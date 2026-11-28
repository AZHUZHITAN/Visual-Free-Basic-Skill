Type Class_MyDrawWin_Menu_type '记录菜单，便于自动操作菜单
   Txt    As Wstring * 50 '文字UTF8
   Index  As Long '菜单位置
   Cid    As Long '菜单的命令ID号
   hMenus As HMENU '子菜单句柄
   fState  As ULong ' 属性 菜单属性 2=禁用 8=选择 10=禁用又选择
   nKey   As Long '快捷键
   fVirt  As Long '功能键
   nTw    As Long '文本字符的宽度（像素，显示时赋值）
   nTx    As Long '起点
   nTy    As Long '起点
   nTh    As Long '起点
End Type
Type Class_MyDrawWin
   Private : 
   m_hWndForm As hWnd '控件句柄
   m_IDC As Long '控件IDC

   gMenuTime As ULong '窗口菜单刷新时间，避免显示时频繁向系统获取菜单，采用 3秒缓存
   gMenuTan As Long '菜单是否弹出
   Declare Function GetFP() As FormControlsPro_TYPE Ptr '返回控件保存数据的指针（一般是类自己用）
   nTimer As Long '定时器是不是已经启用
   Declare Function MouseAA(hWndForm As hWnd, wParam As wParam, lParam As lParam) As Long '根据鼠标按下或移动来定位
   Declare Sub ePaint(hWndForm As hWnd, jiaodian As Long) '绘制非客户区
   Declare Sub DrawAnDs(ggp As Any Ptr, aa As Long, x As Long, y As Long, c1 As Long, c2 As Long, ByRef oy As Long) '画小按钮底色
   Mouse As Long '鼠标在按钮上 =1关闭 =2最大s =3最小s =4皮肤s =5菜单s =6置顶s  +1000窗口菜单
   Down  As Long '是否按下
   Public : 
   Declare Property hWndForm() As .hWnd '返回/设置控件所在的窗口句柄，主要用于多开同一个窗口后，要使用控件前，必须先指定控件所在的窗口句柄，才能正常使用控件。
   Declare Property hWndForm(ByVal hWndParent As .hWnd) '获取控件所在的窗口句柄（父窗口）
   Declare Property Enabled() As BOOLEAN '返回/设置控件是否允许操作。{=.True.False}
   Declare Property Enabled(ByVal bValue As BOOLEAN)
   Declare Property IDC() As Long '返回/设置控件IDC，控件标识符，1个窗口里每个控件IDC都是唯一的，包括控件数组。（不可随意修改，系统自动处理）
   Declare Property IDC(NewIDC As Long)
   Declare Property Tag() As StringW '存储程序所需的附加数据。
   Declare Property Tag(sText As Wstring)
   Declare Property UserData(idx As Long) As Integer '返回/设置用户数据，idx索引号，范围为0至99。就是1个控件可以存放100个数值。
   Declare Property UserData(idx As Long ,bValue As Integer)   
   Declare Property Caption() As StringW '设置对象的标题栏中或图标下面的文本。
   Declare Property Caption(sText As Wstring)
   Declare Sub Refresh()  '刷新显示（刷新非客户区） 
   Declare Property WindowsMenu()As HMENU '窗口菜单，当窗口有菜单时，会把句柄保存到这里，然后把窗口菜单清空，避免影响窗口非客户区，要是代码改变窗口菜单就要本属性修改。(不支持多线程，多线程设置可能造成软件崩溃)
   Declare Property WindowsMenu(bValue As HMENU) '给属性赋值 

   BorderColor  As Long '默认颜色，有焦点时底色
   BorderColor2 As Long '默认颜色，失去焦点事底色
   ButtonMenu   As Long '菜单按钮{=.True.False}
   ButtonTop    As Long '置顶按钮 =0没有 非0显示 {=.True.False}
   ButtonSkin   As Long '皮肤按钮 =0没有 非0显示{=.True.False}
   ButtonMax    As Long '最大化 =0没有 非0显示{=.True.False}
   ButtonMin    As Long '最小化 =0没有 非0显示{=.True.False}
   ButtonClose  As Long '关闭 =0没有 非0显示{=.True.False}
   nButTxt(9)   As String  '扩展按钮，0 从右开始显示 ,>1 为显示，是矢量图标
   nButID(9)    As Long '扩展按钮ID，0 从右开始显示 点击后发给窗口 Command 消息的 wParam 值
   BorderLR     As Long '; /*左右边框的厚度*/
   BorderB      As Long '; /*下边框的厚度*/
   BorderTitle  As Long '; /*标题栏的高度*/
   Fillet       As Long '四个角落的圆角大小
   '{代码不提示}
   Declare Function ChuLiMsg(MehWnd As hWnd, wMsg As UInteger, wParam As wParam, lParam As lParam) As Long '处理消息
   Declare Constructor '创建时
   Declare Sub UnLoadControl() ' 当窗口被销毁时，最后需要清理的工作，由控件内部调用。   
   '{代码可提示}
End Type
'fp->CtlData(0)   'hMenu 菜单总句柄
'fp->CtlData(1)   菜单的个数
'fp->CtlData(2)   菜单内容数组指针   gMenu(Any) As Class_MyDrawWin_Menu_type '窗口菜单缓冲区
Constructor Class_MyDrawWin
   '注意：由于窗口类是永久的，全局变量，因此这里从开软件到关软件只执行1次。
End Constructor
Sub Class_MyDrawWin.UnLoadControl() ' 当窗口被销毁时，最后需要清理的工作，由控件内部调用。
   Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(m_hWndForm)
   If fp Then
      Dim zMenu As HMENU = Cast(Any Ptr, fp->CtlData(0))
      fp->CtlData(1) = 0
      Dim gMenu As Class_MyDrawWin_Menu_type Ptr = Cast(Any Ptr, fp->CtlData(2))
      If gMenu Then
         Delete[] gMenu
         fp->CtlData(2) = 0
      End If
      
      '1，每次窗口销毁  就执行1次
   End If
End Sub

Function Class_MyDrawWin_GDItoGDI(c As ULong ,p As Long) As Long 'p 为 百分比 0--99  ，主要用来辅助，稍微变化
   Dim HSBvalue As Long = RGBtoHSB_Gdi(c)
   Dim hsbH As Long = (HSBvalue Shr 14) And 511 '色盘    0--360度  0大红 60黄 120绿 180兰 240蓝 300紫 360大红
   Dim hsbS As Long = (HSBvalue Shr 7)  And 127 '饱和度  0%--100%  100为最高
   Dim hsbB As Long = HSBvalue          And 127 '亮度    0%--100%  100为最亮
   Dim hsbA As Long = (HSBvalue Shr 24) And 255 '不透明度 0--255 0为全透明 255为不透明
   If Bit(HSBvalue ,23) Then
      HSBvalue = RGBtoHSB_Gdi(GetSysColor(hsbB))
      hsbH     = (HSBvalue Shr 14) And 511 '色盘    0--360度  0大红 60黄 120绿 180兰 240蓝 300紫 360大红
      hsbS     = (HSBvalue Shr 7)  And 127 '饱和度  0%--100%  100为最高
      hsbB     = HSBvalue          And 127 '亮度    0%--100%  100为最亮
   End If
   If hsbB < 30 Then
      hsbB += (100 - hsbB) * (p / 100)
   Else
      hsbB -= hsbB * (p / 100)
   End If
   HSBvalue = ((hsbH And 511) Shl 14) Or ((hsbS And 127) Shl 7) Or (hsbB And 127)
   Function = HSBtoRGB_Gdi(HSBvalue)
End Function
Function Class_MyDrawWin.GetFP() As FormControlsPro_TYPE Ptr '返回自己控件的指针
   Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(m_hWndForm)
   While fp
      If fp->IDC = m_IDC Then Return fp      
      fp = fp->VrControls
   Wend

End Function
Property Class_MyDrawWin.hWndForm() As .hWnd         '返回/设置控件所在的窗口句柄
      Return m_hWndForm
End Property
Property Class_MyDrawWin.hWndForm(ByVal hWndParent As .hWnd)
   m_hWndForm = hWndParent
End Property
Property Class_MyDrawWin.Enabled() As Boolean
   Dim fp As FormControlsPro_TYPE Ptr = GetFP()
   if fp then  ' 虚拟控件通用样式 样式结构：&H01020304  04 选项 &H1=允许 &H2=显示
      Return (fp->Style And &H1 )<>0
   End If
End Property
Property Class_MyDrawWin.Enabled(ByVal bValue As Boolean)
   Dim fp As FormControlsPro_TYPE Ptr = GetFP()
   If fp Then
      If bValue Then fp->Style Or= &H1 Else fp->Style And= Not &H1
      Dim m_Value As Long = HiWord(fp->Style)
      '刷新非客户区
      SetWindowPos(m_hWndForm, 0, 0, 0, 0, 0, SWP_NOMOVE Or SWP_NOSIZE Or SWP_NOZORDER Or SWP_NOACTIVATE Or SWP_FRAMECHANGED Or SWP_DRAWFRAME)
   End If
End Property

Property Class_MyDrawWin.IDC() As Long                  '返回/设置两次调用 Timer 控件的 Timer 事件间隔的毫秒数。
   Return m_IDC
End Property
Property Class_MyDrawWin.IDC(ByVal NewIDC As Long)
   m_IDC  =NewIDC
End Property
Property Class_MyDrawWin.Tag() As StringW 
   Dim fp As FormControlsPro_TYPE Ptr = GetFP()
   if fp then
      Return fp->Tag
   End If
End Property
Property Class_MyDrawWin.Tag(sText As WString )
   Dim fp As FormControlsPro_TYPE Ptr = GetFP()
   If fp Then
      fp->Tag = sText
   End If
End Property
Property Class_MyDrawWin.UserData(idx AS LONG) As Integer      '返回/设置用户数据，就是1个控件可以存放100个数值。
   If idx < 0 Or idx > 99 Then Return 0
   Dim fp As FormControlsPro_TYPE ptr = GetFP()
   If fp  Then
      Return fp->UserData(idx)
   End If   

End Property
Property Class_MyDrawWin.UserData(idx As Long, bValue As Integer)
   If idx < 0 Or idx > 99 Then Return 
   Dim fp As FormControlsPro_TYPE Ptr = GetFP()
   If fp  Then
      fp->UserData(idx) = bValue
   End If    
End Property
Private Function Class_MyDrawWin.ChuLiMsg(MehWnd As hWnd, wMsg As UInteger, wParam As wParam, lParam As lParam) As Long '处理消息
   '用法，放在 FORM1_CUSTOM 里最前面
   If This.Enabled = False Then Return 0
   If IsWindow(MehWnd) = 0 Then Exit Function
   If IsIconic(MehWnd)     Then Exit Function
   Dim eRc As Rect, tText As String
   Dim As Long x, y, w, h, aa, bb
   
   Select Case wMsg
      Case WM_NCCALCSIZE
         If wParam Then
            Dim rc As Rect Ptr = Cast(Rect Ptr, lParam) 'left:LONG|top:LONG|right:LONG|bottom:LONG
            ''输入 系统发来的 rc 数组
            ''0 =包含已被移动或调整大小的窗口的新坐标
            ''1 =包含窗口在移动或调整大小之前的坐标
            ''2 =包含窗口移动或调整大小之前窗口客户区的坐标 如果窗口是子窗口，则坐标是相对于父窗口的客户区域的。如果窗口是顶层窗口，则坐标是相对于屏幕原点的。
            ''输出 需要我们设置 rc 数组的值返回给系统
            ''0 =包含由移动或调整大小而产生的新客户端矩形的坐标。
            ''1 =包含有效的目标矩形
            ''2 =包含有效的源矩形
            
            '一般情况下，我们只需要设置数组0的值即可，其它不需要设置
            'If (W9GetWindowStyle(MehWnd) And WS_THICKFRAME) = WS_THICKFRAME Then '可以调大小和不可调大小的窗口，根据自己需要修改
            '   rc[0].Left   += BorderLR + 2 '左右边框的厚度
            '   rc[0].top    += BorderTitle '标题栏的高度
            '   rc[0].Right  -= BorderLR + 2 '左右边框的厚度
            '   rc[0].bottom -= BorderB  + 2 '下边框的厚度
            'End If
            rc[0].Left   += BorderLR '左右边框的厚度
            rc[0].top    += IIf(BorderTitle <= BorderB, BorderB, BorderTitle) '标题栏的高度
            rc[0].Right  -= BorderLR '左右边框的厚度
            rc[0].bottom -= BorderB  '下边框的厚度
            
            If IsZoomed(MehWnd) <> 0 Then '最大化时的情况
               x            = GetSystemMetrics(SM_CXDLGFRAME) + GetSystemMetrics(SM_CYDLGFRAME)
               rc[0].Left   += x
               rc[0].top    += x
               rc[0].Right  -= x
               rc[0].bottom -= x
            End If
            Return True
         End If
      Case WM_SIZE
         'w = GetSystemMetrics(SM_CXSCREEN)*2  屏幕尺寸
         'h = GetSystemMetrics(SM_CYSCREEN)*2
         If wParam = SIZE_RESTORED Or wParam = SIZE_MAXIMIZED Then
            w = LoWord(lParam)
            h = HiWord(lParam)
            If IsZoomed(MehWnd) Then w += DpiScaleI(10)
            If w > 0 And h > 0 Then
               h += h + BorderB + IIf(BorderTitle <= BorderB, BorderB, BorderTitle) + 1
               If IsZoomed(hWndForm) <> 0 Then h += DpiScaleI(5)
               Dim nHRGN As HRGN = CreateRoundRectRgn(0, 0, w + BorderLR * 2 + 1, h, DpiScaleI(Fillet), DpiScaleI(Fillet)) '建立一个大的圆角矩形区域
               SetWindowRgn(MehWnd, nHRGN, True) '绘制窗口
               DeleteObject nHRGN
            End If
         End If
         If wParam = SIZE_MAXIMIZED Then
            
            InvalidateRect(MehWnd, NULL, True)
            UpdateWindow(MehWnd)
            
         End If
         Mouse = 0
         This.ePaint(MehWnd, GetForegroundWindow = MehWnd) '绘制非客户区
         
      Case WM_NCPAINT
         Mouse = 0
         This.ePaint(MehWnd, GetForegroundWindow = MehWnd) '绘制非客户区
         Function = True ' 根据你的需要改变
      Case WM_NCHITTEST
         aa = This.MouseAA(MehWnd, wParam, lParam)
         Select Case Mouse
            Case HTCLOSE, HTMINBUTTON, HTMAXBUTTON, 103, 101, 102
               Select Case aa
                  Case HTCLOSE, HTMINBUTTON, HTMAXBUTTON, 103, 101, 102, 110 To 120
                  Case Else
                     Mouse = aa
                     This.ePaint(MehWnd, GetForegroundWindow = MehWnd) '绘制非客户区
               End Select
         End Select
         
         Function = aa
      Case WM_NCACTIVATE
         Mouse = 0
         This.ePaint(MehWnd, wParam) '绘制非客户区
         Function =  True ' 根据你的需要改变
      Case &HAE, &HAF 'WM_NCUAHDRAWCAPTION,WM_NCUAHDRAWFRAME
         This.ePaint(MehWnd, GetForegroundWindow = MehWnd) '绘制非客户区
         Function = True ' 根据你的需要改变
         '最后说一下一个比较重要的问题，当我们做完上述的工作后，运行程序，会发现会出现默认的关闭/最小化/最大化按钮，
         '这是我们不希望看到的，究其原因，是WM_NCUAHDRAWCAPTION和WM_NCUAHDRAWFRAME这两个该死的消息在作怪，我想把这
         '两个消息详细的讲解一下，可是居然在msdn上没有找到这两个消息，还好，最后在一篇帖子上找到了这样一段话：
         '引用
         '原来是windows对绘制处理的一个操作（XP才增加的消息),猜测是一个只有微软内部才知道的BUG处理，其处理方式是通过
         '向标题栏发送以下消息以解决余留问题,但我们重写后未曾予以适当的处理，故出现如题所述的现象
         '而我们大家所作的就是屏蔽掉这两个消息，不做任何的处理。
      Case WM_NCLBUTTONDOWN
         aa = wParam
         If aa <> Mouse Or Down = 0 Then
            Mouse = aa
            Down  = 1
            This.ePaint(MehWnd, 1) '绘制非客户区
         End If
         Select Case aa
            Case HTCLOSE, HTMINBUTTON, HTMAXBUTTON, 103, 101, 102
               Function = True ' 有按钮，自己处理
            Case Is >= 1000
               aa -= 1000
               Dim fp As FormControlsPro_TYPE Ptr = GetFP()
               If fp Then
                  Dim u As Long = fp->CtlData(1) -1
                  If aa >= 0 And aa <= u Then
                     Dim gMenu As Class_MyDrawWin_Menu_type Ptr = Cast(Any Ptr, fp->CtlData(2))
                     If gMenu Then
                        If (gMenu[aa].fState And 2) = 2 Then
                           '禁用状态
                        Else
                           If gMenu[aa].hMenus Then
                              Dim rc As Rect
                              GetWindowRect(MehWnd, @rc)
                              SetTimer(MehWnd, 9997, 50, NULL) '修改图标要刷新
                              gMenuTan = aa + 1000
                              'Threaddetach ThreadCreate(Cast(Any Ptr, @菜单弹出移动检测), hWndForm) '经典调用方法
                              TrackPopupMenu gMenu[aa].hMenus, 0, rc.Left + DpiScaleI(gMenu[aa].nTx), rc.top + DpiScaleI(gMenu[aa].nTh), 0, hWndForm, NULL '比方说弹出菜单
                              
                           Else
                              PostMessage(MehWnd, WM_COMMAND, gMenu[aa].Cid, 0) '默认为 PostMessageW
                           End If
                           gMenuTan = 0
                           Mouse    = 0
                           KillTimer(MehWnd, 9997)
                           SetTimer(MehWnd, 9998, 100, NULL) '刷新
                        End If
                     End If
                  End If
               End If
         End Select
      Case WM_NCMOUSEMOVE
         If nTimer = 0 Then
            nTimer = 1
            SetTimer(MehWnd, 9999, 100, NULL)
         End If
         Static m_hwndTip As hWnd
         Dim aa           As Short = GetKeyState(VK_LBUTTON)
         aa = Cast(Byte, HiByte(aa))
         If aa <> 0 Then
            bb = 1
            Select Case wParam
               Case HTCLOSE, HTMINBUTTON, HTMAXBUTTON, 103, 101, 102
                  aa = Mouse
               Case Else
                  aa = wParam
            End Select
         Else
            aa = wParam
            bb = 0
         End If
         If aa <> Mouse Or Down <> bb Then
            If aa <> 0 Then
               'If IsWindow(m_hwndTip) Then  DestroyWindow m_hwndTip
               Select Case aa '鼠标在按钮上 =1关闭 =2最大s =3最小s =4皮肤s =5菜单s =6置顶s 鼠标是不是按下 +10
                     'Case 1
                     'tText = "关闭"
                     'Case 2
                     'tText = "最大化"
                     'Case 3
                     'tText = "最小化"
                  Case 102
                     tText = "皮肤"
                  Case 103
                     tText = "菜单"
                  Case 101
                     tText = "置顶"
               End Select
               'm_hwndTip= ChuangJieQiPaoTiSi( MehWnd,tText,"",0,64,0,,,,1000,0,-50,1000,0)
            End If
            Mouse = aa
            Down  = bb
            This.ePaint(MehWnd, GetForegroundWindow = MehWnd) '绘制非客户区
         End If
      Case WM_NCLBUTTONUP
         aa = wParam
         If aa = Mouse Then '鼠标在按钮上 =1关闭 =2最大s =3最小s =4皮肤s =5菜单s =6置顶s

            Dim fidc As Long
            Dim fp   As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(MehWnd)
            If fp Then fidc = fp->IDC
            Dim nn As NMHDR
            nn.hwndFrom = MehWnd
            nn.idFrom   = fidc+ m_IDC            
            Select Case Mouse
               Case HTCLOSE
                  nn.code = 104
                  If SendMessage(MehWnd, WM_NOTIFY,fidc+ m_IDC, Cast(.lParam, @nn)) = 0 Then PostMessage(MehWnd, WM_SYSCOMMAND, 61536, 0)
               Case HTMAXBUTTON
                  nn.code = 102
                  If SendMessage(MehWnd, WM_NOTIFY, fidc+ m_IDC, Cast(.lParam, @nn)) = 0 Then
                     If IsZoomed(MehWnd) = 0 Then
                        PostMessage(MehWnd, WM_SYSCOMMAND, 61488, 0)
                     Else
                        PostMessage(MehWnd, WM_SYSCOMMAND, 61728, 0)
                     End If
                  End If
               Case HTMINBUTTON
                  nn.code = 103
                  If SendMessage(MehWnd, WM_NOTIFY, fidc+ m_IDC, Cast(.lParam, @nn)) = 0 Then PostMessage(MehWnd, WM_SYSCOMMAND, 61472, 0)
               Case 102
                  nn.code = 105
                  SendMessage(MehWnd, WM_NOTIFY, fidc+ m_IDC, Cast(.lParam, @nn))
               Case 103
                  nn.code = 106
                  SendMessage(MehWnd, WM_NOTIFY, fidc+ m_IDC, Cast(.lParam, @nn))
               Case 101
                  nn.code = 101
                  If SendMessage(MehWnd, WM_NOTIFY, fidc+ m_IDC, Cast(.lParam, @nn)) = 0 Then
                     If (W9GetWindowExStyle(MehWnd) And WS_EX_TOPMOST) = WS_EX_TOPMOST Then
                        SetWindowPos MehWnd, HWND_NOTOPMOST, 0, 0, 0, 0, &H2 Or &H1
                     Else
                        SetWindowPos MehWnd, HWND_TOPMOST, 0, 0, 0, 0, &H2 Or &H1
                     End If
                  End If
               Case 110 To 120
                  nn.code = Mouse -110
                  If SendMessage(MehWnd, WM_NOTIFY, fidc+ m_IDC, Cast(.lParam, @nn)) = 0 Then
                     If nButID(Mouse -110) Then PostMessage(MehWnd, WM_COMMAND, nButID(Mouse -110), 0)
                  End If
            End Select
         End If
         'If aa <> Mouse Or Down <> 0 Then
         Down  = 0
         Mouse = 0
         This.ePaint(MehWnd, 1) '绘制非客户区
         'End If
         
      Case WM_NCRBUTTONUP, WM_NCRBUTTONDOWN, WM_NCLBUTTONDBLCLK
         Select Case wParam
            Case HTCLOSE, HTMINBUTTON, HTMAXBUTTON, 103, 101, 102
               Function = True ' 有按钮，自己处理
         End Select
      Case WM_CREATE
         Dim vi As OSVERSIONINFO, kk As Long
         vi.dwOsVersionInfoSize = SizeOf(OSVERSIONINFO)
         GetVersionEx @vi
         If vi.dwPlatformId = VER_PLATFORM_WIN32_NT Then
            If vi.dwMajorVersion > 5 Then kk = 1
         End If
         If kk = 0 Then SetWindowPos(MehWnd, 0, 0, 0, 0, 0, SWP_NOMOVE Or SWP_NOSIZE Or SWP_NOZORDER Or SWP_NOACTIVATE Or SWP_FRAMECHANGED Or SWP_DRAWFRAME) '重新绘制指定窗口的非客户区域。'必须的，不然刚开软件XP就原位置
      Case WM_TIMER
         Select Case wParam
            Case 9999
               GetWindowRect(MehWnd, @eRc)
               eRc.bottom = eRc.top + IIf(BorderTitle <= BorderB, BorderB, BorderTitle)
               Dim aa As Point
               GetCursorPos @aa
               If PtInRect(@eRc, aa) = 0 Then
                  nTimer = 0
                  KillTimer(MehWnd, 9999)
                  If Mouse <> 0 Then
                     
                     Mouse = 0
                     Down  = 0
                     This.ePaint(MehWnd, GetForegroundWindow = MehWnd) '绘制非客户区
                  End If
               End If
            Case 9998
               This.ePaint(MehWnd, GetForegroundWindow = MehWnd) '绘制非客户区
            Case 9997
               '检查弹出菜单，鼠标是否移动到其它菜单上
               Dim pt As Point, kk As Long, x As Long, y As Long, i As Long
               Dim rc As Rect
               GetCursorPos(@pt)
               GetWindowRect(MehWnd, @rc)
               x = DpiUnScaleI(pt.x - rc.Left)
               y = DpiUnScaleI(pt.y - rc.top)
               Dim fp As FormControlsPro_TYPE Ptr = GetFP()
               If fp->CtlData(1) Then
                  Dim gMenu As Class_MyDrawWin_Menu_type Ptr = Cast(Any Ptr, fp->CtlData(2))
                  If gMenu Then
                     For i = 0 To fp->CtlData(1) -1
                        If x > gMenu[i].nTx And x < gMenu[i].nTx + gMenu[i].nTw And y > gMenu[i].nTy And y <= gMenu[i].nTh Then
                           If i + 1000 <> gMenuTan Then
                              MouseClick pt.x, pt.y, IIf(GetSystemMetrics(SM_SWAPBUTTON), 2, 1)
                              Return 0
                           End If
                           Exit For
                        End If
                     Next
                  End If
               End If
            Case 9996 '菜单监控按键，获取键盘支持
               Dim Alt As Long = IsKeyPress(VK_MENU)
               Dim pp  As Long = GetForegroundWindow = MehWnd
               If pp = 0 Then Alt = 0
               Static sAlt As Long
               If Alt <> sAlt Then '按下和放开ALT要刷新显示
                  sAlt = Alt
                  This.ePaint(MehWnd, pp) '绘制非客户区
               End If
               If Alt Then
                  Dim fp As FormControlsPro_TYPE Ptr = GetFP(), ff As Long, i As Long
                  If fp->CtlData(1) Then
                     Dim gMenu As Class_MyDrawWin_Menu_type Ptr = Cast(Any Ptr, fp->CtlData(2))
                     If gMenu Then
                        For i = 0 To fp->CtlData(1) -1
                           ff = InStr(gMenu[i].Txt, "&")
                           If ff Then
                              ff = Asc(gMenu[i].Txt, ff + 1)
                              If ff >= 97 And ff <= 122 Then ff -= 32
                              If ff >= 65 And ff <= 90 Then
                                 If IsKeyPress(ff) Then
                                    If gMenu[i].hMenus Then
                                       Dim rc As Rect
                                       GetWindowRect(MehWnd, @rc)
                                       'SetTimer(MehWnd, 9997, 50, NULL) '修改图标要刷新
                                       KillTimer(MehWnd, 9996)
                                       gMenuTan = i + 1000
                                       'Threaddetach ThreadCreate(Cast(Any Ptr, @菜单弹出移动检测), hWndForm) '经典调用方法
                                       TrackPopupMenu gMenu[i].hMenus, 0, rc.Left + DpiScaleI(gMenu[i].nTx), rc.top + DpiScaleI(gMenu[i].nTh), 0, hWndForm, NULL '比方说弹出菜单
                                       SetTimer(MehWnd, 9996, 100, NULL) '
                                       gMenuTan = 0
                                    Else
                                       PostMessage(MehWnd, WM_COMMAND, gMenu[i].Cid, 0) '默认为 PostMessageW
                                    End If
                                    Exit For
                                 End If
                              End If
                           End If
                        Next
                     End If
                  End If
               End If
         End Select
      Case WM_SETICON
         KillTimer(MehWnd, 9998)
         SetTimer(MehWnd, 9998, 100, NULL) '修改图标要刷新
         
      Case Else
         Function = 0 ' 根据你的需要改变
   End Select
   
End Function
'--------------------------------------------------------------------------
Private Function Class_MyDrawWin.MouseAA(MehWnd As hWnd, wParam As wParam, lParam As lParam) As Long '根据鼠标按下或移动来定位
   Dim eRc As Rect, nStyle As UInteger
   Dim As Long x, y, w, h, aa, xx, zz, I
   Dim ee As Single
   If IsZoomed(MehWnd) <> 0 Then '最大化时的情况
      zz = GetSystemMetrics(SM_CxDLGFRAME) + GetSystemMetrics(SM_CyDLGFRAME)
   Else
      zz = 0
   End If
   GetWindowRect(MehWnd, @eRc)
   x      = GET_X_LPARAM(lParam) - eRc.Left : y = GET_Y_LPARAM(lParam) - eRc.Top
   w      = eRc.Right  - eRc.Left
   h      = eRc.bottom - eRc.top
   ee     = DpiScaleF(24)
   nStyle = W9GetWindowStyle(MehWnd)
   If (nStyle And WS_THICKFRAME) = WS_THICKFRAME Then '可以调大小
      '圆角时判断4角
      If x <= Fillet Then
         If y <= Fillet     Then Return HTTOPLEFT    '在窗口边框的左上角。
         If y >= h - Fillet Then Return HTBOTTOMLEFT '在可调整大小的窗口的边框的左下角
      ElseIf x >= w - Fillet Then
         If y <= Fillet     Then Return HTTOPRIGHT    '在窗口边框的右上角。
         If y >= h - Fillet Then Return HTBOTTOMRIGHT '在可调整大小的窗口的边框的右下角
      End If
   End If
   If x <= BorderLR Then
      If (nStyle And WS_THICKFRAME) = WS_THICKFRAME Then '可以调大小
         If y <= BorderB Then
            Return HTTOPLEFT '在窗口边框的左上角。
         ElseIf y >= h - BorderB Then
            Return HTBOTTOMLEFT '在可调整大小的窗口的边框的左下角（用户可以单击鼠标以对角调整窗口大小）。
         Else
            Return HTLEFT '在可调整大小的窗口的左边框中（用户可以单击鼠标以水平调整窗口大小）。
         End If
      Else
         Return HTBORDER '在没有大小边框的窗口的边框中。
      End If
   ElseIf x >= w - BorderLR Then
      If (nStyle And WS_THICKFRAME) = WS_THICKFRAME Then '可以调大小
         If y <= BorderB Then
            Return HTTOPRIGHT '在窗口边框的右上角。
         ElseIf y >= h - BorderB Then
            Return HTBOTTOMRIGHT '在可调整大小的窗口的边框的右下角（用户可以单击鼠标以对角调整窗口大小）。
         Else
            Return HTRIGHT '在可调整大小的窗口的右边框（用户可以单击鼠标以水平调整窗口大小）。
         End If
      Else
         Return HTBORDER '在没有大小边框的窗口的边框中。
      End If
   ElseIf y >= h - BorderB Then
      If (nStyle And WS_THICKFRAME) = WS_THICKFRAME Then '可以调大小
         Return HTBOTTOM '在可调整大小的窗口的低水平边框中（用户可以单击鼠标以垂直调整窗口大小）。
      Else
         Return HTBORDER '在没有大小边框的窗口的边框中。
      End If
   ElseIf y <= BorderTitle Then '在标题栏中。
      If (nStyle And WS_THICKFRAME) = WS_THICKFRAME Then '可以调大小
         If y <= BorderB Then Return HTTOP '在窗口的上水平边框中。
      End If
      If BorderTitle > BorderB Then
         xx = w - (DpiScaleI(23) + BorderLR + zz)
         If x >= xx And x < xx + ee Then Return HTCLOSE '在“ 关闭”按钮中。
         xx -= DpiScaleI(24)
         If (nStyle And WS_MAXIMIZEBOX) = WS_MAXIMIZEBOX Then '最大化按钮
            If x > xx And x < xx + ee Then Return HTMAXBUTTON '在最大化按钮中。
            xx -= DpiScaleI(24)
         End If
         If (nStyle And WS_MINIMIZEBOX) = WS_MINIMIZEBOX Then '最小化按钮
            If x > xx And x < xx + ee Then Return HTMINBUTTON '在最小化按钮中。
            xx -= DpiScaleI(24)
         End If
         If ButtonMenu <> 0 Then
            If x > xx And x < xx + ee Then Return 103 '在菜单中。
            xx -= DpiScaleI(24)
         End If
         If ButtonTop <> 0 Then '置顶s
            If x > xx And x < xx + ee Then Return 101 '置顶s
            xx -= DpiScaleI(24)
         End If
         If ButtonSkin <> 0 Then '皮肤s
            If x > xx And x < xx + ee Then Return 102 '皮肤s
            xx -= DpiScaleI(24)
         End If
         
         For i = 0 To 9
            If Len(nButTxt(I)) = 0         Then Exit For
            If x > xx And x < xx + ee Then Return 110 + I '皮肤s
            xx -= DpiScaleI(24)
         Next
         Dim fp As FormControlsPro_TYPE Ptr = GetFP()
         If fp AndAlso fp->CtlData(1) Then
            Dim gMenu As Class_MyDrawWin_Menu_type Ptr = Cast(Any Ptr, fp->CtlData(2))
            If gMenu Then
               For I = 0 To fp->CtlData(1) -1
                  If x > DpiScaleI(gMenu[I].nTx) And x < DpiScaleI(gMenu[I].nTx + gMenu[I].nTw) And _
                     y> DpiScaleI(gMenu[I].nTy) And y<=DpiScaleI(gMenu[I].nTy+gMenu[I].nTh) Then Return 1000 + i
                  Next
            End If
         End If
         If x < BorderLR + zz + DpiScaleI(16) And y < BorderB + zz + DpiScaleI(16) Then Return HTMENU
      End If
       
      Return HTCAPTION '在标题栏中。
   Else
      Return HTCLIENT ' 在客户区。
   End If
   
   
   
   'If y > 3 + zz And y < ee + zz Then
   'Xx = w - ee - zz - DpiScaleI(2)
   '
   'If x >= xx And x < xx + ee Then
   'aa = 1 '鼠标在按钮上 =1关闭 =2最大s =3最小s =4皮肤s =5菜单s =6置顶s
   'Else
   'xx -= ee
   '
   'If (nStyle And WS_MAXIMIZEBOX) = WS_MAXIMIZEBOX Then '最大化按钮
   'If x > xx And x < xx + ee Then  aa = 2
   'xx -= DpiScaleI(24)
   'End If
   'If (nStyle And WS_MINIMIZEBOX) = WS_MINIMIZEBOX Then '最小化按钮
   'If x > xx And x < xx + ee Then  aa = 3
   'xx -= DpiScaleI(24)
   'End If
   '
   'If ButtonMenu <> 0 Then
   'If x > xx And x < xx + ee Then  aa = 5
   'xx -= DpiScaleI(24)
   'End If
   'If ButtonTop <> 0 Then '置顶s
   'If x > xx And x < xx + ee Then  aa = 6
   'xx -= DpiScaleI(24)
   'End If
   'If ButtonSkin <> 0 Then '皮肤s
   'If x > xx And x < xx + ee Then  aa = 4
   '
   'End If
   'End If
   'End If
   'Function = aa
End Function


'--------------------------------------------------------------------------
Private Sub Class_MyDrawWin.ePaint(MehWnd As hWnd, jiaodian As Long) '绘制非客户区
   Dim fp As FormControlsPro_TYPE Ptr = GetFP()
   If fp = 0 Then Return
   Dim As Rect rc, yrc
   '为了求出用户区RC，避免画上了用户区，那样会闪的。----------------------
   GetWindowRect(MehWnd, @rc)
   GetClientRect MehWnd, @yrc
   'PrintA "用户", rc.Left,rc.top,rc.Right,rc.bottom
   MapWindowPoints MehWnd, HWND_DESKTOP, Cast(LPPOINT, @yrc), 2
   yrc.Left   = yrc.Left   - rc.Left
   yrc.top    = yrc.top    - rc.top
   yrc.Right  = yrc.Right  - rc.Left
   yrc.bottom = yrc.bottom - rc.top
   'PrintA "用户", yrc.Left,yrc.top,yrc.Right,yrc.bottom

   Dim btColor As COLORREF  = IIf(jiaodian, BorderColor, BorderColor2)
   Dim cb      As UByte Ptr = Cast(Any Ptr, @btColor)
   Dim fColor  As COLORREF  = IIf(cb[0] + cb[2] > 450 Or cb[1] > &HD2 Or cb[0] + cb[1] + cb[2] > 530 Or cb[0] + cb[1] > 320 Or cb[1] + cb[2] > 400, 0, &HFFFFFF& )
   Dim gg      As yGDI      = yGDI(MehWnd, btColor, 0, 0, 0, 0, 0, 1)
   Dim As Long w, h, x, y, zz, oy, c1, c2, i
   Dim nStyle As ULong
   
   If IsZoomed(MehWnd) <> 0 Then '最大化时的情况
      zz =DpiUnScaleI(GetSystemMetrics(SM_CXDLGFRAME) + GetSystemMetrics(SM_CYDLGFRAME))
   Else
      zz = 0
   End If
   
   '画标题栏 ----------------------------
   Dim ehIcon As HICON
   '画图标
   If BorderTitle > BorderB Then
      ehIcon = Cast(HICON, SendMessage(MehWnd, WM_GETICON, ICON_BIG, 96)) ' Cast(hicon, GetClassLongPtr(MehWnd, GCLP_HICON))
      If ehIcon Then
         DrawIconEx gg.m_Dc, BorderLR + zz + DpiScaleI(2), (BorderTitle - DpiScaleI(16)) / 2 + zz, ehIcon, DpiScaleI(16), DpiScaleI(16), 0, 0, DI_NORMAL
         'DestroyIcon ehIcon  '不可以销毁
      End If
   End If
   gg.Dpi =1
   
   Dim mColor As Long
   'if fColor Then
   'mColor = BGR(cb[0] * 1.3, cb[1] * 1.3, cb[2] * 1.3)
   'Else
   'mColor = BGR(cb[0] * 0.7, cb[1] * 0.7, cb[2] * 0.7)
   'End if
   mColor = GDIP_ARGB(255, cb[0] * 0.7, cb[1] * 0.7, cb[2] * 0.7)
   gg.GpBrush
   gg.GpPen 1, &HFF7C7C7C
   gg.GpDrawCircleFrame 0, 0, rc.Right - rc.Left -1, rc.bottom - rc.top -1, DpiScaleF(Fillet), DpiScaleF(Fillet), 1 Or 4
   gg.GpPen 1, mColor
   gg.GpDrawCircleFrame 0, 0, rc.Right - rc.Left -1, rc.bottom - rc.top -1, DpiScaleF(Fillet) + 1, DpiScaleF(Fillet) + 1, 1 Or 4
   'gg.Pen 1, mColor
   'gg.Brush
   'gg.DrawCircleFrame  0, 0, rc.Right - rc.Left, rc.bottom - rc.top ,DpiScaleI(10),  DpiScaleI(10)
   'gg.DrawFrame 0, 0, rc.Right - rc.Left, rc.bottom - rc.top
   'gg.SetPixel 1, 1, mColor
   'gg.SetPixel rc.Right - rc.Left -2, 1, mColor
   
   'gg.DrawArc 0,0,6,6,270,180
   
   If BorderTitle > BorderB Then
      gg.dpi = DpiScaleF(1)
      '显示按钮 =============
      x = DpiUnScaleI(gg.m_Width) - (19 + DpiUnScaleI(BorderLR) + zz)
      y = 6 + zz - (24 - DpiUnScaleI(BorderTitle)) / 2
      
      '关闭按钮
      This.DrawAnDs(@gg, HTCLOSE, x, y, &HA4FF0000, &HA45A0000, oy) '根据鼠标按下或移动来定位
      c1 = GDIP_ARGB(&HFF, GetRValue(fColor), GetGValue(fColor), GetBValue(fColor))
      c2 = GDIP_ARGB(&HFF, GetRValue(btColor), GetGValue(btColor), GetBValue(btColor))
      Dim vicoclor As String = hex(c1)
      gg.GpPen 1, c1
      gg.GpBrush c2
      
      gg.GpDrawLine x, oy, x + 11, oy + 11
      gg.GpDrawLine x, oy + 11, x + 11, oy
      x -= 24
      
      nStyle = W9GetWindowStyle(MehWnd)
      If (nStyle And WS_MAXIMIZEBOX) = WS_MAXIMIZEBOX Then '最大化按钮
         This.DrawAnDs(@gg, HTMAXBUTTON, x, y, &H7400FF00, &H74006400, oy) '根据鼠标按下或移动来定位
         gg.GpPen 1, c1
         If IsZoomed(MehWnd) = 0 Then
            gg.GpDrawCircleFrame x, oy, 12, 12, 2, 2 '正常窗口显示最大化图标
         Else
            gg.GpDrawCircleFrame x + 3, oy -1, 10, 10, 2, 2 '最大化窗口显示还原图标
            gg.GpDrawCircleFrame x -1, oy + 3, 10, 10, 2, 2 '最大化窗口显示还原图标
         End If
         X -= 24
      End If
      If (nStyle And WS_MINIMIZEBOX) = WS_MINIMIZEBOX Then '最小化按钮
         This.DrawAnDs(@gg, HTMINBUTTON, x, y, &H7400D2EE, &H74003CEE, oy) '根据鼠标按下或移动来定位
         gg.GpPen 1, c1
         gg.GpDrawLine x, oy + 8, x + 11, oy + 8
         X -= 24
      End If
      
      If ButtonMenu <> 0 Then
         This.DrawAnDs(@gg, 103, x, y, &HA8FFFF00, &HA8A8A600, oy) '根据鼠标按下或移动来定位
         gg.GpPen 1, c1
         gg.GpDrawLine x, oy + 1, x  + 1, oy + 1
         gg.GpDrawLine x, oy + 6, x  + 1, oy + 6
         gg.GpDrawLine x, oy + 11, x + 1, oy + 11
         
         gg.GpDrawLine x + 3, oy + 1, x  + 11, oy + 1
         gg.GpDrawLine x + 3, oy + 6, x  + 11, oy + 6
         gg.GpDrawLine x + 3, oy + 11, x + 11, oy + 11
         
         X -= 24
      End If
      If ButtonTop <> 0 Then '置顶s
         This.DrawAnDs(@gg, 101, x, y, &H8AFF00FF, &H8A8000FF, oy) '根据鼠标按下或移动来定位
         gg.GpPen 1, c1
         If (W9GetWindowExStyle(MehWnd) And WS_EX_TOPMOST) = WS_EX_TOPMOST Then
            '已经置顶
            gg.GpDrawLine x, oy + 10, x + 4, oy + 7  '钉头
            gg.GpDrawLine x, oy + 3, x  + 8, oy + 11 '前竖条
            gg.GpDrawLine x + 7, oy -1, x + 12, oy + 4 '屁股竖条
            gg.GpDrawLine x + 7, oy + 2, x + 8, oy  + 1 '屁股双横条
            gg.GpDrawLine x + 9, oy + 4, x + 11, oy + 3 '屁股双横条
            gg.GpDrawLine x + 7, oy + 2, x, oy + 3 '上斜线
            gg.GpDrawLine x + 9, oy + 4, x + 8, oy + 11 '下斜线
         Else
            '未置顶
            gg.GpDrawLine x, oy + 5, x + 4, oy + 5  '钉头
            gg.GpDrawLine x + 4, oy, x + 4, oy + 11 '前竖条
            gg.GpDrawLine x + 11, oy + 2, x + 11, oy + 9 '屁股竖条
            gg.GpDrawLine x + 9, oy  + 4, x + 11, oy + 4 '屁股双横条
            gg.GpDrawLine x + 9, oy  + 7, x + 11, oy + 7 '屁股双横条
            gg.GpDrawLine x + 9, oy  + 4, x + 4, oy '上斜线
            gg.GpDrawLine x + 9, oy  + 7, x + 4, oy + 11 '下斜线
         End If
         
         
         X -= 24
      End If
      If ButtonSkin <> 0 Then '皮肤s
         gg.GpBrush c2
         This.DrawAnDs(@gg, 102, x, y, &H400000FF, &H8C0000FF, oy) '根据鼠标按下或移动来定位
         gg.GpPen 1, c1
         
         gg.GpDrawFrame x, oy, 5, 5
         gg.GpDrawFrame x + 7, oy, 5, 5
         gg.GpDrawFrame x + 2, oy + 3, 8, 9
         gg.GpPen 0
         gg.GpDrawFrame x + 1, oy + 2, 4, 3
         gg.GpDrawFrame x + 7, oy + 2, 4, 3
         X -= 24
      End If
      gg.SetColor fColor
      'gg.Font "ICONFONT", 12
      For i = 0 To 9
         If Len(nButTxt(i)) = 0 Then Exit For
         gg.GpBrush c2
         This.DrawAnDs(@gg, 110 + i, x, y, &H9000FFFF, &H7A00C6FF, oy) '根据鼠标按下或移动来定位
         gg.GpDrawVectorIcon x -6 + 4, oy -6 + 4, 16, 16, nButTxt(i), vicoclor
         'gg.DrawTextS x -6, oy -6, 24, 24, WChr(nButTxt(i)), DT_CENTER Or DT_VCENTER Or DT_SINGLELINE
         x -= 24
      Next
      x += 20
      gg.Font
      If GetTickCount - gMenuTime > 3000 Then '获取窗口菜单
         gMenuTime = GetTickCount
         Dim cd As HMENU = GetMenu(MehWnd)
         If cd Then
            SetTimer(MehWnd, 9996, 100, NULL) '
            This.WindowsMenu = cd
            'PrintA cd
            SetMenu MehWnd, 0
         else
            cd = Cast(Any Ptr, fp->CtlData(0))
            This.WindowsMenu = cd
         End If
      End If
      'PrintA "fp",fp
      '画菜单
      Dim As Long mx = BorderLR + 5 + zz, my = zz + 1, mh = DpiUnScaleI(BorderTitle), kw
      If ehIcon Then mx += 15
      'PrintA 22,fp->CtlData(1)
      Dim nn As Stringw
      If LenW(fp->nText) Then
         nn = fp->nText
      Else
         nn = GetWindowText(MehWnd)
      End If      
      If fp->CtlData(1) Then
         Dim gMenu As Class_MyDrawWin_Menu_type Ptr = Cast(Any Ptr, fp->CtlData(2))
         gg.Pen 1, Class_MyDrawWin_GDItoGDI(btColor, 30)
         gg.Brush Class_MyDrawWin_GDItoGDI(btColor, 20)
         Dim tx As WString * 30, Alt As Long = IsKeyPress(VK_MENU), ff As Long
         'PrintA "xx",gMenu,fp->CtlData(1)
         For i = 0 To fp->CtlData(1) -1
            
            ff = InStr(gMenu[i].Txt, "&")
            If ff = 0 Then tx = gMenu[i].Txt Else tx = Left(gMenu[i].Txt, ff -1) & Mid(gMenu[i].Txt, ff + 1)
            kw = gg.GetTextWidth(tx) + 7
            If Alt Then tx = gMenu[i].Txt
            
            If kw < 15  Then kw = 15
            If kw > 200 Then kw = 200
            kw += 4
            If kw + mx < x Then
               gMenu[i].nTx = mx
               gMenu[i].nTy = my
               gMenu[i].nTw = kw
               gMenu[i].nTh = mh
               If (gMenu[i].fState And 2) = 2 Then
                  gg.SetColor Class_MyDrawWin_GDItoGDI(btColor, 30)
               Else
                  If i + 1000 = Mouse Or i + 1000 = gMenuTan Then
                     gg.DrawFrame(mx, my + 4, kw, mh -8)
                  End If
               End If
               
               gg.DrawTextS mx, my, kw, mh, tx, DT_CENTER Or DT_VCENTER Or DT_SINGLELINE
               If (gMenu[i].fState And 2) = 2 Then gg.SetColor fColor
               mx += kw
            Else
               gMenu[i].nTx = 0
               gMenu[i].nTy = 0
               gMenu[i].nTw = 0
               gMenu[i].nTh = 0
               Exit For
            End If
            
            'Print i, GetMenuItemID(cd, i), GetSubMenu(cd, i), bb
         Next
         mx += 1
         If LenW(nn) Then 
            gg.DrawLine mx, my + 4, mx, my + mh -4
            mx += 1
            gg.Pen 1, Class_MyDrawWin_GDItoGDI(btColor, 10)
            gg.DrawLine mx, my + 4, mx, my + mh -4
         End If
         mx += 7
      End If
      '画文本
      gg.Font

      gg.DrawTextS mx, my, x - mx, DpiUnScaleI(BorderTitle) -1, nn, DT_SINGLELINE Or DT_END_ELLIPSIS Or DT_VCENTER
      'gg.DrawString 24 + zz, 6 + zz, FF_Control_GetText(MehWnd)
   End If
   ExcludeClipRect gg.m_nDC, yrc.Left, yrc.top, yrc.Right, yrc.bottom '将客户区移除

End Sub
'--------------------------------------------------------------------------
Private Sub Class_MyDrawWin.DrawAnDs(ggp As Any Ptr, aa As Long, x As Long, y As Long, c1 As Long, c2 As Long, ByRef oy As Long)  '画小按钮底色
   Dim gg As yGDI Ptr = ggp
   oy = y
   If Mouse = aa Then
      gg->GpPen 0
      If Down = 0 Then
         gg->GpBrush c1
      Else
         gg->GpBrush c2
         oy += 1
      End If
      gg->gpDrawFrame x -6, y -6, 24, 24
   End If
End Sub
Property Class_MyDrawWin.Caption() As StringW '返回属性
   Dim fp As FormControlsPro_TYPE Ptr = GetFP()
   If fp = 0 Then Return ""
   Return fp->nText
   
End Property
Property Class_MyDrawWin.Caption(sText As WString) '给属性赋值
   Dim fp As FormControlsPro_TYPE Ptr = GetFP()
   If fp = 0 Then Return
   fp->nText = sText
   FF_Redraw m_hWndForm
End Property
Sub Class_MyDrawWin.Refresh()
   SetWindowPos(m_hWndForm, 0, 0, 0, 0, 0, SWP_NOMOVE Or SWP_NOSIZE Or SWP_NOZORDER Or SWP_NOACTIVATE Or SWP_FRAMECHANGED Or SWP_DRAWFRAME)
End Sub
Property Class_MyDrawWin.WindowsMenu() As hMenu '
   Dim fp    As FormControlsPro_TYPE Ptr = GetFP()
   Dim zMenu As HMENU '窗口菜单句柄
   If fp Then ' 虚拟控件通用样式 样式结构：&H01020304  04 选项 &H1=允许 &H2=显示
      zMenu = Cast(Any Ptr, fp->CtlData(0))
   End If
   Property = zMenu
End Property
Property Class_MyDrawWin.WindowsMenu(zMenu As hMenu) '
   Dim fp As FormControlsPro_TYPE Ptr = GetFP()
   If fp Then ' 虚拟控件通用样式 样式结构：&H01020304  04 选项 &H1=允许 &H2=显示
      fp->CtlData(0) = Cast(Integer, zMenu)
      fp->CtlData(1) = 0
      Dim gMenu As Class_MyDrawWin_Menu_type Ptr = Cast(Any Ptr, fp->CtlData(2))
      If gMenu Then 
         Delete[] gMenu
         gMenu =0  
      End If 
      fp->CtlData(2) =0 
      If zMenu Then
         Dim u As Long = GetMenuItemCount(zMenu)
         fp->CtlData(1) = u 
         If u Then
            gMenu = New Class_MyDrawWin_Menu_type[u]
            fp->CtlData(2) = Cast(Integer,gMenu)
            Dim mType As MENUITEMINFOW
            mType.cbSize = SizeOf(mType)
            mType.fMask  = MIIM_STATE
            For i As Long = 0 To u -1
               GetMenuStringW zMenu, i, Cast(Any Ptr, @gMenu[i].Txt), 49, MF_BYPOSITION
               gMenu[i].Index  = i
               gMenu[i].Cid    = GetMenuItemID(zMenu, i)
               gMenu[i].hMenus = GetSubMenu(zMenu, i)
               gMenu[i].Index  = i
               GetMenuItemInfoW(zMenu, i, True, @mType)
               gMenu[i].fState = mType.fState
               'PrintA i, gMenu(i).fState
            Next
         End If
      End If
      'This.Refresh
   End If
End Property
