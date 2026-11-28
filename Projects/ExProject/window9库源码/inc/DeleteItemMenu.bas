#include once "window9.bi"

Sub DeleteItemMenu(ByVal menu As HMENU, ByVal iPos As Long, ByVal flag As long) export
	DeleteMenu(menu, iPos, flag)
End Sub

