#include once "window9.bi"

Sub HideWindow(ByVal hWin As HWND, ByVal state As Long) Export
	ShowWindow(hWin,iif(state,0,1))
End Sub
