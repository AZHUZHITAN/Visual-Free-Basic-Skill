#include once "window9.bi"

sub Delete_Menu(ByVal menu As HMENU) Export
	SetMenu(GadgetID(cast(integer,menu)),NULL)
	win9RemoveMenu(CInt(menu))
	DestroyMenu(menu)
End Sub
