#include once "window9.bi"

Sub CreateIconItemMenu(ByVal menu As HMENU, _
						ByVal Number As Long, _
						ByVal ImageId As Hbitmap) Export
	SetMenuItemBitmaps(menu,number,0,ImageId,0)
End Sub
