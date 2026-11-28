#include once "window9.bi"

Sub ResetAllListBox(ByVal gadget As long) Export
	SendMessage(GadgetID(gadget),lb_ResetContent ,0 ,0)
End Sub
