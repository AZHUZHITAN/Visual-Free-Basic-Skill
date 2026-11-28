#include once "window9.bi"

Function GetItemListBox(ByVal gadget As long) As Integer Export
	Return SendMessage(GadgetID(gadget),LB_GETCURSEL ,0 ,0)
End Function
