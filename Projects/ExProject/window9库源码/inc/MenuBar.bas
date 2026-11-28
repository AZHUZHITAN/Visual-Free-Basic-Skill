#include once "window9.bi"

Function MenuBar(ByVal menu As HMENU) As Integer Export
	Return AppendMenu(Menu, 2048, 0, 0)
End Function
