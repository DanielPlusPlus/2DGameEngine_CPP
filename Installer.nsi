Name "2DGameEngine"

OutFile "2DGameEngineDemoInstaller.exe"
InstallDir "$PROGRAMFILES\2DGameEngine"
Icon "assets\icons\icon.ico"
UninstallIcon "assets\icons\icon.ico"
RequestExecutionLevel admin

Page directory
Page instfiles

Section "Install"

  SetOutPath "$INSTDIR"
  File "build\2DGameEngineDemo.exe"
  File /r "build\*.dll"
  SetOutPath "$INSTDIR\assets"
  File /r "assets\*.*"
  SetOutPath "$INSTDIR"
  File "readme.txt"
  WriteUninstaller "$INSTDIR\Uninstall.exe"
  CreateDirectory "$SMPROGRAMS\2DGameEngine"
  CreateShortCut "$SMPROGRAMS\2DGameEngine\2DGameEngineDemo.lnk" "$INSTDIR\2DGameEngineDemo.exe" "" "$INSTDIR\assets\icons\icon.ico" 0 SW_SHOWNORMAL "" "$INSTDIR"
  CreateShortCut "$DESKTOP\2DGameEngineDemo.lnk" "$INSTDIR\2DGameEngineDemo.exe" "" "$INSTDIR\assets\icons\icon.ico" 0 SW_SHOWNORMAL "" "$INSTDIR"
  CreateShortCut "$SMPROGRAMS\2DGameEngine\Uninstall.lnk" "$INSTDIR\Uninstall.exe" "" "$INSTDIR\assets\icons\icon.ico"
  WriteRegStr HKLM "Software\Microsoft\Windows\CurrentVersion\Uninstall\2DGameEngine" "DisplayName" "2DGameEngine"
  WriteRegStr HKLM "Software\Microsoft\Windows\CurrentVersion\Uninstall\2DGameEngine" "UninstallString" "$INSTDIR\Uninstall.exe"
  WriteRegStr HKLM "Software\Microsoft\Windows\CurrentVersion\Uninstall\2DGameEngine" "DisplayIcon" "$INSTDIR\assets\icons\icon.ico"

SectionEnd

Section "Uninstall"

  Delete "$INSTDIR\2DGameEngineDemo.exe"
  Delete "$INSTDIR\*.dll"
  RMDir /r "$INSTDIR\assets"
  Delete "$INSTDIR\2DGameEngine.ini"
  Delete "$INSTDIR\stats.txt"
  Delete "$INSTDIR\readme.txt"
  Delete "$INSTDIR\Uninstall.exe"
  Delete "$SMPROGRAMS\2DGameEngine\2DGameEngineDemo.lnk"
  Delete "$SMPROGRAMS\2DGameEngine\Uninstall.lnk"
  RMDir "$SMPROGRAMS\2DGameEngine"
  Delete "$DESKTOP\2DGameEngineDemo.lnk"
  RMDir "$INSTDIR"
  DeleteRegKey HKLM "Software\Microsoft\Windows\CurrentVersion\Uninstall\2DGameEngine"

SectionEnd