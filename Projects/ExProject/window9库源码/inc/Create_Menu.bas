#include once "window9.bi"

Function Create_Menu() As HMENU Export
	Var hMessages = CreateMenu()
	win9AddNewGadget (Cast(Integer,hMessages) , win9GetCurrent())
	Return hMessages
End Function
