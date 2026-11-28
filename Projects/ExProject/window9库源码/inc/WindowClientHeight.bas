#include once "window9.bi"

Function WindowClientHeight(ByVal wnd As HWND) As Integer Export
	Dim As RECT r
	GetClientRect(wnd,@r)
	Return r.bottom
End Function

