'控件类
W9RegisterClass("YFtext")
#include Once "TextBox\ClsTextBox_e.inc"
#include Once "UpDown\ClsUpDown_e.inc"

Type Class_YFtext Extends Class_Control
   Private : '私有区
   kMouse      As Long '鼠标在那个按钮上，0表示不在按钮上，xy
   kPress      As Long '鼠标是不是按下
   tipCH_E69687E69CAC_     As Wstring * 50
   LCH_E69687E69CAC_       As Wstring * 30
   RCH_E69687E69CAC_       As Wstring * 30
   mLVico      As String
   mRVico      As String
   FCH_E5A496E6A186_       As Boolean '外框在控件周围，标签显示也在其中，否则只在输入文字的地方，标签显示在外面。
   UpCH_E4B88AE4B88B_      As Boolean '控件后面添加上下调节控件，来调节数字
   LCH_E5B7A6E8BEB9E7A9BAE997B4_   As Long    '左边空间大小，100%DPI时的像素单位，自动感知DPI缩放，数值为100%DPI。
   RCH_E58FB3E8BEB9E7A9BAE997B4_   As Long    '右边空间大小，100%DPI时的像素单位，自动感知DPI缩放，数值为100%DPI。
   ColorCH_E4B8BBE69687E69CAC_ As Long    ' 主文本的颜色，就是输入文字的显示的颜色。（GDI颜色值，用BGR(r,g,b)）
   ColorCH_E68F90E7A4BA_   As Long    '显示提示时的文本的颜色，就是输入文字的显示的颜色（GDI颜色值，用BGR(r,g,b)）
   ColorCH_E5B7A6E8BEB9_   As Long    '左边标签文本的颜色。（GDI颜色值，用BGR(r,g,b)）
   ColorCH_E58FB3E6A087_   As Long    '右标签文本的颜色 （GDI颜色值，用BGR(r,g,b)）
   ColorCH_E5BA95E889B2_   As Long    '控件整体的底色（GDI颜色值，用BGR(r,g,b)）
   ColorCH_E4B8BBE5BA95_   As Long    '主文本显示的底色（GDI颜色值，用BGR(r,g,b)）
   ColorCH_E7BABFE6A186_   As Long    '平常或失去焦点显示的线框颜色（GDI颜色值，用BGR(r,g,b)）
   ColorCH_E784A6E782B9_   As Long    '控件获取到焦点显示的线框颜色（GDI颜色值，用BGR(r,g,b)）
   PCH_E5AF86E7A081_       As String  '密码文字
   Declare Function GetAn(fp As FormControlsPro_TYPE Ptr, xPos As Long, yPos As Long) As Long '根据鼠标位置，返回按钮，0表示不在按钮上，1开始在按钮上。包含 XY
   Declare Sub TabPainting(vhWnd As .hWnd) ' 绘画（控件自用）
   Public : '公共区
   Declare Constructor
   Declare Destructor
   Declare Property Text() As StringW '返回/设置控件中的文本
   Declare Property Text(sText As Wstring)
   Declare Property TipText() As StringW '返回/设置控件中的文本
   Declare Property TipText(sText As Wstring)
   Declare Property LeftText() As StringW '返回/设置控件中的文本
   Declare Property LeftText(sText As Wstring)
   Declare Property RightText() As StringW '返回/设置控件中的文本
   Declare Property RightText(sText As Wstring)
   
   Declare Property LvIco() As String '返回属性
   Declare Property LvIco(vIco As String) '给属性赋值
   Declare Property RvIco() As String '返回属性
   Declare Property RvIco(vIco As String) '给属性赋值
   
   Declare Property PasswordChar() As String '返回/设置编辑控件的密码字符。当设置密码字符时，将显示该字符而不是用户键入的字符。
   Declare Property PasswordChar(nPassword As String)
   Declare Sub SelClear() '清除（删除）当前所选内容。
   Declare Sub SelCopy()  ' 复制当前所选内容，并放置在剪贴板。
   Declare Sub SelCut()   ' 剪切当前所选内容，并放置在剪贴板。
   Declare Sub Paste()    ' 粘贴剪贴板中的到当前位置，有选择将替换选择。
   Declare Sub ReplaceText(TheText As Wstring) ' 当前所选内容替换成指定的文本。
   Declare Property Modify() As Boolean '返回/设置文本框已被修改标志。{=.True.False}
   Declare Property Modify(nFlagValue As Boolean)
   Declare Property SelStart() As Long '返回/设置当前所选内容在文本框中的起始字符位置。1个中文算1个字符
   Declare Property SelStart(Value As Long)
   Declare Property SelEnd() As Long '返回/设置文本框中当前所选内容的结束字符位置。1个中文算1个字符
   Declare Property SelEnd(Value As Long)
   Declare Function SetSel(nStartPos As Long, nEndPos As Long) As Long ' 设置选择某个范围的字符(当前所选字符)。1个中文算1个字符
   Declare Function TextLength() As Long '返回文本的长度
   Declare Property MaxLength()  As Long '返回/设置可以在控件中输入最多的字符数。零为默认值。默认限制是32,767个字符
   Declare Property MaxLength(nValue As Long)
   Declare Property Locked() As Boolean '返回/设置是否锁住内容，上锁后用户不可以修改，代码还是可以修改的{=.True 上锁，不可以编辑.False 没锁，可以编辑}
   Declare Property Locked(nValue As Boolean)
   Number As Boolean '数字属性
   Declare Property Frame() As Boolean '外框在控件周围，标签显示也在其中，否则只在输入文字的地方，标签显示在外面。{=.True 控件周围.False 输入周围}
   Declare Property Frame(nValue As Boolean)
   Declare Property UpDown() As Boolean '控件后面添加上下调节控件，来调节数字。{=.True 有上下调节控件.False 没有}
   Declare Property UpDown(nValue As Boolean)
   Declare Property UpMax() As Long '使用上下调节控件是，最大的数字调节
   Declare Property UpMax(nValue As Long)
   Declare Property UpMin() As Long '使用上下调节控件，最小的数字调节
   Declare Property UpMin(nValue As Long)
   Declare Property UpValue() As Long '返回/设置 上下调节控件的当前值
   Declare Property UpValue(ByVal bValue As Long)
   Declare Property LSpace() As Long '左边空间大小，100%DPI时的像素单位，自动感知DPI缩放，数值为100%DPI。
   Declare Property LSpace(nValue As Long)
   Declare Property RSpace() As Long '右边空间大小，100%DPI时的像素单位，自动感知DPI缩放，数值为100%DPI。
   Declare Property RSpace(nValue As Long)
   Declare Property ZColor() As Long '主文本的颜色，就是输入文字的显示的颜色。（GDI颜色值，用BGR(r,g,b)）
   Declare Property ZColor(nValue As Long)
   Declare Property TColor() As Long '显示提示时的文本的颜色，就是输入文字的显示的颜色（GDI颜色值，用BGR(r,g,b)）
   Declare Property TColor(nValue As Long)
   Declare Property LColor() As Long '左边标签文本的颜色。（GDI颜色值，用BGR(r,g,b)）
   Declare Property LColor(nValue As Long)
   Declare Property RColor() As Long '右标签文本的颜色 （GDI颜色值，用BGR(r,g,b)）
   Declare Property RColor(nValue As Long)
   Declare Property DColor() As Long '控件整体的底色（GDI颜色值，用BGR(r,g,b)）
   Declare Property DColor(nValue As Long)
   Declare Property ZDColor() As Long '主文本显示的底色（GDI颜色值，用BGR(r,g,b)）
   Declare Property ZDColor(nValue As Long)
   Declare Property kColor() As Long '平常或失去焦点显示的线框颜色（GDI颜色值，用BGR(r,g,b)）
   Declare Property kColor(nValue As Long)
   Declare Property jColor() As Long '控件获取到焦点显示的线框颜色（GDI颜色值，用BGR(r,g,b)）
   Declare Property jColor(nValue As Long)
   Declare Property ForeColor() As Long '返回/设置前景色：设置用：BGR(r, g, b)
   Declare Property ForeColor(nColor As Long)
   Declare Property BackColor() As Long '返回/设置背景色：设置用：BGR(r, g, b)
   Declare Property BackColor(nColor As Long)
   
   
   '{代码不提示}
   Declare Function MsgProcedure(vhWnd As .hWnd, wMsg As UInteger, nwParam As wParam, nlParam As lParam, nk As Long) As LResult '消息处理（控件自用）
   TextBox   As Class_TextBox '控件
   UpDownBox As Class_UpDown
   Declare Sub UnLoadControl() ' 当窗口被销毁时，最后需要清理的工作，由控件内部调用。
End Type
Constructor Class_YFtext()

End Constructor
Destructor Class_YFtext()

End Destructor
Sub Class_YFtext.UnLoadControl() ' 当窗口被销毁时，最后需要清理的工作，由控件内部调用。
   Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(hWndControl)
   If fp Then

   End If
End Sub

Function Class_YFtext.MsgProcedure(vhWnd As .hWnd, wMsg As UInteger, nwParam As wParam, nlParam As lParam, nk As Long) As LResult
   Dim fp As FormControlsPro_TYPE Ptr
   If nk = 0 Then
      '控件本身
      
      Select Case wMsg
            
         Case WM_PAINT
            This.TabPainting(vhWnd)
            Return True
         Case WM_TIMER
            Select Case nwParam
               Case 101 '延迟处理
                  Dim aa As .hWnd = FindWindowEx(vhWnd, 0, "Edit", null)
                  Dim bb As .hWnd = FindWindowEx(vhWnd, 0, "msctls_updown32", null)
                  Dim rc As Rect
                  GetWindowRect(vhWnd, @rc)
                  Dim nWidth  As Long   = (rc.Right - rc.Left)
                  Dim nHeight As Long   = (rc.Bottom - rc.Top)
                  Dim dpi     As Single = DpiScaleF(1)
                  Dim As Long x = 4 + dpi * LCH_E5B7A6E8BEB9E7A9BAE997B4_, y = 4, w = nWidth -8 - dpi * (RCH_E58FB3E8BEB9E7A9BAE997B4_ + LCH_E5B7A6E8BEB9E7A9BAE997B4_), h = nHeight - 8
                  fp = vfb_Get_Control_Ptr(vhWnd)
                  If fp Then
                     Dim evv() As String
                     vbSplit(fp->nFont, ",", evv())
                     ReDim Preserve evv(5)
                     Dim k As Long = Val(evv(1))
                     If k = 0 Then k = 9
                     Dim th As Long = DpiScaleI(Int(18 / 9 *k))
                     If h > th Then
                        y += Int((h - th) / 2)
                        h = th
                     End If
                     
                  End If
                  If UpCH_E4B88AE4B88B_ Then w -= dpi * 18
                  If w > 0 And h > 0 Then
                     SetWindowPos(aa, 0, x, y, w, h, SWP_NOZORDER Or SWP_NOACTIVATE)
                     If UpCH_E4B88AE4B88B_ Then
                        w = dpi    * 16
                        x = nWidth - w -5 - Int(dpi * RCH_E58FB3E8BEB9E7A9BAE997B4_)
                        SetWindowPos(bb, 0, x, 4, w, nHeight - 8, SWP_NOZORDER Or SWP_NOACTIVATE)
                     Else
                        SetWindowPos(bb, 0, x + nWidth, y, 10, 10, SWP_NOZORDER Or SWP_NOACTIVATE)
                     End If
                  Else
                     SetWindowPos(aa, 0, x + nWidth, y, 10, 10, SWP_NOZORDER Or SWP_NOACTIVATE)
                  End If
            End Select
         Case WM_COMMAND
            If HiWord(nwParam) = EN_CHANGE Then
               fp = vfb_Get_Control_Ptr(vhWnd)
               If fp Then
                  
                  
               End If
            End If
         Case WM_SIZE
            Dim fwSizeType As Long = Cast(Long, nwParam)
            If fwSizeType <> SIZE_MINIMIZED Then
               SetTimer(vhWnd, 101, 10, NULL)
            End If
         Case WM_MOUSEWHEEL
         Case WM_SETFOCUS ', WM_KILLFOCUS
            Dim nz As .hWnd = FindWindowEx(vhWnd, 0, "Edit", null)
            .SetFocus nz
         Case WM_MOUSEMOVE
            ''移出控件侦察
            'Dim entTrack As tagTRACKMOUSEEVENT
            'entTrack.cbSize      = SizeOf(tagTRACKMOUSEEVENT)
            'entTrack.dwFlags     = TME_LEAVE
            'entTrack.hwndTrack   = vhWnd
            'entTrack.dwHoverTime = HOVER_DEFAULT
            'TrackMouseEvent @entTrack
            ''处理移动
            'fp = vfb_Get_Control_Ptr(vhWnd)
            'If fp = 0 Then Return 0
            'Dim As Long xPos = GET_X_LPARAM(nlParam), yPos = GET_Y_LPARAM(nlParam), MouseFlags = nwParam
            'Dim aa As Long = GetAn(fp, xPos, yPos)
            'Dim bb As Long = MouseFlags = 1
            'If bb Then
            '
            'Else
            '
            'End If
            '
            'If aa <> kMouse Or kPress <> bb Then
            '   kMouse = aa
            '   kPress = bb
            '   This.Refresh
            '   If aa = 0 Then
            '
            '   End If
            'End If
            
         Case WM_MOUSELEAVE '处理移出
         Case WM_LBUTTONDOWN
            Dim nz As .hWnd = FindWindowEx(vhWnd, 0, "Edit", null)
            .SetFocus nz
            'fp = vfb_Get_Control_Ptr(vhWnd)
            'If fp = 0 Then Return 0
            Dim As Long xPos = GET_X_LPARAM(nlParam), yPos = GET_Y_LPARAM(nlParam), MouseFlags = nwParam
            'ReleaseCapture '取消鼠标绑定控件
            
            'Dim aa As Long = GetAn(fp, xPos, yPos)
            'Dim bb As Long = True
            'Dim As Long xx = LoWord(aa), yy = HiWord(aa)
            '
            'If aa <> kMouse Or kPress <> bb Then
            '
            '   kMouse = aa
            '   kPress = bb
            '   This.Refresh
            'End If
            'L左边空间 As Long '左边空间大小，100%DPI时的像素单位，自动感知DPI缩放，数值为100%DPI。
            'R右边空间 As Long '右边空间大小，100%DPI时的像素单位，自动感知DPI缩放，数值为100%DPI。
            Dim As Long ww, hh
            FF_Control_GetSize(vhWnd, ww, hh)
            If LCH_E5B7A6E8BEB9E7A9BAE997B4_ > 0 Then
               If yPos > 3 And yPos < hh -3 And xPos > 3 And xPos < DpiScaleI(LCH_E5B7A6E8BEB9E7A9BAE997B4_) Then SendMessage(vhWnd, WM_USER + 101, nwParam, nlParam)
            End If
            If RCH_E58FB3E8BEB9E7A9BAE997B4_ > 0 Then
               If yPos > 3 And yPos < hh -3 And xPos > ww -3 - DpiScaleI(RCH_E58FB3E8BEB9E7A9BAE997B4_) And xPos < ww -3 Then
                  SendMessage(vhWnd, WM_USER + 103, nwParam, nlParam)
                  If Len(PCH_E5AF86E7A081_) And RCH_E69687E69CAC_ = "*" Then '
                     Dim aa As Long
                     Dim nz As .hWnd = FindWindowEx(vhWnd, 0, "Edit", null)
                     SendMessageW(nz, EM_SETPASSWORDCHAR, aa, 0)
                     fp = vfb_Get_Control_Ptr(vhWnd)
                     If fp Then
                        TextBox.hWndForm = fp->hWndParent ' GetParent(vhWnd)
                        TextBox.Refresh
                     End If
                  End If
               End If
            End If
         Case WM_LBUTTONUP
            'fp = vfb_Get_Control_Ptr(vhWnd)
            'If fp = 0 Then Return 0
            Dim As Long xPos = GET_X_LPARAM(nlParam), yPos = GET_Y_LPARAM(nlParam), MouseFlags = nwParam
            Dim As Long ww, hh
            FF_Control_GetSize(vhWnd, ww, hh)
            If LCH_E5B7A6E8BEB9E7A9BAE997B4_ > 0 Then
               If yPos > 3 And yPos < hh -3 And xPos > 3 And xPos < DpiScaleI(LCH_E5B7A6E8BEB9E7A9BAE997B4_) Then SendMessage(vhWnd, WM_USER + 102, nwParam, nlParam)
            End If
            If RCH_E58FB3E8BEB9E7A9BAE997B4_ > 0 Then
               If yPos > 3 And yPos < hh -3 And xPos > ww -3 - DpiScaleI(RCH_E58FB3E8BEB9E7A9BAE997B4_) And xPos < ww -3 Then
                  SendMessage(vhWnd, WM_USER + 104, nwParam, nlParam)
                  If Len(PCH_E5AF86E7A081_) And RCH_E69687E69CAC_ = "*" Then
                     Dim aa As Long
                     aa = Asc(PCH_E5AF86E7A081_)
                     Dim nz As .hWnd = FindWindowEx(vhWnd, 0, "Edit", null)
                     SendMessageW(nz, EM_SETPASSWORDCHAR, aa, 0)
                     fp = vfb_Get_Control_Ptr(vhWnd)
                     If fp Then
                        TextBox.hWndForm = fp->hWndParent ' GetParent(vhWnd)
                        TextBox.Refresh
                     End If
                  End If
               End If
            End If
            'Dim aa As Long = GetAn(fp, xPos, yPos)
            'Dim bb As Long
            'Dim As Long xx = LoWord(aa), yy = HiWord(aa)
            'If aa = kMouse Then
            'End If
            'If aa <> kMouse Or kPress <> bb Then
            '   kMouse = aa
            '   kPress = bb
            '   This.Refresh
            'End If
         Case WM_ERASEBKGND
            Dim As BOOL isEnabled = IsWindowEnabled(vhWnd)
            Dim nz As .hWnd = FindWindowEx(vhWnd, 0, "Edit", null)
            EnableWindow(nz, isEnabled)
            Return True '防止擦除背景
            'Case WM_NOTIFY
            '   '为了工具提示时，鼠标指针挡住了提示文字，因此需要我们自己调整显示位置。
            '   fp = vfb_Get_Control_Ptr(vhWnd)
            '   If fp = 0 Then Return 0
            '   If fp->ToolTipBalloon = 0 Then
            '      Dim nn As NMHDR Ptr = Cast(Any Ptr ,nlParam)
            '      Select Case nn->code
            '         Case TTN_SHOW '工具提示时，设置显示位置
            '            Dim A As Point
            '            GetCursorPos @a
            '            SetWindowPos(nn->hwndFrom ,NULL ,A.x ,A.y + GetSystemMetrics(SM_CYCURSOR) ,0 ,0 ,SWP_NOSIZE Or SWP_NOZORDER Or SWP_NOACTIVATE)
            '            Return True
            '      End Select
            '   End If
         Case WM_SETCURSOR
            ' '加载自定义鼠标指针,这里使用系统提供的十字指针
            'Dim SOR As HCURSOR = LoadCursor(NULL, IDC_CROSS)
            ''设置鼠标指针
            ' SetCursor(SOR)
            ''返回 TRUE 表示已处理该消息
            ' Return True
         Case WM_CTLCOLOREDIT, WM_CTLCOLORBTN, WM_CTLCOLORLISTBOX, WM_CTLCOLORSTATIC
            Dim nz As .hWnd = FindWindowEx(vhWnd, 0, "Edit", null)
            If nz = Cast(.hWnd, nlParam) Then
               TextBox.hWnd = nz
               Dim cc As Long = IIf(tipCH_E69687E69CAC_=TextBox.text,ColorCH_E68F90E7A4BA_, ColorCH_E4B8BBE69687E69CAC_) 'TextBox.ForeColor
               If cc <> -1 Then SetTextColor(Cast(.HDC, nwParam), cc)
               cc = ColorCH_E4B8BBE5BA95_
               If cc = -1 Then
                  cc = ColorCH_E5BA95E889B2_
               End If
               If cc = -1 Then cc = GetSysColor(COLOR_BTNFACE)
               SetBkColor(Cast(.HDC, nwParam), cc)
               Static hb As HBRUSH
               If hb Then DeleteBrush(hb)
               hb = CreateSolidBrush(cc)
               Return Cast(LResult, hb)
            End If
         Case WM_SETFONT
            Dim nz As .hWnd = FindWindowEx(vhWnd, 0, "Edit", null)
            '如果这是一个文本框，那么我们需要保存左右边距，以便在设置字体之后可以恢复它们。设置字体会重置为默认页边距。
            Dim hh As Long
            hh = SendMessageA(nz, EM_GETMARGINS, 0, 0)
            SendMessageW nz, WM_SETFONT, nwParam, nlParam
            SendMessageA hWndControl, EM_SETMARGINS, EC_LEFTMARGIN Or EC_RIGHTMARGIN, hh
            'Case WM_COMMAND
            '   Print "WM_COMMAND"
            '   Dim As Long IDC =LoWord(nwParam) ,CODE = HiWord(nwParam)  '控件处理初始化代码
            '   If CODE = EN_CHANGE Then Print "EN_CHANGE"
            'Case WM_NOTIFY
            '   Print "WM_NOTIFY"
            '   Dim FLY_pNotify As NMHDR Ptr = Cast(NMHDR Ptr, nlParam)
            '   If FLY_pNotify->CODE = UDN_DELTAPOS Then  Print "UDN_DELTAPOS"
            
      End Select
   ElseIf nk = 1 Then
      '控件内的EDIT控件
      Select Case wMsg
         Case WM_CHAR
            If Number Then
               ' 允许退格键、删除键、方向键
               If nwParam = VK_BACK Or nwParam = VK_LEFT Or nwParam = VK_RIGHT Or nwParam = 9 Then Return 0
               ' 允许小数点（但只能有一个）
               If nwParam = 46 Or nwParam = 45 Then ''.' -)
                  ' 获取当前文本
                  Dim tt As WString * 256
                  GetWindowTextW(vhWnd, @tt, 256)
                  If InStr(tt, WChr(nwParam)) Then
                     Beep
                     Return 1
                  End If
                  Return 0
               End If
               ' 允许数字0-9
               If nwParam >= 48 And nwParam <= 57 Then Return 0
               ' 其他字符不处理
               'MessageBox(hwnd, TEXT("请输入数字或小数点"), TEXT("输入错误"), MB_ICONWARNING);
               Beep
               Return 1
            End If
         Case WM_KEYDOWN
            If nwParam = 9 Then PostMessage(GetParent(vhWnd), WM_KEYDOWN, nwParam, nlParam)
         Case WM_SETFOCUS
            fp = vfb_Get_Control_Ptr(vhWnd)
            If fp Then
               TextBox.hWndForm = fp->hWndParent ' GetParent(vhWnd)
               Dim cwsText As StringW = TextBox.Text
               If cwsText = tipCH_E69687E69CAC_ Then
                  TextBox.Text      = ""
                  TextBox.ForeColor = ColorCH_E4B8BBE69687E69CAC_
                  TextBox.Refresh
               ElseIf TextBox.ForeColor = ColorCH_E68F90E7A4BA_ Then
                  TextBox.ForeColor = ColorCH_E4B8BBE69687E69CAC_
                  TextBox.Refresh
               End If
               This.Refresh
            End If
         Case WM_KILLFOCUS
            fp = vfb_Get_Control_Ptr(vhWnd)
            If fp Then
               TextBox.hWndForm = fp->hWndParent ' GetParent(vhWnd)
               Dim cwsText As StringW = TextBox.Text
               If cwsText = "" Then
                  TextBox.Text      = tipCH_E69687E69CAC_
                  TextBox.ForeColor = ColorCH_E68F90E7A4BA_
                  TextBox.Refresh
               End If
               This.Refresh
            End If
      End Select
   Else
      '
      Select Case wMsg
         Case WM_SETFOCUS ', WM_KILLFOCUS
            Dim nz As .hWnd = FindWindowEx(GetParent(vhWnd), 0, "Edit", null)
            .SetFocus nz
         Case 533 '用上下控件调节后，TextBox 无法收到修改消息，用这个模拟，鼠标按下上下控件后，放开，就有这个消息。
            PostMessage(GetParent(GetParent(vhWnd)), WM_COMMAND, MAKEWPARAM(TextBox.idc, EN_CHANGE), 0)
      End Select
   End If
   Function = 0
End Function
Sub Class_YFtext.TabPainting(vhWnd As .hWnd) ' 绘画
   Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(hWndControl)
   If fp = 0 Then
      Dim gg As yGDI = yGDI(vhWnd, &HFFFFFF, True) 'WM_PAINT事件里必须用这行初始化 yGDI
      Return
   End If
   
   Dim gg  As yGDI   = yGDI(vhWnd, ColorCH_E5BA95E889B2_, True) 'WM_PAINT事件里必须用这行初始化 yGDI
   Dim dpi As Single = gg.Dpi
   gg.dpi = 1
   Dim ww As Long  = gg.m_Width, hh As Long = gg.m_Height
   Dim aa As .hWnd = FindWindowEx(vhWnd, 0, "Edit", null)
   Dim As Long x = 3, y = 3, w = ww -6, h = hh - 6, k
   If FCH_E5A496E6A186_ = 0 Then
      x += dpi * LCH_E5B7A6E8BEB9E7A9BAE997B4_ -3
      w -= dpi * (RCH_E58FB3E8BEB9E7A9BAE997B4_ + LCH_E5B7A6E8BEB9E7A9BAE997B4_) -6
   End If
   gg.Brush ColorCH_E4B8BBE5BA95_
   If ColorCH_E784A6E782B9_ = -1 And ColorCH_E7BABFE6A186_ = -1 Then
      gg.Pen 0, 0
   ElseIf ColorCH_E784A6E782B9_ = -1 Then
      gg.Pen 1, ColorCH_E7BABFE6A186_
   Else
      If .GetFocus = aa Then
         gg.Pen 1, ColorCH_E784A6E782B9_
         k = 1
      Else
         gg.Pen 1, ColorCH_E7BABFE6A186_
      End If
   End If
   gg.DrawFrame x, y, w, h
   If k Then
      Dim As UByte r, g, b, r1 = GetRValue(ColorCH_E784A6E782B9_), g1 = GetGValue(ColorCH_E784A6E782B9_), b1 = GetBValue(ColorCH_E784A6E782B9_), r2 = GetRValue(ColorCH_E5BA95E889B2_), g2 = GetGValue(ColorCH_E5BA95E889B2_), b2 = GetBValue(ColorCH_E5BA95E889B2_)
      Dim a As Single
      gg.Brush
      For k = 1 To 2
         a = 1 - k * 0.35
         r = Int((r1 * a) + (r2 * (1 - a)))
         g = Int((g1 * a) + (g2 * (1 - a)))
         b = Int((b1 * a) + (b2 * (1 - a)))
         gg.Pen 1, BGR(r, g, b)
         gg.DrawFrame x - k, y - k, w + k * 2, h + k * 2
      Next
   End If
   Dim evv() As String, cc As Long
   vbSplit(fp->nFont, ",", evv())
   ReDim Preserve evv(5)
   If ValInt(evv(1)) = 0 Then evv(1) = "9"
   If Len(evv(0)) = 0    Then evv(0) = "SimSun" '宋体
   gg.Font(evv(0), DpiScaleI(ValInt(evv(1))), ValInt(evv(2)), ValInt(evv(3)), ValInt(evv(4)), ValInt(evv(5)))
   Dim bi       As Single = DpiScaleF(ValInt(evv(1)) / 9)
   Dim CH_E59BBEE6A087E5B0BAE5AFB8_ As Single = bi * 14
   
   If LCH_E5B7A6E8BEB9E7A9BAE997B4_ Then
      cc = IIf(ColorCH_E5B7A6E8BEB9_ = -1, IIf(ColorCH_E4B8BBE69687E69CAC_ = -1, 0, ColorCH_E4B8BBE69687E69CAC_), ColorCH_E5B7A6E8BEB9_)
      gg.SetColor cc
      x = IIf(FCH_E5A496E6A186_, DpiScaleI(3) + 3, 0)
      w = DpiScaleI(LCH_E5B7A6E8BEB9E7A9BAE997B4_)
      If Len(mLVico) > 0 And Len(LCH_E69687E69CAC_) > 0 Then '有文字有图标
         gg.GpDrawVectorIcon(x, (hh - CH_E59BBEE6A087E5B0BAE5AFB8_) / 2, CH_E59BBEE6A087E5B0BAE5AFB8_, CH_E59BBEE6A087E5B0BAE5AFB8_, mLVico)
         gg.DrawTextS x + CH_E59BBEE6A087E5B0BAE5AFB8_ + DpiScaleI(3), 3, w - CH_E59BBEE6A087E5B0BAE5AFB8_ - DpiScaleI(6), h, LCH_E69687E69CAC_, DT_VCENTER Or DT_SINGLELINE Or DT_NOPREFIX Or DT_WORD_ELLIPSIS
      ElseIf Len(mLVico) > 0 Then '只有图标
         gg.GpDrawVectorIcon(x + (w - CH_E59BBEE6A087E5B0BAE5AFB8_) / 2, (hh - CH_E59BBEE6A087E5B0BAE5AFB8_) / 2, CH_E59BBEE6A087E5B0BAE5AFB8_, CH_E59BBEE6A087E5B0BAE5AFB8_, mLVico)
      ElseIf Len(LCH_E69687E69CAC_) > 0 Then '只有文字
         gg.DrawTextS x, 3, w - DpiScaleI(3), h, LCH_E69687E69CAC_, DT_VCENTER Or DT_SINGLELINE Or DT_NOPREFIX Or DT_WORD_ELLIPSIS
      End If
   End If
   If RCH_E58FB3E8BEB9E7A9BAE997B4_ Then
      cc = IIf(ColorCH_E58FB3E6A087_ = -1, IIf(ColorCH_E4B8BBE69687E69CAC_ = -1, 0, ColorCH_E4B8BBE69687E69CAC_), ColorCH_E58FB3E6A087_)
      gg.SetColor cc
      w = DpiScaleI(RCH_E58FB3E8BEB9E7A9BAE997B4_)
      x = ww - w +1 -IIf(FCH_E5A496E6A186_, DpiScaleI(3)+3 , 0)
      If Len(mRVico) > 0 And Len(RCH_E69687E69CAC_) > 0 Then '有文字有图标
         gg.GpDrawVectorIcon(x, (hh - CH_E59BBEE6A087E5B0BAE5AFB8_) / 2, CH_E59BBEE6A087E5B0BAE5AFB8_, CH_E59BBEE6A087E5B0BAE5AFB8_, mRVico)
         gg.DrawTextS x + CH_E59BBEE6A087E5B0BAE5AFB8_ + DpiScaleI(3), 3, w - CH_E59BBEE6A087E5B0BAE5AFB8_ - DpiScaleI(6), h, RCH_E69687E69CAC_, DT_VCENTER Or DT_SINGLELINE Or DT_NOPREFIX Or DT_WORD_ELLIPSIS
      ElseIf Len(mRVico) > 0 Then '只有图标
         gg.GpDrawVectorIcon(x + (w - CH_E59BBEE6A087E5B0BAE5AFB8_) / 2, (hh - CH_E59BBEE6A087E5B0BAE5AFB8_) / 2, CH_E59BBEE6A087E5B0BAE5AFB8_, CH_E59BBEE6A087E5B0BAE5AFB8_, mRVico)
      ElseIf Len(RCH_E69687E69CAC_) > 0 Then '只有文字
         gg.DrawTextS x, 3, w - DpiScaleI(3), h, RCH_E69687E69CAC_, DT_VCENTER Or DT_SINGLELINE Or DT_NOPREFIX Or DT_WORD_ELLIPSIS
      End If
   End If
End Sub



Function Class_YFtext.GetAn(fp As FormControlsPro_TYPE Ptr, xPos As Long, yPos As Long) As Long
   '获取鼠标在什么按钮
   
   Function = 0 ' MAKELONG(xx, yy)
End Function

Property Class_YFtext.Text() As StringW
   If IsWindow(hWndControl) = 0 Then Return ""
   Dim nz   As .hWnd = FindWindowEx(hWndControl, 0, "Edit", null)
   Dim nLen As Long  = SendMessageW(nz, WM_GETTEXTLENGTH, 0, 0)
   If nLen = 0 Then Return ""
   Dim cwsText As StringW = WSPACE(nLen)
   SendMessageW(nz, WM_GETTEXT, nLen + 1, Cast(lParam, cwsText.WstrPtr))
   If cwsText = tipCH_E69687E69CAC_ Then cwsText = ""
   Return cwsText
End Property
Property Class_YFtext.Text(sText As WString)
   If IsWindow(hWndControl) = 0 Then Return
   Dim nz As .hWnd = FindWindowEx(hWndControl, 0, "Edit", null)
   TextBox.hWndForm = nz ' GetParent(hWndControl)
   SendMessageW(nz, WM_SETTEXT, 0, Cast(lParam, @sText))
   If sText = ""  Then
      TextBox.ForeColor = ColorCH_E68F90E7A4BA_  ' If TextBox.ForeColor = Color主文本 Then 
      TextBox.text = tipCH_E69687E69CAC_
   Else
      TextBox.ForeColor = ColorCH_E4B8BBE69687E69CAC_ 'If TextBox.ForeColor = Color提示 Then 
      TextBox.Refresh
   End If
End Property
Property Class_YFtext.TipText() As StringW
   Return tipCH_E69687E69CAC_
End Property
Property Class_YFtext.TipText(sText As WString)
   tipCH_E69687E69CAC_ = sText
   Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(hWndControl)
   If fp Then
      TextBox.hWndForm = fp->hWndParent  ' GetParent(hWndControl)
      Dim z As StringW = TextBox.text
      If z = "" Then
         TextBox.text = tipCH_E69687E69CAC_
         If TextBox.ForeColor = ColorCH_E4B8BBE69687E69CAC_ Then TextBox.ForeColor = ColorCH_E68F90E7A4BA_
      End If
      .SetFocus hWndControl
      This.Refresh
   End If
   
End Property
Property Class_YFtext.LeftText() As StringW
   Return LCH_E69687E69CAC_
End Property
Property Class_YFtext.LeftText(sText As WString)
   LCH_E69687E69CAC_ = sText
   This.Refresh
End Property
Property Class_YFtext.RightText() As StringW
   Return RCH_E69687E69CAC_
End Property
Property Class_YFtext.RightText(sText As WString)
   RCH_E69687E69CAC_ = sText
   This.Refresh
End Property
Property Class_YFtext.Frame() As Boolean
   Return FCH_E5A496E6A186_
End Property
Property Class_YFtext.Frame(nValue As Boolean)
   FCH_E5A496E6A186_ = nValue
   This.Refresh
End Property
Property Class_YFtext.UpDown() As Boolean
   Return UpCH_E4B88AE4B88B_
End Property
Property Class_YFtext.UpDown(nValue As Boolean)
   UpCH_E4B88AE4B88B_ = nValue
   If IsWindow(hWndControl) Then
      Dim As Long w, h
      FF_Control_GetClient hWndControl, w, h
      PostMessage(hWndControl, WM_SIZE, SIZE_MAXSHOW, MAKELPARAM(w, h))
      If nValue then
         Dim bb As .hWnd = FindWindowEx(hWndControl, 0, "msctls_updown32", null)
         ShowWindow bb, SW_SHOWNA
      End If
      This.Refresh
   End If
End Property
Property Class_YFtext.UpMax() As Long '
   If IsWindow(hWndControl) = 0 Then Return 0
   Dim nz As .hWnd = FindWindowEx(hWndControl, 0, "msctls_updown32", null)
   Dim As Long pLow, pHigh
   SendMessage(nz, UDM_GETRANGE32, Cast(wParam, @pLow), Cast(lParam, @pHigh))
   Return pHigh
End Property
Property Class_YFtext.UpMax(bValue As Long)
   If IsWindow(hWndControl) = 0 Then Return
   Dim nz As .hWnd = FindWindowEx(hWndControl, 0, "msctls_updown32", null)
   Dim As Long pLow, pHigh
   SendMessage(nz, UDM_GETRANGE32, Cast(wParam, @pLow), Cast(lParam, @pHigh))
   SendMessage nz, UDM_SETRANGE32, pLow, bValue
End Property
Property Class_YFtext.UpMin() As Long '
   If IsWindow(hWndControl) = 0 Then Return 0
   Dim nz As .hWnd = FindWindowEx(hWndControl, 0, "msctls_updown32", null)
   Dim As Long pLow, pHigh
   SendMessage(nz, UDM_GETRANGE32, Cast(wParam, @pLow), Cast(lParam, @pHigh))
   Return pLow
End Property
Property Class_YFtext.UpMin(bValue As Long)
   If IsWindow(hWndControl) = 0 Then Return
   Dim nz As .hWnd = FindWindowEx(hWndControl, 0, "msctls_updown32", null)
   Dim As Long pLow, pHigh
   SendMessage(nz, UDM_GETRANGE32, Cast(wParam, @pLow), Cast(lParam, @pHigh))
   SendMessage nz, UDM_SETRANGE32, bValue, pHigh
End Property
Property Class_YFtext.UpValue() As Long '返回/设置当前值
   If IsWindow(hWndControl) = 0 Then Return 0
   Dim nz As .hWnd = FindWindowEx(hWndControl, 0, "msctls_updown32", null)
   Return SendMessage(nz, UDM_GETPOS32, 0, 0)
End Property
Property Class_YFtext.UpValue(ByVal bValue As Long)
   If IsWindow(hWndControl) = 0 Then Return
   Dim nz As .hWnd = FindWindowEx(hWndControl, 0, "msctls_updown32", null)
   SendMessage(nz, UDM_SETPOS32, 0, bValue)
End Property
Property Class_YFtext.LSpace() As Long
   Return LCH_E5B7A6E8BEB9E7A9BAE997B4_
End Property
Property Class_YFtext.LSpace(nValue As Long)
   LCH_E5B7A6E8BEB9E7A9BAE997B4_ = nValue
   If IsWindow(hWndControl) Then
      Dim As Long w, h
      FF_Control_GetClient hWndControl, w, h
      PostMessage(hWndControl, WM_SIZE, SIZE_MAXSHOW, MAKELPARAM(w, h))
      This.Refresh
   End If
End Property
Property Class_YFtext.RSpace() As Long
   Return RCH_E58FB3E8BEB9E7A9BAE997B4_
End Property
Property Class_YFtext.RSpace(nValue As Long)
   RCH_E58FB3E8BEB9E7A9BAE997B4_ = nValue
   If IsWindow(hWndControl) Then
      Dim As Long w, h
      FF_Control_GetClient hWndControl, w, h
      PostMessage(hWndControl, WM_SIZE, SIZE_MAXSHOW, MAKELPARAM(w, h))
      This.Refresh
   End If
End Property
Property Class_YFtext.ForeColor() As Long
   Return ColorCH_E4B8BBE69687E69CAC_
End Property
Property Class_YFtext.ForeColor(nValue As Long)
   This.ZColor= nValue
End Property

Property Class_YFtext.ZColor() As Long
   Return ColorCH_E4B8BBE69687E69CAC_
End Property
Property Class_YFtext.ZColor(nValue As Long)
   ColorCH_E4B8BBE69687E69CAC_ = nValue
   If IsWindow(hWndControl) Then
      Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(hWndControl)
      If fp Then
         TextBox.hWndForm =fp->hWndParent ' GetParent(hWndControl)
         If TextBox.Text <> tipCH_E69687E69CAC_ Then
            TextBox.ForeColor = ColorCH_E4B8BBE69687E69CAC_
            TextBox.Refresh
         End If
      End If
   End If
End Property
Property Class_YFtext.TColor() As Long
   Return ColorCH_E68F90E7A4BA_
End Property
Property Class_YFtext.TColor(nValue As Long)
   ColorCH_E68F90E7A4BA_ = nValue
   If IsWindow(hWndControl) Then
      Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(hWndControl)
      If fp Then
         TextBox.hWndForm = fp->hWndParent ' GetParent(hWndControl)
         If TextBox.Text = tipCH_E69687E69CAC_ Then
            TextBox.ForeColor = ColorCH_E68F90E7A4BA_
            TextBox.Refresh
         End If
      End If
   End If
End Property
Property Class_YFtext.LColor() As Long
   Return ColorCH_E5B7A6E8BEB9_
End Property
Property Class_YFtext.LColor(nValue As Long)
   ColorCH_E5B7A6E8BEB9_ = nValue
   If IsWindow(hWndControl) Then This.Refresh
End Property
Property Class_YFtext.RColor() As Long
   Return ColorCH_E58FB3E6A087_
End Property
Property Class_YFtext.RColor(nValue As Long)
   ColorCH_E58FB3E6A087_ = nValue
   If IsWindow(hWndControl) Then This.Refresh
End Property
Property Class_YFtext.DColor() As Long
   Return ColorCH_E5BA95E889B2_
End Property
Property Class_YFtext.DColor(nValue As Long)
   ColorCH_E5BA95E889B2_ = nValue
   If IsWindow(hWndControl) Then This.Refresh
End Property
Property Class_YFtext.BackColor() As Long
   Return ColorCH_E4B8BBE5BA95_
End Property
Property Class_YFtext.BackColor(nValue As Long)
   This.ZDColor = nValue
End Property
Property Class_YFtext.ZDColor() As Long
   Return ColorCH_E4B8BBE5BA95_
End Property
Property Class_YFtext.ZDColor(nValue As Long)
   ColorCH_E4B8BBE5BA95_ = nValue
   If IsWindow(hWndControl) Then
      Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(hWndControl)
      If fp Then
         TextBox.hWndForm =fp->hWndParent ' GetParent(hWndControl)
         'If TextBox.Text = tip文本 Then
            TextBox.BackColor = ColorCH_E4B8BBE5BA95_
            TextBox.Refresh
         'End If
      End If
   End If
End Property
Property Class_YFtext.kColor() As Long
   Return ColorCH_E7BABFE6A186_
End Property
Property Class_YFtext.kColor(nValue As Long)
   ColorCH_E7BABFE6A186_ = nValue
   If IsWindow(hWndControl) Then This.Refresh
End Property
Property Class_YFtext.jColor() As Long
   Return ColorCH_E784A6E782B9_
End Property
Property Class_YFtext.jColor(nValue As Long)
   ColorCH_E784A6E782B9_ = nValue
   If IsWindow(hWndControl) Then This.Refresh
End Property


Property Class_YFtext.MaxLength() As Long '返回/设置当前的文本长度限制，以字符为单位。
   If IsWindow(hWndControl) = 0 Then Return 0
   Dim nz As .hWnd = FindWindowEx(hWndControl, 0, "Edit", null)
   Return SendMessageW(nz, EM_GETLIMITTEXT, 0, 0)
End Property
Property Class_YFtext.MaxLength(MaxCharacters As Long)
   If IsWindow(hWndControl) = 0 Then Return
   Dim nz As .hWnd = FindWindowEx(hWndControl, 0, "Edit", null)
   SendMessageW nz, EM_SETLIMITTEXT, MaxCharacters, 0
End Property
Property Class_YFtext.PasswordChar() As String '设置或删除编辑控件的密码字符。
   
   Return PCH_E5AF86E7A081_
End Property
Property Class_YFtext.PasswordChar(nPassword As String)
   If IsWindow(hWndControl) Then
      Dim aa As Long
      If Len(nPassword) = 0 Then aa = 0 Else aa = Asc(nPassword)
      Dim nz As .hWnd = FindWindowEx(hWndControl, 0, "Edit", null)
      SendMessageW(nz, EM_SETPASSWORDCHAR, aa, 0)
      PCH_E5AF86E7A081_ = nPassword
   End If
End Property
Sub Class_YFtext.SelClear() '清除（删除）当前所选内容。
   If IsWindow(hWndControl) = 0 Then Return
   Dim nz As .hWnd = FindWindowEx(hWndControl, 0, "Edit", null)
   SendMessageW nz, WM_CLEAR, 0, 0
End Sub
Sub Class_YFtext.SelCopy() ' 复制当前所选内容，并放置在剪贴板。
   If IsWindow(hWndControl) = 0 Then Return
   Dim nz As .hWnd = FindWindowEx(hWndControl, 0, "Edit", null)
   SendMessageW nz, WM_COPY, 0, 0
End Sub
Sub Class_YFtext.SelCut() ' 剪切当前所选内容，并放置在剪贴板。
   If IsWindow(hWndControl) = 0 Then Return
   Dim nz As .hWnd = FindWindowEx(hWndControl, 0, "Edit", null)
   SendMessageW nz, WM_CUT, 0, 0
End Sub
Sub Class_YFtext.Paste() ' 粘贴剪贴板中的到当前位置，有选择将替换选择。
   If IsWindow(hWndControl) = 0 Then Return
   Dim nz As .hWnd = FindWindowEx(hWndControl, 0, "Edit", null)
   SendMessageW nz, WM_PASTE, 0, 0
End Sub
Sub Class_YFtext.ReplaceText(TheText As WString) ' 当前所选内容替换成指定的文本。
   If IsWindow(hWndControl) = 0 Then Return
   Dim nz As .hWnd = FindWindowEx(hWndControl, 0, "Edit", null)
   SendMessageW nz, EM_REPLACESEL, True, Cast(lParam, @TheText)
End Sub
Property Class_YFtext.Modify() As Boolean '返回/设置文本框已被修改标志。{=.True.False}
   If IsWindow(hWndControl) = 0 Then Return 0
   Dim nz As .hWnd = FindWindowEx(hWndControl, 0, "Edit", null)
   Property = SendMessageW(nz, EM_GETMODIFY, 0, 0)
End Property
Property Class_YFtext.Modify(nFlagValue As Boolean)
   If IsWindow(hWndControl) = 0 Then Return
   Dim nz As .hWnd = FindWindowEx(hWndControl, 0, "Edit", null)
   SendMessageW(nz, EM_SETMODIFY, nFlagValue, 0)
End Property
Property Class_YFtext.SelStart() As Long '检索当前所选内容在文本框中的起始字符位置。
   Dim nStartPos As Long, nEndPos As Long
   If IsWindow(hWndControl) = 0 Then Return 0
   Dim nz As .hWnd = FindWindowEx(hWndControl, 0, "Edit", null)
   SendMessageW(nz, EM_GETSEL, Cast(wParam, @nStartPos), Cast(lParam, @nEndPos))
   Property = nStartPos
End Property
Property Class_YFtext.SelStart(Value As Long)
   This.SetSel Value, This.SelEnd
End Property
Property Class_YFtext.SelEnd() As Long '检索文本框中当前所选内容的结束字符位置。
   Dim nStartPos As Long, nEndPos As Long
   If IsWindow(hWndControl) = 0 Then Return 0
   Dim nz As .hWnd = FindWindowEx(hWndControl, 0, "Edit", null)
   SendMessageW(nz, EM_GETSEL, Cast(wParam, @nStartPos), Cast(lParam, @nEndPos))
   Property = nEndPos
End Property
Property Class_YFtext.SelEnd(Value As Long)
   This.SetSel This.SelStart, Value
End Property
Function Class_YFtext.SetSel(nStartPos As Long, nEndPos As Long) As Long ' 设置选择某个范围的字符。
   If IsWindow(hWndControl) = 0 Then Return 0
   Dim nz As .hWnd = FindWindowEx(hWndControl, 0, "Edit", null)
   Function = SendMessageW(nz, EM_SETSEL, nStartPos, nEndPos)
End Function
Function Class_YFtext.TextLength() As Long '返回文本的长度
   If IsWindow(hWndControl) = 0 Then Return 0
   Dim nz As .hWnd = FindWindowEx(hWndControl, 0, "Edit", null)
   Function = GetWindowTextLength(nz)
End Function
Property Class_YFtext.Locked() As Boolean
   If IsWindow(hWndControl) = 0 Then Return 0
   Dim nz As .hWnd = FindWindowEx(hWndControl, 0, "Edit", null)
   Return(GetWindowLongPtrW(nz, GWL_STYLE) And ES_READONLY) <> 0
End Property
Property Class_YFtext.Locked(nValue As Boolean)
   If IsWindow(hWndControl) = 0 Then Return
   Dim nz As .hWnd = FindWindowEx(hWndControl, 0, "Edit", null)
   SendMessageW(nz, EM_SETREADONLY, nValue, 0)
End Property

Property Class_YFtext.LvIco() As String '返回属性
   Property = mLVico
End Property
Property Class_YFtext.LvIco(vIco As String) '给属性赋值
   mLVico = Vico
   This.Refresh
End Property
Property Class_YFtext.RvIco() As String '返回属性
   Property = mRVico
End Property
Property Class_YFtext.RvIco(vIco As String) '给属性赋值
   mRVico = Vico
   This.Refresh
End Property


