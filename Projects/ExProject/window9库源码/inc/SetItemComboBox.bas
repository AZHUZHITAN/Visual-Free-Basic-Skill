#include once "window9.bi"

Sub SetItemComboBox(ByVal gadget As long, ByVal number As long) Export
	SendMessage(GadgetID(gadget),CB_SETCURSEL , CInt(number) ,0)
End Sub
