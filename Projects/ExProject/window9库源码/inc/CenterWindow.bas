#include once "window9.bi"

Sub CenterWindow(hWindow As HWND, hwndParent As HWND = null) Export
   Dim wRect As RECT, wRect2 As RECT, x As Long, y As Long, w As Long, h As Long
   GetWindowRect(hWindow, @wRect)
   wRect.Right  = wRect.Right  - wRect.Left
   wRect.bottom = wRect.bottom - wRect.top
   w = GetSystemMetrics(0)
   h = GetSystemMetrics(1)
   If hwndParent Then
      GetWindowRect(hwndParent, @wRect2)
      wRect2.Right  = wRect2.Right  - wRect2.Left
      wRect2.bottom = wRect2.bottom - wRect2.top
   Else
      wRect2.Right  = w
      wRect2.bottom = h
   End If
   x = (wRect2.Right - wRect.Right)   / 2 + wRect2.Left
   y = (wRect2.bottom - wRect.bottom) / 2 + wRect2.top
   If hwndParent Then
      If x + wRect.Right > w  Then x = w - wRect.Right
      If y + wRect.bottom > h Then y = wRect.bottom - h
   End If
   If x < 0 Then x = 0
   If y < 0 Then y = 0
   MoveWindow(hWindow, x, y, wRect.Right, wRect.bottom, 1)
End Sub
