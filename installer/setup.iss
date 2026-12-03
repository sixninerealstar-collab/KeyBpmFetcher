; Inno Setup script — สร้างตัวติดตั้ง KeyBpmFetcher_Setup.exe
; ต้องสร้างปลั๊กอินก่อน (build.bat) แล้วค่อยคอมไพล์ไฟล์นี้ด้วย Inno Setup

#define AppName "Key BPM Fetcher"
#define AppVer  "1.0.0"
#define VstSrc  "..\build\KeyBpmFetcher_artefacts\Release\VST3\Key BPM Fetcher.vst3"

[Setup]
AppId={{7C1F3B52-5B1E-4C8A-9A55-3E8E0B6D9A11}
AppName={#AppName}
AppVersion={#AppVer}
DefaultDirName={commonpf64}\KeyBpmFetcher
DisableDirPage=yes
DefaultGroupName={#AppName}
DisableProgramGroupPage=yes
OutputDir=output
OutputBaseFilename=KeyBpmFetcher_Setup
Compression=lzma2/max
SolidCompression=yes
PrivilegesRequired=admin
ArchitecturesAllowed=x64compatible
ArchitecturesInstallIn64BitMode=x64compatible
WizardStyle=modern
UninstallDisplayName={#AppName}

[Files]
; ตัวปลั๊กอิน -> โฟลเดอร์ VST3 มาตรฐานที่ FL Studio สแกน
Source: "{#VstSrc}\*"; DestDir: "{commoncf64}\VST3\Key BPM Fetcher.vst3"; Flags: ignoreversion recursesubdirs createallsubdirs
; เครื่องมือดึงเสียง (ใส่ไว้ใน installer\tools\ ก่อนคอมไพล์ ถ้าไม่มีจะข้ามไป)
Source: "tools\yt-dlp.exe"; DestDir: "{app}\tools"; Flags: ignoreversion skipifsourcedoesntexist
Source: "tools\ffmpeg.exe"; DestDir: "{app}\tools"; Flags: ignoreversion skipifsourcedoesntexist

[Messages]
FinishedLabel=ติดตั้งเสร็จแล้ว%nเปิด FL Studio > Options > Manage plugins > กด "Find installed plugins" (Verify plugins) แล้วค้นหา "Key BPM Fetcher"
