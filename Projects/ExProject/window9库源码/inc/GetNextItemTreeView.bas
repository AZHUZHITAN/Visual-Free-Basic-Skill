#include once "window9.bi"

Function GetNextItemTreeView(iGadget As Long , iItem As Integer) As Integer
	
	Return Cast(Integer,SendMessage(Gadgetid(iGadget),TVM_GETNEXTITEM,TVGN_NEXT,Cast(LPARAM,iItem)))
	
End Function