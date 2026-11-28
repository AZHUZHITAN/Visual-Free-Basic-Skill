#include once "window9.bi"

Function WindowClientWidth(ByVal wnd As HWND) As Integer Export
	Dim As RECT r
	GetClientRect(wnd,@r)
	Return r.right
End Function

