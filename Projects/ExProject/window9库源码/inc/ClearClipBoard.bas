#include once "window9.bi"

Function ClearClipBoard() As Integer Export
	OpenClipboard(0)
	Function = EmptyClipboard()
	CloseClipboard()
End Function
