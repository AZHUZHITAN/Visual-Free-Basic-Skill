#include once "window9.bi"

Function FreeMenu(ByVal menu as HMENU) As Integer Export
	Return SetMenu(GadgetID(cast(integer,menu)),0)
End Function
