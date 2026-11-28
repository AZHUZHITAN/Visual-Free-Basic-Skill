'控件类
W9RegisterClass("YFflow")
#include Once "YFscroll\ClsYFscroll_e.inc"

Type YFflowData '数据
   CH_E69687E5AD97_     As StringW 'W文本数据 ，最多2行字
   CH_E794A8E688B7E695B0E68DAE_ As Integer '用户附加数据
   CH_E69687E5AD97E9A29CE889B2_ As Long = -1 'GDI色 文字显示的颜色，-1时显示控件前景色  ,当前行的整行 颜色
   CH_E8838CE699AFE9A29CE889B2_ As Long = -1 'GDI色 背景色，-1时默认背景色 ,当前行的整行 颜色
   CH_E6A0B7E5BC8F_     As Long ' 样式 0=无(不显示) 1=矩形 2=菱形 3=圆形 4=圆角矩形
   CH_E59091E58FB3E7AEADE5A4B4_ As Long '向右边画箭头，数字几就表示右边有几个，平行1个，超过1依次画下面
   CH_E59091E4B88BE7AEADE5A4B4_ As Long '向下画箭头,最多一个
   CH_E8BF94E59B9EE7AEADE5A4B4_ As Long '返回箭头,负数从左边向上面返回，1表示返回上1层，2返回上2层 ,正数从右边向下面画
   
End Type
Type Class_YFflow Extends Class_Control
   Private : '私有区
   kMouse      As Long    '鼠标在那个按钮上，0表示不在按钮上，xy
   kPress      As Long    '鼠标是不是按下
   dragY       As Long    '拖动时的鼠标位置
   dragY2      As Long    '拖动时的鼠标位置
   dragX       As Long    '拖动时的鼠标位置
   dragX2      As Long    '拖动时的鼠标位置
   mItemWidth  As Long    '行高
   mItemHeight As Long    '行高
   mMoveColor  As Long    '鼠标在项目上移动时的底色
   mSelFore    As Long    '选择项目的文字色
   mSelBack    As Long    '选择项目的背景色
   mFocusLine  As Long    '是否显示焦点线
   Mutex       As Any Ptr '用于同步线程执行的互斥体，避免多线程操作控件时发生数据破坏。
   Declare Function GetAn(fp As FormControlsPro_TYPE Ptr, xPos As Long, yPos As Long) As Long '根据鼠标位置，返回按钮，0表示不在按钮上，1开始在按钮上。包含 XY
   Declare Sub TabPainting(vhWnd As .hWnd) ' 绘画（控件自用）
   Public : '公共区
   Declare Constructor
   Declare Destructor
   Declare Property Caption() As StringW '返回/设置控件中的文本
   Declare Property Caption(sText As Wstring)
   Declare Function Item(xIndex As Long, yIndex As Long) As YFflowData '返回项目,下标为0，开始位置为：x=0 y=0
   Declare Sub Item(xIndex As Long, yIndex As Long, CH_E696B0E9A1B9E79BAE_ As YFflowData) '设置项目,下标为0，开始位置为：x=0 y=0
   Declare Sub Item(xIndex As Long, yIndex As Long, CH_E69687E5AD97_ As Wstring, CH_E6A0B7E5BC8F_ As Long, CH_E69687E5AD97E9A29CE889B2_ As Long = -1, CH_E8838CE699AFE9A29CE889B2_ As Long = -1, CH_E59091E58FB3E7AEADE5A4B4_ As Long = 0, CH_E59091E4B88BE7AEADE5A4B4_ As Long = 0, CH_E8BF94E59B9EE7AEADE5A4B4_ As Long = 0,CH_E794A8E688B7E695B0E68DAE_ As Integer =0 ) '设置项目,下标为0，开始位置为：x=0 y=0
   Declare Sub ItemCH_E5889BE5BBBA_(xCH_E59091E680BBE695B0_ As Long, yCH_E59091E680BBE695B0_ As Long) '创建项目，二维数据表(若存在旧数据，将会被清除)，然后用 YFflow.Item(x,y,nn) 设置数据
   Declare Property ItemWidth() As Long '返回/设置每行的高度，100%DPI时的像素单位，自动感知DPI缩放，数值为100%DPI。
   Declare Property ItemWidth(nValue As Long)
   Declare Property ItemHeight() As Long '返回/设置每行的高度，100%DPI时的像素单位，自动感知DPI缩放，数值为100%DPI。
   Declare Property ItemHeight(nValue As Long)
   Declare Property SelectItem() As Long '返回选择 为：x=LoWord(SelectItem)-1,y=HiWord(SelectItem)-1
   Declare Property SelectItem(bValue As Long) '设置选择 为： MAKELPARAM(xIndex+1, yIndex+1)
   
   Declare Property MoveColor() As Long '鼠标在项目上移动时的底色 当为 -1 时不显示
   Declare Property MoveColor(bValue As Long) '
   Declare Property ForeColor() As Long '返回/设置前景色：设置用：BGR(r, g, b)
   Declare Property ForeColor(nColor As Long)
   Declare Property BackColor() As Long '返回/设置背景色：设置用：BGR(r, g, b)
   Declare Property BackColor(nColor As Long)
   Declare Property SelFore() As Long '返回/设置选择项目的文字色：设置用：BGR(r, g, b)  当为 -1 时不显示
   Declare Property SelFore(nColor As Long) '
   Declare Property SelBack() As Long '返回/设置选择项目的背景色：设置用：BGR(r, g, b)  当为 -1 时不显示
   Declare Property SelBack(nColor As Long) '
   Declare Property ScrollFore() As Long '返回/设置滚动条的前景颜色：设置用：BGR(r, g, b)
   Declare Property ScrollFore(nColor As Long) '
   Declare Property ScrollBack() As Long '返回/设置滚动条的背景色：设置用：BGR(r, g, b)
   Declare Property ScrollBack(nColor As Long) '
   Declare Property ScrollMove() As Long '返回/设置鼠标在滚动条上显示的颜色：设置用：BGR(r, g, b)
   Declare Property ScrollMove(nColor As Long) '
   RlWidth As Single '右边指示线的颜色
   RlArrow As Single '右边指示线终点箭头大小
   RlColor As Long   '右边指示线的颜色
   DlWidth As Single '下边指示线的粗细
   DlArrow As Single '下边指示线终点箭头大小
   DlColor As long   '下边指示线的颜色
   AlWidth As Single '返回指示线的粗细
   AlArrow As Single '返回指示线终点箭头大小
   AlColor As long   '返回指示线的颜色
   '{代码不提示}
   Declare Function MsgProcedure(vhWnd As .hWnd, wMsg As UInteger, nwParam As wParam, nlParam As lParam) As LResult '消息处理（控件自用）
   Vscroll As Class_YFscroll '垂直滚动条控件
   Hscroll As Class_YFscroll '水平滚动条控件
   Declare Sub SetEventProc(Index As Long, pProc As Any Ptr) '设置直接调用事件，不走消息，速度和效率快
   Declare Sub UnLoadControl() ' 当窗口被销毁时，最后需要清理的工作，由控件内部调用。
End Type
Constructor Class_YFflow()
   Mutex = MutexCreate()
End Constructor
Destructor Class_YFflow()
   MutexDestroy Mutex
End Destructor
Sub Class_YFflow.UnLoadControl() ' 当窗口被销毁时，最后需要清理的工作，由控件内部调用。
   Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(hWndControl)
   If fp Then
      MutexLock Mutex
      Dim nList As YFflowData Ptr = Cast(Any Ptr, fp->CtlData(0)) '根
      Dim xU    As Long           = fp->CtlData(2) 'x向总数
      Dim yU    As Long           = fp->CtlData(3) 'y向总数
      If nList <> 0 And xU > 0 And yU > 0 Then Delete[] nList '清理内存
      fp->CtlData(1) = 10 '缩放比例 ,除以 10 为倍数，
      fp->CtlData(2) = 0
      fp->CtlData(3) = 0
      fp->CtlData(4) = 0 '当前选择的列表,MAKELONG(x+1, y+1)
      MutexUnlock Mutex
   End If
End Sub

Function Class_YFflow.MsgProcedure(vhWnd As .hWnd, wMsg As UInteger, nwParam As wParam, nlParam As lParam) As LResult
   Dim fp As FormControlsPro_TYPE Ptr
   Select Case wMsg
      Case WM_PAINT
         This.TabPainting(vhWnd)
         'Return True
      Case WM_TIMER
         Select Case nwParam
            Case 101 '延迟处理
               'KillTimer(vhWnd, 101)
               'Dim rc    As Rect
               'GetClientRect(vhWnd, @rc)
               'Dim As Long ww = (rc.Right - rc.Left), hh = (rc.Bottom - rc.Top)
               'This.Hscroll.hWndForm = vhWnd
               'This.Vscroll.hWndForm = vhWnd
               'If This.Vscroll.Visible Then
               '   This.Hscroll.Move 1, hh - DpiScaleI(10) -1, ww - DpiScaleI(10) -2, DpiScaleI(10)
               'Else
               '   This.Hscroll.Move 1, hh - DpiScaleI(10) -1, ww -2, DpiScaleI(10)
               'End If
               '
               'This.Refresh
         End Select
      Case WM_COMMAND
         
      Case WM_SIZE
         
         KillTimer(vhWnd, 101)
         Dim ww As Long = LoWord(nlParam), hh As Long = HiWord(nlParam)
         This.Vscroll.hWndForm = vhWnd
         This.Vscroll.Move ww - DpiScaleI(10), 0, DpiScaleI(10), hh
         This.Hscroll.hWndForm = vhWnd
         If This.Vscroll.Visible Then
            This.Hscroll.Move 0, hh - DpiScaleI(10), ww - DpiScaleI(10), DpiScaleI(10)
         Else
            This.Hscroll.Move 0, hh - DpiScaleI(10), ww, DpiScaleI(10)
         End If
         
      Case WM_USER + 301 '滚动条值改变
         This.Refresh
      Case WM_MOUSEWHEEL
         KillTimer(vhWnd, 101)
         Dim WheelDelta As Long = GET_WHEEL_DELTA_WPARAM(nwParam), MouseFlags As Long = GET_KEYSTATE_WPARAM(nwParam), xPos As Long = GET_X_LPARAM(nlParam), yPos As Long = GET_Y_LPARAM(nlParam)
         'WheelDelta 为旋转的距离，以倍数或分度表示，通常为120（具体看WIN系统设置），正值 120 表示向前旋转，负值 -120 表示向后旋转
         fp = vfb_Get_Control_Ptr(vhWnd)
         If fp Then
            MutexLock Mutex
            If fp->CtlData(1) = 0 Then fp->CtlData(1) = 10
            fp->CtlData(1) += WheelDelta / 120
            If fp->CtlData(1) < 1   Then fp->CtlData(1) = 1
            If fp->CtlData(1) > 100 Then fp->CtlData(1) = 100
            MutexUnlock Mutex
            This.Refresh
         End If
      Case WM_SETFOCUS, WM_KILLFOCUS
         
      Case WM_MOUSEMOVE
         '移出控件侦察
         Dim entTrack As tagTRACKMOUSEEVENT
         entTrack.cbSize      = SizeOf(tagTRACKMOUSEEVENT)
         entTrack.dwFlags     = TME_LEAVE
         entTrack.hwndTrack   = vhWnd
         entTrack.dwHoverTime = HOVER_DEFAULT
         TrackMouseEvent @entTrack
         '处理移动
         fp = vfb_Get_Control_Ptr(vhWnd)
         If fp = 0 Then Return 0
         Dim As Long xPos = GET_X_LPARAM(nlParam), yPos = GET_Y_LPARAM(nlParam), MouseFlags = nwParam
         This.Vscroll.hWndForm = vhWnd
         Dim aa As Long = GetAn(fp, xPos, yPos)
         Dim bb As Long = MouseFlags = 1
         If bb Then
            If dragY2 Or dragX2 Then
               This.Vscroll.hWndForm = vhWnd
               If This.Vscroll.Visible = True Then
                  Dim v As Long = This.Vscroll.Value
                  v += dragY - yPos
                  This.Vscroll.Value = v
                  dragY = yPos
                  If Abs(dragY2 - dragY) > DpiScaleI(10) Or dragY2 = -9999 Then
                     '当拖动时，不应该显示鼠标在项目上移动的色彩
                     '但经常有人点击项目会打滑造成假拖动，因此设定 DpiScaleI(10) 的范围为不拖动
                     aa     = 0
                     dragY2 = -9999
                  End If
               End If
               This.Hscroll.hWndForm = vhWnd
               If This.Hscroll.Visible = True Then
                  Dim v As Long = This.Hscroll.Value
                  v += dragX - xPos
                  This.hscroll.Value = v
                  dragX = xPos
                  If Abs(dragX2 - dragY) > DpiScaleI(10) Or dragX2 = -9999 Then
                     '当拖动时，不应该显示鼠标在项目上移动的色彩
                     '但经常有人点击项目会打滑造成假拖动，因此设定 DpiScaleI(10) 的范围为不拖动
                     aa     = 0
                     dragX2 = -9999
                  End If
               End If
               This.Refresh
            End If
         End If
         
         If aa <> kMouse Or kPress <> bb Then
            kMouse = aa
            kPress = bb
            This.Refresh
         End If
         
      Case WM_MOUSELEAVE '处理移出
         kMouse = 0
         kPress = 0
         dragY2 = 0
         dragX2 = 0
         This.Refresh
      Case WM_LBUTTONDOWN, WM_LBUTTONDBLCLK
         
         fp = vfb_Get_Control_Ptr(vhWnd)
         If fp = 0 Then Return 0
         Dim As Long xPos = GET_X_LPARAM(nlParam), yPos = GET_Y_LPARAM(nlParam), MouseFlags = nwParam
         ReleaseCapture '取消鼠标绑定控件
         SetCapture vhWnd '绑定鼠标控件，让鼠标按下拖动到控件外面也能有鼠标移动消息
         dragY  = yPos
         dragY2 = yPos
         dragX  = xPos
         dragX2 = xPos
         Dim aa As Long = GetAn(fp, xPos, yPos)
         Dim bb As Long = True
         KillTimer(vhWnd, 101)
         If aa <> kMouse Or kPress <> bb Then
            If SendMessage(vhWnd, WM_USER + 101, fp->CtlData(4), aa) = 0 Then '即将切换标签事件，返回非零不允许切换
               fp->CtlData(4) = aa
               SendMessage(hWndControl, WM_USER + 102, 0, aa) '切换标签后事件
            End If
            kMouse = aa
            kPress = bb
            This.Refresh
         End If
      Case WM_LBUTTONUP
         ReleaseCapture '取消鼠标绑定控件
         fp = vfb_Get_Control_Ptr(vhWnd)
         If fp = 0 Then Return 0
         Dim As Long xPos = GET_X_LPARAM(nlParam), yPos = GET_Y_LPARAM(nlParam), MouseFlags = nwParam
         dragY2 = 0
         dragY  = 0
         dragX2 = 0
         dragX  = 0
         This.Vscroll.hWndForm = vhWnd
         Dim aa As Long = GetAn(fp, xPos, yPos)
         Dim bb As Long
         If aa <> kMouse Or kPress <> bb Then
            kMouse = aa
            kPress = bb
            This.Refresh
         End If
      Case WM_ERASEBKGND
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
         
         
   End Select
   Function = 0
End Function
Sub Class_YFflow.TabPainting(vhWnd As .hWnd) ' 绘画
   Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(hWndControl)
   If fp = 0 Then
      Dim gg As yGDI = yGDI(vhWnd, &HFFFFFF, True) 'WM_PAINT事件里必须用这行初始化 yGDI
      Return
   End If
   MutexLock Mutex
   Dim BColor   As Long           = GetCodeColorGDI(fp->BackColor, BGR(255, 255, 255)) '背景色
   Dim fColor   As Long           = GetCodeColorGDI(fp->ForeColor, BGR(0, 0, 0))       '前景色
   Dim nList    As YFflowData Ptr = Cast(Any Ptr, fp->CtlData(0)) '  '列表数据组指针
   Dim xU       As Long           = fp->CtlData(2) 'x向总数
   Dim yU       As Long           = fp->CtlData(3) 'y向总数
   Dim CH_E7BCA9E694BEE6AF94E4BE8B_ As Single         = fp->CtlData(1) / 10
   If CH_E7BCA9E694BEE6AF94E4BE8B_ = 0 Then CH_E7BCA9E694BEE6AF94E4BE8B_ = 1
   Dim sel As Long = fp->CtlData(4) '当前选择的列表,MAKELONG(x+1, y+1)
   
   Dim As Long i, x, y, w, h, ww, hh, xi, yi, tx, ty, ti, maxW, maxH
   This.Vscroll.hWndForm = vhWnd
   y = - This.Vscroll.Value + 10
   This.Hscroll.hWndForm = vhWnd
   x = - This.Hscroll.Value + 25
   Dim ca As Cairo = cairo(vhWnd, 1)
   ww = DpiUnScaleI(ca.xsWinW)
   hh = DpiUnScaleI(ca.xsWinH)
   w  = mItemWidth
   h  = mItemHeight
   ca.htCH_E6B885E7A9BAE794BBE69DBF_ BColor
   ca.zbCH_E7BCA9E694BE_(CH_E7BCA9E694BEE6AF94E4BE8B_, CH_E7BCA9E694BEE6AF94E4BE8B_)
   '字体
   Dim pvv(5) As String, ff As Long, zz As String = fp->nFont '格式为：字体,字号,加粗,斜体,下划线,删除线
   For i As Long = 0 To 5
      ff = InStr(zz, ",")
      If ff = 0 Then
         pvv(i) = Trim(zz)
         exit for
      end if
      pvv(i) = Trim(.Left(zz, ff -1))
      zz     = Mid(zz, ff + 1)
   next
   If ValInt(pvv(1)) = 0 Then pvv(1) = "9"
   If Len(pvv(0)) = 0    Then pvv(0) = "SimSun" '宋体
   ca.wzCH_E69687E5AD97E6A0B7E5BC8F_(pvv(0), IIf(Val(pvv(3)), CAIRO_FONT_SLANT_ITALIC, CAIRO_FONT_SLANT_NORMAL), IIf(Val(pvv(2)), CAIRO_FONT_WEIGHT_BOLD, CAIRO_FONT_WEIGHT_NORMAL))
   ca.wzCH_E69687E5AD97E5B0BAE5AFB8_(Val(pvv(1)))
   Dim As Long bc = ColorGdiToGDIplue(BColor), fc = ColorGdiToGDIplue(fColor), tbc, tfc
   If Len(fp->nText) Then
      ca.htCH_E7BB98E69687E5AD97_(x -10, y, fp->nText, Val(pvv(1)), fc)
      y += 30
   End If
   
   If nList <> 0 And xU > 0 And yU > 0 Then
      For yi = 0 To yU -1
         For xi = 0 To xU -1
            i  = yi *xU + xi
            tx = xi * w * 1.5 + x
            ty = yi * h * 1.5 + y
            
            If nList[i].CH_E6A0B7E5BC8F_ Then
               If maxW < xi Then maxW = xi
               If maxH < yi Then maxH = yi
               If MAKELONG(xi + 1, yi + 1) = sel Then
                  tbc = ColorGdiToGDIplue(mSelBack)
                  tfc = ColorGdiToGDIplue(mSelFore)
               ElseIf MAKELONG(xi + 1, yi + 1) = kMouse Then
                  tbc = ColorGdiToGDIplue(mMoveColor)
                  tfc = fc
                  
               Else
                  tbc = bc
                  tfc = fc
               End If
               Select Case nList[i].CH_E6A0B7E5BC8F_
                  Case 1
                     ca.htCH_E7BB98E79FA9E5BDA2_(tx, ty, w, h, tbc, tfc, 1)
                  Case 2
                     ca.htCH_E7BB98E88FB1E5BDA2_(tx, ty, w, h, tbc, tfc, 1)
                  Case 3
                     ca.htCH_E7BB98E6A4ADE59C86_(tx + w / 2, ty + h / 2, w / 2, h / 2, tbc, tfc, 1)
                  Case 4
                     ca.htCH_E7BB98E79FA9E5BDA2E59C86E8A792_(tx, ty, w, h, h * 0.4, h * 0.4, h * 0.4, h * 0.4, tbc, tfc, 1)
               End Select
               ca.htCH_E7BB98E69687E5AD97E99990E588B6_(tx, ty, w, h, nList[i].CH_E69687E5AD97_, Val(pvv(1)), 1, 1, tfc)
            End If
            If nList[i].CH_E59091E58FB3E7AEADE5A4B4_ Then
               For ti = 0 To nList[i].CH_E59091E58FB3E7AEADE5A4B4_ -1
                  'ca.ht绘直线终点箭头(tx + w, ty + h / 2, tx + mItemWidth * 1.5, ty + h / 2 + ti *h * 1.5, RlArrow, RlWidth, RlColor)
                  ca.ljCH_E8AEBEE7BDAEE7BB9DE5AFB9E59D90E6A087_(tx + w, ty + h / 2)
                  ca.ljCH_E79BB4E7BABFE588B0E79BB8E5AFB9E59D90E6A087_(w * 0.2, 0)
                  ca.ljCH_E79BB4E7BABFE588B0E79BB8E5AFB9E59D90E6A087_(0, ti *h * 1.5)
                  ca.ljCH_E79BB4E7BABFE588B0E79BB8E5AFB9E59D90E6A087_(w * 0.2, 0)
                  ca.scCH_E58D95E889B2_RGBA(rlColor)
                  ca.xkCH_E7BABFE6A186E7B297E7BB86_ = rlWidth
                  ca.xkCH_E68A98E7BABFE5BDA2E78AB6_ = CAIRO_LINE_JOIN_ROUND
                  ca.mhCH_E68F8FE7BABF_ True
                  ca.htCH_E7BB98E79BB4E7BABFE7BB88E782B9E7AEADE5A4B4_(tx + w * 1.22, ty + h * 0.5 + ti *h * 1.5, tx + mItemWidth * 1.5, ty + h * 0.5 + ti *h * 1.5, RlArrow, rlWidth, rlColor)
               Next
            End If
            If nList[i].CH_E59091E4B88BE7AEADE5A4B4_ Then
               ca.htCH_E7BB98E79BB4E7BABFE7BB88E782B9E7AEADE5A4B4_(tx + w / 2, ty + h, tx + w / 2, ty + h * 1.5, DlArrow, DlWidth, DlColor)
            End If
            If nList[i].CH_E8BF94E59B9EE7AEADE5A4B4_ Then
               If nList[i].CH_E8BF94E59B9EE7AEADE5A4B4_ < 0 Then
                  ca.ljCH_E8AEBEE7BDAEE7BB9DE5AFB9E59D90E6A087_(tx, ty + h * 0.5)
                  ca.ljCH_E79BB4E7BABFE588B0E79BB8E5AFB9E59D90E6A087_( - w * 0.2, 0)
                  ca.ljCH_E79BB4E7BABFE588B0E79BB8E5AFB9E59D90E6A087_(0, nList[i].CH_E8BF94E59B9EE7AEADE5A4B4_ *h * 1.5)
                  ca.ljCH_E79BB4E7BABFE588B0E79BB8E5AFB9E59D90E6A087_(w * 0.18, 0)
                  ca.scCH_E58D95E889B2_RGBA(AlColor)
                  ca.xkCH_E7BABFE6A186E7B297E7BB86_ = AlWidth
                  ca.xkCH_E68A98E7BABFE5BDA2E78AB6_ = CAIRO_LINE_JOIN_ROUND
                  ca.mhCH_E68F8FE7BABF_ True
                  ca.htCH_E7BB98E79BB4E7BABFE7BB88E782B9E7AEADE5A4B4_(tx - w * 0.18, ty + h * 0.5 + nList[i].CH_E8BF94E59B9EE7AEADE5A4B4_ *h * 1.5, tx, ty + h * 0.5 + nList[i].CH_E8BF94E59B9EE7AEADE5A4B4_ *h * 1.5, AlArrow, AlWidth, AlColor)
               Else
                  ca.ljCH_E8AEBEE7BDAEE7BB9DE5AFB9E59D90E6A087_(tx + w, ty + h * 0.5)
                  ca.ljCH_E79BB4E7BABFE588B0E79BB8E5AFB9E59D90E6A087_(w * 0.2, 0)
                  ca.ljCH_E79BB4E7BABFE588B0E79BB8E5AFB9E59D90E6A087_(0, nList[i].CH_E8BF94E59B9EE7AEADE5A4B4_ *h * 1.5)
                  ca.ljCH_E79BB4E7BABFE588B0E79BB8E5AFB9E59D90E6A087_( - w * 0.18, 0)
                  ca.scCH_E58D95E889B2_RGBA(AlColor)
                  ca.xkCH_E7BABFE6A186E7B297E7BB86_ = AlWidth
                  ca.xkCH_E68A98E7BABFE5BDA2E78AB6_ = CAIRO_LINE_JOIN_ROUND
                  ca.mhCH_E68F8FE7BABF_ True
                  ca.htCH_E7BB98E79BB4E7BABFE7BB88E782B9E7AEADE5A4B4_(tx + w * 1.18, ty + h * 0.5 + nList[i].CH_E8BF94E59B9EE7AEADE5A4B4_ *h * 1.5, tx + w, ty + h * 0.5 + nList[i].CH_E8BF94E59B9EE7AEADE5A4B4_ *h * 1.5, AlArrow, AlWidth, AlColor)
               End If
            End If
         Next
         
      Next
   End If
   MutexUnlock Mutex
   This.Vscroll.hWndForm = vhWnd
   maxH = ((maxH + 1) *h * 1.5 + 10 + IIf(Len(fp->nText), 30, 0)) *CH_E7BCA9E694BEE6AF94E4BE8B_ - hh
   If maxH > 1 AndAlso (This.Vscroll.Visible = 0 OrElse This.Vscroll.nMax <> maxH) Then
      This.Vscroll.Visible     = True
      This.Vscroll.LargeChange = hh
      This.Vscroll.nPage       = hh
      This.Vscroll.nMin        = 0 '-hh*0.3
      This.Vscroll.nMax        = maxH
      This.Vscroll.SmallChange = 3
   ElseIf maxH < 1 AndAlso This.Vscroll.Visible Then
      This.Vscroll.Value   = 0
      This.Vscroll.nMax    = 0
      This.Vscroll.nMin    = 0
      This.Vscroll.Visible = False
   End If
   This.Hscroll.hWndForm = vhWnd
   maxW = ((maxW + 1) *w * 1.5 + 25) *CH_E7BCA9E694BEE6AF94E4BE8B_ - ww
   If maxW > 1 AndAlso (This.Hscroll.Visible = 0 OrElse This.Hscroll.nMax <> maxW) Then
      This.Hscroll.Visible     = True
      This.Hscroll.LargeChange = ww
      This.Hscroll.nPage       = ww
      This.Hscroll.nMax        = maxW
      This.Hscroll.nMin        = 0 ' -ww*0.3
      This.Hscroll.SmallChange = 3
   ElseIf maxW < 1 AndAlso This.Hscroll.Visible Then
      This.Hscroll.Value   = 0
      This.Hscroll.nMax    = 0
      This.Hscroll.nMin    = 0
      This.Hscroll.Visible = False
   End If
   
End Sub

Function Class_YFflow.GetAn(fp As FormControlsPro_TYPE Ptr, xPos As Long, yPos As Long) As Long
   '获取鼠标在什么按钮
   
   Dim As Long   i, x, y, w, h, tx, ty, ti
   Dim As Single xi, yi
   This.Vscroll.hWndForm = hWndControl
   y = - This.Vscroll.Value + 10
   This.Hscroll.hWndForm = hWndControl
   x = - This.Hscroll.Value + 25
   w = mItemWidth
   h = mItemHeight
   If Len(fp->nText) Then y += 30
   MutexLock Mutex
   Dim CH_E7BCA9E694BEE6AF94E4BE8B_ As Single = fp->CtlData(1) / 10
   MutexUnlock Mutex
   If CH_E7BCA9E694BEE6AF94E4BE8B_ = 0 Then CH_E7BCA9E694BEE6AF94E4BE8B_ = 1
   xi = DpiUnScaleF(xPos)
   yi = DpiUnScaleF(yPos)
   tx = Int((xi - x *CH_E7BCA9E694BEE6AF94E4BE8B_) / (w * 1.5 *CH_E7BCA9E694BEE6AF94E4BE8B_))
   ty = Int((yi - y *CH_E7BCA9E694BEE6AF94E4BE8B_) / (h * 1.5 *CH_E7BCA9E694BEE6AF94E4BE8B_))
   If xi / CH_E7BCA9E694BEE6AF94E4BE8B_ > tx * (w * 1.5) + w + x Then tx = 0 Else tx += 1
   If yi / CH_E7BCA9E694BEE6AF94E4BE8B_ > ty * (h * 1.5) + h + y Then ty = 0 Else ty += 1
   Function = MAKELONG(tx, ty)
End Function
Property Class_YFflow.Caption() As StringW
   Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(hWndControl)
   If fp Then
      Return fp->nText
   End If
End Property
Property Class_YFflow.Caption(sText As WString)
   Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(hWndControl)
   If fp Then
      fp->nText = sText
   End If
End Property
Function Class_YFflow.Item(xIndex As Long, yIndex As Long) As YFflowData '返回项目
   Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(hWndControl)
   If fp Then
      MutexLock Mutex
      Dim nList As YFflowData Ptr = Cast(Any Ptr, fp->CtlData(0)) '  '列表数据组指针
      Dim xU    As Long           = fp->CtlData(2) 'x向总数
      Dim yU    As Long           = fp->CtlData(3) 'y向总数
      If nList <> 0 And xU > 0 And yU > 0 Then
         If xIndex >= 0 And xIndex < xU And yIndex >= 0 And yIndex < yU Then
            Function = nList[yIndex *xU + xIndex]
         End If
      End If
      MutexUnlock Mutex
   End If
End Function

Sub Class_YFflow.Item(xIndex As Long, yIndex As Long, CH_E696B0E9A1B9E79BAE_ As YFflowData)
   Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(hWndControl)
   If fp = 0 Then Return
   MutexLock Mutex
   Dim nList As YFflowData Ptr = Cast(Any Ptr, fp->CtlData(0)) '  '列表数据组指针
   Dim xU    As Long           = fp->CtlData(2) 'x向总数
   Dim yU    As Long           = fp->CtlData(3) 'y向总数
   If nList <> 0 And xU > 0 And yU > 0 Then
      If xIndex >= 0 And xIndex < xU And yIndex >= 0 And yIndex < yU Then
         nList[yIndex *xU + xIndex] = CH_E696B0E9A1B9E79BAE_
      End If
   End If
   MutexUnlock Mutex
   This.Refresh
End Sub
Sub Class_YFflow.Item(xIndex As Long, yIndex As Long, CH_E69687E5AD97_ As WString, CH_E6A0B7E5BC8F_ As Long, CH_E69687E5AD97E9A29CE889B2_ As Long = -1, CH_E8838CE699AFE9A29CE889B2_ As Long = -1, CH_E59091E58FB3E7AEADE5A4B4_ As Long = 0, CH_E59091E4B88BE7AEADE5A4B4_ As Long = 0, CH_E8BF94E59B9EE7AEADE5A4B4_ As Long = 0,CH_E794A8E688B7E695B0E68DAE_ As Integer =0 ) '设置项目,下标为0，开始位置为：x=0 y=0
   Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(hWndControl)
   If fp = 0 Then Return
   MutexLock Mutex
   Dim nList As YFflowData Ptr = Cast(Any Ptr, fp->CtlData(0)) '  '列表数据组指针
   Dim xU    As Long           = fp->CtlData(2) 'x向总数
   Dim yU    As Long           = fp->CtlData(3) 'y向总数
   If nList <> 0 And xU > 0 And yU > 0 Then
      If xIndex >= 0 And xIndex < xU And yIndex >= 0 And yIndex < yU Then
         Dim i As Long = yIndex *xU + xIndex
         nList[i].CH_E69687E5AD97_     = CH_E69687E5AD97_
         nList[i].CH_E6A0B7E5BC8F_     = CH_E6A0B7E5BC8F_
         nList[i].CH_E69687E5AD97E9A29CE889B2_ = CH_E69687E5AD97E9A29CE889B2_
         nList[i].CH_E8838CE699AFE9A29CE889B2_ = CH_E8838CE699AFE9A29CE889B2_
         nList[i].CH_E59091E58FB3E7AEADE5A4B4_ = CH_E59091E58FB3E7AEADE5A4B4_
         nList[i].CH_E59091E4B88BE7AEADE5A4B4_ = CH_E59091E4B88BE7AEADE5A4B4_
         nList[i].CH_E8BF94E59B9EE7AEADE5A4B4_ = CH_E8BF94E59B9EE7AEADE5A4B4_
         nList[i].CH_E794A8E688B7E695B0E68DAE_ = CH_E794A8E688B7E695B0E68DAE_
      End If
   End If
   MutexUnlock Mutex
   This.Refresh
End Sub
Sub Class_YFflow.ItemCH_E5889BE5BBBA_(xCH_E59091E680BBE695B0_ As Long, yCH_E59091E680BBE695B0_ As Long) '创建项目
   Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(hWndControl)
   If fp = 0 Then Return
   MutexLock Mutex
   Dim nList As YFflowData Ptr = Cast(Any Ptr, fp->CtlData(0)) '  '列表数据组指针
   Dim xU    As Long           = fp->CtlData(2) 'x向总数
   Dim yU    As Long           = fp->CtlData(3) 'y向总数
   If nList <> 0    Then Delete[] nList
   If xCH_E59091E680BBE695B0_ < 0   Then xCH_E59091E680BBE695B0_ = 0
   If xCH_E59091E680BBE695B0_ > 256 Then xCH_E59091E680BBE695B0_ = 256
   If yCH_E59091E680BBE695B0_ < 0   Then yCH_E59091E680BBE695B0_ = 0
   If yCH_E59091E680BBE695B0_ > 256 Then yCH_E59091E680BBE695B0_ = 256
   nList          = New YFflowData[yCH_E59091E680BBE695B0_ *xCH_E59091E680BBE695B0_ + 1]
   fp->CtlData(2) = xCH_E59091E680BBE695B0_ -1
   fp->CtlData(3) = yCH_E59091E680BBE695B0_ -1
   fp->CtlData(0) = Cast(Integer, nList)
   MutexUnlock Mutex
   This.Refresh
   Dim rc As Rect
   GetClientRect(hWndControl, @rc)
   Dim As Long ww = (rc.Right - rc.Left), hh = (rc.Bottom - rc.Top)
   PostMessage(hWndControl, WM_SIZE, SIZE_MAXSHOW, MAKELPARAM(ww, hh))
End Sub
Property Class_YFflow.ItemWidth() As Long '返回属性
   If IsWindow(hWndControl) = 0 Then Return 0
   Return mItemWidth
End Property
Property Class_YFflow.ItemWidth(nValue As Long) '给属性赋值
   If IsWindow(hWndControl) = 0 Then Return
   mItemWidth = nValue
   This.Refresh
End Property
Property Class_YFflow.ItemHeight() As Long '返回属性
   If IsWindow(hWndControl) = 0 Then Return 0
   Return mItemHeight
End Property
Property Class_YFflow.ItemHeight(nValue As Long) '给属性赋值
   If IsWindow(hWndControl) = 0 Then Return
   mItemHeight = nValue
   This.Refresh
End Property

Property Class_YFflow.MoveColor() As Long '返回属性
   Return mMoveColor
End Property
Property Class_YFflow.MoveColor(bValue As Long) '给属性赋值
   mMoveColor = bValue
   This.Refresh() '刷新控件
   
End Property
Property Class_YFflow.BackColor() As Long '返回/设置背景色： RGB 颜色值(用 BGR(r, g, b) 获取)
   Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(hWndControl)
   If fp Then
      Dim cc As Long = GetCodeColorGDI(fp->BackColor)
      If cc = -1 Then cc = GetSysColor(COLOR_BTNFACE)
      Return cc
   End If
End Property
Property Class_YFflow.BackColor(nColor As Long)
   If IsWindow(hWndControl) Then
      Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(hWndControl)
      If fp Then
         fp->BackColor = nColor
         This.Refresh() '刷新控件
      End If
   End If
End Property
Property Class_YFflow.ForeColor() As Long '返回/设置前景色： RGB 颜色值(用 BGR(r, g, b) 获取)
   Dim fp As FormControlsPro_TYPE ptr = vfb_Get_Control_Ptr(hWndControl)
   if fp then
      Dim cc As Long = GetCodeColorGDI(fp->ForeColor)
      if cc = -1 then cc = GetSysColor(COLOR_BTNTEXT)
      Return cc
   end if
End Property
Property Class_YFflow.ForeColor(nColor As Long)
   If IsWindow(hWndControl) Then
      Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(hWndControl)
      if fp then
         fp->ForeColor = nColor
         This.Refresh() '刷新控件
      End If
   End If
End Property
Property Class_YFflow.SelFore() As Long '返回属性
   Return mSelFore
End Property
Property Class_YFflow.SelFore(nColor As Long) '给属性赋值
   mSelFore = nColor
   This.Refresh()
End Property
Property Class_YFflow.SelBack() As Long '返回属性
   Return mSelBack
End Property
Property Class_YFflow.SelBack(nColor As Long) '给属性赋值
   mSelBack = nColor
   This.Refresh()
End Property
Property Class_YFflow.ScrollFore() As Long '返回属性
   Return This.Vscroll.ForeColor
End Property
Property Class_YFflow.ScrollFore(nColor As Long) '给属性赋值
   This.Vscroll.ForeColor = nColor
   This.Hscroll.ForeColor = nColor
End Property
Property Class_YFflow.ScrollBack() As Long '返回属性
   Return This.Vscroll.BackColor
End Property
Property Class_YFflow.ScrollBack(nColor As Long) '给属性赋值
   This.Vscroll.BackColor = nColor
   This.Hscroll.BackColor = nColor
End Property
Property Class_YFflow.ScrollMove() As Long '返回属性
   Return This.Vscroll.MoveColor
End Property
Property Class_YFflow.ScrollMove(nColor As Long) '给属性赋值
   This.Vscroll.MoveColor = nColor
   This.Hscroll.MoveColor = nColor
End Property


Property Class_YFflow.SelectItem() As Long '返回属性 
   Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(hWndControl)
   If fp Then
      Dim sel As Long = fp->CtlData(4) '当前选择的列表,MAKELONG(x+1, y+1)
      Return sel
   End If
End Property
Property Class_YFflow.SelectItem(bValue As Long)'给属性赋值 
   Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(hWndControl)
   If fp Then
      fp->CtlData(4) = bValue
      This.Refresh 
   End If
End Property




