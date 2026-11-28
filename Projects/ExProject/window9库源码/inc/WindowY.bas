#include once "window9.bi"

Function WindowY(ByVal WindowID As HWND) As Integer Export
	Dim As RECT  FWRECT
	GetWindowRect(WindowID,@FWRECT)
	Return FWRECT.top
End Function
