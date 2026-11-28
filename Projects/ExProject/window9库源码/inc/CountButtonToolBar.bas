#include once "window9.bi"

Function CountButtonToolBar(ByVal hwndToolBar As Integer) As Integer export
	Return SendMessage( Cast(HWND,hwndToolBar), 1048, 0,0)
End Function

