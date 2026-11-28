Type Class_Frame Extends Class_Virtual
   Declare Property Style() As Long '返回设置控件样式 {=.0 - 传统VB6.1 - 基础卡片.2 - 左划线提示框}
   Declare Property Style(bValue As Long) 
   Declare Property Caption() As StringW '返回/设置控件中的文本
   Declare Property Caption(sText As Wstring)
   Declare Property TextAlign() As Long '返回/设置0 - 左对齐,1 - 居中,2 - 右对齐
   Declare Property TextAlign(bValue As Long)
   Declare Property BackColor() As Long '返回/设置背景色：设置用：BGR(r, g, b)
   Declare Property BackColor(nColor As Long)
   Declare Property ForeColor() As Long '返回/设置前景色：设置用：BGR(r, g, b)
   Declare Property ForeColor(nColor As Long)
   Declare Property BorderColor() As Long '返回/设置用于周围的线条颜色：设置用：BGR(r, g, b)
   Declare Property BorderColor(nColor As Long)
   Declare Property BackColorGDIplue() As ARGB '返回/设置背景色：GDIplue（GDI+）颜色，带透明度 A ，用：RGBA (r, g, b, a)
   Declare Property BackColorGDIplue(GDIplue_Color As ARGB)
   Declare Property ForeColorGDIplue() As ARGB '返回/设置前景色：GDIplue（GDI+）颜色，带透明度 A ，用：RGBA (r, g, b, a)
   Declare Property ForeColorGDIplue(GDIplue_Color As ARGB)
   Declare Property BorderColorGDIplue() As ARGB '返回/设置用于周围的线条颜色：GDIplue（GDI+）颜色，带透明度 A ，用：RGBA (r, g, b, a)
   Declare Property BorderColorGDIplue(GDIplue_Color As ARGB)
   Declare Property titleBackColor() As Long '返回/设置标题背景色：设置用：BGR(r, g, b)
   Declare Property titleBackColor(nColor As Long)   
   Declare Property titleBackColorGDIplue() As ARGB '返回/设置背景色：GDIplue（GDI+）颜色，带透明度 A ，用：RGBA (r, g, b, a)
   Declare Property titleBackColorGDIplue(GDIplue_Color As ARGB)
   Declare Property shadowColor() As Long '返回/设置阴影色：设置用：BGR(r, g, b)
   Declare Property shadowColor(nColor As Long) 
   Declare Property shadowColorGDIplue() As ARGB '返回/设置阴影色：GDIplue（GDI+）颜色，带透明度 A ，用：RGBA (r, g, b, a)
   Declare Property shadowColorGDIplue(GDIplue_Color As ARGB)    
   Declare Property Shadow() As Long '返回/设置 阴影等级
   Declare Property Shadow(bValue As Long) '      
   Declare Property Fillet() As Long '返回/设置圆角半径 0--999
   Declare Property Fillet(bValue As Long)
   Declare Property BorderWidth() As Long '返回/设置边框宽度0到15
   Declare Property BorderWidth(bValue As Long)
   Declare Property Font() As String '返回/设置用于在控件中绘制文本的字体，格式为：字体,字号,加粗,斜体,下划线,删除线  中间用英文豆号分割，可以省略参数 默认为：宋体,9,0,0,0,0  自动响应系统DPI创建字体大小。
   Declare Property Font(nFont As String) '
   Declare Sub Drawing(gg As yGDI, hWndForm As hWnd, nBackColor As Long) '描绘控件，窗口需要描绘，通知类把控件画到 gg 中。（** VFB系统自用）
   Declare Property Visible() As Boolean '显示或隐藏控件。{=.True.False}
   Declare Property Visible(ByVal bValue As Boolean)
   Declare Property Enabled() As BOOLEAN '返回/设置控件是否允许操作。{=.True.False}
   Declare Property Enabled(ByVal bValue As Boolean)
   Declare Property Frame() As BOOLEAN '返回/设置是否允许当成容器使用。{=.True.False}
   Declare Property Frame(ByVal bValue As Boolean)
   Declare Sub Move(ByVal nLeft As Long, ByVal nTop As Long, ByVal nWidth As Long = 0, ByVal nHeight As Long = 0) '设置窗口位置和大小，高度、宽度=0时不修改。
   '{代码不提示}
   Declare Sub SetFrameFrameWithin() ' 设置 Frame 内控件
   Private : 
   zIDC(Any) As Long '属于本控件内的其它控件IDC,真控件
   xIDC(Any) As Long '属于本控件内的其它控件IDC,虚拟控件
End Type
'样式结构：&H12345678  12主样式 34填充 5宽度   678 选项 &H1=允许 &H2=显示 &H4=容器
'Control.CtlData(0)  线条色彩
'Control.CtlData(1)  卡片样式，外观
'Control.CtlData(2)  标题背景色
'Control.CtlData(3)  影子的颜色
'Control.CtlData(4)  影子的等级


Sub Class_Frame.SetFrameFrameWithin() '
   '利用重复设置属性，来设置 Frame 内控件，这样少一个控件属性
   Dim i As Long
    
   If UBound(zidc) = -1 Then
      Dim fp As FormControlsPro_TYPE Ptr = GetFP()
      If fp Then
         '寻找属于 Frame 内的控件
         Dim zi As Long
         ReDim xidc(10)
         Dim mjiu As Rect, yjiu1 As Rect, yjiu2 As Rect
         SetRect(@yjiu1, fp->nLeft, fp->nTop, fp->nLeft + fp->nWidth, fp->nTop + fp->nHeight)
         '虚拟控件的情况
         Dim fp2 As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(m_hWndParent)
         While fp2
            If fp2->IDC > 0 And fp2->IDC <> m_IDC Then
               SetRect(@yjiu2, fp2->nLeft, fp2->nTop, fp2->nLeft + fp2->nWidth, fp2->nTop + fp2->nHeight)
               If ((yjiu1.Right - yjiu1.Left) * (yjiu1.bottom - yjiu1.top)) / ((yjiu2.Right - yjiu2.Left) * (yjiu2.bottom - yjiu2.top)) > 1 Then
                  '目标必须比本控件小
                  If IntersectRect(@mjiu, @yjiu1, @yjiu2) Then
                     '获取相交的矩形
                     If ((mjiu.Right - mjiu.Left) * (mjiu.bottom - mjiu.top)) / ((yjiu2.Right - yjiu2.Left) * (yjiu2.bottom - yjiu2.top)) > 0.80 Then
                        '其它控件在其内部占自身面积的80%以上
                        If zi > UBound(xidc) Then ReDim Preserve xidc(zi + 10)
                        xidc(zi) = fp2->IDC
                        zi       += 1
                     End If
                  End If
               End If
            End If
            fp2 = fp2->VrControls
         Wend
         '真实控件情况
         Dim dpi  As Single = DpiScaleF(1)
         Dim mWin As hWnd
         zi=0
         Do
            mWin = FindWindowEx(m_hWndParent, mWin, NULL, NULL)
            If mWin = 0 Then Exit Do
            GetWindowRect(mWin, @yjiu2)
            MapWindowPoints HWND_DESKTOP, m_hWndParent, Cast(LPPOINT, Varptr(yjiu2)), 2
            yjiu2.Left   /= dpi
            yjiu2.top    /= dpi
            yjiu2.Right  /= dpi
            yjiu2.bottom /= dpi
            If ((yjiu1.Right - yjiu1.Left) * (yjiu1.bottom - yjiu1.top)) / ((yjiu2.Right - yjiu2.Left) * (yjiu2.bottom - yjiu2.top)) > 1 Then
               '目标必须比本控件小
               If IntersectRect(@mjiu, @yjiu1, @yjiu2) Then
                  '获取相交的矩形
                  If ((mjiu.Right - mjiu.Left) * (mjiu.bottom - mjiu.top)) / ((yjiu2.Right - yjiu2.Left) * (yjiu2.bottom - yjiu2.top)) > 0.80 Then
                     Dim fp3 As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(mWin)
                     If fp3 <> 0 Then
                        If zi > UBound(zidc) Then ReDim Preserve zidc(zi + 10)
                        zidc(zi) = fp3->IDC
                        zi       += 1
                     End If
                  End If
               End If
            End If
         Loop
      End If
   End If
   
End Sub
Property Class_Frame.Enabled() As Boolean
   Dim fp As FormControlsPro_TYPE ptr = GetFP()
   If fp Then  ' 虚拟控件通用样式 样式结构：&H01020304  04 选项 &H1=允许 &H2=显示
      Return (fp->Style And &H1 )<>0
   End If
End Property
Property Class_Frame.Enabled(ByVal bValue As Boolean)
   Dim fp As FormControlsPro_TYPE Ptr = GetFP()
   If fp Then
      If bValue = ((fp->Style And &H1) <> 0) Then Return
      
      If bValue Then fp->Style Or= &H1 Else fp->Style And= Not &H1
      Dim i As Long
      If (fp->Style And &H4) <> 0 Then
         If UBound(xidc) > -1 Then
            ''同步所有在 Frame 内的控件
            Dim fp2 As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(m_hWndParent)
            While fp2
               For i = 0 To UBound(xidc)
                  If xidc(i) = 0 Then Exit For
                  If fp2->IDC = xidc(i) Then
                     If bValue Then fp2->Style Or= &H1 Else fp2->Style And= Not &H1
                  End If
               Next
               fp2 = fp2->VrControls
            Wend
         End If
         If UBound(zidc) > -1 Then
            Dim fid As Long
            Dim fpb As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(fp->hWndParent)
            If fpb Then fid = fpb->IDC
            
            '真实控件情况
            For i = 0 To UBound(zidc)
               If zidc(i) = 0 Then Exit For
               Dim mWin As .hWnd = GetDlgItem(m_hWndParent, zidc(i) + fid)
               If IsWindow(mWin) Then EnableWindow mWin, bValue
            Next
         End If
      End If
      This.Refresh
   End If
End Property
Property Class_Frame.Visible() As Boolean
   Dim fp As FormControlsPro_TYPE Ptr = GetFP()
   if fp then
      Return (fp->Style And &H2 )<>0 
   End If
End Property
Property Class_Frame.Visible(ByVal bValue As Boolean)
   Dim fp As FormControlsPro_TYPE Ptr = GetFP()
   If fp Then
      If bValue Then fp->Style Or= &H2 Else fp->Style And= Not &H2
      Dim i As Long
      If (fp->Style And &H4) <> 0 Then
         If UBound(xidc) > -1 Then
            ''同步所有在 Frame 内的控件
            Dim fp2 As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(m_hWndParent)
            While fp2
               For i = 0 To UBound(xidc)
                  If xidc(i) = 0 Then Exit For
                  If fp2->IDC = xidc(i) Then
                     If bValue Then fp2->Style Or= &H2 Else fp2->Style And= Not &H2
                  End If
               Next
               fp2 = fp2->VrControls
            Wend
         End If
         If UBound(zidc) > -1 Then
            Dim fid As Long
            Dim fpb As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(fp->hWndParent)
            If fpb Then fid = fpb->IDC            
            '真实控件情况
            For i = 0 To UBound(zidc)
               If zidc(i) = 0 Then Exit For
               Dim mWin As .hWnd = GetDlgItem(m_hWndParent, zidc(i)+fid)
               If IsWindow(mWin) Then
                  If bValue Then
                     ShowWindow(mWin, SW_SHOWNOACTIVATE)
                  Else
                     ShowWindow(mWin, SW_HIDE)
                  End If
               End If
            Next
         End If
      End If
      This.Refresh
      
   End If
End Property
Property Class_Frame.Frame() As Boolean
   Dim fp As FormControlsPro_TYPE Ptr = GetFP()
   If fp Then
      Return (fp->Style And &H4 )<>0 
   End If
End Property
Property Class_Frame.Frame(ByVal bValue As BOOLEAN)
   Dim fp As FormControlsPro_TYPE Ptr = GetFP()
   If fp Then
      If bValue Then fp->Style Or= &H4 Else fp->Style And= Not &H4
   End If
End Property
Property Class_Frame.Caption() As StringW
   Dim fp As FormControlsPro_TYPE ptr = GetFP()
   if fp then
      Return fp->nText
   end if
End Property
Property Class_Frame.Caption(sText As WString)
   Dim fp As FormControlsPro_TYPE ptr = GetFP()
   If fp Then
      fp->nText = sText
      This.Refresh
   end if
End Property
Property Class_Frame.TextAlign() As Long  
   Dim fp As FormControlsPro_TYPE ptr = GetFP()
   if fp then
      Return (fp->Style And &HFF000000) Shr 24
   End If
End Property
Property Class_Frame.TextAlign(bValue As Long)
   Dim fp As FormControlsPro_TYPE ptr = GetFP()
   if fp then
      Dim sy As UInteger = bValue
      if sy > 5 then sy = 5
      fp->Style = (fp->Style And &H00FFFFFF) Or (sy Shl 24)
      This.Refresh
   End If
End Property
Property Class_Frame.BackColor() As Long    
   Dim fp As FormControlsPro_TYPE Ptr = GetFP()
   if fp then
      Dim cc As Long = GetCodeColorGDI(fp->BackColor,GetSysColor(COLOR_BTNFACE))
   
      Return cc      
   End If
End Property
Property Class_Frame.BackColor(ByVal nColor As Long)
   Dim fp As FormControlsPro_TYPE ptr = GetFP()
   If fp Then
      fp->BackColor = nColor Or &HFF000000 '增加 A通道，不透明，不然是全透明 
      This.Refresh
   End If
End Property
Property Class_Frame.ForeColor() As Long    
   Dim fp As FormControlsPro_TYPE ptr = GetFP()
   if fp then
      Dim cc As Long = GetCodeColorGDI(fp->ForeColor,GetSysColor(COLOR_BTNTEXT))
      Return cc      
   End If
End Property
Property Class_Frame.ForeColor(ByVal nColor As Long)
   Dim fp As FormControlsPro_TYPE Ptr = GetFP()
   if fp then
      fp->ForeColor = nColor Or &HFF000000 '增加 A通道，不透明，不然是全透明 
      This.Refresh
   End If
End Property
Property Class_Frame.BorderColor() As Long    
   Dim fp As FormControlsPro_TYPE Ptr = GetFP()
   If fp Then
      Dim cc As Long = GetCodeColorGDI(fp->CtlData(0),GetSysColor(COLOR_WINDOWTEXT))
      Return cc        
   End If
End Property
Property Class_Frame.BorderColor(ByVal nColor As Long)
   Dim fp As FormControlsPro_TYPE Ptr = GetFP()
   if fp then
      fp->CtlData(0) = nColor Or &HFF000000 '增加 A通道，不透明，不然是全透明       
      This.Refresh
   End If
End Property
Property Class_Frame.BackColorGDIplue() As ARGB    
   Dim fp As FormControlsPro_TYPE ptr = GetFP()
   if fp then
      Dim cc As Long = GetCodeColorGDIplue(fp->BackColor)
      If cc = 0 Then
         cc = GetSysColor(COLOR_BTNFACE)
         Dim b As UByte Ptr = Cast(Any Ptr, @cc ) 'GDI颜色到GDI+颜色转换
         cc = RGBA(b[0], b[1], b[2], &HFF)  
      End if
      Return cc      
   End If
End Property
Property Class_Frame.BackColorGDIplue(ByVal nColor As ARGB)
   Dim fp As FormControlsPro_TYPE ptr = GetFP()
   if fp then
      Dim b As UByte Ptr = Cast(Any Ptr, @nColor )
      Dim c As Long = BGRA(b[2], b[1], b[0], b[3])  'GDI+ 样式内存结构 BGRA  VFB 里内存结构 RGBA（主要为兼容GDI，去掉A就是GDI色）
      fp->BackColor = c
      This.Refresh
   End If
End Property
Property Class_Frame.ForeColorGDIplue() As ARGB    
   Dim fp As FormControlsPro_TYPE Ptr = GetFP()
   if fp then
      Dim cc As Long = GetCodeColorGDIplue(fp->ForeColor)
      if cc = 0 then
         cc = GetSysColor(COLOR_BTNTEXT)
         Dim b As UByte Ptr = Cast(Any Ptr, @cc ) 'GDI颜色到GDI+颜色转换
         cc = RGBA(b[0], b[1], b[2], &HFF)  
      End If
      Return cc      
   End If
End Property
Property Class_Frame.ForeColorGDIplue(ByVal nColor As ARGB)
   Dim fp As FormControlsPro_TYPE ptr = GetFP()
   if fp then
      Dim b As UByte Ptr =  Cast(Any Ptr, @nColor )
      Dim c As Long = BGRA(b[2], b[1], b[0], b[3])  'GDI+ 样式内存结构 BGRA  VFB 里内存结构 RGBA（主要为兼容GDI，去掉A就是GDI色）
      fp->ForeColor = c
      This.Refresh
   End If
End Property
Property Class_Frame.BorderColorGDIplue() As ARGB    
   Dim fp As FormControlsPro_TYPE Ptr = GetFP()
   If fp Then
      Dim cc As Long = GetCodeColorGDIplue(fp->CtlData(0))
      if cc = 0 then
         cc = GetSysColor(COLOR_WINDOWTEXT)
         Dim b As UByte Ptr = Cast(Any Ptr, @cc ) 'GDI颜色到GDI+颜色转换
         cc = RGBA(b[0], b[1], b[2], &HFF)  
      End if
      Return cc      
   End If
End Property
Property Class_Frame.BorderColorGDIplue(ByVal nColor As ARGB)
   Dim fp As FormControlsPro_TYPE Ptr = GetFP()
   If fp Then
      Dim b As UByte Ptr = Cast(Any Ptr, @nColor )
      Dim c As Long = BGRA(b[2], b[1], b[0], b[3])  'GDI+ 样式内存结构 BGRA  VFB 里内存结构 RGBA（主要为兼容GDI，去掉A就是GDI色）      
      fp->CtlData(0) = c
      This.Refresh
   End If
End Property
Property Class_Frame.BorderWidth() As Long  '样式结构：&H12345678  12主样式 34填充 5宽度   678 选项 &H1=允许 &H2=显示
   Dim fp As FormControlsPro_TYPE ptr = GetFP()
   if fp then
      Return (fp->Style And &H0000F000) Shr 12
   End If
End Property
Property Class_Frame.BorderWidth(bValue As Long)
   Dim fp As FormControlsPro_TYPE Ptr = GetFP()
   if fp then
      Dim sy As UInteger = bValue
      if sy > 15 then sy = 15
      fp->Style = (fp->Style and &HFFFF0FFF) Or (sy Shl 12)
      This.Refresh
   End If
End Property
Property Class_Frame.Fillet() As Long  '样式结构：&H12345678  12主样式 34填充 5宽度   678 选项 &H1=允许 &H2=显示
   Dim fp As FormControlsPro_TYPE Ptr = GetFP()
   If fp Then
      Return (fp->Style And &H00FF0000) Shr 16
   End If
End Property
Property Class_Frame.Fillet(bValue As Long)
   Dim fp As FormControlsPro_TYPE ptr = GetFP()
   if fp then
      Dim sy As UInteger = bValue
      if sy > 9 then sy = 9
      fp->Style = (fp->Style And &HFF00FFFF) Or (sy Shl 16)
      This.Refresh
   End If
End Property
Property Class_Frame.Font() As String
   Dim fp As FormControlsPro_TYPE ptr = GetFP()
   if fp then   
      Return fp->nFont  
   End If
End Property
Property Class_Frame.Font(nFont As String)
   Dim fp As FormControlsPro_TYPE ptr = GetFP()
   if fp then
      fp->nFont = nFont
      This.Refresh
   end if
End Property
Sub Class_Frame.Drawing(gg As yGDI, hWndForm As hWnd, nBackColor As Long)
   m_hWndParent = hWndForm
   Dim fp As FormControlsPro_TYPE ptr = GetFP()
   if fp = 0 then return
   If (fp->Style And &H2) = 0 Then Return
   Dim As Long nStyles = (fp->Style And &HFF000000) Shr 24, nFillet = (fp->Style And &H00FF0000) Shr 16, _
      nBorderWidth = (fp->Style And &H0000F000) Shr 12, x, y, w, h, zh, fc, bc
   x = fp->nLeft : y = fp->nTop : w = fp->nWidth : h = fp->nHeight
   SetBkMode gg.m_Dc, 0 '设置这个后，画上的字是透明的
   fc = GetCodeColorGDI(fp->ForeColor)
   If fc = -1 Then fc = GetSysColor(COLOR_WINDOWTEXT)
   bc = GetCodeColorGDI(fp->BackColor)
   If bc = -1 Then bc = nBackColor
   If bc = -1 Then bc = GetSysColor(COLOR_BTNFACE)
   
   Dim tBC As Long = GetCodeColorGDIplue(fp->CtlData(2)) '标题背景色
   
   Dim As Long lFormat
   Select Case nStyles
      Case 1 '居中
         lFormat = DT_CENTER Or DT_TOP
      Case 0 ' 左对齐
         lFormat = DT_LEFT Or DT_TOP
      Case 2 '右对齐
         lFormat = DT_RIGHT Or DT_TOP
   End Select
   lFormat = lFormat Or DT_SINGLELINE Or DT_EXPANDTABS
   Dim oFont  As HGDIOBJ = SelectObject(gg.m_Dc, gFLY_GetFontHandles(fp->nFont))
   Dim CH_E998B4E5BDB1E889B2_ As Long    = GetCodeColorGDIplue(fp->CtlData(3)), i As Long, mshadowV As Long = fp->CtlData(4)
   
   Select Case fp->CtlData(1) '卡片样式
      Case 0
         Dim tt As StringW = WStr(" ") & fp->nText & " "
         If LenW(fp->nText) Then zh = gg.DrawTextS(x + nFillet + nBorderWidth + 1, y, w -20, h, tt, lFormat Or DT_CALCRECT) / DpiScaleF(1)
         zh /= 2
         If  CH_E998B4E5BDB1E889B2_<>0 And mshadowV>0  Then
            gg.GpBrush 0
            For i As Long = 9 To 1 Step -1
               gg.GpPen i *mshadowV, (CH_E998B4E5BDB1E889B2_ And &H00FFFFFF) Or (((10 - i) * 2) Shl 24)
               gg.GpDrawCircleFrame x, y + zh, w, h - zh, nFillet * 2, nFillet * 2
            Next
         End If
         gg.GpPen nBorderWidth, GetCodeColorGDIplue(fp->CtlData(0))
         gg.GpBrush GetCodeColorGDIplue(fp->BackColor)
         
         gg.GpDrawCircleFrame x, y + zh, w, h - zh, nFillet * 2, nFillet * 2
         gg.SetColor fc, bc
         If LenW(fp->nText) Then gg.DrawTextS(x + nFillet + nBorderWidth + 1, y, w -20, h, tt, lFormat)
      Case 1, 2
         If  CH_E998B4E5BDB1E889B2_<>0 And mshadowV>0  Then
            gg.GpBrush 0
            For i As Long = 9 To 1 Step -1
               gg.GpPen i *mshadowV, (CH_E998B4E5BDB1E889B2_ And &H00FFFFFF) Or (((10 - i) * 2) Shl 24)
               gg.GpDrawCircleFrame x, y, w, h, nFillet * 2, nFillet * 2
            Next
         End If
         gg.GpPen 0, 0
         gg.GpBrush GetCodeColorGDIplue(fp->BackColor)
         gg.GpDrawCircleFrame x, y, w, h, nFillet * 2, nFillet * 2
         
         gg.GpBrush GetCodeColorGDIplue(fp->CtlData(2))
         zh = gg.GetTextHeight(fp->nText) + 10
         gg.GpDrawCircleFrame x, y, w, zh + nBorderWidth, nFillet * 2, nFillet * 2, 1 Or 4
         gg.GpPen nBorderWidth, GetCodeColorGDIplue(fp->CtlData(0))
         gg.GpBrush 0
         gg.GpDrawCircleFrame x, y, w, h, nFillet * 2, nFillet * 2
         If fp->CtlData(1) = 2 Then gg.GpDrawLine(x, y + zh + nBorderWidth, x + w, y + zh + nBorderWidth)
         gg.SetColor fc
         If LenW(fp->nText) Then gg.DrawTextS(x + 10 + nBorderWidth / 2, y + 5 + nBorderWidth / 2, w -20 - nBorderWidth, zh, fp->nText, lFormat)
      Case 3
         If  CH_E998B4E5BDB1E889B2_<>0 And mshadowV>0  Then
            gg.GpBrush 0
            For i As Long = 9 To 1 Step -1
               gg.GpPen i *mshadowV, (CH_E998B4E5BDB1E889B2_ And &H00FFFFFF) Or (((10 - i) * 2) Shl 24)
               gg.GpDrawCircleFrame x, y, w, h, nFillet * 2, nFillet * 2
            Next
         End If
         
         gg.GpPen 0, 0
         gg.GpBrush GetCodeColorGDIplue(fp->BackColor)
         gg.GpDrawCircleFrame x, y, w, h, nFillet * 2, nFillet * 2
         gg.GpBrush GetCodeColorGDIplue(fp->CtlData(2))
         zh = gg.GetTextHeight(fp->nText) + 10
         gg.GpDrawCircleFrame x, y, 5 + nBorderWidth / 2, h, nFillet * 2, nFillet * 2, 1 Or 2
         gg.GpPen nBorderWidth, GetCodeColorGDIplue(fp->CtlData(0))
         gg.GpBrush 0
         gg.GpDrawCircleFrame x, y, w, h, nFillet * 2, nFillet * 2
         
         gg.SetColor fc
         If LenW(fp->nText) Then gg.DrawTextS(x + 10 + nBorderWidth / 2, y + 5 + nBorderWidth / 2, w -20 - nBorderWidth, zh, fp->nText, lFormat)
         
         
   End Select
   
   
   SetBkMode gg.m_Dc, 1 '设置这个后，画上的字是透明的
   SelectObject(gg.m_Dc, oFont)
   
   
End Sub
Sub Class_Frame.Move(ByVal nLeft As Long, ByVal nTop As Long, ByVal nWidth As Long = 0, ByVal nHeight As Long = 0)
   Dim fp As FormControlsPro_TYPE Ptr = GetFP()
   If fp Then
      ''同步所有在 Frame 内的控件
      Dim mjiu As Rect, yjiu1 As Rect, yjiu2 As Rect
      SetRect(@yjiu1, fp->nLeft, fp->nTop, fp->nLeft + fp->nWidth, fp->nTop + fp->nHeight)
      Dim As Long x, y
      y         = DpiUnScaleI(nTop)  - fp->nTop
      x         = DpiUnScaleI(nLeft) - fp->nLeft
      fp->nTop  = DpiUnScaleI(nTop)
      fp->nLeft = DpiUnScaleI(nLeft)
      If nWidth <> 0  Then fp->nWidth  = DpiUnScaleI(nWidth)
      If nHeight <> 0 Then fp->nHeight = DpiUnScaleI(nHeight)
      Dim i As Long
      If (fp->Style And &H4) <> 0 Then
         If UBound(xidc) > -1 Then
            ''同步所有在 Frame 内的控件
            Dim fp2 As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(m_hWndParent)
            While fp2
               For i = 0 To UBound(xidc)
                  If xidc(i) = 0 Then Exit For
                  If fp2->IDC = xidc(i) Then
                     fp2->nTop  += y
                     fp2->nLeft += x
                  End If
               Next
               fp2 = fp2->VrControls
            Wend
         End If
         If UBound(zidc) > -1 Then
            Dim fid As Long
            Dim fpb As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(fp->hWndParent)
            If fpb Then fid = fpb->IDC
            '真实控件情况
            Dim dpi As Single = DpiScaleF(1)
            For i = 0 To UBound(zidc)
               If zidc(i) = 0 Then Exit For
               Dim mWin As .hWnd = GetDlgItem(m_hWndParent, zidc(i)+fid)
               If IsWindow(mWin) Then
                  GetWindowRect(mWin, @yjiu2)
                  MapWindowPoints HWND_DESKTOP, m_hWndParent, Cast(LPPOINT, Varptr(yjiu2)), 2
                  yjiu2.Left   /= dpi 'VFB 内部记录的是响应DPI的数值，就是永远是 DPI=100%时的数值
                  yjiu2.top    /= dpi
                  yjiu2.Right  /= dpi
                  yjiu2.bottom /= dpi
                  yjiu2.Left   += x
                  yjiu2.top    += y
                  SetWindowPos(mWin, 0, yjiu2.Left *dpi, yjiu2.top *dpi, nWidth, nHeight, SWP_NOZORDER Or SWP_NOACTIVATE Or SWP_NOSIZE)
                  Dim fp3 As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(mWin)
                  If fp3 Then
                     fp3->nLeft = yjiu2.Left 'VFB 内部记录的是响应DPI的数值，就是永远是 DPI=100%时的数值
                     fp3->nTop  = yjiu2.top
                  End If
               End If
            Next
         End If
      End If
      This.Refresh
      
   End If
End Sub

Property Class_Frame.Style() As Long '返回属性 
   Dim fp As FormControlsPro_TYPE Ptr = GetFP()
   If fp Then
     Return fp->CtlData(1) 
   End If
End Property
Property Class_Frame.Style(bValue As Long)'给属性赋值 
   Dim fp As FormControlsPro_TYPE Ptr = GetFP()
   If fp Then
      fp->CtlData(1) = bValue
      This.Refresh
   End If
End Property
Property Class_Frame.titleBackColor() As Long    
   Dim fp As FormControlsPro_TYPE Ptr = GetFP()
   If fp Then
      Dim cc As Long = GetCodeColorGDI(fp->CtlData(2),GetSysColor(COLOR_WINDOWTEXT))
      Return cc        
   End If
End Property
Property Class_Frame.titleBackColor(ByVal nColor As Long)
   Dim fp As FormControlsPro_TYPE ptr = GetFP()
   if fp then
      fp->CtlData(2) = nColor Or &HFF000000 '增加 A通道，不透明，不然是全透明       
      This.Refresh
   End If
End Property
Property Class_Frame.titleBackColorGDIplue() As ARGB    
   Dim fp As FormControlsPro_TYPE Ptr = GetFP()
   If fp Then
      Dim cc As Long = GetCodeColorGDIplue(fp->CtlData(2))
      if cc = 0 then
         cc = GetSysColor(COLOR_WINDOWTEXT)
         Dim b As UByte Ptr = Cast(Any Ptr, @cc ) 'GDI颜色到GDI+颜色转换
         cc = RGBA(b[0], b[1], b[2], &HFF)  
      End if
      Return cc      
   End If
End Property
Property Class_Frame.titleBackColorGDIplue(ByVal nColor As ARGB)
   Dim fp As FormControlsPro_TYPE Ptr = GetFP()
   If fp Then
      Dim b As UByte Ptr = Cast(Any Ptr, @nColor )
      Dim c As Long = BGRA(b[2], b[1], b[0], b[3])  'GDI+ 样式内存结构 BGRA  VFB 里内存结构 RGBA（主要为兼容GDI，去掉A就是GDI色）      
      fp->CtlData(2) = c
      This.Refresh
   End If
End Property
Property Class_Frame.shadowColor() As Long    
   Dim fp As FormControlsPro_TYPE Ptr = GetFP()
   If fp Then
      Dim cc As Long = GetCodeColorGDI(fp->CtlData(3),GetSysColor(COLOR_WINDOWTEXT))
      Return cc        
   End If
End Property
Property Class_Frame.shadowColor(ByVal nColor As Long)
   Dim fp As FormControlsPro_TYPE ptr = GetFP()
   if fp then
      fp->CtlData(3) = nColor Or &HFF000000 '增加 A通道，不透明，不然是全透明       
      This.Refresh
   End If
End Property
Property Class_Frame.shadowColorGDIplue() As ARGB    
   Dim fp As FormControlsPro_TYPE Ptr = GetFP()
   If fp Then
      Dim cc As Long = GetCodeColorGDIplue(fp->CtlData(3))
      if cc = 0 then
         cc = GetSysColor(COLOR_WINDOWTEXT)
         Dim b As UByte Ptr = Cast(Any Ptr, @cc ) 'GDI颜色到GDI+颜色转换
         cc = RGBA(b[0], b[1], b[2], &HFF)  
      End if
      Return cc      
   End If
End Property
Property Class_Frame.shadowColorGDIplue(ByVal nColor As ARGB)
   Dim fp As FormControlsPro_TYPE Ptr = GetFP()
   If fp Then
      Dim b As UByte Ptr = Cast(Any Ptr, @nColor )
      Dim c As Long = BGRA(b[2], b[1], b[0], b[3])  'GDI+ 样式内存结构 BGRA  VFB 里内存结构 RGBA（主要为兼容GDI，去掉A就是GDI色）      
      fp->CtlData(3) = c
      This.Refresh
   End If
End Property
Property Class_Frame.shadow() As Long    
   Dim fp As FormControlsPro_TYPE Ptr = GetFP()
   If fp Then
      Return fp->CtlData(4)       
   End If
End Property
Property Class_Frame.shadow(ByVal v As Long)
   Dim fp As FormControlsPro_TYPE ptr = GetFP()
   if fp then
      fp->CtlData(4) = v       
      This.Refresh
   End If
End Property


