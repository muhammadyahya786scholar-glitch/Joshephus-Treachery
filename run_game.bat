@echo off
rem Opens the game through a tiny local web server so YouTube music is allowed to play.
cd /d "%~dp0"
start "" http://localhost:8000/josephus_circle.html
where python >nul 2>&1 && (python -m http.server 8000) || (py -m http.server 8000)
pause
