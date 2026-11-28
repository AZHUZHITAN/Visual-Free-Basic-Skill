'[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\forms\Form1.frm|568]
'-----------------------------------------------------------------------------
' 由 VisualFreeBasic 6.0.5 生成的源代码
' 生成时间：2026年07月25日 16时54分22秒
' 更多信息请访问 www.yfvb.com 
'-----------------------------------------------------------------------------

'------------------------------------------------------------------------------
'VisualFreeBasic 自动生成的 Form1 函数
'------------------------------------------------------------------------------

'{FORM_WS_EX_NOACTIVATE3}  '为无焦点窗口创建定义
Function Form1_Class_Form.Show(hWndParent As .hWnd = HWND_DESKTOP, Modal As Boolean = False, UserData As Integer = 0) As .hWnd '加载窗口并且显示, 模态显示用True {2.True.False} UserData 是传递给创建事件的参数，不保存数值
   '注：hWnd 是类属性，与API的 hWnd 冲突，因此使用 .hWnd 表示API，就是前面加个小数点。
   If This.Repeat = False Then '是不是不允许多开窗口
      If IsWindow(This.hWnd) Then
         This.FlashWindow
         Return This.hWnd
      End if
   End If
   '{FORM_WS_EX_NOACTIVATE}  '为无焦点窗口创建多线程代码
   
   '创建一个窗口
   Dim NewhWnd As .hWnd = OpenWindow(!"\u52C7\u82B3\u81EA\u52A8\u6821\u65F6\u0020\u0031\u002E\u0031\uFF08\u8BEF\u5DEE\u00B1\u0030\u002E\u0035\u79D2\uFF09", DpiScaleI(0), DpiScaleI(0), DpiScaleI(295), DpiScaleI(239), WS_CAPTION Or WS_SYSMENU Or WS_CLIPSIBLINGS Or WS_CLIPCHILDREN Or WS_POPUP Or WS_SIZEBOX, WS_EX_WINDOWEDGE Or WS_EX_TOPMOST Or WS_EX_LEFT Or WS_EX_LTRREADING Or WS_EX_RIGHTSCROLLBAR Or WS_EX_CONTROLPARENT, Cast(WNDPROC, @Form1_FORMPROCEDURE), hWndParent, !"\u81EA\u52A8\u6821\u65F6\u005F\u0046\u006F\u0072\u006D\u0031")
   '{FORM_WS_EX_NOACTIVATE2}  '为无焦点窗口返回窗口句柄
   hWnd = NewhWnd
   If IsWindow(NewhWnd) = 0 Then Return 0
   'Setwindowcallback(CInt(@Form1_FORMPROCEDURE()), 1)
   SetPropW(NewhWnd, "OLDWNDPROC", Cast(HANDLE, .SetWindowLongPtrW(NewhWnd, GWLP_WNDPROC, Cast(LONG_PTR, @Form1_FORMPROCEDURE()))))
   
   Dim fp As FormControlsPro_TYPE Ptr = New FormControlsPro_TYPE
   vfb_Set_Control_Ptr(NewhWnd, fp)
   Dim rcParent As RECT '为控件布局属性，初始化数据用
   .GetClientRect(NewhWnd, @rcParent)
   rcParent.Right  = DpiUnScaleI(rcParent.Right) ' 为自动响应DPI，全部调整为 100%DPI 时的数值
   rcParent.Bottom = DpiUnScaleI(rcParent.Bottom)
   fp->hWndParent  = hWndParent
   fp->nName       = "Form1"
   Dim fIDC As Long = VFB_Gadget_IDC '预防多线程下发生问题
   DimS S_IDC() As Long, S_hwnd() As .hWnd 'W9库需要唯一IDC，而复用窗口，一直弹窗将会耗尽IDC，虽然可以弹3.6万次，但AI说了，虽然发生渺茫，但也有可能，那么只能做回收操作
   Dim i        As Long, u        As Long, S_Y As Long
   u = UBound(S_IDC)
   If u > -1 Then
      For i = 0 To u
         If IsWindow(S_hwnd(i)) = 0 Then
            fIDC      = S_IDC(i) '窗口已经关闭，就使用旧的IDC
            S_hwnd(i) = NewhWnd
            S_Y       = 1
            Exit For
         End If
      Next
   End If
   If S_Y = 0 Then
      i = u + 1
      ReDim Preserve S_IDC(i), S_hwnd(i)
      S_IDC(i)  = fIDC '备份IDC
      S_hwnd(i) = NewhWnd
      VFB_Gadget_IDC +=108 '累计IDC，适应W9库必须所有窗口的控件都要保存唯一的IDC      
   End If
   
   fp->IDC = fIDC
   
   '给窗口设置其它参数
   SetClassLongPtrW(NewhWnd, GCL_STYLE, CS_VREDRAW Or  CS_HREDRAW Or  CS_DBLCLKS)
   '图标
   fp->BigIcon   = LoadImage(app.hInstance, "ICON_TIME", IMAGE_ICON, 48, 48, LR_SHARED)
   fp->SmallIcon = LoadImage(app.hInstance, "ICON_TIME", IMAGE_ICON, 32, 32, LR_SHARED)
   W9SetWindowIcon(NewhWnd, ICON_BIG, fp->BigIcon)
   W9SetWindowIcon(NewhWnd, ICON_SMALL, fp->SmallIcon)
   '菜单
   '启动位置
   .CenterWindow(NewhWnd)
   hWnd = NewhWnd '在特殊情况下，多开窗口后发生 hWnd 的值被前一个窗口替换的情况
   '鼠标穿透 透明度 透明颜色
   
   
   This.TransColor = GetCodeColorGDI(&H197F7F7F)
   fp->TransColor = &H197F7F7F
   This.MousePointer = 0
   This.BackColor = GetCodeColorGDI(&H0F7F7F7F)
   fp->BackColor = &H0F7F7F7F
   
   
   
   '[Create main window]  创建主窗口，在此前一行插入。
   Dim hWndControl As .hWnd '控件句柄
   
   '[Create control top]  顶部创建控件的代码，（主要为了顶部菜单，必须在所有控件之前创建）在此前一行插入。
   
      fp->VrControls = new FormControlsPro_TYPE '创建虚拟控件链表
   fp = fp->VrControls
   If fp Then 
      This.Label1.hWndForm = hWnd 
      fp->hWndParent = hWnd
      fp->Index = -1
      fp->IDC = 102
      fp->nText = !"\u6807\u51C6\u7684\u7F51\u7EDC\u65F6\u95F4\uFF1A"
      This.Label1.IDC =102
      fp->nName = !"\u004C\u0061\u0062\u0065\u006C\u0031"
      fp->Style = (fp->Style And &H00FFFFFF) Or (Cast(UInteger,0) Shl 24)
      This.Label1.CAPTION = !"\u6807\u51C6\u7684\u7F51\u7EDC\u65F6\u95F4\uFF1A"
      fp->Style Or= &H1 
      fp->Style Or= &H2 
      This.Label1.ForeColorGDIplue =GetCodeColorGDIplue(&H087F7F7F,&HFF000000)
      fp->ForeColor =&H087F7F7F
      This.Label1.BackColorGDIplue =GetCodeColorGDIplue(&H0F7F7F7F,&HFFE0E0E0)
      fp->BackColor =&H0F7F7F7F
      This.Label1.Font = "Microsoft YaHei,9,0"
      This.Label1.FontWidth =0
      This.Label1.FontAngle =0
      fp->Style = (fp->Style And &HFF00FFFF) Or (Cast(UInteger,0) Shl 16)
      fp->Style Or= &H4 
      fp->Style And= Not &H8 
      fp->nLeft = 18
      fp->nTop = 127
      fp->nWidth = 305
      fp->nHeight = 17
   End IF

   fp->VrControls = new FormControlsPro_TYPE '创建虚拟控件链表
   fp = fp->VrControls
   If fp Then 
      This.Label2.hWndForm = hWnd 
      fp->hWndParent = hWnd
      fp->Index = -1
      fp->IDC = 103
      fp->nText = !"\u73B0\u5728\u7684\u7535\u8111\u65F6\u95F4\uFF1A"
      This.Label2.IDC =103
      fp->nName = !"\u004C\u0061\u0062\u0065\u006C\u0032"
      fp->Style = (fp->Style And &H00FFFFFF) Or (Cast(UInteger,0) Shl 24)
      This.Label2.CAPTION = !"\u73B0\u5728\u7684\u7535\u8111\u65F6\u95F4\uFF1A"
      fp->Style Or= &H1 
      fp->Style Or= &H2 
      This.Label2.ForeColorGDIplue =GetCodeColorGDIplue(&H087F7F7F,&HFF000000)
      fp->ForeColor =&H087F7F7F
      This.Label2.BackColorGDIplue =GetCodeColorGDIplue(&H0F7F7F7F,&HFFE0E0E0)
      fp->BackColor =&H0F7F7F7F
      This.Label2.Font = "Microsoft YaHei,9,0"
      This.Label2.FontWidth =0
      This.Label2.FontAngle =0
      fp->Style = (fp->Style And &HFF00FFFF) Or (Cast(UInteger,0) Shl 16)
      fp->Style Or= &H4 
      fp->Style And= Not &H8 
      fp->nLeft = 18
      fp->nTop = 148
      fp->nWidth = 305
      fp->nHeight = 17
   End IF

   hWndControl = CheckBoxGadget(fIDC+104,  DpiScaleI(16), DpiScaleI(173), DpiScaleI(132),DpiScaleI(22),!"\u6BCF\u6B21\u5F00\u7535\u8111\u81EA\u52A8\u6821\u6B63",WS_CHILD Or WS_CLIPCHILDREN Or WS_CLIPSIBLINGS Or BS_AUTOCHECKBOX Or BS_TEXT Or BS_NOTIFY Or BS_LEFT Or BS_VCENTER Or BS_MULTILINE Or WS_VISIBLE Or WS_TABSTOP)
   If hWndControl Then 
      SetPropW(hWndControl, "OLDWNDPROC", Cast(HANDLE, .SetWindowLongPtrW(hWndControl, GWLP_WNDPROC, Cast(LONG_PTR, @Form1_CODEPROCEDURE))))
      Dim fp As FormControlsPro_TYPE ptr = new FormControlsPro_TYPE
      vfb_Set_Control_Ptr(hWndControl,fp)
      fp->hWndParent = hWnd
      fp->Index = -1
      fp->IDC = 104
      fp->nText = !"\u6BCF\u6B21\u5F00\u7535\u8111\u81EA\u52A8\u6821\u6B63"
      This.Check1.hWnd = hWndControl 
      This.Check1.IDC =104
      fp->nName = !"\u0043\u0068\u0065\u0063\u006B\u0031"
      This.Check1.CAPTION = !"\u6BCF\u6B21\u5F00\u7535\u8111\u81EA\u52A8\u6821\u6B63"
      This.Check1.ForeColor =GetCodeColorGDI(&H087F7F7F,GetSysColor(COLOR_BTNTEXT))
      fp->ForeColor =&H087F7F7F
      This.Check1.BackColor =GetCodeColorGDI(&H0F7F7F7F,GetSysColor(COLOR_BTNFACE))
      fp->BackColor =&H0F7F7F7F
      This.Check1.Font = "Microsoft YaHei,9,0"
      fp->nLeft = 16
      fp->nTop = 173
      fp->nWidth = 132
      fp->nHeight = 22
   End IF

   hWndControl = ButtonGadget(fIDC+105, DpiScaleI(206), DpiScaleI(175), DpiScaleI(65),DpiScaleI(26),!"\u7ACB\u5373\u6821\u6B63",WS_CHILD Or WS_CLIPSIBLINGS Or BS_PUSHBUTTON Or BS_VCENTER Or BS_CENTER Or WS_VISIBLE Or WS_TABSTOP)
   If hWndControl Then 
      SetPropW(hWndControl, "OLDWNDPROC", Cast(HANDLE, .SetWindowLongPtrW(hWndControl, GWLP_WNDPROC, Cast(LONG_PTR, @Form1_CODEPROCEDURE))))
      Dim fp As FormControlsPro_TYPE ptr = new FormControlsPro_TYPE
      vfb_Set_Control_Ptr(hWndControl,fp)
      fp->hWndParent = hWnd
      fp->Index = -1
      fp->IDC = 105
      fp->nText = !"\u7ACB\u5373\u6821\u6B63"
      This.Command1.hWnd = hWndControl 
      This.Command1.IDC =105
      fp->nName = !"\u0043\u006F\u006D\u006D\u0061\u006E\u0064\u0031"
      This.Command1.CAPTION = !"\u7ACB\u5373\u6821\u6B63"
      This.Command1.Font = "Microsoft YaHei,9,0"
      fp->nLeft = 206
      fp->nTop = 175
      fp->nWidth = 65
      fp->nHeight = 26
   End IF

   fp->VrControls = new FormControlsPro_TYPE '创建虚拟控件链表
   fp = fp->VrControls
   If fp Then 
      This.Timer1.hWndForm = hWnd 
      fp->hWndParent = hWnd
      fp->Index = -1
      fp->IDC = 106
      fp->nText = ""
      This.Timer1.IDC =106
      fp->nName = !"\u0054\u0069\u006D\u0065\u0072\u0031"
      This.Timer1.Interval = 1000
      fp->Style Or= &H1 
      This.Timer1.Enabled = True
      fp->nLeft = 1
      fp->nTop = 107
   End IF

   hWndControl = W9CustomGadget("static", fIDC+107,  DpiScaleI(21), DpiScaleI(3), DpiScaleI(115),DpiScaleI(115),"",WS_CHILD Or SS_NOTIFY Or WS_CLIPCHILDREN Or WS_CLIPSIBLINGS Or WS_VISIBLE Or WS_TABSTOP ,0)
   If hWndControl Then 
      SetPropW(hWndControl, "OLDWNDPROC", Cast(HANDLE, .SetWindowLongPtrW(hWndControl, GWLP_WNDPROC, Cast(LONG_PTR, @Form1_CODEPROCEDURE))))
      Dim fp As FormControlsPro_TYPE ptr = new FormControlsPro_TYPE
      vfb_Set_Control_Ptr(hWndControl,fp)
      fp->hWndParent = hWnd
      fp->Index = 0
      fp->IDC = 107
      fp->nText = ""
      This.Picture1(0).hWnd = hWndControl 
      This.Picture1(0).IDC =107
      fp->nName = !"\u0050\u0069\u0063\u0074\u0075\u0072\u0065\u0031"
      fp->nLeft = 21
      fp->nTop = 3
      fp->nWidth = 115
      fp->nHeight = 115
   End IF

   hWndControl = W9CustomGadget("static", fIDC+108,  DpiScaleI(163), DpiScaleI(5), DpiScaleI(115),DpiScaleI(115),"",WS_CHILD Or SS_NOTIFY Or WS_CLIPCHILDREN Or WS_CLIPSIBLINGS Or WS_VISIBLE Or WS_TABSTOP ,0)
   If hWndControl Then 
      SetPropW(hWndControl, "OLDWNDPROC", Cast(HANDLE, .SetWindowLongPtrW(hWndControl, GWLP_WNDPROC, Cast(LONG_PTR, @Form1_CODEPROCEDURE))))
      Dim fp As FormControlsPro_TYPE ptr = new FormControlsPro_TYPE
      vfb_Set_Control_Ptr(hWndControl,fp)
      fp->hWndParent = hWnd
      fp->Index = 1
      fp->IDC = 108
      fp->nText = ""
      This.Picture1(1).hWnd = hWndControl 
      This.Picture1(1).IDC =108
      fp->nName = !"\u0050\u0069\u0063\u0074\u0075\u0072\u0065\u0031"
      fp->nLeft = 163
      fp->nTop = 5
      fp->nWidth = 115
      fp->nHeight = 115
   End IF

'[Create control]  创建控件的代码，在此前一行插入。
   
   '[Create control end]  创建全部控件后需要处理的代码，在此前一行插入。
 FORM1_WM_CREATE(hWnd ,UserData )  '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\forms\Form1.frm|4]
   
   PostMessage(NewhWnd, &H1000, &H1000, Cast(lParam, UserData)) '触发显示事件

   hWndControl = NewhWnd '设置焦点后会发生消息循环的情况，要是同时多开同一个窗口，就发生 hWnd 被赋值为下一个窗口句柄的情况。
      This.Check1.SetFocus
'[SET_FOCUS] '将焦点设置为选项卡顺序中的最低控件
   Function = FLY_DoMessagePump(Modal, hWndControl, hWndParent, SW_SHOWNORMAL, False) ' IsMDIForm 如果这是MDI窗口，请设置标志
End Function

Function Form1_FORMPROCEDURE(ByVal hWndForm As hWnd, ByVal wMsg As UInteger, ByVal wParam As wParam, ByVal lParam As lParam) As LResult 'Form1 窗口回调过程
   Dim tLResult As LResult
   Dim fp       As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(hWndForm)
   If fp = 0 Then Return CallWindowProcW(GetPropW(hWndForm, "OLDWNDPROC"), hWndForm, wMsg, wParam, lParam)
   Dim fIDC As Long = fp->IDC
   Select Case wMsg
      Case WM_SIZE
         If wParam <> SIZE_MINIMIZED Then
            '[CONTROL_WM_SIZE] 状态栏调整大小
            FLY_VFB_Layout_hWndForm(hWndForm) '控件布局调整大小
            '[CONTROL_WM_SIZE_END] 状态栏调整大小
         End If
      Case WM_PAINT '处理虚拟控件
         Dim WinCc As Long = GetCodeColorGDI(fp->BackColor)
         If WinCc = -1 Then WinCc = GetSysColor(COLOR_BTNFACE)
         Dim gg As yGDI = yGDI(hWndForm, WinCc, True)
         
'[FORM_PAINT_START]  主窗口开始画画事件，在此前一行插入。
         '[DRAWINGVIRTUALCONTROLS] '描绘虚拟控件，在此下一行插入（这样就最底层先画）。
            Form1.Label2.hWndForm = hWndForm 
            Form1.Label2.Drawing(gg,hWndForm,WinCc)  
            Form1.Label1.hWndForm = hWndForm 
            Form1.Label1.Drawing(gg,hWndForm,WinCc)  
         
'[FORM_PAINT_END] 主窗口开始画画事件，在此前一行插入。
   End Select
   '以下CASE从表单上的控件以及用户自己处理的任何这些消息中调用通知事件。
   Select Case wMsg
      Case &H1000
         if wParam = &H1000 then
            Dim rc as Rect '由于控件创建时间比尺寸消息晚，需要重新触发一次
            GetClientRect(hWndForm, @rc)
            SendMessage(hWndForm, WM_SIZE, SIZE_RESTORED, MAKELPARAM(rc.Right - rc.Left, rc.Bottom - rc.Top))
            
'[FORM_SHOWN]  主窗口第一次显示事件，在此前一行插入。
            InvalidateRect(hWndForm, Null, True)
            UpdateWindow(hWndForm)
            '[Create window shadow]  创建窗口阴影，在此前一行插入。
            Return 0
         End If
      Case WM_COMMAND
         
'[FORM_WM_COMMAND]  主窗口命令处理事件，在此前一行插入。
                  Dim As Long IDC =LoWord(wParam) ,CODE = HiWord(wParam)  '控件处理初始化代码
                   If IDC = fIDC+104 And CODE = BN_CLICKED Then  ' Check1
              FORM1_CHECK1_BN_CLICKED(hWndForm, Cast(HWND, lParam))  '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\forms\Form1.frm|179]
           End If
          If IDC = fIDC+105 And CODE = BN_CLICKED Then  ' Command1
              FORM1_COMMAND1_BN_CLICKED(hWndForm, Cast(HWND, lParam))  '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\forms\Form1.frm|152]
           End If
'[CONTROL_WM_COMMAND]  控件处理事件，在此前一行插入。
      Case WM_HSCROLL
         
'[FORM_WM_HSCROLL]  主窗口和一些特殊控件要的事件，在此前一行插入。
      Case WM_VSCROLL
         
'[FORM_WM_VSCROLL]  主窗口和一些特殊控件要的事件，在此前一行插入。
         
         















'[Other events in main window]  主窗口其它事件，需要加 Case ，在此前一行插入。 注意每个消息值不可重复，不然后面的无法执行
         '{FORM_WM_DRAWITEM}
         '[FORM_WM_DRAWITEM]
      Case WM_TIMER
         If wParam = 357897 then '虚拟控件要刷新，使用防抖动方式刷新，避免虚拟控件多时，同时设置控件属性，造成大量刷新变卡顿。
            killTimer hWndForm, 357897
            W9Redraw hWndForm
         End If
                   If wParam = 106 Then
             Form1.Timer1.hWndForm = hWndForm 
             KillTimer(hWndForm, 106)
             FORM1_TIMER1_WM_TIMER(hWndForm, Cast(Long, wParam))  '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\forms\Form1.frm|164]
             Form1.Timer1.hWndForm = hWndForm 
             If Form1.Timer1.Enabled = True Then  SetTimer(hWndForm, 106, Form1.Timer1.Interval(), NULL) 
          End if 

'[FORM_WM_TIMER]  时间控件事件
      Case WM_NOTIFY
         Dim FLY_pNotify As NMHDR Ptr = Cast(NMHDR Ptr, lParam)
         '[CONTROLS_NOTIFY]  控件事件，标准控件的事件都是按照这个传递
         
'[FORM_WM_NOTIFY]   主窗口的事件
   End Select
   Select Case wMsg
      Case WM_LBUTTONDOWN, WM_LBUTTONUP, WM_LBUTTONDBLCLK, WM_RBUTTONDOWN, WM_RBUTTONUP, WM_RBUTTONDBLCLK, WM_MOUSEMOVE, WM_CONTEXTMENU, WM_MOUSEWHEEL, WM_Timer
         Dim As Long xPos = GET_X_LPARAM(lParam), yPos = GET_Y_LPARAM(lParam)
         '[VIRTUAL_CONTROL_EVENTS] 处理虚拟控件事件，在此前一行插入。
         
   End Select
   
   
   
'[CALL_FORM_CUSTOM] 处理任何自定义消息。
   
   '以下CASE处理VisualFreeBasic内部要求
   Select Case wMsg
      Case WM_GETMINMAXINFO
         '不要为MDI子窗体处理此消息，因为它会干扰子窗体的最大化。
         If (GetWindowLongPtr(hWndForm, GWL_EXSTYLE) And WS_EX_MDICHILD) <> WS_EX_MDICHILD Then
            
            Dim FLY_pMinMaxInfo As MINMAXINFO Ptr = Cast(MINMAXINFO Ptr, lParam)
            
            
            
            
         End If
      Case WM_SYSCOMMAND
         If (wParam And &HFFF0) = SC_CLOSE Then
            SendMessage hWndForm, WM_CLOSE, wParam, lParam
            Exit Function
         End If
      Case WM_SETFOCUS
         '将焦点设置回正确的子控件。
         If IsWindow(fp->CtrlFocus) Then '预防控件已经关闭或没控件
            If GetAncestor(fp->CtrlFocus, GA_ROOT) = hWndForm Then '预防控件被设置其它主窗口了
               SetFocus fp->CtrlFocus
            End If
         End If
      Case WM_SYSCOLORCHANGE, WM_THEMECHANGED '当对系统颜色设置进行更改, 在主题更改事件之后广播到每个窗口。
         '为窗体上的控件重新创建任何背景画笔。
         '将此消息转发给任何通用控件，因为它们不会自动接收此消息。
         Dim cc As Long = GetCodeColorGDI(fp->BackColor)
         if cc = -1        then cc = GetSysColor(COLOR_BTNFACE)
         If fp->hBackBrush Then DeleteBrush(fp->hBackBrush)
         fp->hBackBrush = CreateSolidBrush(cc)
         dim zhWnd as HWND = GetWindow(hWndForm, GW_CHILD)
         While zhWnd
            Dim zfp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(zhWnd)
            if zfp Then
               Dim zcc as Long = GetCodeColorGDI(zfp->BackColor)
               If zcc = -1        Then zcc = cc
               If zfp->hBackBrush Then DeleteBrush(zfp->hBackBrush)
               zfp->hBackBrush = CreateSolidBrush(zcc)
            End if
            zhWnd = GetWindow(zhWnd, GW_HWNDNEXT)
         Wend
         
      Case WM_SETCURSOR
         dim a as long = LOWORD(lParam)
         If a = 1 Then '位于客户区
            If fp->nCursor Then
               SetCursor(fp->nCursor)
               Return True
            End If
         End If
      Case WM_PAINT
         Return True '采用自绘，需要立即返回
      Case WM_ERASEBKGND ' 采用自绘，不需要系统画背景
         Return True '防止擦除背景，不加这个会闪的。 与mCrtl控件冲突，加了后，mCrtl控件有透明的就不会画了。去掉这行，对窗口也无影响。
      Case WM_MOUSEMOVE
         
         
'[CALL_FORM_WM_MOUSEMOVE]
      Case WM_CLOSE
         '处理模式窗口，发现所有者窗口被禁用后，恢复即可 ------
         '以前在消息循环中处理，关闭窗口后，由于此时所有者窗口还被禁用中，系统就把前台窗口交给下一个窗口
         '虽然在消息循环后面重新设置前台窗口，但会发生快速切换前台窗口的闪，虽然很快很难察觉，特殊情况下还会发生前台失败、闪耀明显感觉等。
         '在关闭窗口前恢复被禁用的所有者窗口，其它无需任何处理就完美解决。
         '本来在消息循环里判断 WM_Close ，然后没想到消息循环里并没有这个消息，只能用在这里才可以。
         Dim hWndParent As hWnd = GetParent(hWndForm)
         If hWndParent Then
            While (GetWindowLongPtr(hWndParent, GWL_STYLE) And WS_CHILD) <> 0 '确定活动控件的顶层窗口
               hWndParent = GetParent(hWndParent)
               If IsWindow(hWndParent) = 0 Then Exit While
               If (GetWindowLongPtr(hWndParent, GWL_EXSTYLE) And WS_EX_MDICHILD) <> 0 Then Exit While
            Wend
            If IsWindow(hWndParent) Then EnableWindow(hWndParent, True)
         End If
         Close_Window(hWndForm) ' 关闭副窗口：安全销毁，释放资源（防内存泄漏）
      Case WM_DESTROY
         
'[CALL_FORM_WM_DESTROY]  窗口卸载事件
         
                  KillTimer hWndForm, 106
'[DELETE_USER_TIMERS] 删除任何用户定义的Timer控件
         
         Form1.hWnd = 0
         
         While fp '清理虚拟控件
            If fp->BigIcon    Then DestroyIcon fp->BigIcon
            if fp->SmallIcon  then DestroyIcon fp->SmallIcon
            if fp->hBackBrush then DeleteBrush(fp->hBackBrush)
            If fp->ToolWnd    Then DestroyWindow fp->ToolWnd
            If fp->nCursor    Then DestroyCursor fp->nCursor
            Dim sfp As FormControlsPro_TYPE ptr = fp->VrControls
            Delete fp
            fp = sfp
         Wend
         vfb_Remove_Control_Ptr(hWndForm)
      Case WM_CTLCOLOREDIT, WM_CTLCOLORLISTBOX, WM_CTLCOLORSTATIC, WM_CTLCOLORBTN
         '从子控件收到的消息即将显示。在此处设置颜色属性。lParam是Control的句柄。 wParam是hDC。
         Dim cn As String = GetClassName_(Cast(hWnd, lParam))
         If cn <> "ComboLBox" And cn <> "ComboBox" Then 'W9库，不跳过这个控件，会显示黑底。
            '这里主要是为了text控件可以显示底色和文字颜色
            Dim zfp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(Cast(HWND, lParam))
            If zfp Then
               Dim cc As Long = GetCodeColorGDI(zfp->ForeColor)
               If cc <> -1 Then SetTextColor(Cast(HDC, wParam), cc)
               cc = GetCodeColorGDI(zfp->BackColor)
               If cc = -1 Then
                  cc = GetCodeColorGDI(fp->BackColor)
               End If
               If cc = -1 Then cc = GetSysColor(COLOR_BTNFACE)
               SetBkColor(Cast(hDC, wParam), cc)
               If zfp->hBackBrush Then DeleteBrush(zfp->hBackBrush)
               zfp->hBackBrush = CreateSolidBrush(cc)
               'SetBkMode Cast(hDC, wParam), TRANSPARENT
               Return Cast(LResult, zfp->hBackBrush)
            End If
         End If
   End Select
   '此控件是子类，因此我们必须将所有未处理的消息发送到原始窗口过程。
   Function = CallWindowProcW(GetPropW(hWndForm, "OLDWNDPROC"), hWndForm, wMsg, wParam, lParam)
End Function

Function Form1_CODEPROCEDURE(ByVal hWndControl As HWND, ByVal wMsg As UInteger, ByVal wParam As WPARAM, ByVal lParam As LPARAM) As LRESULT ' Form1 控件回调
   'Form1 窗口上每个控件的所有消息都在此函数中处理。
   Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(hWndControl)
   Dim fIDC As Long 
   If fp Then 
      Dim xfp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(fp->hWndParent)  '获取窗口FP
      If xfp Then  fIDC = xfp->IDC '获取这个窗口的基层IDC
   End If    
   Dim tLResult As LResult
   Dim IDC      As Long = ID_In_Number(hWndControl) ' GetDlgCtrlId(hWndControl)
   
   '[CONTROL_LEAVEHOVER]  '启用鼠标出窗口检查
   
   '[CALL_CONTROL_CUSTOM]  处理任何自定义消息。
   
   '以下CASE在处理用户定义事件之前处理内部VisualFreeBasic要求（这些事件在此之后的单独CASE中处理）。
   Select Case wMsg
      Case 0 '需要这一行，万一没控件事件，语句也能成立
         
         
               Case WM_PAINT ''' 
          If IDC = fIDC+108 Then  ' Picture1(1)
          tLResult =  FORM1_PICTURE1_WM_PAINT(1,GetParent(hWndControl), hWndControl)  '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\forms\Form1.frm|206]
          If tLResult Then Return tLResult
          End If

          If IDC = fIDC+107 Then  ' Picture1(0)
          tLResult =  FORM1_PICTURE1_WM_PAINT(0,GetParent(hWndControl), hWndControl)  '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\forms\Form1.frm|206]
          If tLResult Then Return tLResult
          End If

'[CONTROL_CASE_OTHER]  '控件事件。
         
   End Select
   
   Select Case wMsg
      Case WM_SETCURSOR
         If fp->nCursor Then
            SetCursor(fp->nCursor)
            Return True
         End If
      Case WM_DESTROY '// 需要：删除控件子类
         Select Case IDC
            Case 0 '需要这一行，万一没控件事件，语句也能成立
               '[CALL_CONTROL_DESTROY] 销毁。
         End Select
         
         SetWindowLongPtrW hWndControl, GWLP_WNDPROC, CAST(LONG_PTR, RemovePropW(hWndControl, "OLDWNDPROC"))
         vfb_Remove_Control_Ptr(hWndControl)
         If fp Then
            if fp->hBackBrush then DeleteBrush(fp->hBackBrush)
            If fp->ToolWnd    Then DestroyWindow fp->ToolWnd
            if fp->nCursor    then DestroyCursor fp->nCursor
            Delete fp
         End If
         
      Case WM_SETFOCUS
         ' 如果这是一个TextBox，我们检查是否需要突出显示文本。
         '         If fp Then
         '            If ff->SelText Then
         '               SendMessage hWndControl, EM_SETSEL, 0, -1
         '            Else
         '               SendMessage hWndControl, EM_SETSEL, -1, 0
         '            End If
         '         End If
         ' 将焦点控件存储在父窗体中如果此窗体是TabControl子窗体，则需要将CtrlFocus存储在此子窗体的父窗体中。
         Dim FLY_tempLong As Long = GetWindowLongPtr(GetParent(hWndControl), GWL_STYLE)
         If (FLY_tempLong And WS_CHILD) = WS_CHILD Then
            ' 必须是TabControl子对话框
            fp = vfb_Get_Control_Ptr(GetParent(GetParent(hWndControl)))
         Else
            fp = vfb_Get_Control_Ptr(GetParent(hWndControl))
         End If
         If fp Then fp->CtrlFocus = hWndControl
         
   End Select
   '此控件是子类，因此我们必须将所有未处理的消息发送到原始窗口过程。
   Function = CallWindowProcW(GetPropW(hWndControl, "OLDWNDPROC"), hWndControl, wMsg, wParam, lParam)
   
End Function

' #include Once "win/winsock2.bi" '已经搬到定义文件处
' Dim Shared IntTime As Double, ca As Double '已经搬到定义文件处
'--------------------------------------------------------------------------------
Sub Form1_WM_Create(hWndForm As hWnd,UserData As Integer)  '完成创建窗口及所有的控件后，此时窗口还未显示。注：自定义消息里 WM_Create 此时还未创建控件和初始赋值。

  FORM1_TIMER1_WM_TIMER 0, 0
Threaddetach ThreadCreate(Cast(Any Ptr,@CH_E58AA0E8BDBD_),0) '经典调用方法
End Sub
                      
'--------------------------------------------------------------------------
Sub CH_E58AA0E8BDBD_(aa As Long) '
  If FF_GetRegistryString(HKEY_LOCAL_MACHINE, "SOFTWARE\Microsoft\Windows\CurrentVersion\Run", "勇芳_自动校时", "") = App.Path & App.EXEName & " 1" Then
       Form1.Check1.Value=1
  End If
  
  IntTime = GetInternetTime
  If IntTime > 0 Then
      'FF_Control_Enable HWND_FORM1_COMMAND1  '函数和控件都可以，一样
      Form1.Command1.Enabled = True
      IntTime = DateAdd("h", 8, IntTime)
      'Print Format(IntTime, "yyyy-mm-dd hh:mm:ss")
      ca = IntTime - Now
  End If
End Sub

'--------------------------------------------------------------------------
Function GetInternetTime() As Double  '获取网络时间,失败=0
   Dim www(2) As String = {"https://www.baidu.com/", "https://www.qq.com/", "http://www.jd.com/"}
   Dim i As Long, bb As String, ss() As String
   For i = 0 To 2
      bb = GetSocket(www(i))
      If Len(bb) > 0 Then
         bb = UCase(bb)
         vbSplit bb, " ", ss()
         'Print UBound(ss),bb
         If UBound(ss) = 4 Then
            If ss(4) = "GMT" Then
               'Print ss(1)
               Select Case ss(1)
                  Case "JAN" : ss(1) = "1"
                  Case "FEB" : ss(1) = "2"
                  Case "MAR" : ss(1) = "3"
                  Case "APR" : ss(1) = "4"
                  Case "MAY" : ss(1) = "5"
                  Case "JUN" : ss(1) = "6"
                  Case "JUL" : ss(1) = "7"
                  Case "AUG" : ss(1) = "8"
                  Case "SEP" : ss(1) = "9"
                  Case "OCT" : ss(1) = "10"
                  Case "NOV" : ss(1) = "11"
                  Case "DEC" : ss(1) = "12"
               End Select
               'Print ValInt(ss(2)),ValInt(ss(1)),ValInt(ss(0))
               Function = DateSerial(ValInt(ss(2)), ValInt(ss(1)), ValInt(ss(0))) + TimeValue(ss(3))
               Exit For
            End If
         End If
         
      End If
   Next
   
End Function
'--------------------------------------------------------------------------
Function GetSocket(www As String) As String  '联网,获取时间
   Dim As String hostname, path, sendBuffer
   Dim duiko As UShort 
   Dim sa As sockaddr_in
   Dim bytes As Integer
   Dim ip As UInteger
   Dim s As SOCKET
   'Print "初始化WinSock"
   Dim wsaData As WSAData
   If WSAStartup(MAKEWORD(1, 1), @wsaData) Then Return ""
   'Print "检查网址"
   URL_FenLiYuMinLuJing www, hostname, path, duiko
   
   If (Len(hostname) = 0) Then
      WSACleanup
      Return ""
   End If
   ip = resolveHost(hostname)
   If (ip = 0) Then
      WSACleanup : Return ""
   End If
   s = opensocket(AF_INET, SOCK_STREAM, IPPROTO_TCP)
   If (s = 0) Then
      WSACleanup : Return ""
   End If
   'Print "duiko=" & duiko
   duiko = 80
   sa.sin_port = htons(duiko)
   sa.sin_family = AF_INET
   sa.sin_addr.S_addr = ip
   'Print ip
   If (connect(s, Cast(PSOCKADDR, @sa), SizeOf(sa)) = SOCKET_ERROR) Then
      closesocket(s) : WSACleanup : Return ""
   End If
   sendBuffer = "GET /" + path + " HTTP/1.0" + Chr(13, 10) + _
      "Host: " + hostname + Chr(13, 10) + _
      "Connection: close" + Chr(13, 10) + _
      "User-Agent: GetHTTP 0.0" + Chr(13, 10) + _
      Chr(13, 10)
   'Print sendBuffer
   If (send(s, sendBuffer, Len(sendBuffer), 0) = SOCKET_ERROR) Then
      closesocket(s) : WSACleanup : Return ""
   End If
   Dim by(999) As Byte
   
   'Do
   'bytes = recv( s, @by(0), 4096, 0 )
   'If( bytes <= 0 ) Then
   'Exit Do
   'End If
   'sendBuffer=String(bytes,0)
   'memcpy SAdd(sendBuffer),@by(0),bytes
   'Print sendBuffer
   '
   'Loop
   
   bytes = recv(s, @by(0), 1000, 0)
   shutdown(s, 2) '关闭socket
   closesocket(s) '关闭socket
   WSACleanup '释放
   'Print "释放",bytes
   
   If bytes > 0 Then
      Dim ff As Long
      sendBuffer = String(bytes, 0)
      memcpy SAdd(sendBuffer), @by(0), bytes
      
      ff = InStr(sendBuffer, "Date:")
      If ff > 0 Then
         yf_Print_IDE www
         sendBuffer = Mid(sendBuffer, ff + 6)
         ff = InStr(sendBuffer, vbCrLf)
         If ff > 0 Then sendBuffer = Left(sendBuffer, ff -1)
         ff = InStr(sendBuffer, ",")
         If ff > 0 Then
            sendBuffer = Trim(Mid(sendBuffer, ff + 1))
            
            Return sendBuffer
         End If
      End If
   End If
   aaa
   
   
End Function


'--------------------------------------------------------------------------------
Sub Form1_Command1_BN_Clicked(hWndForm As hWnd, hWndControl As hWnd)  '单击

  SetDate Format(Now + ca, "mm/dd/yyyy")
  SetTime  Format(Now + ca, "hh:mm:ss")
  Threaddetach ThreadCreate(Cast(Any Ptr,@CH_E58AA0E8BDBD_), 0)
  Form1.Command1.Enabled=False 
  ca = 0

End Sub


'--------------------------------------------------------------------------------
Sub Form1_Timer1_WM_Timer(hWndForm As hWnd, wTimerID As Long)  '定时器

  If IntTime = 0 Then
     Form1.Label1.Caption= "标准的网络时间：获取中"
     
  Else
      Form1.Label1.Caption= "标准的网络时间：" & Format(Now + ca, "yyyy-mm-dd hh:mm:ss")
  End If
  Form1.Label2.Caption= "现在的电脑时间：" & NowString
  Form1.Picture1(0).Refresh
  Form1.Picture1(1).Refresh
End Sub


'--------------------------------------------------------------------------------
Sub Form1_Check1_BN_Clicked(hWndForm As hWnd, hWndControl As hWnd)  '单击

  If FF_Control_GetCheck(hWndControl) Then
      If FF_SetRegistryString(HKEY_LOCAL_MACHINE, "SOFTWARE\Microsoft\Windows\CurrentVersion\Run", "勇芳_自动校时", App.Path & App.EXEName & " 1") = 0 Then
         Form1.Check1.Value= False 
          MessageBox(hWndForm, "增加开机启动失败" & Chr(13, 10) & "如果杀毒软件拦截，请允许通过" & Chr(13, 10) & _
              "如果是WIN7或者以上系统，请用" & Chr(13, 10) & _
              "管理员方式打开本软件后，再设置。"  & Chr(13, 10) & "正常使用软件时不可以用管理员方式打开", "勇芳_自动校时", _
              MB_OK Or MB_ICONERROR Or MB_DEFBUTTON1 Or MB_APPLMODAL)
          
      End If
  Else
      FF_DeleteRegistryKey(HKEY_LOCAL_MACHINE, "SOFTWARE\Microsoft\Windows\CurrentVersion\Run", "勇芳_自动校时")
      If FF_GetRegistryString(HKEY_LOCAL_MACHINE, "SOFTWARE\Microsoft\Windows\CurrentVersion\Run", "勇芳_自动校时", "") = App.Path & App.EXEName & " 1" Then
          Form1.Check1.Value=True 
          MessageBox(hWndForm, "清除开机启动失败" & Chr(13, 10) & "如果杀毒软件拦截，请允许通过" & Chr(13, 10) & _
              "如果是WIN7或者以上系统，请用" & Chr(13, 10) & _
              "管理员方式打开本软件后，再设置。" & Chr(13, 10) & "正常使用软件时不可以用管理员方式打开", "勇芳_自动校时", _
              MB_OK Or MB_ICONERROR Or MB_DEFBUTTON1 Or MB_APPLMODAL)
      End If
  End If

End Sub

' #define pi 3.1415926 '已经搬到定义文件处

'--------------------------------------------------------------------------------
Function Form1_Picture1_WM_Paint(ControlIndex as Long , hWndForm As hWnd, hWndControl As hWnd) As LResult  '重绘，系统通知控件需要重新绘画。

  
  Dim As Long w, h, x, y, a, ss, mm, hh, x1, y1, x2, y2, rr, i
  Dim aa As String, Nn As Double
  Dim gg As yGDI = yGDI(hWndControl, GetSysColor(COLOR_BTNFACE), True)
  
  gg.GpPen 2, &HFF000000
  gg.GpBrush 0
  gg.GpDrawEllipse 2, 2, 110, 110
  x = 57 : y = 57 '圆心
  '画格子
  For i = 0 To 11
      rr = 55
      y1 = y + rr *Sin((i -3) * (30 *pi / 180))
      x1 = x + rr *Cos((i -3) * (30 *pi / 180))
      rr = 50
      y2 = y + rr *Sin((i -3) * (30 *pi / 180))
      x2 = x + rr *Cos((i -3) * (30 *pi / 180))
      gg.gpDrawLine x1, y1, x2, y2
  Next
  '画格子
  gg.GpPen 1, &HFF000000
  For i = 0 To 59
      rr = 55
      y1 = y + rr *Sin(i * 6 * (pi / 180))
      x1 = x + rr *Cos(i * 6 * (pi / 180))
      rr = 52
      y2 = y + rr *Sin(i * 6 * (pi / 180))
      x2 = x + rr *Cos(i * 6 * (pi / 180))
      gg.gpDrawLine x1, y1, x2, y2
  Next
  
  If ControlIndex = 0 Then nn = Now Else nn = Now + ca
  ss = Second(nn) : mm = Minute(nn) : hh = Hour(nn)
  
  '画时针
  rr = 40
  y2 = y + rr *Sin((hh * 30 + mm / 2 -90) * (pi / 180))
  x2 = x + rr *Cos((hh * 30 + mm / 2 -90) * (pi / 180))
  gg.gpPen 3, &HFFFF3FC0
  gg.gpDrawLine x, y, x2, y2
  
  '画分针
  rr = 50
  y2 = y + rr *Sin((mm * 6 -90) * (pi / 180))
  x2 = x + rr *Cos((mm * 6 -90) * (pi / 180))
  gg.gpPen 1, &HFF1FE080
  gg.gpDrawLine x, y, x2, y2
  
  
  '画秒针
  rr = 50
  y2 = y + rr *Sin((ss * 6 -90) * (pi / 180))
  x2 = x + rr *Cos((ss * 6 -90) * (pi / 180))
  rr = 5
  ss -= 15 : If ss < 0 Then ss += 60
  y1 = y + rr *Sin((ss * 6 -90) * (pi / 180))
  x1 = x + rr *Cos((ss * 6 -90) * (pi / 180))
  gg.gpPen 1, GDIP_ARGB(255, 0, 0, &HFF)
  gg.gpDrawLine x1, y1, x2, y2
  rr = 5
  y2 = y + rr *Sin((ss * 6 -90) * (pi / 180))
  x2 = x + rr *Cos((ss * 6 -90) * (pi / 180))
  rr = 15
  ss -= 15 : If ss < 0 Then ss += 60
  y1 = y + rr *Sin((ss * 6 -90) * (pi / 180))
  x1 = x + rr *Cos((ss * 6 -90) * (pi / 180))
  gg.gpDrawLine x1, y1, x2, y2
  rr = 15
  y2 = y + rr *Sin((ss * 6 -90) * (pi / 180))
  x2 = x + rr *Cos((ss * 6 -90) * (pi / 180))
  rr = 5
  ss -= 15 : If ss < 0 Then ss += 60
  y1 = y + rr *Sin((ss * 6 -90) * (pi / 180))
  x1 = x + rr *Cos((ss * 6 -90) * (pi / 180))
  gg.gpDrawLine x1, y1, x2, y2
  rr = 5
  y2 = y + rr *Sin((ss * 6 -90) * (pi / 180))
  x2 = x + rr *Cos((ss * 6 -90) * (pi / 180))
  rr = 50
  ss -= 15 : If ss < 0 Then ss += 60
  y1 = y + rr *Sin((ss * 6 -90) * (pi / 180))
  x1 = x + rr *Cos((ss * 6 -90) * (pi / 180))
  gg.gpDrawLine x1, y1, x2, y2
  
  Function = True
  
End Function

