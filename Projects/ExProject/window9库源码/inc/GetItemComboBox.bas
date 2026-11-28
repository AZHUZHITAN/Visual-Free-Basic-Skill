#include once "window9.bi"

Function GetItemComboBox(ByVal gadget As Long) As Integer Export
	Return SendMessage(GadgetID(gadget),CB_GETCURSEL ,0 ,0)
End Function
