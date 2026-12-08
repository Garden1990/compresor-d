; Script de Inno Setup para generar el instalador .exe de 64 bits
[Setup]
AppName=API 2500-X Lilac Pro v3
AppVersion=3.0.4
AppPublisher=CustomStudioDSP
DefaultDirName={commoncf64}\VST3
DisableDirPage=no
DefaultGroupName=API 2500-X Lilac Pro v3
OutputDir=installer_out
OutputBaseFilename=Instalar_API_2500X_LilacPro_v3_Win64
Compression=lzma2
SolidCompression=yes
ArchitecturesAllowed=x64compatible
ArchitecturesInstallIn64BitMode=x64compatible
PrivilegesRequired=admin
WizardStyle=modern

[Languages]
Name: "spanish"; MessagesFile: "compiler:Languages\Spanish.isl"

[Files]
Source: "build\API_2500X_LilacPro_v3_artefacts\Release\VST3\API 2500-X Lilac Pro v3.vst3\*"; DestDir: "{app}\API 2500-X Lilac Pro v3.vst3"; Flags: ignoreversion recursesubdirs createallsubdirs

[Messages]
FinishedLabel=La instalacion de API 2500-X Lilac Pro v3 VST3 ha finalizado.%n%nAbre Fender Studio Pro y actualiza la lista de plugins VST3 para empezar a usarlo.
