@echo off
title John Saves Da World
cd /d "%~dp0"

".\UZDoom\uzdoom.exe" -iwad "freedoom2.wad" -file "COMTEX.pk3" "sigma.pk3" "JohnSavesDaWorld1.wad" "M60 Sprites.wad" "MAP02.wad" "MAP03.wad" "MAP99.wad" "OTEX_1.1.WAD" "TEXTURES.wad" +skill 3 +map MAP99

pause