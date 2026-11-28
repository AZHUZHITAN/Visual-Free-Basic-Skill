#include once "window9.bi"

Function LenItemTextListBox(ByVal gadget As long, ByVal item As Long) As Integer Export
	Return SendMessage(GadgetID(gadget), lb_GetTextLen ,CInt(item) ,0)
End Function
