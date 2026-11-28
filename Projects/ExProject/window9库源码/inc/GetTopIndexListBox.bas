#include once "window9.bi"

Function GetTopIndexListBox(ByVal gadget As long) As Integer Export
	Return SendMessage(GadgetID(gadget), lb_GetTopIndex ,0 ,0)
End Function
