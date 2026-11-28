#include Once "window9.bi"

Function GetFirstItemTreeView(iGadget As Long) As Integer
	
	Return Cast(Integer,SendMessage(Gadgetid(iGadget),TVM_GETNEXTITEM,TVGN_ROOT,Cast(LPARAM,0)))
	
End Function