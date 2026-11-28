
#include once "window9.bi"

Function ButtonGadget(ByVal gadget As Long, _
               ByVal x As Long,ByVal y As Long, _
               ByVal w As Long,ByVal h As Long, _
               ByRef sWindowTitle As USTRING, ByVal Style As Long) As hWnd Export
   #ifdef UNICODE
      Var hWin = CreateWindowEx( 0, "Button", *sWindowTitle, WS_VISIBLE Or WS_CHILD Or Style, x,y,w,h, Cast(hWnd,win9GetCurrent()), Cast(HMENU,CInt(gadget)), 0, 0)
   #else   
      Var hWin = CreateWindowEx( 0, "Button", sWindowTitle, WS_VISIBLE Or WS_CHILD Or Style, x,y,w,h, Cast(hWnd,win9GetCurrent()), Cast(HMENU,CInt(gadget)), 0, 0)
   #endif
   win9AddNewGadget(gadget,hWin)
    Dim As hwnd hwParent = Cast(HWND,win9GetCurrent())
    For i As Long = 0 To 1000
        If GetParent(hwParent) = 0 Then
            If GetProp(hwParent , "tabstopenable") Then
                win9AddTabStop(hwParent , gadget)
            EndIf
            Exit For
        else
            hwParent = GetParent(hwParent)
            If hwParent = 0 Then Exit For
        EndIf
    Next
   If win9GetGadgetFont()<>0 Then SendMessage(hWin,WM_SETFONT,win9GetGadgetFont(),0)
   Return hWin
End Function
