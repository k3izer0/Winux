Get-ChildItem -File | Where-Object { $_.Extension -notin '.bat', '.exe' } | ForEach-Object {
    try {
        code --reuse-window $_.FullName
        if ($LASTEXITCODE -ne 0) {
            Write-Host "[ERROR] Failed to open: $($_.Name)" -ForegroundColor Red
        }
        else {
            Write-Host "[OK] Opened: $($_.Name)" -ForegroundColor Green
        }
    }
    catch {
        Write-Host "[ERROR] $($_.Name): $_" -ForegroundColor Red
    }
}
