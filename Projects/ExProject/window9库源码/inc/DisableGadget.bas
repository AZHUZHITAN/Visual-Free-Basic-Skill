#include once "window9.bi"

Sub DisableGadget(ByVal gadget As Long, ByVal state As long)  Export
	EnableWindow(Cast(HWND,GadgetID(gadget)),iif(state,0,1))
End Sub

