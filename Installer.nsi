Name "2D Engine CPP"

OutFile "2DEngineCPPInstaller.exe"
InstallDir "$PROGRAMFILES\2DEngineCPP"
Icon "assets\icons\icon.ico"
UninstallIcon "assets\icons\icon.ico"
RequestExecutionLevel admin

Page directory
Page instfiles

Section "Install"

  SetOutPath "$INSTDIR"
  File "build\2DEngineCPP.exe"
  File /r "build\*.dll"
  SetOutPath "$INSTDIR\assets"
  File /r "assets\*.*"
  SetOutPath "$INSTDIR"
  File "readme.txt"
  WriteUninstaller "$INSTDIR\Uninstall.exe"
  CreateDirectory "$SMPROGRAMS\2DEngineCPP"
  CreateShortCut "$SMPROGRAMS\2DEngineCPP\2DEngineCPP.lnk" "$INSTDIR\2DEngineCPP.exe" "" "$INSTDIR\assets\icons\icon.ico" 0 SW_SHOWNORMAL "" "$INSTDIR"
  CreateShortCut "$DESKTOP\2DEngineCPP.lnk" "$INSTDIR\2DEngineCPP.exe" "" "$INSTDIR\assets\icons\icon.ico" 0 SW_SHOWNORMAL "" "$INSTDIR"
  CreateShortCut "$SMPROGRAMS\2DEngineCPP\Uninstall.lnk" "$INSTDIR\Uninstall.exe" "" "$INSTDIR\assets\icons\icon.ico"
  WriteRegStr HKLM "Software\Microsoft\Windows\CurrentVersion\Uninstall\2DEngineCPP" "DisplayName" "2DEngineCPP"
  WriteRegStr HKLM "Software\Microsoft\Windows\CurrentVersion\Uninstall\2DEngineCPP" "UninstallString" "$INSTDIR\Uninstall.exe"
  WriteRegStr HKLM "Software\Microsoft\Windows\CurrentVersion\Uninstall\2DEngineCPP" "DisplayIcon" "$INSTDIR\assets\icons\icon.ico"

SectionEnd

Section "Uninstall"

  Delete "$INSTDIR\2DEngineCPP.exe"
  Delete "$INSTDIR\*.dll"
  RMDir /r "$INSTDIR\assets"
  Delete "$INSTDIR\2DEngineCPP.ini"
  Delete "$INSTDIR\stats.txt"
  Delete "$INSTDIR\readme.txt"
  Delete "$INSTDIR\Uninstall.exe"
  Delete "$SMPROGRAMS\2DEngineCPP\2DEngineCPP.lnk"
  Delete "$SMPROGRAMS\2DEngineCPP\Uninstall.lnk"
  RMDir "$SMPROGRAMS\2DEngineCPP"
  Delete "$DESKTOP\2DEngineCPP.lnk"
  RMDir "$INSTDIR"
  DeleteRegKey HKLM "Software\Microsoft\Windows\CurrentVersion\Uninstall\2DEngineCPP"

SectionEnd