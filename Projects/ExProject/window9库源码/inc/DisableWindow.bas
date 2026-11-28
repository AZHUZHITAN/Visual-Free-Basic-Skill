#include once "window9.bi"

Sub DisableWindow(ByVal hWin As HWND, ByVal state As Long)  Export
	EnableWindow(hWin,iif(state,0,1))
End Sub
