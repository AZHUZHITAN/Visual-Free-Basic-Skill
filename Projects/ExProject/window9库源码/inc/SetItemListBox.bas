#include once "window9.bi"

Sub SetItemListBox(ByVal gadget As long, ByVal number As Long) Export
	SendMessage(GadgetID(gadget),LB_SETCURSEL ,CInt(number) ,0)
End Sub
