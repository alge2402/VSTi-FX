Unicode true
RequestExecutionLevel admin
SetCompressor /SOLID zlib
ManifestDPIAware true
CRCCheck force
ShowInstDetails show
ShowUninstDetails show

!include "MUI2.nsh"
!include "LogicLib.nsh"
!include "x64.nsh"

!define VERSION "0.3.0"
!define APPKEY "Software\Microsoft\Windows\CurrentVersion\Uninstall\VSTi-FX"
!ifdef UPDATE
  !define LABEL "VSTi-FX Update"
  !define MODE "Update"
!else
  !define LABEL "VSTi-FX Setup"
  !define MODE "Setup"
!endif

Name "${LABEL} ${VERSION}"
OutFile "${OUTPUT}"
InstallDir "$COMMONFILES64\VST3\VSTi-FX"
VIProductVersion "0.3.0.0"
VIAddVersionKey "LegalCopyright" "Copyright (c) VSTi-FX contributors"
VIAddVersionKey "ProductName" "VSTi-FX"
VIAddVersionKey "ProductVersion" "0.3.0"
VIAddVersionKey "FileDescription" "${LABEL}"
VIAddVersionKey "FileVersion" "0.3.0"

Var Result
Var Details
Var PS
Var RegisteredPath
Var HostNoticeShown

!define MUI_ABORTWARNING
!define MUI_PAGE_CUSTOMFUNCTION_SHOW ShowHostNotice
!insertmacro MUI_PAGE_WELCOME
!insertmacro MUI_PAGE_LICENSE "${PAYLOAD}\Documentation\LICENSE"
!insertmacro MUI_PAGE_DIRECTORY
!insertmacro MUI_PAGE_COMPONENTS
!insertmacro MUI_PAGE_INSTFILES
!define MUI_FINISHPAGE_SHOWREADME
!define MUI_FINISHPAGE_SHOWREADME_TEXT "$(OpenManualText)"
!define MUI_FINISHPAGE_SHOWREADME_FUNCTION OpenManual
!define MUI_FINISHPAGE_SHOWREADME_NOTCHECKED
!insertmacro MUI_PAGE_FINISH
!insertmacro MUI_UNPAGE_CONFIRM
!insertmacro MUI_UNPAGE_INSTFILES

!insertmacro MUI_LANGUAGE "German"
!insertmacro MUI_LANGUAGE "English"

LangString CloseHosts ${LANG_GERMAN} "Bitte Projekte speichern und OpenDAW, Mixcraft sowie andere VST3-Hosts schließen."
LangString CloseHosts ${LANG_ENGLISH} "Save your projects and close OpenDAW, Mixcraft and any other VST3 hosts."
LangString ConfirmMove ${LANG_GERMAN} "Diese bekannten VSTi-FX-Bundles werden gesichert und aus den VST3-Suchpfaden verschoben. Fortfahren?"
LangString ConfirmMove ${LANG_ENGLISH} "Back up these known VSTi-FX bundles and move them out of the VST3 search paths?"
LangString ExistingPath ${LANG_GERMAN} "Für VSTi-FX ist bereits ein anderes Verzeichnis registriert."
LangString ExistingPath ${LANG_ENGLISH} "A different VSTi-FX directory is already registered."
LangString InstallerError ${LANG_GERMAN} "VSTi-FX konnte den Vorgang nicht abschließen."
LangString InstallerError ${LANG_ENGLISH} "VSTi-FX could not complete the operation."
LangString InstallVerified ${LANG_GERMAN} "Dateien der gewählten Plugins wurden für VSTi-FX 0.3.0 geprüft."
LangString InstallVerified ${LANG_ENGLISH} "The selected VSTi-FX 0.3.0 plug-ins passed file verification."

LangString OpenManualText ${LANG_GERMAN} "Deutsches Benutzerhandbuch öffnen"
LangString OpenManualText ${LANG_ENGLISH} "Open the English user manual"
LangString ManualPath ${LANG_GERMAN} "VSTi-FX-0.3.0-Benutzerhandbuch-DE.pdf"
LangString ManualPath ${LANG_ENGLISH} "VSTi-FX-0.3.0-User-Manual-EN.pdf"
LangString UnsupportedArch ${LANG_GERMAN} "VSTi-FX erfordert Windows x64."
LangString UnsupportedArch ${LANG_ENGLISH} "VSTi-FX requires Windows x64."

Function OpenManual
  ExecShell "open" "$INSTDIR\Documentation\PDF\$(ManualPath)"
FunctionEnd

Function ShowHostNotice
  ${If} $HostNoticeShown == ""
    StrCpy $HostNoticeShown "1"
    MessageBox MB_OK|MB_ICONINFORMATION "$(CloseHosts)"
  ${EndIf}
FunctionEnd

!macro SelectPowerShell
  SetRegView 64
  StrCpy $PS "$WINDIR\Sysnative\WindowsPowerShell\v1.0\powershell.exe"
!macroend

!macro CallMigration mode action
  nsExec::ExecToStack '"$PS" -NoLogo -NoProfile -NonInteractive -ExecutionPolicy Bypass -File "$PLUGINSDIR\Windows-Migration.ps1" -Mode ${mode} -Action ${action} -Target "$INSTDIR" -Stage "$PLUGINSDIR" -Language $LANGUAGE'
  Pop $Result
  Pop $Details
  DetailPrint "$Details"
!macroend

!macro ExtractEngine
  SetOutPath "$PLUGINSDIR"
  File "${ENGINE}"
  File "${JOURNAL}"
  File "${PAYLOAD}\release-inputs.json"
  File "${PAYLOAD}\documentation.json"
!macroend

Function .onInit
  !insertmacro MUI_LANGDLL_DISPLAY
  ${IfNot} ${RunningX64}
    IfSilent +2
      MessageBox MB_OK|MB_ICONSTOP "$(UnsupportedArch)"
    SetErrorLevel 1
    Abort
  ${EndIf}
  !insertmacro SelectPowerShell
  ReadRegStr $RegisteredPath HKLM "${APPKEY}" "InstallLocation"
  ${If} $RegisteredPath != ""
    StrCpy $INSTDIR "$RegisteredPath"
  ${EndIf}
FunctionEnd

!macro Effect section name
  Section "${name}" ${section}
    SetOverwrite on
    SetOutPath "$PLUGINSDIR\bundles"
    File /r "${PAYLOAD}\bundles\VSTi-FX ${name}.vst3"
  SectionEnd
!macroend

!include "${EFFECTS}"

Section -Apply
  ${If} $RegisteredPath != ""
  ${AndIf} $RegisteredPath != $INSTDIR
    StrCpy $Details "$(ExistingPath) $RegisteredPath"
    Goto failed
  ${EndIf}
  !insertmacro ExtractEngine
  File /r "${PAYLOAD}\Documentation"
  ClearErrors
  WriteUninstaller "$PLUGINSDIR\Uninstall.exe"
  IfErrors failed
  !insertmacro CallMigration "${MODE}" "Review"
  ${If} $Result == 10
    IfSilent refused
    MessageBox MB_YESNO|MB_ICONEXCLAMATION|MB_DEFBUTTON2 "$(ConfirmMove)$\r$\n$\r$\n$Details" IDYES approved
    Goto refused
  ${ElseIf} $Result != 0
    Goto failed
  ${EndIf}
approved:
  !insertmacro CallMigration "${MODE}" "Apply"
  ${If} $Result != 0
    Goto failed
  ${EndIf}
  DetailPrint "$(InstallVerified)"
  Goto done
refused:
  SetErrorLevel 2
  Abort
failed:
  SetErrorLevel 1
  IfSilent +2
    MessageBox MB_OK|MB_ICONSTOP "$(InstallerError)$\r$\n$Details"
  Abort
done:
SectionEnd

Function un.onInit
  !insertmacro SelectPowerShell
  ReadRegDWORD $0 HKLM "${APPKEY}" "Language"
  ${If} $0 == ${LANG_GERMAN}
    StrCpy $LANGUAGE "${LANG_GERMAN}"
  ${ElseIf} $0 == ${LANG_ENGLISH}
    StrCpy $LANGUAGE "${LANG_ENGLISH}"
  ${EndIf}
  ReadRegStr $RegisteredPath HKLM "${APPKEY}" "InstallLocation"
  ${If} $RegisteredPath == ""
  ${OrIf} $RegisteredPath != $INSTDIR
    SetErrorLevel 1
    Abort
  ${EndIf}
FunctionEnd

Section Uninstall
  InitPluginsDir
  !insertmacro ExtractEngine
  !insertmacro CallMigration "Uninstall" "Review"
  ${If} $Result != 0
    Goto failed
  ${EndIf}
  !insertmacro CallMigration "Uninstall" "Apply"
  ${If} $Result != 0
    Goto failed
  ${EndIf}
  SetOutPath "$TEMP"
  Delete "$INSTDIR\Uninstall.exe"
  RMDir "$INSTDIR"
  Goto done
failed:
  SetErrorLevel 1
  IfSilent +2
    MessageBox MB_OK|MB_ICONSTOP "$(InstallerError)$\r$\n$Details"
  Abort
done:
SectionEnd