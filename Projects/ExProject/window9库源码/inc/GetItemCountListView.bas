#include once "window9.bi"

Function GetItemCountListView(ByVal gadget As Long) As Integer Export
	Dim szClass As USTRING = GetClassName_(GadgetID(gadget))
	If szClass = "ExplorerGadget" Then
		Return SendMessage(GetProp(GadgetID(gadget),"EXPLORERGADGETLISTVIEWWINDOW"),LVM_GETITEMCOUNT,0,0)
	Else
		Return SendMessage(GadgetID(gadget),LVM_GETITEMCOUNT,0,0)
	EndIf
End Function
