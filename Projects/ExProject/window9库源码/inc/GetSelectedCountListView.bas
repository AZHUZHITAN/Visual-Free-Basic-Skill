#include once "window9.bi"

Function GetSelectedCountListView(ByVal gadget As Long, ByVal iArray as long ptr = 0) As Integer Export
	Dim szClass As USTRING = GetClassName_(GadgetID(gadget))
	If szClass = "ExplorerGadget" Then
		Return SendMessage(GetProp(GadgetID(gadget),"EXPLORERGADGETLISTVIEWWINDOW"),4096+50,0,0 )
	Else
		Return SendMessage(GadgetID(gadget),4096+50,0,0 )
	EndIf
End Function
