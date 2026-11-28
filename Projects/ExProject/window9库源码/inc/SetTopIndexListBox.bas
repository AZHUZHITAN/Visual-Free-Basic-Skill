#include once "window9.bi"

Sub SetTopIndexListBox(ByVal gadget As long, ByVal item As Long) Export
	SendMessage(GadgetID(gadget), lb_SetTopIndex , CInt(item) ,0)
End sub
