#include once "window9.bi"

Sub DeleteComboBoxItem Alias "DeleteComboBoxItem" (ByVal gadget As Long,ByVal pos_ As long) Export
	SendMessage(GadgetID(gadget), CB_DELETESTRING ,pos_ ,0)
End Sub
