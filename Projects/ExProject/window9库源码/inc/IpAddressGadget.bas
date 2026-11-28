#include once "window9.bi"

Function IpAddressGadget(ByVal gadget As integer, _
						ByVal x As Integer, ByVal y As Integer, _
						ByVal w As Integer, ByVal h As Integer) As HWND Export
	Var hWin=CreateWindowEx(0, "SysIPAddress32", "", WS_CHILD Or WS_VISIBLE, x,y,w,h, win9GetCurrent(),Cast(HMENU,gadget),0,0)
	win9AddNewGadget(gadget,hWin)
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
