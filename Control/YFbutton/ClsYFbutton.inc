Type Class_YFbutton Extends Class_Virtual '属于虚拟控件，是直接画在窗口上的 ，所有私有属性记录，保存在主窗口中，
   Private : '私有区
   mRounded        As Long   '
   mIco            As String '矢量图标字符串，用勇芳_矢量图标编辑器，编辑好图标，复制字符串到此即可。
   mFrameColor     As Long   '边框颜色,保存的是 GDIplue（GDI+）颜色，带透明度 A
   mFrameWidth     As Long   '线框粗细
   mMouseMoveColor As Long   '鼠标移动时显示底色,保存的是 GDIplue（GDI+）颜色，带透明度 A
   mMouseDownColor As Long   '鼠标按下时显示底色,保存的是 GDIplue（GDI+）颜色，带透明度 A
   mMouse          As Long   '鼠标状态，0=什么都没发生 1=鼠标移动到控件上面 2=鼠标在控件上按下
   mshadowColor As Long '阴影颜色
   mshadowV As Long '阴影等级
   Public : '公共区
   vIcoColor As String '矢量图标颜色列表，GDI+颜色16进制，如："FF000000,FFFF1A1A"
   IcoSize   As Long = 16 '图标尺寸，正方形，像素（支持高DPI，按100%设置值即可）
   IcoPos    As Long '图标和文字的位置关系 0 - 左图右字,1 - 上图下字,2 - 左图右字下
   Declare Property Caption() As StringW '返回/设置控件中的文本
   Declare Property Caption(sText As Wstring)
   Declare Property TextAlign() As Long '返回/设置控件上显示的文本的对齐方式。{=.0 - 左对齐.1 - 居中.2 - 右对齐.3 - 中左对齐.4 - 置中.5 - 中右对齐.6 - 下左对齐.7 - 下居中.8 - 下右对齐}
   Declare Property TextAlign(bValue As Long)
   Declare Property Style() As Long '返回/设置指示控件边界的外观和行为。{=.0 - 无边框.1 - 细边框}
   Declare Property Style(bValue As Long)
   Declare Property ForeColor() As Long '返回/设置前景色：设置用：BGR(r, g, b)
   Declare Property ForeColor(nColor As Long)
   Declare Property BackColor() As Long '返回/设置背景色：设置用：BGR(r, g, b)
   Declare Property BackColor(nColor As Long)
   Declare Property ForeColorGDIplue() As ARGB '返回/设置前景色：GDIplue（GDI+）颜色，带透明度 A ，用：RGBA (r, g, b, a)
   Declare Property ForeColorGDIplue(GDIplue_Color As ARGB)
   Declare Property BackColorGDIplue() As ARGB '返回/设置背景色：GDIplue（GDI+）颜色，带透明度 A ，用：RGBA (r, g, b, a)
   Declare Property BackColorGDIplue(GDIplue_Color As ARGB)
   Declare Property Font() As String '返回/设置用于在控件中绘制文本的字体，格式为：字体,字号,加粗,斜体,下划线,删除线  中间用英文豆号分割，可以省略参数 默认为：宋体,9,0,0,0,0  自动响应系统DPI创建字体大小。
   Declare Property Font(nFont As String) '
   Declare Property VIco() As String '返回/设置 矢量图标
   Declare Property VIco(bValue As String)
   Declare Sub Click() '模拟用户点击了这个按钮
   Declare Property Rounded() As Long '返回/设置 圆角大小
   Declare Property Rounded(bValue As Long) '
   Declare Property FrameColorGDIplue() As ARGB '返回/设置边框颜色：GDIplue（GDI+）颜色，带透明度 A ，用：RGBA (r, g, b, a)
   Declare Property FrameColorGDIplue(GDIplue_Color As ARGB)
   Declare Property FrameColor() As Long '返回/设置边框颜色：设置用：BGR(r, g, b)
   Declare Property FrameColor(nColor As Long)
   Declare Property FrameWidth() As Long '返回/设置粗细 ，像素（支持高DPI，按100%设置值即可）
   Declare Property FrameWidth(nWidth As Long)
   Declare Property MouseMoveColorGDIplue() As ARGB '返回/设置鼠标移动时显示底色：GDIplue（GDI+）颜色，带透明度 A ，用：RGBA (r, g, b, a)
   Declare Property MouseMoveColorGDIplue(GDIplue_Color As ARGB)
   Declare Property MouseMoveColor() As Long '返回/设置鼠标移动时显示底色：设置用：BGR(r, g, b)
   Declare Property MouseMoveColor(nColor As Long)
   Declare Property MouseDownColorGDIplue() As ARGB '返回/设置鼠标按下时显示底色：GDIplue（GDI+）颜色，带透明度 A ，用：RGBA (r, g, b, a)
   Declare Property MouseDownColorGDIplue(GDIplue_Color As ARGB)
   Declare Property MouseDownColor() As Long '返回/设置鼠标按下时显示底色：设置用：BGR(r, g, b)
   Declare Property MouseDownColor(nColor As Long)
   Declare Property shadowColor() As Long '返回/设置阴影色：设置用：BGR(r, g, b)
   Declare Property shadowColor(nColor As Long)
   Declare Property shadowColorGDIplue() As ARGB '返回/设置阴影色：GDIplue（GDI+）颜色，带透明度 A ，用：RGBA (r, g, b, a)
   Declare Property shadowColorGDIplue(GDIplue_Color As ARGB)
   Declare Property Shadow() As Long '返回/设置 阴影等级
   Declare Property Shadow(bValue As Long) '   
   '{代码不提示}
   Declare Function MsgProcedure(vhWnd As .hWnd, wMsg As UInteger, nwParam As wParam, nlParam As lParam) As LResult '消息处理（控件自用）
   Declare Sub Drawing(gg As yGDI, hWndForm As .hWnd, nBackColor As Long) '描绘控件，窗口需要描绘，通知类把控件画到 gg 中。（** VFB系统自用）
End Type


Function Class_YFbutton.MsgProcedure(vhWnd As .hWnd, wMsg As UInteger, nwParam As wParam, nlParam As lParam) As LResult
   Dim fp As FormControlsPro_TYPE Ptr = GetFP()
   If fp Then
      '鼠标的坐标转换为相对控件
      Dim As Long xPos = GET_X_LPARAM(nlParam) - DpiScaleI(fp->nLeft), yPos = GET_Y_LPARAM(nlParam) - DpiScaleI(fp->nTop)
      Dim As Long w    = DpiScaleI(fp->nWidth), h = DpiScaleI(fp->nHeight)
      Dim MouseFlags As Long = Cast(Long, nwParam)
      'MouseFlags  MK_CONTROL   MK_LBUTTON     MK_MBUTTON     MK_RBUTTON    MK_SHIFT     MK_XBUTTON1       MK_XBUTTON2
      ''           CTRL键按下   鼠标左键按下   鼠标中键按下   鼠标右键按下  SHIFT键按下  第一个X按钮按下   第二个X按钮按下
      '检查什么键按下用  If (MouseFlags And MK_CONTROL)<>0 Then CTRL键按下
      Select Case wMsg '为了快速处理，只有些鼠标消息，且鼠标在自己控件上才会有调用，其它的不会进来
         Case WM_TIMER
            '用于鼠标移出控件侦察
            Dim p As Point
            GetCursorPos @p
            Dim rc As Rect
            GetClientRect(vhWnd, @rc)
            MapWindowPoints vhWnd, HWND_DESKTOP, Cast(LPPOINT, Varptr(rc)), 2
            xPos = DpiScaleI(fp->nLeft)
            yPos = DpiScaleI(fp->nTop)
            If p.x < rc.Left + xPos Or p.y < rc.top + yPos Or p.x > rc.Left + xPos + w Or p.y > rc.top + yPos + h Then
               KillTimer(vhWnd, m_IDC)
               mMouse = 0
               This.Refresh
            End If
         Case WM_LBUTTONDOWN, WM_LBUTTONDBLCLK

            If nwParam=WM_USER + 101 Then Return 1
            If mMouse <> 2 Then
               mMouse = 2
               This.Refresh
            End If
         Case WM_LBUTTONUP '

            If mMouse = 2 Then
               '自己控件按下然后放开，完成单击
               PostMessage(vhWnd, WM_LBUTTONDOWN, WM_USER + 101, nlParam)
            End If
            If mMouse <> 1 Then
               mMouse = 1
               This.Refresh
            End If
            
         Case WM_LBUTTONDBLCLK
         Case WM_RBUTTONDOWN
         Case WM_RBUTTONUP
         Case WM_RBUTTONDBLCLK
         Case WM_MOUSEMOVE
            KillTimer(vhWnd, m_IDC) '用于鼠标移出控件侦察
            SetTimer(vhWnd, m_IDC, 50, NULL)
            Dim aa As Long = 1
            '预防从控件外面按下拖动到控件中，拖动到控件中不会有任何反应
            If MouseFlags = 1 And mMouse = 2 Then
               aa = 2
            Else
               If MouseFlags <> 0 Then aa = 0
            End If
            If mMouse <> aa Then
               mMouse = aa
               This.Refresh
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
Property Class_YFbutton.Caption() As StringW
   Dim fp As FormControlsPro_TYPE Ptr = GetFP()
   if fp then
      Return fp->nText
   End If
End Property
Property Class_YFbutton.Caption(sText As WString)
   Dim fp As FormControlsPro_TYPE Ptr = GetFP()
   If fp Then
      fp->nText = sText
      This.Refresh
   End If
End Property
Property Class_YFbutton.TextAlign() As Long ' "LABEL"  样式结构：&H01020304  01主样式 02对齐 03 04 选项 &H1=允许 &H2=显示 &H4=前缀 &H8=省略号
   Dim fp As FormControlsPro_TYPE ptr = GetFP()
   if fp then
      Return(fp->Style And &H00FF0000) Shr 16
   End If
End Property
Property Class_YFbutton.TextAlign(bValue As Long)
   Dim fp As FormControlsPro_TYPE ptr = GetFP()
   if fp then
      Dim sy As UInteger = bValue
      if sy > 8 then sy = 8
      fp->Style = (fp->Style And &HFF00FFFF) Or (sy Shl 16)
      This.Refresh
   End If
End Property
Property Class_YFbutton.Style() As Long
   Dim fp As FormControlsPro_TYPE ptr = GetFP()
   if fp then ' "LABEL"  样式结构：&H01020304  01主样式 02对齐 03 04 选项 &H1=允许 &H2=显示 &H4=前缀 &H8=省略号
      Return((fp->Style And &HFF000000) Shr 24)
   End If
End Property
Property Class_YFbutton.Style(bValue As Long)
   Dim fp As FormControlsPro_TYPE ptr = GetFP()
   if fp then
      Dim sy As UInteger = bValue
      if sy > 255 then sy = 255
      fp->Style = (fp->Style And &H00FFFFFF) Or (sy Shl 24)
      This.Refresh
   End If
End Property
Property Class_YFbutton.ForeColor() As Long 'GDI 前景色返回
   Dim fp As FormControlsPro_TYPE Ptr = GetFP()
   if fp then
      Dim cc As Long = GetCodeColorGDI(fp->ForeColor)
      if cc = -1 then cc = GetSysColor(COLOR_BTNTEXT)
      Return cc
   End If
End Property
Property Class_YFbutton.ForeColor(ByVal nColor As Long) 'GDI 前景色设置
   Dim fp As FormControlsPro_TYPE ptr = GetFP()
   if fp then
      fp->ForeColor = nColor Or &HFF000000 '增加 A通道，不透明，不然是全透明
      This.Refresh
   End If
End Property
Property Class_YFbutton.BackColor() As Long 'GDI 背景色返回
   Dim fp As FormControlsPro_TYPE ptr = GetFP()
   if fp then
      Dim cc As Long = GetCodeColorGDI(fp->BackColor)
      if cc = -1 then cc = GetSysColor(COLOR_BTNFACE)
      Return cc
   End If
End Property
Property Class_YFbutton.BackColor(ByVal nColor As Long) 'GDI 背景色设置
   Dim fp As FormControlsPro_TYPE ptr = GetFP()
   if fp then
      fp->BackColor = nColor Or &HFF000000 '增加 A通道，不透明，不然是全透明
      This.Refresh
   End If
End Property
Property Class_YFbutton.ForeColorGDIplue() As ARGB 'GDI+ 前景色返回
   Dim fp As FormControlsPro_TYPE ptr = GetFP()
   if fp then
      Dim cc As Long = GetCodeColorGDIplue(fp->ForeColor)
      if cc = 0 then
         cc = GetSysColor(COLOR_BTNTEXT)
         Dim b As UByte Ptr = Cast(Any Ptr ,@cc) 'GDI颜色到GDI+颜色转换
         cc = RGBA(b[0] ,b[1] ,b[2] ,&HFF)
      End if
      Return cc
   End If
End Property
Property Class_YFbutton.ForeColorGDIplue(ByVal nColor As ARGB) 'GDI+ 前景色设置
   Dim fp As FormControlsPro_TYPE Ptr = GetFP()
   if fp then
      Dim b As UByte Ptr = Cast(Any Ptr ,@nColor)
      Dim c As Long      = BGRA(b[2] ,b[1] ,b[0] ,b[3]) 'GDI+ 样式内存结构 BGRA  VFB 里内存结构 RGBA（主要为兼容GDI，去掉A就是GDI色）
      fp->ForeColor = c
      This.Refresh
   End If
End Property
Property Class_YFbutton.BackColorGDIplue() As ARGB 'GDI+ 背景色返回
   Dim fp As FormControlsPro_TYPE ptr = GetFP()
   if fp then
      Dim cc As Long = GetCodeColorGDIplue(fp->BackColor)
      If cc = 0 Then
         cc = GetSysColor(COLOR_BTNFACE)
         Dim b As UByte Ptr = Cast(Any Ptr ,@cc) 'GDI颜色到GDI+颜色转换
         cc = RGBA(b[0] ,b[1] ,b[2] ,&HFF)
      End if
      Return cc
   End If
End Property
Property Class_YFbutton.BackColorGDIplue(ByVal nColor As ARGB) 'GDI+ 背景色设置
   Dim fp As FormControlsPro_TYPE ptr = GetFP()
   if fp then
      Dim b As UByte Ptr = Cast(Any Ptr ,@nColor)
      Dim c As Long      = BGRA(b[2] ,b[1] ,b[0] ,b[3]) 'GDI+ 样式内存结构 BGRA  VFB 里内存结构 RGBA（主要为兼容GDI，去掉A就是GDI色）
      fp->BackColor = c
      This.Refresh
   End If
End Property
Property Class_YFbutton.Font() As String
   Dim fp As FormControlsPro_TYPE ptr = GetFP()
   if fp then
      Return fp->nFont
   End If
End Property
Property Class_YFbutton.Font(nFont As String)
   Dim fp As FormControlsPro_TYPE Ptr = GetFP()
   if fp then
      fp->nFont = nFont
      This.Refresh
   end if
End Property
Property Class_YFbutton.Rounded() As Long '返回属性
   Return mRounded
End Property
Property Class_YFbutton.Rounded(bValue As Long) '给属性赋值
   mRounded = bValue
   This.Refresh
End Property
Sub Class_YFbutton.Drawing(pgg As yGDI, hWndForm As .hWnd, nBackColor As Long)
   m_hWndParent = hWndForm
   Dim fp As FormControlsPro_TYPE Ptr = GetFP()
   if fp = 0 then return
   '样式结构：&H01020304  01主样式 02对齐 03 04 选项 &H1=允许 &H2=显示 &H4=前缀 &H8=省略号
   If (fp->Style And &H2) = 0 Then Return
   Dim cc As Long 'mMouse          As Long '鼠标状态，0=什么都没发生 1=鼠标移动到控件上面 2=鼠标在控件上按下
   'Print "mMouse",mMouse
   Select Case mMouse
      Case 0
         cc = GetCodeColorGDIplue(fp->BackColor)
      Case 1
         cc = mMouseMoveColor
      Case 2
         cc = mMouseDownColor
   End Select
   Dim dpi As Single = DpiScaleF(1)
   Dim gg  As yGDI   = yGDI(pgg.m_Dc, 1, (fp->nLeft - 10) *dpi, (fp->nTop - 10) *dpi, (fp->nWidth + 20) *dpi + 1, (fp->nHeight + 20) *dpi + 1)
   Dim As Long x =DpiScaleI(10), y = DpiScaleI(10), w = DpiScaleI(fp->nWidth), h = DpiScaleI(fp->nHeight)
   If (fp->Style And &H1) = 0 Then cc = &HFFD2D2D2
   
   
   If ((fp->Style And &HFF000000) Shr 24) = 1 And mFrameWidth > 0 Then
      If mshadowColor<>0 And mshadowV>0  Then
         gg.GpBrush 0
         For i As Long = 9 To 1 Step -1
            gg.GpPen i*mshadowV, (mshadowColor And &H00FFFFFF) Or (((10 - i) * 2) Shl 24)
            gg.GpDrawCircleFrame x+mFrameWidth *dpi / 2, y+mFrameWidth *dpi / 2, fp->nWidth *dpi - mFrameWidth *dpi, fp->nHeight *dpi - mFrameWidth *dpi, mRounded, mRounded
         Next
      End If
      gg.gpBrush cc
      If (fp->Style And &H1) = 0 Then gg.GpPen 1, &HFFA5A5A5 Else gg.GpPen mFrameWidth *dpi, mFrameColor
      gg.GpDrawCircleFrame x+mFrameWidth *dpi / 2, y+mFrameWidth *dpi / 2, fp->nWidth *dpi - mFrameWidth *dpi, fp->nHeight *dpi - mFrameWidth *dpi, mRounded, mRounded
   Else
      If mshadowColor<>0 And mshadowV>0  Then
         gg.GpBrush 0
         For i As Long = 9 To 1 Step -1
            gg.GpPen i*mshadowV, (mshadowColor And &H00FFFFFF) Or (((10 - i) * 2) Shl 24)
            gg.GpDrawCircleFrame x, y, fp->nWidth *dpi, fp->nHeight *dpi, mRounded, mRounded
         Next
      End If
      gg.gpBrush cc
      If (fp->Style And &H1) = 0 Then gg.GpPen 1, &HFFA5A5A5 Else gg.GpPen 0
      gg.GpDrawCircleFrame x, y, fp->nWidth *dpi, fp->nHeight *dpi, mRounded, mRounded
   End If
   
   cc = GetCodeColorGDI(fp->ForeColor)
   If (fp->Style And &H1) = 0 Then cc = &H969696
   If cc <> -1 Then gg.SetColor cc
   
   'Windows使用带有dt_wordbreak和dt_expandtabs参数的drawtext绘制带有ss_left、cc_center和ss_right样式的标签。其他样式必须使用dt_单线，而不是换行。
   
   Dim As Long lWrapMode = DT_SINGLELINE
   Dim As Long lFormat, tx, ty, tw, th, ww = fp->nWidth *dpi, hh = fp->nHeight *dpi
   Dim pvv(5) As String, ff As Long, zz As String = fp->nFont
   For i As Long = 0 To 5
      ff = InStr(zz, ",")
      If ff = 0 Then
         pvv(i) = Trim(zz)
         Exit For
      End If
      pvv(i) = Trim(.Left(zz, ff -1))
      zz     = Mid(zz, ff + 1)
   next
   If ValInt(pvv(1)) = 0 Then pvv(1) = "9"
   If Len(pvv(0)) = 0    Then pvv(0) = "SimSun" '宋体
   gg.dpi = 1
   gg.Font(pvv(0), ValInt(pvv(1)) *dpi, ValInt(pvv(2)), ValInt(pvv(3)), ValInt(pvv(4)), ValInt(pvv(5)))
   Dim twh As SIZE, iwh As Long = IcoSize *dpi
   If LenW(fp->nText) Then GetTextExtentPoint32W gg.m_Dc, fp->nText.WStr, LenW(fp->nText), @twh
   
   If Len(mIco) Then '有图标
      If LenW(fp->nText) Then
         If IcoPos = 1 Then
            tw = IIf(twh.cx > iwh, twh.cx, iwh)
            th = twh.CY + iwh + 3 *dpi
         Else
            tw = twh.Cx + iwh + 1 *dpi
            th = IIf(twh.CY > iwh, twh.CY, iwh)
         End If
      Else
         tw = iwh
         th = iwh
      End If
   Else
      iwh = 0
      tw  = twh.cx
      th  = twh.CY
   End If
   If tw > ww Then tw = ww
   lFormat = DT_CENTER Or DT_VCENTER
   Select Case (fp->Style And &H00FF0000) Shr 16
      Case 7 '下居中
         tx = (ww - tw) / 2 : ty = hh - th + 3 *dpi
      Case 6 '下左对齐
         tx = 2 *dpi : ty = hh - th + 3 *dpi
      Case 8 ' 下右对齐
         tx = ww - tw -3 *dpi : ty = hh - th + 3 *dpi
      Case 4 '置中
         tx = (ww - tw) / 2 : ty = (hh - th) / 2
      Case 3 '中左对齐
         tx = 2 *dpi : ty = (hh - th) / 2
      Case 5 '中右对齐
         tx = ww - tw -3 *dpi : ty = (hh - th) / 2
      Case 1 '居中
         tx = (ww - tw) / 2 : ty = 2 *dpi
      Case 0 ' 左对齐
         tx = 2 *dpi : ty = 2 *dpi
      Case 2 '右对齐
         tx = ww - tw -3 *dpi : ty = 2 *dpi
   End Select
   lFormat Or= DT_NOPREFIX
   lFormat Or= DT_WORD_ELLIPSIS
   lFormat = lFormat Or lWrapMode Or DT_EXPANDTABS
   'tx      += fp->nLeft *dpi
   'ty      += fp->nTop *dpi
   Dim As Long itx, ity, wtx, wty
   Select Case IcoPos '图标和文字的位置关系 0 - 左图右字,1 - 上图下字,2 - 左图右字下
      Case 0
         itx = tx : ity = (th - iwh) / 2      + ty
         wtx = tx + iwh : wty = (th - twh.CY) / 2 + ty
         If iwh Then wtx += 3 *dpi
      Case 1
         itx = (tw - iwh)    / 2 + tx : ity = ty
         wtx = (tw - twh.Cx) / 2 + tx : wty = ty + iwh + 1 *dpi
      Case Else
         itx = tx + twh.cx : ity = (th - iwh) / 2 + ty
         If twh.cx Then itx += 3 *dpi
         wtx = tx : wty = (th - twh.CY) / 2 + ty
   End Select
   
   If Len(mIco) Then '有图标
      gg.GpDrawVectorIcon(x+itx, y+ity, iwh, iwh, mIco, IIf(Len(vIcoColor), vIcoColor, Hex(ColorGdiToGDIplue(cc))))
   End If
   
   gg.SetColor cc
   gg.DrawTexts x+wtx, y+wty, twh.cx, twh.CY, fp->nText, lFormat '
   
   
   gg.dpi = dpi '必须还原，不然后会影响到后面虚拟控件
   
   
End Sub

Property Class_YFbutton.FrameWidth() As Long 'GDI 前景色返回
   Return mFrameWidth
End Property
Property Class_YFbutton.FrameWidth(ByVal nWidth As Long) 'GDI
   mFrameWidth = nWidth
   This.Refresh
End Property
Property Class_YFbutton.FrameColor() As Long 'GDI 前景色返回
   Dim b As UByte Ptr = Cast(Any Ptr ,@mFrameColor) 'GDI+颜色到GDI颜色转换
   Return BGR(b[2] ,b[1] ,b[0])
End Property
Property Class_YFbutton.FrameColor(ByVal nColor As Long) 'GDI
   Dim b As UByte Ptr = Cast(Any Ptr ,@nColor) 'GDI颜色到GDI+颜色转换
   mFrameColor = RGBA(b[0] ,b[1] ,b[2] ,&HFF)
   This.Refresh
End Property
Property Class_YFbutton.FrameColorGDIplue() As ARGB '返回/设置边框颜色
   Return mFrameColor
End Property
Property Class_YFbutton.FrameColorGDIplue(GDIplue_Color As ARGB)
   mFrameColor = GDIplue_Color
   This.Refresh
End Property
Property Class_YFbutton.MouseMoveColor() As Long 'GDI 前景色返回
   Dim b As UByte Ptr = Cast(Any Ptr ,@mMouseMoveColor) 'GDI+颜色到GDI颜色转换
   Return BGR(b[2] ,b[1] ,b[0])
End Property
Property Class_YFbutton.MouseMoveColor(ByVal nColor As Long) 'GDI
   Dim b As UByte Ptr = Cast(Any Ptr ,@nColor) 'GDI颜色到GDI+颜色转换
   mMouseMoveColor = RGBA(b[0] ,b[1] ,b[2] ,&HFF)
End Property
Property Class_YFbutton.MouseMoveColorGDIplue() As ARGB '返回/设置边框颜色
   Return mMouseMoveColor
End Property
Property Class_YFbutton.MouseMoveColorGDIplue(GDIplue_Color As ARGB)
   mMouseMoveColor = GDIplue_Color
End Property
Property Class_YFbutton.MouseDownColor() As Long 'GDI 前景色返回
   Dim b As UByte Ptr = Cast(Any Ptr ,@mMouseDownColor) 'GDI+颜色到GDI颜色转换
   Return BGR(b[2] ,b[1] ,b[0])
End Property
Property Class_YFbutton.MouseDownColor(ByVal nColor As Long) 'GDI
   Dim b As UByte Ptr = Cast(Any Ptr ,@nColor) 'GDI颜色到GDI+颜色转换
   mMouseDownColor = RGBA(b[0] ,b[1] ,b[2] ,&HFF)
End Property
Property Class_YFbutton.MouseDownColorGDIplue() As ARGB '返回/设置边框颜色
   Return mMouseDownColor
End Property
Property Class_YFbutton.MouseDownColorGDIplue(GDIplue_Color As ARGB)
   mMouseDownColor = GDIplue_Color
End Property
Property Class_YFbutton.VIco() As String  '返回属性 
    Return mIco
End Property
Property Class_YFbutton.VIco(bValue As String ) '给属性赋值
   mIco = bValue
   This.Refresh
End Property

Sub Class_YFbutton.Click() '模拟用户点击了这个按钮
   Dim fp As FormControlsPro_TYPE Ptr = GetFP()
   If fp Then
      '鼠标的坐标转换为相对控件
      Dim As Long xPos = DpiScaleI (fp->nLeft+1) ,yPos = DpiScaleI (fp->nTop+1)   
      SendMessage(m_hWndParent, WM_LBUTTONUP, WM_USER + 101, MAKELPARAM(xPos, yPos))
               mMouse = 0
               This.Refresh      
   End If 
End Sub
Property Class_YFbutton.shadowColor() As Long    
   Dim fp As FormControlsPro_TYPE Ptr = GetFP()
   If fp Then
      Return mshadowColor        
   End If
End Property
Property Class_YFbutton.shadowColor(ByVal nColor As Long)
   Dim fp As FormControlsPro_TYPE ptr = GetFP()
   if fp then
      mshadowColor = nColor Or &HFF000000 '增加 A通道，不透明，不然是全透明       
      This.Refresh
   End If
End Property
Property Class_YFbutton.shadowColorGDIplue() As ARGB    
   Dim fp As FormControlsPro_TYPE Ptr = GetFP()
   If fp Then
      Dim cc As Long = GetCodeColorGDIplue(mshadowColor)
      if cc = 0 then
         cc = GetSysColor(COLOR_WINDOWTEXT)
         Dim b As UByte Ptr = Cast(Any Ptr, @cc ) 'GDI颜色到GDI+颜色转换
         cc = RGBA(b[0], b[1], b[2], &HFF)  
      End if
      Return cc      
   End If
End Property
Property Class_YFbutton.shadowColorGDIplue(ByVal nColor As ARGB)
   Dim fp As FormControlsPro_TYPE Ptr = GetFP()
   If fp Then
      Dim b As UByte Ptr = Cast(Any Ptr, @nColor )
      Dim c As Long = BGRA(b[2], b[1], b[0], b[3])  'GDI+ 样式内存结构 BGRA  VFB 里内存结构 RGBA（主要为兼容GDI，去掉A就是GDI色）      
      mshadowColor = c
      This.Refresh
   End If
End Property
Property Class_YFbutton.shadow() As Long    
   Dim fp As FormControlsPro_TYPE Ptr = GetFP()
   If fp Then
      Return mshadowV        
   End If
End Property
Property Class_YFbutton.shadow(ByVal v As Long)
   Dim fp As FormControlsPro_TYPE ptr = GetFP()
   If fp Then
      mshadowV = v        
      This.Refresh
   End If
End Property