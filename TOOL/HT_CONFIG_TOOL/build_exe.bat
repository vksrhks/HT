@echo off
chcp 65001 >nul
echo ====================================================
echo   HT Config Tool - 고객사 배포용 단일 실행 파일 빌드
echo ====================================================
echo.
echo [1] 필수 라이브러리(PyInstaller) 설치 확인 중...
python -m pip install pyinstaller pyserial PyQt5 >nul 2>&1

echo [2] 기존 빌드 찌꺼기 청소 중...
if exist "build" rmdir /s /q "build"
if exist "dist" rmdir /s /q "dist"
if exist "main.spec" del /q "main.spec"

echo [3] PyInstaller를 통한 단일 실행파일 빌드 시작...
:: 아이콘 파일이 준비되면 아래 명령어에 --icon=app_icon.ico 를 추가하세요.
python -m PyInstaller --noconfirm --noconsole --onefile main.py

echo.
if exist "dist\main.exe" (
    echo [4] 빌드 성공! 파일 이름을 HT_Config_Tool.exe로 변경합니다.
    ren "dist\main.exe" "HT_Config_Tool.exe"
    echo.
    echo ====================================================
    echo   모든 작업이 완료되었습니다!
    echo   dist 폴더 안의 'HT_Config_Tool.exe' 파일을
    echo   고객사에게 배포하시면 됩니다.
    echo ====================================================
) else (
    echo [4] 오류: 빌드에 실패했습니다. 파이썬 환경을 확인하세요.
)
echo.
pause
