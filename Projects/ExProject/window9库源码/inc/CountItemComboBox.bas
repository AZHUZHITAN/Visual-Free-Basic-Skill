#include once "window9.bi"

Function CountItemComboBox(ByVal gadget As long) As Integer Export
	Return SendMessage(GadgetID(gadget),CB_GETCOUNT ,0 ,0)
End Function
