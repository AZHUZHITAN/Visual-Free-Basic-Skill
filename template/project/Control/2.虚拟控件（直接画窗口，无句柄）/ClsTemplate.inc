Type Class_Template Extends Class_Virtual '属于虚拟控件，是直接画在窗口上的 ，所有私有属性记录，保存在主窗口中，
   Private : '私有区
   mMouseMoveColor As Long '鼠标移动时显示底色,保存的是 GDIplue（GDI+）颜色，带透明度 A
   mMouseDownColor As Long '鼠标按下时显示底色,保存的是 GDIplue（GDI+）颜色，带透明度 A
   mMouse          As Long '鼠标状态，0=什么都没发生 1=鼠标移动到控件上面 2=鼠标在控件上按下
   Public : '公共区   
   Declare Property Caption() As CWSTR                 '返回/设置控件中的文本
   Declare Property Caption(sText As CWSTR)
   Declare Property TextAlign() As Long      '返回/设置控件上显示的文本的对齐方式。{=.0 - 左对齐.1 - 居中.2 - 右对齐.3 - 中左对齐.4 - 置中.5 - 中右对齐.6 - 下左对齐.7 - 下居中.8 - 下右对齐}
   Declare Property TextAlign(bValue As Long)
   Declare Property Style() As Long      '返回/设置指示控件边界的外观和行为。{=.0 - 无边框.1 - 细边框}
   Declare Property Style(bValue As Long)
   Declare Property ForeColor() As Long       '返回/设置前景色：设置用：BGR(r, g, b)  
   Declare Property ForeColor(nColor As Long)
   Declare Property BackColor() As Long      '返回/设置背景色：设置用：BGR(r, g, b)  
   Declare Property BackColor(nColor As Long)
   Declare Property ForeColorGDIplue() As ARGB       '返回/设置前景色：GDIplue（GDI+）颜色，带透明度 A ，用：RGBA (r, g, b, a) 
   Declare Property ForeColorGDIplue(GDIplue_Color As ARGB)
   Declare Property BackColorGDIplue() As ARGB      '返回/设置背景色：GDIplue（GDI+）颜色，带透明度 A ，用：RGBA (r, g, b, a) 
   Declare Property BackColorGDIplue(GDIplue_Color As ARGB)
   Declare Property Font() As String          '返回/设置用于在控件中绘制文本的字体，格式为：字体,字号,加粗,斜体,下划线,删除线  中间用英文豆号分割，可以省略参数 默认为：宋体,9,0,0,0,0  自动响应系统DPI创建字体大小。
   Declare Property Font(nFont As String)     '
   Declare Property Prefix() As Boolean                 '处理前缀字符，通常将助记符前缀＆解释为下划线{=.True.False}
   Declare Property Prefix(ByVal bValue As Boolean)
   Declare Property Ellipsis() As Boolean                 '截断所有不适合大小的单词并添加省略号。{=.True.False}
   Declare Property Ellipsis(ByVal bValue As Boolean)
   Declare Property MouseMoveColorGDIplue() As ARGB '返回/设置鼠标移动时显示底色：GDIplue（GDI+）颜色，带透明度 A ，用：RGBA (r, g, b, a)
   Declare Property MouseMoveColorGDIplue(GDIplue_Color As ARGB)
   Declare Property MouseMoveColor() As Long '返回/设置鼠标移动时显示底色：设置用：BGR(r, g, b)
   Declare Property MouseMoveColor(nColor As Long)   
   Declare Property MouseDownColorGDIplue() As ARGB '返回/设置鼠标按下时显示底色：GDIplue（GDI+）颜色，带透明度 A ，用：RGBA (r, g, b, a)
   Declare Property MouseDownColorGDIplue(GDIplue_Color As ARGB)
   Declare Property MouseDownColor() As Long '返回/设置鼠标按下时显示底色：设置用：BGR(r, g, b)
   Declare Property MouseDownColor(nColor As Long)     
   '{代码不提示}   
   Declare Function MsgProcedure(vhWnd As .hWnd ,wMsg As UInteger ,nwParam As wParam ,nlParam As lParam) As LResult '消息处理（控件自用）
   Declare Sub Drawing(gg As yGDI ,hWndForm As .hWnd ,nBackColor As Long) '描绘控件，窗口需要描绘，通知类把控件画到 gg 中。（** VFB系统自用）
   Declare Sub UnLoadControl() ' 当窗口被销毁时，最后需要清理的工作，由控件内部调用。
   Declare Constructor   
End Type
Constructor Class_Template
   '注意：由于窗口类是永久的，全局变量，因此这里从开软件到关软件只执行1次。
End Constructor
Sub Class_Template.UnLoadControl() ' 当窗口被销毁时，最后需要清理的工作，由控件内部调用。
   Dim fp As FormControlsPro_TYPE Ptr = GetFP()
   If fp Then
      
   End If    
End Sub

Function Class_Template.MsgProcedure(vhWnd As .hWnd ,wMsg As UInteger ,nwParam As wParam ,nlParam As lParam) As LResult
   Dim fp As FormControlsPro_TYPE Ptr = GetFP()
   If fp Then
      '鼠标的坐标转换为相对控件
      Dim As Long xPos = GET_X_LPARAM(nlParam) - AfxScaleX(fp->nLeft) ,yPos = GET_Y_LPARAM(nlParam) - AfxScaleY(fp->nTop)
      Dim As Long w    = AfxScaleX(fp->nWidth) ,h = AfxScaleY(fp->nHeight)
      Dim MouseFlags As Long = Cast(Long ,nwParam)
      'MouseFlags  MK_CONTROL   MK_LBUTTON     MK_MBUTTON     MK_RBUTTON    MK_SHIFT     MK_XBUTTON1       MK_XBUTTON2
      ''           CTRL键按下   鼠标左键按下   鼠标中键按下   鼠标右键按下  SHIFT键按下  第一个X按钮按下   第二个X按钮按下
      '检查什么键按下用  If (MouseFlags And MK_CONTROL)<>0 Then CTRL键按下
      Select Case wMsg '为了快速处理，只有些鼠标消息，且鼠标在自己控件上才会有调用，其它的不会进来
         Case WM_TIMER
            '用于鼠标移出控件侦察
            Dim p As Point
            GetCursorPos @p
            Dim rc As Rect
            GetClientRect(vhWnd ,@rc)
            MapWindowPoints vhWnd, HWND_DESKTOP, Cast(LPPOINT, Varptr(rc)), 2
            xPos = AfxScaleX(fp->nLeft)
            yPos = AfxScaleY(fp->nTop)
            If p.x < rc.Left + xPos Or p.y < rc.top + yPos Or p.x > rc.Left + xPos + w Or p.y > rc.top + yPos + h Then
               KillTimer(vhWnd ,m_IDC)
               mMouse = 0
               FF_Redraw vhWnd
            end if
         Case WM_LBUTTONDOWN
            If mMouse <> 2 Then
               mMouse = 2
               FF_Redraw vhWnd
            End If
         Case WM_LBUTTONUP
            If mMouse = 2 Then 
               '自己控件按下然后放开，完成单击
                PrintA "完成单击"
            End If   
            If mMouse <> 1 Then
               mMouse = 1
               FF_Redraw vhWnd
            End If
         Case WM_LBUTTONDBLCLK
         Case WM_RBUTTONDOWN
         Case WM_RBUTTONUP
         Case WM_RBUTTONDBLCLK
         Case WM_MOUSEMOVE
            KillTimer(vhWnd ,m_IDC) '用于鼠标移出控件侦察
            SetTimer(vhWnd ,m_IDC ,50 ,NULL)
            Dim aa As Long = 1
            '预防从控件外面按下拖动到控件中，拖动到控件中不会有任何反应
            If MouseFlags = 1 And mMouse = 2 Then 
               aa = 2
            Else 
               If MouseFlags <> 0  Then aa = 0
            End If 
            If mMouse <> aa Then
               mMouse = aa
               FF_Redraw vhWnd
            End If
         Case WM_CONTEXTMENU
         Case WM_MOUSEWHEEL '滚轮时
            Dim WheelDelta As Long = GET_WHEEL_DELTA_WPARAM(nwParam)
            'WheelDelta 为旋转的距离，以倍数或分度表示，通常为120（具体看WIN系统设置），正值 120 表示向前旋转，负值 -120 表示向后旋转
            MouseFlags = GET_KEYSTATE_WPARAM(nwParam)
      End Select
   End If
   Function = 0
End Function
Property Class_Template.Caption() As CWSTR
   Dim fp As FormControlsPro_TYPE ptr = GetFP()
   if fp then
      Return fp->nText
   End If
End Property
Property Class_Template.Caption(sText As CWSTR)
   Dim fp As FormControlsPro_TYPE ptr = GetFP()
   if fp then
      fp->nText = sText
      AfxRedrawWindow m_hWndParent
   End If
End Property
Property Class_Template.TextAlign() As Long ' "LABEL"  样式结构：&H01020304  01主样式 02对齐 03 04 选项 &H1=允许 &H2=显示 &H4=前缀 &H8=省略号
   Dim fp As FormControlsPro_TYPE ptr = GetFP()
   if fp then
      Return (fp->Style And &H00FF0000) Shr 16
   End If
End Property
Property Class_Template.TextAlign(bValue As Long )
   Dim fp As FormControlsPro_TYPE ptr = GetFP()
   if fp then
      Dim sy As UInteger = bValue
      if sy>8 then sy=8
      fp->Style = (fp->Style And &HFF00FFFF) Or (sy Shl 16)
      AfxRedrawWindow m_hWndParent
   End If
End Property
Property Class_Template.Style() As Long
   Dim fp As FormControlsPro_TYPE ptr = GetFP()
   if fp then  ' "LABEL"  样式结构：&H01020304  01主样式 02对齐 03 04 选项 &H1=允许 &H2=显示 &H4=前缀 &H8=省略号
      Return  ((fp->Style And &HFF000000) Shr 24)  
   End If
End Property
Property Class_Template.Style(bValue As Long)
   Dim fp As FormControlsPro_TYPE ptr = GetFP()
   if fp then
      Dim sy As UInteger = bValue
      if sy>255 then sy=255
      fp->Style = (fp->Style And &H00FFFFFF) Or (sy Shl 24)
      AfxRedrawWindow m_hWndParent
   End If
End Property
Property Class_Template.ForeColor() As Long         'GDI 前景色返回
   Dim fp As FormControlsPro_TYPE ptr = GetFP()
   if fp then
      Dim cc As Long = GetCodeColorGDI(fp->ForeColor)
      if cc = -1 then cc = GetSysColor(COLOR_BTNTEXT)    
      Return cc
   End If
End Property
Property Class_Template.ForeColor(ByVal nColor As Long)   'GDI 前景色设置
   Dim fp As FormControlsPro_TYPE ptr = GetFP()
   if fp then
      fp->ForeColor = nColor Or &HFF000000 '增加 A通道，不透明，不然是全透明 
      AfxRedrawWindow m_hWndParent
   End If
End Property
Property Class_Template.BackColor() As Long          'GDI 背景色返回
   Dim fp As FormControlsPro_TYPE ptr = GetFP()
   if fp then
      Dim cc As Long = GetCodeColorGDI(fp->BackColor)
      if cc = -1 then cc = GetSysColor(COLOR_BTNFACE)      
      Return cc
   End If
End Property
Property Class_Template.BackColor(ByVal nColor As Long)    'GDI 背景色设置
   Dim fp As FormControlsPro_TYPE ptr = GetFP()
   if fp then
      fp->BackColor = nColor Or &HFF000000 '增加 A通道，不透明，不然是全透明 
      AfxRedrawWindow m_hWndParent
   End If
End Property
Property Class_Template.ForeColorGDIplue() As ARGB   'GDI+ 前景色返回
   Dim fp As FormControlsPro_TYPE ptr = GetFP()
   if fp then
      Dim cc As Long = GetCodeColorGDIplue(fp->ForeColor)
      if cc = 0 then
         cc = GetSysColor(COLOR_BTNTEXT)
         Dim b As UByte Ptr = Cast(Any Ptr, @cc ) 'GDI颜色到GDI+颜色转换
         cc = RGBA(b[0], b[1], b[2], &HFF)  
      End if
      Return cc
   End If
End Property
Property Class_Template.ForeColorGDIplue(ByVal nColor As ARGB) 'GDI+ 前景色设置
   Dim fp As FormControlsPro_TYPE ptr = GetFP()
   if fp then
      Dim b As UByte Ptr = Cast(Any Ptr, @nColor )
      Dim c As Long = BGRA(b[2], b[1], b[0], b[3])  'GDI+ 样式内存结构 BGRA  VFB 里内存结构 RGBA（主要为兼容GDI，去掉A就是GDI色）
      fp->ForeColor = c
      AfxRedrawWindow m_hWndParent
   End If
End Property
Property Class_Template.BackColorGDIplue() As ARGB     'GDI+ 背景色返回
   Dim fp As FormControlsPro_TYPE ptr = GetFP()
   if fp then
      Dim cc As Long = GetCodeColorGDIplue(fp->BackColor)
      if cc = 0 then
         cc = GetSysColor(COLOR_BTNFACE)
         Dim b As UByte Ptr = Cast(Any Ptr, @cc ) 'GDI颜色到GDI+颜色转换
         cc = RGBA(b[0], b[1], b[2], &HFF)  
      End if
      Return cc
   End If
End Property
Property Class_Template.BackColorGDIplue(ByVal nColor As ARGB)   'GDI+ 背景色设置
   Dim fp As FormControlsPro_TYPE ptr = GetFP()
   if fp then
      Dim b As UByte Ptr = Cast(Any Ptr, @nColor )
      Dim c As Long = BGRA(b[2], b[1], b[0], b[3])  'GDI+ 样式内存结构 BGRA  VFB 里内存结构 RGBA（主要为兼容GDI，去掉A就是GDI色）
      fp->BackColor = c
      AfxRedrawWindow m_hWndParent
   End If
End Property
Property Class_Template.Font() As String
   Dim fp As FormControlsPro_TYPE ptr = GetFP()
   if fp then   
      Return fp->nFont  
   End If
End Property
Property Class_Template.Font(nFont As String)
   Dim fp As FormControlsPro_TYPE ptr = GetFP()
   if fp then
      fp->nFont = nFont
      AfxRedrawWindow m_hWndParent
   end if
End Property
Property Class_Template.Prefix() As Boolean 
   Dim fp As FormControlsPro_TYPE ptr = GetFP()
   if fp then    ' "LABEL"  样式结构：&H01020304  01主样式 02对齐 03 04 选项 &H1=允许 &H2=显示 &H4=前缀 &H8=省略号
      Return (fp->Style and &H4 )<>0
   End If
End Property
Property Class_Template.Prefix(ByVal bValue As Boolean)
   Dim fp As FormControlsPro_TYPE ptr = GetFP()
   if fp then
      If bValue Then fp->Style Or= &H4 Else fp->Style And= Not &H4 
      AfxRedrawWindow m_hWndParent
   end if
End Property
Property Class_Template.Ellipsis() As Boolean 
   Dim fp As FormControlsPro_TYPE ptr = GetFP()
   if fp then   
      Return (fp->Style and &H8 )<>0
   End If
End Property
Property Class_Template.Ellipsis(ByVal bValue As Boolean)
   Dim fp As FormControlsPro_TYPE ptr = GetFP()
   if fp then
      If bValue Then fp->Style Or= &H8 Else fp->Style And= Not &H8
      AfxRedrawWindow m_hWndParent
   end if
End Property
Property Class_Template.MouseMoveColor() As Long 'GDI 前景色返回
   Dim b As UByte Ptr = Cast(Any Ptr ,@mMouseMoveColor) 'GDI+颜色到GDI颜色转换
   Return BGR(b[2] ,b[1] ,b[0])
End Property
Property Class_Template.MouseMoveColor(ByVal nColor As Long) 'GDI
   Dim b As UByte Ptr = Cast(Any Ptr ,@nColor) 'GDI颜色到GDI+颜色转换
   mMouseMoveColor = RGBA(b[0] ,b[1] ,b[2] ,&HFF)
End Property
Property Class_Template.MouseMoveColorGDIplue() As ARGB '返回/设置边框颜色
   Return mMouseMoveColor
End Property
Property Class_Template.MouseMoveColorGDIplue(GDIplue_Color As ARGB)
   mMouseMoveColor = GDIplue_Color
End Property
Property Class_Template.MouseDownColor() As Long 'GDI 前景色返回
   Dim b As UByte Ptr = Cast(Any Ptr ,@mMouseDownColor) 'GDI+颜色到GDI颜色转换
   Return BGR(b[2] ,b[1] ,b[0])
End Property
Property Class_Template.MouseDownColor(ByVal nColor As Long) 'GDI
   Dim b As UByte Ptr = Cast(Any Ptr ,@nColor) 'GDI颜色到GDI+颜色转换
   mMouseDownColor = RGBA(b[0] ,b[1] ,b[2] ,&HFF)
End Property
Property Class_Template.MouseDownColorGDIplue() As ARGB '返回/设置边框颜色
   Return mMouseDownColor
End Property
Property Class_Template.MouseDownColorGDIplue(GDIplue_Color As ARGB)
   mMouseDownColor = GDIplue_Color
End Property

Sub Class_Template.Drawing(gg as yGDI, hWndForm As .hWnd, nBackColor As Long)
   m_hWndParent = hWndForm
   Dim fp As FormControlsPro_TYPE ptr = GetFP()
   if fp = 0 then return
   '样式结构：&H01020304  01主样式 02对齐 03 04 选项 &H1=允许 &H2=显示 &H4=前缀 &H8=省略号
   if (fp->Style and &H2) = 0 Then Return
   dim cc As Long = GetCodeColorGDIplue(fp->BackColor)
   gg.gpBrush cc
   
   cc = GetCodeColorGDIplue(fp->ForeColor)
   If ((fp->Style And &HFF000000) Shr 24) = 1 Then
      gg.GpPen 1, cc
   Else
      gg.GpPen 0
   End If
   gg.gpDrawFrame fp->nLeft, fp->nTop, fp->nWidth, fp->nHeight
   
   cc = GetCodeColorGDI(fp->ForeColor)
   If cc <> -1 Then gg.SetColor cc
   
   'Windows使用带有dt_wordbreak和dt_expandtabs参数的drawtext绘制带有ss_left、cc_center和ss_right样式的标签。其他样式必须使用dt_单线，而不是换行。
   Dim As Long lWrapMode = DT_SINGLELINE
   Dim As Long lFormat
   
   Select Case (fp->Style And &H00FF0000) Shr 16
      Case 7 '下居中
         lFormat = DT_CENTER Or DT_BOTTOM
      Case 6 '下左对齐
         lFormat = DT_LEFT Or DT_BOTTOM
      Case 8 ' 下右对齐
         lFormat = DT_RIGHT Or DT_BOTTOM
      Case 4 '置中
         lFormat = DT_CENTER Or DT_VCENTER
      Case 3 '中左对齐
         lFormat = DT_LEFT Or DT_VCENTER
      Case 5 '中右对齐
         lFormat = DT_RIGHT Or DT_VCENTER
      Case 1 '居中
         lFormat = DT_CENTER Or DT_TOP
         lWrapMode = DT_WORDBREAK
      Case 0 ' 左对齐
         lFormat = DT_LEFT Or DT_TOP
         lWrapMode = DT_WORDBREAK
      Case 2 '右对齐
         lFormat = DT_RIGHT Or DT_TOP
         lWrapMode = DT_WORDBREAK
   End Select
   If (fp->Style And &H4) = 0 Then lFormat Or= DT_NOPREFIX
   If (fp->Style And &H8) Then lFormat Or= DT_WORD_ELLIPSIS
   lFormat = lFormat Or lWrapMode Or DT_EXPANDTABS
   Dim oFont As HGDIOBJ = SelectObject(gg.m_Dc, gFLY_GetFontHandles(fp->nFont))
   gg.DrawTexts fp->nLeft, fp->nTop, fp->nWidth, fp->nHeight, fp->nText, lFormat
   SelectObject(gg.m_Dc, oFont)
End Sub



