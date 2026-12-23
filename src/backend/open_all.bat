Get-ChildItem -File | Where-Object 
{ $_.Extension -notin '.bat', '.exe' } 
| ForEach-Object { code --reuse-window $_.FullName }
