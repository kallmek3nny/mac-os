#!/bin/sh
# SPDX-License-Identifier: MIT
# Capture a single macOS probe, or recover reports after an interrupted boot.
set -eu
umask 007

usage() {
    echo 'Usage: capture-crash.sh run <log-dir> <executable> [args...]' >&2
    echo '       capture-crash.sh recover <log-dir>' >&2
    exit 64
}

[ "$#" -ge 2 ] || usage
mode=$1
logs=$2
shift 2
[ -d "$logs" ] || usage
logs=$(CDPATH= cd -- "$logs" && pwd)
errors="$logs/collector-errors.log"

report_dirs() {
    printf '%s\n' /Library/Logs/DiagnosticReports
    printf '%s\n' "${report_home:-/var/root}/Library/Logs/DiagnosticReports"
    printf '%s\n' /var/root/Library/Logs/DiagnosticReports
}

save_report_baseline() {
    : > "$logs/report-baseline.txt"
    while IFS= read -r dir; do
        [ -d "$dir" ] || continue
        /usr/bin/find "$dir" -type f \
            \( -name '*.ips' -o -name '*.crash' -o -name '*.panic' \) \
            -print 2>> "$errors" >> "$logs/report-baseline.txt" || :
    done <<EOF
$(report_dirs)
EOF
}

driver_snapshot() {
    {
        /usr/sbin/ioreg -r -c IntelGtBringup -d 1 -l -w0
        /usr/sbin/ioreg -r -c IntelGtAcceleratorBridge -d 1 -l -w0
    } > "$logs/driver-$1.txt" 2>> "$errors" || :
}

collect_reports() {
    while IFS= read -r dir; do
        [ -d "$dir" ] || continue
        /usr/bin/find "$dir" -type f \
            \( -name '*.ips' -o -name '*.crash' -o -name '*.panic' \) \
            -print 2>> "$errors" |
        while IFS= read -r report; do
            /usr/bin/grep -F -x -q "$report" "$logs/report-baseline.txt" && continue
            /bin/cp -n "$report" "$logs/reports/" 2>> "$errors" || :
        done
    done <<EOF
$(report_dirs)
EOF
}

collect_failure() {
    /bin/mkdir -p "$logs/reports"
    report_home=$(/usr/bin/dscl . -read "/Users/${SUDO_USER:-$(/usr/bin/id -un)}" NFSHomeDirectory 2>> "$errors" |
        /usr/bin/sed -n 's/^NFSHomeDirectory: //p')
    case "$mode" in
        run)
            # ReportCrash can publish asynchronously after wait(1) returns.
            attempt=0
            while [ "$attempt" -lt 10 ]; do
                collect_reports
                report_count=$(/usr/bin/find "$logs/reports" -type f -print |
                    /usr/bin/wc -l | /usr/bin/tr -d ' ')
                if [ "$report_count" -gt 0 ]; then break; fi
                attempt=$((attempt+1))
                /bin/sleep 1
            done ;;
        recover) collect_reports ;;
    esac
    collect_reports
    start=$(/bin/cat "$logs/start-time.txt")
    /usr/bin/log show --start "$start" --style compact --predicate \
        'process == "ReportCrash" OR process == "WindowServer" OR process == "loginwindow" OR process CONTAINS[c] "Metal" OR process CONTAINS[c] "IOGPU" OR subsystem CONTAINS[c] "Metal" OR subsystem CONTAINS[c] "IOGPU" OR (process == "kernel" AND (eventMessage CONTAINS[c] "IntelGt" OR eventMessage CONTAINS[c] "GPU Panic"))' \
        > "$logs/unified-$mode.log" 2>> "$errors" || :
    if [ -f "$logs/probe.log" ]; then
        /usr/bin/awk '/^STEP / {last=$0} END {if (last != "") print last}' \
            "$logs/probe.log" > "$logs/last-step.txt"
    fi
    {
        printf 'probe: %s\n' "$name"
        printf 'mode: %s\n' "$mode"
        if [ -f "$logs/exit-status.txt" ]; then
            printf 'exit: %s\n' "$(/bin/cat "$logs/exit-status.txt")"
        fi
        if [ -f "$logs/last-step.txt" ]; then
            /bin/cat "$logs/last-step.txt"
        fi
        printf 'new crash reports:\n'
        /usr/bin/find "$logs/reports" -type f -print
        if [ -f "$logs/timeout.txt" ]; then
            /bin/cat "$logs/timeout.txt"
        fi
    } > "$logs/summary.txt"
}

case "$mode" in
    recover)
        [ "$#" -eq 0 ] && [ -f "$logs/started" ] && [ -f "$logs/executable.txt" ] || usage
        name=$(/bin/cat "$logs/executable.txt")
        report_home=$(/bin/cat "$logs/user-home.txt" 2>/dev/null || :)
        [ -f "$logs/report-baseline.txt" ] || : > "$logs/report-baseline.txt"
        /bin/mkdir -p "$logs/reports"
        /usr/sbin/sysctl kern.boottime > "$logs/recovery-boot.txt" 2>> "$errors" || :
        driver_snapshot recovery
        collect_failure
        printf 'Recovered macOS diagnostics in %s\n' "$logs"
        ;;
    run)
        [ "$#" -ge 1 ] && [ -x "$1" ] && [ ! -e "$logs/started" ] || usage
        name=${1##*/}
        /usr/bin/touch "$errors"
        printf '%s\n' "$@" > "$logs/command.txt"
        /usr/bin/dscl . -read "/Users/${SUDO_USER:-$(/usr/bin/id -un)}" NFSHomeDirectory \
            2>> "$errors" | /usr/bin/sed -n 's/^NFSHomeDirectory: //p' > "$logs/user-home.txt" || :
        report_home=$(/bin/cat "$logs/user-home.txt" 2>/dev/null || :)
        umask 007
        /usr/bin/chgrp admin "$logs" 2>> "$errors" || :
        /bin/chmod 2770 "$logs"
        /bin/mkdir -p "$logs/reports"
        /usr/bin/chgrp admin "$logs/reports" 2>> "$errors" || :
        /bin/chmod 2770 "$logs/reports"
        save_report_baseline
        printf '%s\n' "$name" > "$logs/executable.txt"
        /bin/date '+%Y-%m-%d %H:%M:%S' > "$logs/start-time.txt"
        /usr/bin/touch "$logs/started"
        {
            /usr/bin/sw_vers
            /usr/sbin/sysctl kern.boottime
            /usr/bin/dwarfdump --uuid "$1"
        } > "$logs/system.txt" 2>> "$errors" || :
        driver_snapshot before

        /usr/bin/env -i PATH=/usr/bin:/bin "$@" > "$logs/probe.log" 2>&1 &
        child=$!
        printf '%s\n' "$child" > "$logs/pid.txt"
        (
            /bin/sleep 20
            if /bin/kill -0 "$child" 2>/dev/null; then
                printf 'Probe exceeded 20 seconds\n' > "$logs/timeout.txt"
                target=$(/bin/ps -o pid= -o comm= -p "$child" |
                    /usr/bin/awk -v expected="$name" '$2 ~ ("/" expected "$") || $2 == expected {print $1; exit}')
                if [ -n "$target" ]; then
                    printf '%s\n' "$target" > "$logs/sampled-pid.txt"
                    /usr/bin/sample "$target" 1 10 -file "$logs/sample.txt" >> "$errors" 2>&1 || :
                else
                    /bin/ps -Ao pid,ppid,stat,comm,args > "$logs/processes-at-timeout.txt" 2>> "$errors" || :
                fi
                /bin/kill -TERM "$child" 2>/dev/null || :
                /bin/sleep 2
                /bin/kill -KILL "$child" 2>/dev/null || :
            fi
        ) &
        watchdog=$!
        trap '/bin/kill "$watchdog" "$child" 2>/dev/null || :' HUP INT TERM
        status=0
        wait "$child" 2>> "$errors" || status=$?
        /bin/kill "$watchdog" 2>/dev/null || :
        wait "$watchdog" 2>/dev/null || :
        trap - HUP INT TERM
        if [ -f "$logs/timeout.txt" ]; then status=124; fi
        printf '%s\n' "$status" > "$logs/exit-status.txt"
        driver_snapshot after
        if [ "$status" -ne 0 ]; then collect_failure; fi
        exit "$status"
        ;;
    *) usage ;;
esac
