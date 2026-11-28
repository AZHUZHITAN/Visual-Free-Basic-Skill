#include once "window9.bi"

Function CalendarGadget(ByVal gadget As Long, _
               ByVal x As Long, ByVal y As Long, _
               ByVal w As Long, ByVal h As Long, _
               ByVal Style As Long=0) As hWnd Export
   Var hWin =CreateWindowEx(Style, "SysMonthCal32", "", WS_CHILD Or WS_VISIBLE, x,y,w,h, Cast(hWnd,win9GetCurrent()), Cast(HMENU,CInt(gadget)),0,0)
   win9AddNewGadget(gadget,hWin)
    Dim As hwnd hwParent = Cast(HWND,win9GetCurrent())
    for i as Long = 0 to 1000
        if getparent(hwParent) = 0 then
            If GetProp(hwParent , "tabstopenable") Then
                win9AddTabStop(hwParent , gadget)
            EndIf
            exit for
        else
            hwParent = getparent(hwParent)
            if hwParent = 0 then exit for
        EndIf
    Next
   If win9GetGadgetFont()<>0 Then SendMessage(Cast(HWND,hWin),WM_SETFONT,win9GetGadgetFont(),0)
   Return hWin
End Function
