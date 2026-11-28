Type Class_Picture Extends Class_Control
   Declare Property Icon() As hIcon '返回/设置 关联的图标句柄，必须具有SS_ICON样式控件才有效。
   Declare Property Icon(nIcon As hIcon)
   Declare Property Image() As HBITMAP '返回/设置 关联的位图BMP句柄 ，必须具有SS_BITMAP样式控件才有效。
   Declare Property Image(nBitmap As hBitmap)
   Declare Sub DeleteIcon()  '删除与静态控件关联的图标
   Declare Sub DeleteImage() '删除与静态控件关联的位图
   '{代码不提示}
   Declare Sub Pack() '将在本控件内部的真实控件，内置入本控件中，成为子控件。
   
End Type

'----------------------------------------------------------------------------------------------------------------------------------------------------------------

Property Class_Picture.Icon() As hIcon         '返回/设置 关联的图标句柄，必须具有SS_ICON样式控件才有效。
  Return Cast(HICON, SendMessage(hWndControl, STM_GETICON, 0, 0)) 
End Property
Property Class_Picture.Icon(nIcon As hIcon)
  PostMessage(hWndControl, STM_SETICON, CPtr(wParam, nIcon), 0)
End Property
Property Class_Picture.Image() As hBitmap         '返回/设置 关联的位图BMP句柄，必须具有SS_BITMAP样式控件才有效。
  Return Cast(hBitmap, SendMessage(hWndControl, STM_GETIMAGE, 0, 0))
End Property
Property Class_Picture.Image(nBitmap As hBitmap)
  PostMessage(hWndControl, STM_SETIMAGE, CPtr(wParam, nBitmap), 0)
End Property
Sub Class_Picture.DeleteIcon()
   DeleteObject(Cast(HGDIOBJ, SendMessageW(hWndControl, STM_SETICON, 0, 0)))
End Sub
Sub Class_Picture.DeleteImage()
   DeleteObject(Cast(HGDIOBJ, SendMessageW(hWndControl, STM_SETIMAGE, Cast(wParam, IMAGE_BITMAP), 0)))
End Sub
Sub Class_Picture.Pack() ' '将在本控件内部的真实控件，内置入本控件中，成为子控件。
   Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(hWndControl)
   If fp Then
      '真实控件情况
      Dim mWin() As .hWnd
      Dim fWin   As .hWnd = This.hWndForm '父窗口
      If fWin = 0 Then Return
      Dim mjiu As Rect, yjiu1 As Rect, yjiu2 As Rect
      GetWindowRect(hWndControl, @yjiu1)
      MapWindowPoints HWND_DESKTOP, fWin, Cast(LPPOINT, Varptr(yjiu1)), 2
      Dim As Long i = 1, u
      ReDim mWin(100)
      Do
         mWin(i) = FindWindowEx(fWin, mWin(i -1), NULL, NULL)
         If mWin(i) = 0 Then Exit Do
         i += 1
         If i > UBound(mWin) Then ReDim Preserve mWin(i + 100)
      Loop
      For i = 1 To UBound(mWin)
         If mWin(i)=0 then exit for 
         If mWin(i) = hWndControl Then Continue For
         GetWindowRect(mWin(i), @yjiu2)
         MapWindowPoints HWND_DESKTOP, fWin, Cast(LPPOINT, Varptr(yjiu2)), 2
         If ((yjiu1.Right - yjiu1.Left) * (yjiu1.bottom - yjiu1.top)) / ((yjiu2.Right - yjiu2.Left) * (yjiu2.bottom - yjiu2.top)) > 1 Then
            '目标必须比本控件小
            If IntersectRect(@mjiu, @yjiu1, @yjiu2) Then
               '获取相交的矩形
               If ((mjiu.Right - mjiu.Left) * (mjiu.bottom - mjiu.top)) / ((yjiu2.Right - yjiu2.Left) * (yjiu2.bottom - yjiu2.top)) > 0.80 Then
                  '当超过 80%的面积在本控件内,就内置窗口
                  SetParent mWin(i), hWndControl
                  SetWindowPos(mWin(i), 0, yjiu2.Left - yjiu1.Left, yjiu2.top - yjiu1.top, 0, 0, SWP_NOZORDER Or SWP_NOSIZE Or SWP_NOACTIVATE)
               End If
            End If
         End If
      Next
   End If
End Sub