#include once "window9.bi"

Function GadgetY(ByVal gadget As Long) As Long Export
	Dim As RECT  r
	Dim As Point pt
	GetWindowRect(GadgetID(gadget),@r)
	pt.x = r.left: pt.y = r.top
	ScreenToClient(GetParent(GadgetID(gadget)),@pt)
	Return Cast(Long,pt.y)
End Function
