'控件类
'注意： hWnd 成员存在 Class_Control 类里，因此使用 API的类型 hWnd 需要前面加个点 .hWnd

Type Class_Container Extends Class_Control
   Private : '私有区

   Public : '公共区
   Declare Property BackColor() As Long                  '返回/设置背景色：设置用：BGR(r, g, b) 
   Declare Property BackColor(nColor As Long)

   '{代码不提示}
   Declare Sub SetFrameFrameWithin()  ' 设置 Frame 内控件
   '{代码可提示}    
End Type
Property Class_Container.BackColor() As Long                  '返回/设置背景色： RGB 颜色值(用 BGR(r, g, b) 获取)
   Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(hWndControl)
   If fp Then
      Dim cc As Long = GetCodeColorGDI(fp->BackColor)
      If cc = -1 Then cc = GetSysColor(COLOR_BTNFACE)
      Return cc
   End If
End Property
Property Class_Container.BackColor(nColor As Long)
   If IsWindow(hWndControl) Then
      Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(hWndControl)
      If fp Then
         fp->BackColor = nColor
         Dim nfp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(fp->hWndParent)
         If nfp Then
            SetGadgetColor(nfp->IDC + fp->IDC,nColor,0,1)
         End If
      End If
   End If   
End Property
Sub Class_Container.SetFrameFrameWithin() '
   '利用重复设置属性，来设置 Frame 内控件，这样少一个控件属性
   Dim i As Long
   
   Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(hWndControl)
   If fp Then
      '寻找属于 Frame 内的控件
      
      Dim mjiu As Rect, yjiu1 As Rect, yjiu2 As Rect
      GetWindowRect(hWndControl, @yjiu1)
      MapWindowPoints HWND_DESKTOP, fp->hWndParent, Cast(LPPOINT, Varptr(yjiu1)), 2
      
      '真实控件情况
      Dim mWin As .hWnd
      Dim As Any Ptr p = CreateQueue()
      If p Then
         Do
            mWin = FindWindowEx(fp->hWndParent, mWin, NULL, NULL)
            If mWin = 0 Then Exit Do
            If mWin <> hWndControl Then
               PushQueue(p, mWin)
            End If
         Loop
         Dim u As Long = GetSizeQueue(p)
         Dim i As Long
         If u > 0 Then
            For i = 1 To u
               mWin = PopQueue(p)
               GetWindowRect(mWin, @yjiu2)
               MapWindowPoints HWND_DESKTOP, fp->hWndParent, Cast(LPPOINT, Varptr(yjiu2)), 2
               If ((yjiu1.Right - yjiu1.Left) * (yjiu1.bottom - yjiu1.top)) / ((yjiu2.Right - yjiu2.Left) * (yjiu2.bottom - yjiu2.top)) > 1 Then
                  '目标必须比本控件小
                  If IntersectRect(@mjiu, @yjiu1, @yjiu2) Then
                     '获取相交的矩形
                     If ((mjiu.Right - mjiu.Left) * (mjiu.bottom - mjiu.top)) / ((yjiu2.Right - yjiu2.Left) * (yjiu2.bottom - yjiu2.top)) > 0.80 Then
                        SetParent(mWin, hWndControl)
                        SetWindowPos(mWin, 0, yjiu2.Left - yjiu1.Left, yjiu2.top - yjiu1.top, 0, 0, SWP_NOZORDER Or SWP_NOACTIVATE Or SWP_NOSIZE)
                     End If
                  End If
               End If
            Next
         End If
      End If
      DeleteQueue(p)
   End If
   
End Sub

