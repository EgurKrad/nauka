$ErrorActionPreference = "Stop"

g++ -std=c++14 -Wall -Wextra -O2 main.cpp -mwindows -lgdi32 -luser32 -o world_simulation.exe
if ($LASTEXITCODE -ne 0) {
    throw "Kompilacja nie powiodla sie."
}

Write-Host "Zbudowano: world_simulation.exe"
