#include once "window9.bi"

Function OptionGadget(ByVal gadget As Long, _
					ByVal x As Long, ByVal y As Long, _
					ByVal w As Long, ByVal h As Long, _
					ByRef sText As USTRING, _
					ByVal Style As Long) As HWND Export
	Dim InitCtrlEx As INITCOMMONCONTROLSEX
	InitCtrlEx.dwSize = sizeof(INITCOMMONCONTROLSEX)
	InitCtrlEx.dwICC  = ICC_STANDARD_CLASSES
	InitCommonControlsEx(@InitCtrlEx)
	#ifdef UNICODE
		Var hWin = CreateWindowEx(0, "Button", *sText, WS_VISIBLE Or WS_CHILD Or Style, x,y,w,h, win9GetCurrent(), Cast(HMENU,CInt(gadget)), 0, 0)
	#else	
		Var hWin = CreateWindowEx(0, "Button", sText, WS_VISIBLE Or WS_CHILD Or Style, x,y,w,h, win9GetCurrent(), Cast(HMENU,CInt(gadget)), 0, 0)
	#EndIf
	win9AddNewGadget(gadget,hWin )
	win9AddColor(hWin ,15790320,0)
    dim as hwnd hwParent = Cast(HWND,win9GetCurrent())
    for i as Long = 0 to 1000
        if getparent(hwParent) = 0 then
            if getprop(hwParent , "tabstopenable") then
                win9AddTabStop(hwParent , gadget)
            EndIf
            exit for
        else
            hwParent = getparent(hwParent)
            if hwParent = 0 then exit for
        EndIf
    Next
	If win9GetGadgetFont()<>0 Then SendMessage(hWin, WM_SETFONT, win9GetGadgetFont(), 0)
	Return hWin
End Function
