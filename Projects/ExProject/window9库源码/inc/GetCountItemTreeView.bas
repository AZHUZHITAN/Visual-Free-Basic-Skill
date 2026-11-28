#include once "window9.bi"

Function GetCountItemTreeView(ByVal gadget As long) As Integer
	Return SendMessage(GadgetID(gadget),TVM_GETCOUNT,0,0)
End Function
