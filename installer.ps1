
cls

Set-Alias printf Write-Host
Set-Alias input Read-Host

printf "============================"
printf " WINUX AUTOMATIC INSTALLER    ~by k3izer0"
printf "============================"

function Test-Command {
    param ([string] $name)

    return [bool](Get-Command $name -ErrorAction SilentlyContinue)
}

printf ""
printf "[Checking whether GIT exists...]"

if (-not (Test-Command git)) {
    printf "[Git does not exist!]"
    printf "[Installing git...]"

    winget install --id Git.Git -e

    if ($LASTEXITCODE -ne 0) {
        printf "[Error whilst installing git, try installing it manually!]"
        exit 1
    }

    printf "[Git installed successfully!]"
}
else {
    printf "[Git already exists, skipping installation...]"
}

printf "[Cloning Winux repository...]"

git clone https://github.com/k3izer0/Winux.git

if ($LASTEXITCODE -eq 0) {
    printf "[Successfully cloned Winux]"
}
else {
    printf "[Something went wrong, script will be terminated]"
    exit 1
}

printf "[Navigating to the autostart directory...]"

Set-Location Winux\src\backend\autostart

printf ""

$answer = (input "Would you like to enable autostart for Winux? [Y/N]").ToLower()

if ($answer -eq "y" -or $answer -eq "yes") {

    if (-not (Test-Command python)) {
        printf "[Python is not installed!]"
        printf "[Installing Python...]"

        winget install --id Python.Python.3.14 -e

        if ($LASTEXITCODE -ne 0) {
            printf "[Could not install Python, terminating script]"
            exit 1
        }
    }

    if (-not (Test-Command python)) {
        printf "[Python is not accessible! Restart PowerShell and retry.]"
        exit 1
    }

    printf "[Installing pyshortcuts...]"

    python -m pip install pyshortcuts

    if ($LASTEXITCODE -ne 0) {
        printf "[Failed to install pyshortcuts]"
        exit 1
    }

    printf "[Enabling Winux autostart...]"

    python enable_auto_start.py

    if ($LASTEXITCODE -ne 0) {
        printf "[Failed to enable autostart]"
        exit 1
    }
}
elseif ($answer -eq "n" -or $answer -eq "no") {
    printf "[Skipping autostart...]"
}
else {
    printf "[Invalid answer]"
    exit 1
}

printf ""

printf "=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=--=-=-=-=-=-=-=-=-=-"
printf "WINUX IS INSTALLED, GO TO THE GITHUB FOR THE NEXT STEPS"
printf "=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=--=-=-=-=-=-=-=-=-=-"
