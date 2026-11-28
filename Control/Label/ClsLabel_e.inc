Type Class_Label Extends Class_Virtual '属于虚拟控件，是直接画在窗口上的 ，所有私有属性记录，保存在主窗口中，
   
   Declare Property Caption() As StringW '返回/设置控件中的文本
   Declare Property Caption(sText As Wstring)
   Declare Property TextAlign() As Long '返回/设置控件上显示的文本的对齐方式。{=.0 - 左对齐.1 - 居中.2 - 右对齐.3 - 中左对齐.4 - 置中.5 - 中右对齐.6 - 下左对齐.7 - 下居中.8 - 下右对齐.9 - 自动适应}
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
   Declare Property Prefix() As Boolean '处理前缀字符，通常将助记符前缀＆解释为下划线{=.True.False}
   Declare Property Prefix(ByVal bValue As Boolean)
   Declare Property Ellipsis() As Boolean '截断所有不适合大小的单词并添加省略号。{=.True.False}
   Declare Property Ellipsis(ByVal bValue As Boolean)
   Declare Sub Drawing(gg As yGDI, hWndForm As hWnd, nBackColor As Long) '描绘控件，窗口需要描绘，通知类把控件画到 gg 中。（** VFB系统自用）
   Declare Property Fillet() As Long '返回/设置圆角半径 0--999
   Declare Property Fillet(bValue As Long)   
   Declare Property FontAngle() As Single '返回/设置 文字旋转角度 支持 0.0 -- 360.0 度
   Declare Property FontAngle(bValue As Single) '
   Declare Property FontWidth() As Long '返回/设置 文字宽度，0=默认
   Declare Property FontWidth(bValue As Long) '
   
   
End Type
'fp->CtlData(0)  用来保存 文字旋转角度，使用时需要除10，支持 0.0 -- 360.0 度
'fp->CtlData(1)  用来保存 文字宽度
'fp->CtlData(2)  用来保存 圆角
Property Class_Label.Caption() As StringW
   Dim fp As FormControlsPro_TYPE Ptr = GetFP()
   if fp then
      Return fp->nText
   End If
End Property
Property Class_Label.Caption(sText As WString)
   Dim fp As FormControlsPro_TYPE ptr = GetFP()
   if fp then
      fp->nText = sText
      This.Refresh
   End If
End Property
Property Class_Label.TextAlign() As Long ' "LABEL"  样式结构：&H01020304  01主样式 02对齐 03 04 选项 &H1=允许 &H2=显示 &H4=前缀 &H8=省略号
   Dim fp As FormControlsPro_TYPE Ptr = GetFP()
   If fp Then
      Return (fp->Style And &H00FF0000) Shr 16
   End If
End Property
Property Class_Label.TextAlign(bValue As Long )
   Dim fp As FormControlsPro_TYPE ptr = GetFP()
   if fp then
      Dim sy As UInteger = bValue
      If sy>9 Then sy=9
      fp->Style = (fp->Style And &HFF00FFFF) Or (sy Shl 16)
      This.Refresh
   End If
End Property
Property Class_Label.Style() As Long
   Dim fp As FormControlsPro_TYPE Ptr = GetFP()
   if fp then  ' "LABEL"  样式结构：&H01020304  01主样式 02对齐 03 04 选项 &H1=允许 &H2=显示 &H4=前缀 &H8=省略号
      Return  ((fp->Style And &HFF000000) Shr 24)  
   End If
End Property
Property Class_Label.Style(bValue As Long)
   Dim fp As FormControlsPro_TYPE ptr = GetFP()
   if fp then
      Dim sy As UInteger = bValue
      if sy>255 then sy=255
      fp->Style = (fp->Style And &H00FFFFFF) Or (sy Shl 24)
      This.Refresh
   End If
End Property
Property Class_Label.ForeColor() As Long         'GDI 前景色返回
   Dim fp As FormControlsPro_TYPE ptr = GetFP()
   if fp then
      Dim cc As Long = GetCodeColorGDI(fp->ForeColor)
      If cc = -1 Then cc = GetSysColor(COLOR_BTNTEXT)    
      Return cc
   End If
End Property
Property Class_Label.ForeColor(ByVal nColor As Long)   'GDI 前景色设置
   Dim fp As FormControlsPro_TYPE ptr = GetFP()
   if fp then
      fp->ForeColor = nColor Or &HFF000000 '增加 A通道，不透明，不然是全透明 
      This.Refresh
   End If
End Property
Property Class_Label.BackColor() As Long          'GDI 背景色返回
   Dim fp As FormControlsPro_TYPE ptr = GetFP()
   if fp then
      Dim cc As Long = GetCodeColorGDI(fp->BackColor)
      If cc = -1 Then cc = GetSysColor(COLOR_BTNFACE)      
      Return cc
   End If
End Property
Property Class_Label.BackColor(ByVal nColor As Long)    'GDI 背景色设置
   Dim fp As FormControlsPro_TYPE ptr = GetFP()
   if fp then
      fp->BackColor = nColor Or &HFF000000 '增加 A通道，不透明，不然是全透明 
      This.Refresh
   End If
End Property
Property Class_Label.ForeColorGDIplue() As ARGB   'GDI+ 前景色返回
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
Property Class_Label.ForeColorGDIplue(ByVal nColor As ARGB) 'GDI+ 前景色设置
   Dim fp As FormControlsPro_TYPE ptr = GetFP()
   if fp then
      Dim b As UByte Ptr = Cast(Any Ptr, @nColor )
      Dim c As Long = BGRA(b[2], b[1], b[0], b[3])  'GDI+ 样式内存结构 BGRA  VFB 里内存结构 RGBA（主要为兼容GDI，去掉A就是GDI色）
      fp->ForeColor = c
      This.Refresh
   End If
End Property
Property Class_Label.BackColorGDIplue() As ARGB     'GDI+ 背景色返回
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
Property Class_Label.BackColorGDIplue(ByVal nColor As ARGB)   'GDI+ 背景色设置
   Dim fp As FormControlsPro_TYPE ptr = GetFP()
   if fp then
      Dim b As UByte Ptr = Cast(Any Ptr, @nColor )
      Dim c As Long = BGRA(b[2], b[1], b[0], b[3])  'GDI+ 样式内存结构 BGRA  VFB 里内存结构 RGBA（主要为兼容GDI，去掉A就是GDI色）
      fp->BackColor = c
      This.Refresh
   End If
End Property
Property Class_Label.Font() As String
   Dim fp As FormControlsPro_TYPE ptr = GetFP()
   if fp then   
      Return fp->nFont  
   End If
End Property
Property Class_Label.Font(nFont As String)
   Dim fp As FormControlsPro_TYPE ptr = GetFP()
   if fp then
      fp->nFont = nFont
      This.Refresh
   end if
End Property
Property Class_Label.Prefix() As Boolean 
   Dim fp As FormControlsPro_TYPE ptr = GetFP()
   if fp then    ' "LABEL"  样式结构：&H01020304  01主样式 02对齐 03 04 选项 &H1=允许 &H2=显示 &H4=前缀 &H8=省略号
      Return (fp->Style and &H4 )<>0
   End If
End Property
Property Class_Label.Prefix(ByVal bValue As Boolean)
   Dim fp As FormControlsPro_TYPE ptr = GetFP()
   if fp then
      If bValue Then fp->Style Or= &H4 Else fp->Style And= Not &H4 
      This.Refresh
   end if
End Property
Property Class_Label.Ellipsis() As Boolean 
   Dim fp As FormControlsPro_TYPE ptr = GetFP()
   if fp then   
      Return (fp->Style and &H8 )<>0
   End If
End Property
Property Class_Label.Ellipsis(ByVal bValue As Boolean)
   Dim fp As FormControlsPro_TYPE ptr = GetFP()
   if fp then
      If bValue Then fp->Style Or= &H8 Else fp->Style And= Not &H8
      This.Refresh
   end if
End Property
Sub Class_Label.Drawing(gg As yGDI, hWndForm As hWnd, nBackColor As Long)
   m_hWndParent = hWndForm
   Dim fp As FormControlsPro_TYPE ptr = GetFP()
   if fp = 0 then return
   '样式结构：&H01020304  01主样式 02对齐 03 04 选项 &H1=允许 &H2=显示 &H4=前缀 &H8=省略号
   If (fp->Style And &H2) = 0 Then Return
   Dim cc     As Long   = GetCodeColorGDIplue(fp->BackColor), CH_E5AFB9E9BD90_ As Long = (fp->Style And &H00FF0000) Shr 16
   Dim JiaoDu As Single = fp->CtlData(0) / 10
   Dim pvv(5) As String, ff As Long, zz As String = fp->nFont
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
   gg.FontEx(pvv(0), ValInt(pvv(1)), fp->CtlData(1), JiaoDu, IIf(ValInt(pvv(2)) = 0, FW_NORMAL, FW_BOLD), ValInt(pvv(3)), ValInt(pvv(4)), ValInt(pvv(5)))
   If CH_E5AFB9E9BD90_ = 9 Then
      Dim rr As Rect
      rr.Left   = 0
      rr.top    = 0
      rr.Right  = 10000
      rr.bottom = 10000
      DrawTextW(gg.m_Dc, fp->nText, -1, @rr, DT_CALCRECT)
      fp->nWidth  = DpiUnScaleI(rr.Right)  ' (gg.GetTextWidth(fp->nText))
      fp->nHeight = DpiUnScaleI(rr.bottom) '  gg.DrawTexts(0, 0, fp->nWidth, 1000, fp->nText, DT_CALCRECT)) '(gg.GetTextHeight(fp->nText))
   End If
   gg.gpBrush cc
   
   cc = GetCodeColorGDIplue(fp->ForeColor)
   If ((fp->Style And &HFF000000) Shr 24) = 1 Then
      gg.GpPen 1, cc
   Else
      gg.GpPen 0
   End If
   If fp->CtlData(2) Then
      gg.GpDrawCircleFrame fp->nLeft, fp->nTop, fp->nWidth, fp->nHeight, fp->CtlData(2), fp->CtlData(2)
   Else
      gg.gpDrawFrame fp->nLeft, fp->nTop, fp->nWidth, fp->nHeight
   End If
   cc = GetCodeColorGDI(fp->ForeColor)
   If cc <> -1 Then gg.SetColor cc
   
   'Windows使用带有dt_wordbreak和dt_expandtabs参数的drawtext绘制带有ss_left、cc_center和ss_right样式的标签。其他样式必须使用dt_单线，而不是换行。
   Dim As Long lWrapMode = DT_SINGLELINE
   Dim As Long lFormat
   
   Select Case CH_E5AFB9E9BD90_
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
         lFormat   = DT_CENTER Or DT_TOP
         lWrapMode = DT_WORDBREAK
      Case 0 ' 左对齐
         lFormat   = DT_LEFT Or DT_TOP
         lWrapMode = DT_WORDBREAK
      Case 9 ' 左对齐
         lFormat   = DT_LEFT Or DT_TOP
         lWrapMode = 0
      Case 2 '右对齐
         lFormat   = DT_RIGHT Or DT_TOP
         lWrapMode = DT_WORDBREAK
   End Select
   If (fp->Style And &H4) = 0 Then lFormat Or= DT_NOPREFIX
   If (fp->Style And &H8)     Then lFormat Or= DT_WORD_ELLIPSIS
   lFormat = lFormat Or lWrapMode Or DT_EXPANDTABS
   gg.DrawTexts fp->nLeft, fp->nTop, fp->nWidth, fp->nHeight, fp->nText, lFormat
End Sub
Property Class_Label.FontAngle() As Single '返回/设置 文字旋转角度
   Dim fp As FormControlsPro_TYPE Ptr = GetFP()
   If fp Then
      Return fp->CtlData(0) / 10
   End If
End Property
Property Class_Label.FontAngle(bValue As Single) '
   Dim fp As FormControlsPro_TYPE Ptr = GetFP()
   If fp Then
      fp->CtlData(0) = bValue * 10
      This.Refresh
   End If
End Property
Property Class_Label.FontWidth()As Long '返回/设置 文字宽度，0=默认 
   Dim fp As FormControlsPro_TYPE Ptr = GetFP()
   If fp Then
      Return fp->CtlData(1) 
   End If
End Property
Property Class_Label.FontWidth(bValue As Long) ' 
   Dim fp As FormControlsPro_TYPE Ptr = GetFP()
   If fp Then
      fp->CtlData(1) = bValue 
      This.Refresh
   End If
End Property
Property Class_Label.Fillet() As Long  '样式结构：&H12345678  12主样式 34填充 5宽度   678 选项 &H1=允许 &H2=显示
   Dim fp As FormControlsPro_TYPE Ptr = GetFP()
   If fp Then
      Return fp->CtlData(2)
   End If
End Property
Property Class_Label.Fillet(bValue As Long)
   Dim fp As FormControlsPro_TYPE ptr = GetFP()
   if fp then
      fp->CtlData(2) = bValue
      This.Refresh
   End If
End Property
