gcc *.c -o winux.exe

if ($LASTEXITCODE -eq 0) {
    Write-Host "Compilation successful!"
}
else {
    Write-Host "Compilation failed!"
}