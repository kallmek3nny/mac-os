# READ-ONLY status probe of the laptop (written by Quick). Changes nothing.
"--- identity ---"; hostname; whoami
"--- uptime / OS ---"; (Get-CimInstance Win32_OperatingSystem | Select-Object Caption,Version,LastBootUpTime | Format-List | Out-String).Trim()
"--- network ---"; (Get-NetIPAddress -AddressFamily IPv4 | Where-Object IPAddress -notlike '127.*' | Select-Object InterfaceAlias,IPAddress | Format-Table -Auto | Out-String).Trim()
"--- disk 0 partitions ---"; (Get-Partition -DiskNumber 0 | Select-Object PartitionNumber,DriveLetter,@{n='SizeMB';e={[int]($_.Size/1MB)}},Type,GptType | Format-Table -Auto | Out-String).Trim()
"--- OPENCORE volume ---"; Get-Volume | Where-Object FileSystemLabel -eq 'OPENCORE' | Format-List FileSystemLabel,FileSystem,SizeRemaining,Size | Out-String
"--- firmware boot entries ---"; bcdedit /enum firmware
"--- sshd ---"; (Get-Service sshd | Select-Object Status,StartType | Format-List | Out-String).Trim()
