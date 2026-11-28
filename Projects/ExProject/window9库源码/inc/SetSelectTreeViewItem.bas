#include Once "window9.bi"

Sub Setselecttreeviewitem(iGadget As Long  , iPos As Integer ) Export
	
	Setfocus(Gadgetid(iGadget))
	
	sendmessage(Gadgetid(iGadget) , TVM_SELECTITEM ,  TVGN_CARET , Cast(lparam, iPos))
	
End Sub

Function Getitemtreeview(Byval iGadget As Long = 0) As Integer Export
    Return Cast(Integer , TreeView_GetSelection(Gadgetid(iGadget)))
End Function