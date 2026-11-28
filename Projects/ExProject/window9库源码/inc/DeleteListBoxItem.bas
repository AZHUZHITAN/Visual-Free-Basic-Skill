#include once "window9.bi"

Sub DeleteListBoxItem(ByVal gadget As long, ByVal npos As Long) Export
	SendMessage(GadgetID(gadget), lb_DeleteString , CInt(npos) ,0)
End Sub
