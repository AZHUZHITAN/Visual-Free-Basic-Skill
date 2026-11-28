#include once "window9.bi"

Function DateCalendarGadget(ByVal gadget As Long, _
							ByVal x As Long, ByVal y As Long, _
							ByVal w As long, ByVal h As Long) As HWND Export
	Var hWin = CreateWindowEx(0, "SysDateTimePick32", "", WS_CHILD Or WS_VISIBLE, x,y,w,h, Cast(HWND,win9GetCurrent()), Cast(HMENU,CInt(gadget)),0,0)
	win9AddNewGadget (gadget,hWin)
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
	If win9GetGadgetFont()<>0 Then SendMessage(Cast(hwnd,hWin),WM_SETFONT,win9GetGadgetFont(),0)
	Return hWin
End Function
