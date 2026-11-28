#include once "window9.bi"

Function WindowX(ByVal WindowID As HWND) As Integer Export
	Dim As RECT  FWRECT
	GetWindowRect(WindowID,@FWRECT)
	Return FWRECT.left
End Function
