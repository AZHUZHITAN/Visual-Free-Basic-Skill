#include once "window9.bi"

Sub UpdateItem(ByVal gadget As long, ByVal item As long) Export
	SendMessage(GadgetID(gadget),4096+42,item ,0)
End Sub
