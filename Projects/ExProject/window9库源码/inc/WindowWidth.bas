#include once "window9.bi"

Function WindowWidth(ByVal WindowID As HWND) As Integer Export
	Dim As RECT  FWRECT
	GetWindowRect(WindowID,@FWRECT)
	Return FWRECT.right-FWRECT.left
End Function
