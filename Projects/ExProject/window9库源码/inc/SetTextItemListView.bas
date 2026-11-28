#include Once "window9.bi"

Sub Settextitemlistview(Byval gadget   As Long, _
							Byval Item_    As Long, _
							Byval SubItem_ As Long, _
							Byref txt      As USTRING) Export
	Dim ListViewItem As LVITEM
	With ListViewItem
		.iSubItem   = SubItem_
		#ifdef UNICODE
			.pszText    = Cast(Any Ptr , *txt)
		#else	
			.pszText    = Strptr(txt)
		#endif
		.cchTextMax = Len(txt)
	End With
	SendMessage(Gadgetid( gadget),LVM_SETITEMTEXT,Cint(Item_) ,Cast(LPARAM,@ListViewItem))
End Sub
