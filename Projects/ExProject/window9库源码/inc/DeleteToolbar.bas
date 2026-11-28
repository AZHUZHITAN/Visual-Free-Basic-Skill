#include once "window9.bi"

Sub DeleteToolBar(ByVal hwndToolBar As Integer) Export
	Dim As hImageList hImageList = GetProp(Cast(HWND,hwndToolBar),"HIMAGELISTTOOLBAR")
	If hImageList <> 0 Then
		ImageList_Destroy(hImageList)
		RemoveProp(Cast(HWND,hwndToolBar),"HIMAGELISTTOOLBAR")
	EndIf
	DestroyWindow(Cast(HWND,hwndToolBar))
End Sub