@echo off
setlocal
REM ====== สร้างปลั๊กอิน + ตัวติดตั้ง .exe ในคลิกเดียว (Windows) ======
REM ต้องมี: Visual Studio 2022 (Desktop development with C++), CMake, Git, Inno Setup 6

cd /d "%~dp0"

echo [1/4] เตรียม yt-dlp และ ffmpeg...
if not exist installer\tools mkdir installer\tools
if not exist installer\tools\yt-dlp.exe (
  curl -L -o installer\tools\yt-dlp.exe https://github.com/yt-dlp/yt-dlp/releases/latest/download/yt-dlp.exe || goto :err
)
if not exist installer\tools\ffmpeg.exe (
  curl -L -o installer\tools\ffmpeg.zip https://github.com/BtbN/FFmpeg-Builds/releases/download/latest/ffmpeg-master-latest-win64-gpl.zip || goto :err
  tar -xf installer\tools\ffmpeg.zip -C installer\tools || goto :err
  for /d %%D in (installer\tools\ffmpeg-*) do copy /y "%%D\bin\ffmpeg.exe" installer\tools\ffmpeg.exe >nul
  for /d %%D in (installer\tools\ffmpeg-*) do rmdir /s /q "%%D"
  del installer\tools\ffmpeg.zip
)

echo [2/4] ตั้งค่าโปรเจกต์ (ครั้งแรกจะโหลด JUCE ใช้เวลาสักครู่)...
cmake -B build -G "Visual Studio 17 2022" -A x64 || goto :err

echo [3/4] คอมไพล์ปลั๊กอิน...
cmake --build build --config Release || goto :err

echo [4/4] สร้างตัวติดตั้ง...
set "ISCC=%ProgramFiles(x86)%\Inno Setup 6\ISCC.exe"
if not exist "%ISCC%" set "ISCC=%ProgramFiles%\Inno Setup 6\ISCC.exe"
if not exist "%ISCC%" ( echo ไม่พบ Inno Setup 6 - ติดตั้งจาก https://jrsoftware.org/isdl.php แล้วรันใหม่ & goto :err )
"%ISCC%" installer\setup.iss || goto :err

echo.
echo เสร็จแล้ว! ตัวติดตั้งอยู่ที่ installer\output\KeyBpmFetcher_Setup.exe
pause
exit /b 0

:err
echo.
echo *** เกิดข้อผิดพลาด - ก๊อปข้อความด้านบนส่งให้ผู้ช่วยแก้ได้ ***
pause
exit /b 1
