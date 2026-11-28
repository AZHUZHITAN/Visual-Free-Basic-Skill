#include once "window9.bi"

Function CreatePopMenu() As HMENU Export
	Var hMessages = CreatePopupMenu()
	win9AddNewGadget(Cast(integer,hMessages) ,win9GetCurrent())
	Return hMessages
End Function
