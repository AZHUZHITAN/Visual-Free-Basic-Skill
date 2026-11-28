#include once "window9.bi"

Function CountItemListBox(ByVal gadget As Long) As Integer Export
	Return SendMessage(GadgetID(gadget),LB_GETCOUNT ,0 ,0)
End Function
