#include once "window9.bi"

Function WindowHeight(ByVal WindowID As HWND) As Integer Export
	Dim As RECT  FWRECT
	GetWindowRect(WindowID,@FWRECT)
	Return FWRECT.bottom-FWRECT.top
End Function
