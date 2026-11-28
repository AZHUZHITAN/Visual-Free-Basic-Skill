#include once "window9.bi"

Sub SetColumnWidthListBox(ByVal gadget As long, ByVal w As Long) Export
	SendMessage(GadgetID(gadget), lb_SetColumnWidth, CInt(w), 0)
End Sub
