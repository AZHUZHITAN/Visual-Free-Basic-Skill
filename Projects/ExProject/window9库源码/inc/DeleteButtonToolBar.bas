#include once "window9.bi"

Sub DeleteButtonToolBar(ByVal hwndToolBar As Integer, ByVal IndexButton As Long) Export
	SendMessage( Cast(hwnd,hwndToolBar), 1046 , CInt(IndexButton) ,0)
End Sub
