@echo off
echo.
echo ==============================================
echo HT Config Tool - 빌드 스크립트 (PyInstaller)
echo ==============================================
echo.

echo 1. 패키지 설치 확인 중...
pip install PyQt5
pip install pyinstaller
pip install pyserial

echo.
echo 2. EXE 파일 빌드 시작...
pyinstaller --noconsole --onefile --windowed --icon=logo.png main.py

echo.
echo ==============================================
echo 빌드가 완료되었습니다.
echo dist 폴더 안에 생성된 main.exe 파일의 이름을
echo HT_Config_Tool.exe 등으로 변경하여 사용하세요.
echo ==============================================
pause
