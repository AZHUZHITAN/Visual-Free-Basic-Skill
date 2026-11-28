#include once "window9.bi"

Sub SetTransferTextLineEditorGadget(ByVal gadget As long, ByVal state As Long) Export
	SendMessage(GadgetID(gadget),(&H400 + 72),0,Cast(LPARAM,CInt(state) Xor 1))
End Sub
