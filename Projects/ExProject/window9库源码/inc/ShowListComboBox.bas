#include once "window9.bi"

Sub ShowListComboBox(ByVal gadget As long, ByVal state As long) Export
	SendMessage(GadgetID(gadget), CB_SHOWDROPDOWN , CInt(State) ,0)
End Sub
