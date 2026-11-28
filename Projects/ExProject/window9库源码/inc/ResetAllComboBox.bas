#include once "window9.bi"

Sub ResetAllComboBox(ByVal gadget As long) Export
	SendMessage(GadgetID(gadget),CB_RESETCONTENT ,0 ,0)
End Sub
