; Inno Setup 6 script for Enable Viacam 2.1.4 (x64 Fork with Macros)
; Based on the original Enable Viacam installer by Cesar Mauri Loba

#define APPNAME         "Enable Viacam"
#define APPNAME_SHORT   "eViacam"
#define VERSION         "2.1.4-macro"
#define PUBLISHER       "ivomjunior (baseado em Enable Viacam por Cesar Mauri Loba)"
#define REPO_URL        "https://github.com/ivomjunior/eviacam-fork"

[Setup]
AppId={{BF2FC5F6-EC88-4CA5-BD83-DC6613FD077D}
AppName={#APPNAME}
AppVersion={#VERSION}
AppVerName={#APPNAME} 2.1.4 (Fork com Macros)
AppPublisher={#PUBLISHER}
AppPublisherURL={#REPO_URL}
AppSupportURL={#REPO_URL}/issues
AppUpdatesURL={#REPO_URL}/releases

VersionInfoVersion=2.1.4.0
VersionInfoTextVersion=v{#VERSION}
VersionInfoCompany={#PUBLISHER}
VersionInfoDescription=Instalador para {#APPNAME} (x64)
VersionInfoProductName={#APPNAME}
VersionInfoProductVersion=2.1.4.0

ArchitecturesAllowed=x64compatible
ArchitecturesInstallIn64BitMode=x64compatible

SourceDir=..
OutputDir=build_win\release
OutputBaseFilename=eviacam-2.1.4-macro-setup-x64
SetupIconFile=win32\installer.ico
LicenseFile=COPYING

DefaultDirName={autopf}\{#APPNAME}
DefaultGroupName={#APPNAME}
UninstallDisplayIcon={app}\bin\eviacam.exe

PrivilegesRequired=admin
PrivilegesRequiredOverridesAllowed=dialog
CloseApplications=yes
Compression=lzma2/max
SolidCompression=yes
WizardStyle=modern
ShowLanguageDialog=yes

[Languages]
Name: "portuguese"; MessagesFile: "compiler:Languages\BrazilianPortuguese.isl"
Name: "english"; MessagesFile: "compiler:Default.isl"

[CustomMessages]
portuguese.StartupIconTask=Iniciar Enable Viacam com o Windows
english.StartupIconTask=Start Enable Viacam with Windows

[Tasks]
Name: "desktopicon"; Description: "{cm:CreateDesktopIcon}"
Name: "startupicon"; Description: "{cm:StartupIconTask}"; Flags: unchecked

[Files]
Source: "build_win\dist\*"; DestDir: "{app}\bin"; Flags: recursesubdirs createallsubdirs ignoreversion
Source: "COPYING"; DestDir: "{app}\doc"; DestName: "license.txt"; Flags: ignoreversion
Source: "README.md"; DestDir: "{app}\doc"; Flags: ignoreversion

[Icons]
Name: "{group}\{#APPNAME}"; Filename: "{app}\bin\eviacam.exe"; WorkingDir: "{app}\bin"
Name: "{group}\{cm:UninstallProgram,{#APPNAME}}"; Filename: "{uninstallexe}"
Name: "{autodesktop}\{#APPNAME}"; Filename: "{app}\bin\eviacam.exe"; WorkingDir: "{app}\bin"; Tasks: desktopicon
Name: "{userstartup}\{#APPNAME}"; Filename: "{app}\bin\eviacam.exe"; WorkingDir: "{app}\bin"; Tasks: startupicon

[Registry]
Root: HKCU; Subkey: "Software\eviacam\settings"; ValueType: string; ValueName: "language"; ValueData: "Portuguese (Brazilian)"; Languages: portuguese; Flags: createvalueifdoesntexist

[Run]
Filename: "{app}\bin\eviacam.exe"; Description: "{cm:LaunchProgram,{#APPNAME}}"; WorkingDir: "{app}\bin"; Flags: nowait postinstall skipifsilent
