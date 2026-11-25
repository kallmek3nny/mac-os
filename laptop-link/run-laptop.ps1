$ErrorActionPreference = "Continue"
$here = Split-Path -Parent $MyInvocation.MyCommand.Path
$out  = Join-Path $here "laptop-out.txt"
$cmd  = Join-Path $here "laptop-cmd.ps1"
$gitSsh = "C:\Program Files\Git\usr\bin\ssh.exe"
$ssh = if (Test-Path $gitSsh) { $gitSsh } else { "$env:WINDIR\System32\OpenSSH\ssh.exe" }
$key  = "$env:USERPROFILE\.ssh\intel-laptop-setup"
$kh   = "$env:USERPROFILE\.ssh\intel-laptop-windows.known_hosts"
$target = "kenny@192.168.0.180"
"=== run started $(Get-Date -Format o) using $ssh ===" | Set-Content $out -Encoding utf8
foreach ($f in @($ssh,$key,$kh,$cmd)) { if (-not (Test-Path $f)) { "MISSING: $f" | Add-Content $out } }
$sshArgs = @("-i",$key,"-o","IdentitiesOnly=yes","-o","UserKnownHostsFile=$kh","-o","StrictHostKeyChecking=yes","-o","BatchMode=yes","-o","ConnectTimeout=10",$target,"powershell -NoProfile -NonInteractive -Command -")
Get-Content $cmd -Raw | & $ssh @sshArgs 2>&1 | ForEach-Object { "$_" } | Add-Content $out -Encoding utf8
"=== exit code $LASTEXITCODE  finished $(Get-Date -Format o) ===" | Add-Content $out
Get-Content $out
