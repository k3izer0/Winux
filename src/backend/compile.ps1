cls
Write-Host "                                                                       
██╗    ██╗██╗███╗   ██╗██╗   ██╗██╗  ██╗
██║    ██║██║████╗  ██║██║   ██║╚██╗██╔╝
██║ █╗ ██║██║██╔██╗ ██║██║   ██║ ╚███╔╝ ~  beta compiler  ~
██║███╗██║██║██║╚██╗██║██║   ██║ ██╔██╗   made by k3izer0 
╚███╔███╔╝██║██║ ╚████║╚██████╔╝██╔╝ ██╗
 ╚══╝╚══╝ ╚═╝╚═╝  ╚═══╝ ╚═════╝ ╚═╝  ╚═╝" 
                                          

Write-Host "     +- _ - _ -+"  -ForegroundColor Red
Write-Host "    compiler v0.0.1"  -ForegroundColor Cyan
Write-Host "     +_ - _ - _+"  -ForegroundColor Red
Write-Host ""

$ans = Read-Host("Do you want to compile winux from source [Y]es [N]o").ToLower()

if($ans -eq "y" -or $ans -eq "yes") {
    cmake -S . -B build `
  -G "MinGW Makefiles" `
  -DCMAKE_TOOLCHAIN_FILE=C:/vcpkg/scripts/buildsystems/vcpkg.cmake `
  -DVCPKG_TARGET_TRIPLET=x64-mingw-dynamic `
  -DCMAKE_C_COMPILER=gcc `
  -DCMAKE_CXX_COMPILER=g++

  cmake --build build
  }
