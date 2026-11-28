'下面内容由 VisualFreeBasic 6.0.0 自动产生，请勿自己修改
'[VFB_PROJECT_SETUP_START]
'NumObjects=1
'ProjectName=WindowColor
'CompilationMode=0
'CompilationDebug=0
'ProjectType=GUI
'ShowConsole=1
'MultiLanguage=0
'OmitInformation=0
'StartupIcon=
'UseWinXPthemes=1
'StrUnicode=0
'UseAdminPriv=0
'DeleteGeneratedCode=1
'Namespace=0
'AutoAdd64=0
'APIversion=0
'AddCompOps=
'LastRunFilename=WindowColor
'Major=0
'Minor=0
'Revision=0
'Build=0
'FileMajor=0
'FileMinor=0
'FileRevision=0
'FileBuild=0
'AutoIncrement=3
'DefaultCompiler=32
'Comments=
'CompanyName=
'FileDescription=
'LegalCopyrights=
'LegalTrademarks=
'ProductName=

'Module=.\WindowColor.bas|0|156||Yes|
'TopTab=.\WindowColor.bas|True|0|156
'[VFB_PROJECT_SETUP_END]
#include once "window9.bi"

Sub WindowColor(ByVal hWin As HWND, ByVal colorRGB As ULong) Export
   Var hbr = CreateSolidBrush(Cast(COLORREF, colorRGB))
   Dim nn As HBRUSH = getClassLongPtr(hWin, GCLP_HBRBACKGROUND)
   If nn Then DeleteObject nn
   SetClassLongPtr(hWin, GCLP_HBRBACKGROUND, Cast(LONG_PTR, hbr))
   InvalidateRect(hWin, NULL, True)
End Sub
