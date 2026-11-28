'-----------------------------------------------------------------------------
' 由 VisualFreeBasic 6.0.5 生成的源代码
' 生成时间：2026年07月25日 16时54分22秒
' 更多信息请访问 www.yfvb.com 
'-----------------------------------------------------------------------------

#libpath "K:\VISUAL~1.0(\Libs\System\window9\Lib\32"
Function gFLY_GetFontHandles(mFont As String) As HFONT '由字体字符，返回字体句柄
   DimS gFLY_FontNames() As String ,gFLY_FontHandles() As HFONT
   Dim As Long i,u=UBound(gFLY_FontNames),aa =-1
   If u > -1 Then
      For i = 0 To u
         If gFLY_FontNames(i) = mFont Then
            Return gFLY_FontHandles(i)
         End If
      Next
   End If
   aa = u + 1
   ReDim Preserve gFLY_FontNames(aa), gFLY_FontHandles(aa)
   gFLY_FontNames(aa) = mFont
   Dim pvv(5) As String, ff As Long, zz As String = mFont
   For i = 0 To 5
      ff = instr(zz, ",")
      if ff = 0 then
         pvv(i) = Trim(zz)
         Exit For
      End If
      pvv(i) = Trim(.Left(zz, FF -1))
      zz = Mid(zz, ff + 1)
   Next
   if valint(pvv(1)) = 0 then pvv(1) = "9"
   If Len(pvv(0)) = 0 Then pvv(0) = "SimSun" '宋体
   gFLY_FontHandles(aa) = W9CreateFont(pvv(0), ValInt(pvv(1)), -1, IIf(ValInt(pvv(2)) = 0, FW_NORMAL, FW_BOLD), ValInt(pvv(3)), ValInt(pvv(4)), ValInt(pvv(5)))

   If gFLY_FontHandles(aa) = 0 Then  '创建失败
      aa -= 1
      ReDim Preserve gFLY_FontNames(aa), gFLY_FontHandles(aa)
      Return 0
   End If
   Function = gFLY_FontHandles(aa)
End Function
Function GetCodeColorGDI(coColor As Long, defaultColor As Long = -1) As Long  '把控件特殊颜色值，转换为 GDI 色  ,返回-1 为不使用或默认
   '格式：&H01020304  02.03.04为7F时，01值0到30是系统色（25为不使用）其它时候是A通道，GDI+需要 02 04 里值对调
  If (&H00FFFFFF And coColor) = &H7F7F7F Then
      Dim f As Long = Cast(UInteger, (&HFF000000 And coColor)) Shr 24
      If f = 25 Then Return defaultColor   '不使用或默认值 
      If f < 31 Then 
          Return GetSysColor(f)  
      End If  
  End If
  Function = (&H00FFFFFF And coColor) '去掉 A 通道
End Function
Function GetCodeColorGDIplue(coColor As Long, defaultColor As Long = 0) As Long  '把控件特殊颜色值，转换为 GDI+ 色  ,返回0 为不使用或默认
 '格式：&H01020304  02.03.04为7F时，01值0到30是系统色（25为不使用）其它时候是A通道，GDI+需要 02 04 里值对调  
  Dim tColor As Long = coColor 
  If (&H00FFFFFF And coColor) = &H7F7F7F Then
      Dim f As Long = Cast(UInteger, (&HFF000000 And coColor)) Shr 24
      If f = 25 Then Return defaultColor  ' 不使用或默认值 
      If f < 31 Then 
          tColor = GetSysColor(f) Or &HFF000000 '增加 A通道，不透明，不然是全透明  
      End If  
  End If 
  '因为保存的是GDI 的颜色，GDI+ 需要调换
  Dim As UInteger c1 =(&H00FF0000 And tColor),c2 = (&H000000FF And tColor) ,c3 =(&HFF00FF00 And tColor)
  c1 Shr= 16
  c2 Shl= 16 
  Function = c1 Or c2 Or c3  
End Function
Function FLY_ResourceToIcon(ByVal ResImg As String) As HICON '资源获取图标句柄
   Dim nIcon As HICON
   Dim ffi   As Long = InStr(ResImg ,"|")
   if ffi > 0 Then ResImg = Mid(ResImg ,ffi + 1)
   if Left(ResImg ,7) = "BITMAP_" Then
      Dim nBmp As HBITMAP = LoadImageA(app.hInstance ,ResImg ,IMAGE_BITMAP ,0 ,0 ,LR_DEFAULTCOLOR)
      Dim po   As ICONINFO
      po.fIcon    = True
      po.hbmColor = nBmp
      po.hbmMask  = nBmp
      nIcon       = CreateIconIndirect(@po)
      DeleteObject nBmp
   ElseIf Left(ResImg ,5) = "ICON_" Or ResImg = "AAAAA_APPICON" Then
      nIcon = LoadImageA(app.hInstance ,ResImg ,IMAGE_ICON ,0 ,0 ,LR_DEFAULTCOLOR) '从资源里加载图标
   Else 
      nIcon = CreateIconOrCursorFromBitmap(LoadImageFromResourceA(StrPtr(ResImg))) 'AfxGdipIconFromRes(App.HINSTANCE ,ResImg)
   End if
   Function = nIcon
End Function
' =====================================================================================
' 根据Jose Roca的代码
' 为窗口的整个客户区域创建标准工具提示。
' 参数:
' - hwnd = 窗口句柄
' - strTooltipText = 工具提示文本
' - bBalloon = 气球提示 (TRUE or FALSE)
' 返回值:
'   工具提示控件的句柄
' =====================================================================================
Function FF_AddTooltip(hWndForm As hWnd, strTooltipText As WString, bBalloon As Long, X As Long = 0, Y As Long = 0, W As Long = 0, H As Long = 0) As hWnd
   
   If hWndForm = 0 Then Exit Function
   
   Dim hwndTT AS HWND
   Dim dwStyle As Long
   
   dwStyle = WS_POPUP Or TTS_NOPREFIX Or TTS_ALWAYSTIP
   IF bBalloon THEN dwStyle = dwStyle OR TTS_BALLOON
   hwndTT = CreateWindowExW(WS_EX_TOPMOST, "tooltips_class32", "", dwStyle, 0, 0, 0, 0, 0, Cast(HMENU, NULL), 0, ByVal Cast(LPVOID, NULL))
   
   If hwndTT = 0 Then Exit Function
   'SetWindowPos(hwndTT, null, 100, 100, 0, 0,  SWP_NOSIZE Or SWP_NOZORDER Or SWP_NOACTIVATE)
   
   Dim tti As TTTOOLINFOW
   tti.cbSize = SizeOf(tti)
   tti.uFlags = TTF_SUBCLASS
   tti.hWnd = hWndForm
   tti.hinst = GetModuleHandle(ByVal NULL)
   
   GetClientRect(hWndForm, Varptr(tti.Rect))
   tti.Rect.Left = x
   tti.rect.top = y
   if w > 0 then tti.rect.Right = x + w
   if h > 0 then tti.rect.bottom = y + h
   '// 字符串的长度不能超过80个字符，包括终止的空值
   tti.uId = 0
   Dim ff As Long = InStr(strTooltipText, WChr(13, 10) )
   if ff Then
      tti.lpszText =Cast(LPWSTR, Cast(UInteger, @strTooltipText) + ff * 2 + 2) 
      SendMessageW hwndTT, TTM_ADDTOOLW, 0, Cast(LPARAM, Varptr(tti))
      Dim nw As WString * 100 = Left(strTooltipText,ff-1)
      SendMessageW hwndTT, TTM_SETTITLEW, 0, Cast(LPARAM, @nw)
   Else
      tti.lpszText = @strTooltipText
      SendMessageW hwndTT, TTM_ADDTOOLW, 0, Cast(lParam, Varptr(tti))
   End if

   
   Function = hwndTT
   
End Function
Function FLY_DoMessagePump(ByVal ShowModalFlag As Long, ByVal hWndForm As HWND, ByVal hWndParent As HWND, ByVal nFormShowState As Long, ByVal IsMDIForm As Long) As HWND
   '如果这是一个MDI子窗体，那么它不能显示为模态。

   If (GetWindowLongPtr(hWndForm, GWL_EXSTYLE) And WS_EX_MDICHILD) = WS_EX_MDICHILD Then ShowModalFlag = False
   If (GetWindowLongPtr(hWndForm, GWL_EXSTYLE) And WS_EX_NOACTIVATE) = WS_EX_NOACTIVATE And nFormShowState = SW_SHOWNORMAL Then nFormShowState = SW_SHOWNOACTIVATE
   If ShowModalFlag = True Then '模式窗口，进入消息循环处理
      '确定活动控件的顶层窗口
      While (GetWindowLongPtr(hWndParent, GWL_STYLE) And WS_CHILD) <> 0
         hWndParent = GetParent(hWndParent)
         If IsWindow(hWndParent) = 0 Then Exit While
         If (GetWindowLongPtr(hWndParent, GWL_EXSTYLE) And WS_EX_MDICHILD) <> 0 Then Exit While
      Wend
      
      '为父窗体禁用鼠标和键盘输入
      If IsWindow(hWndParent) Then EnableWindow(hWndParent, False)
      ShowWindow(hWndForm, nFormShowState)
      UpdateWindow(hWndForm)
      '主消息循环：
      Dim uMsg        As MSG
      Dim zTempString As ZString * MAX_PATH
      '获取系统版本号
      Dim vi As OSVERSIONINFO, bil As Long
      vi.dwOsVersionInfoSize = SizeOf(OSVERSIONINFO)
      GetVersionEx @vi
      If vi.dwPlatformId = VER_PLATFORM_WIN32_NT Then
         bil = vi.dwMajorVersion * 10 + vi.dwMinorVersion
      End If
      Dim moua As Point, mouh As hWnd
      
      '消息循环开始
      Do
         Var ev = Waitevent()
         Select Case ev
            Case EventClose
               ' 关闭主窗口才退出程序
               Close_Window(Eventhwnd()) ' 关闭副窗口：安全销毁，释放资源（防内存泄漏）
               If Eventhwnd() = hWndForm Then Exit Do
         End Select
         If IsWindow(hWndForm) = False Then Exit Do
      Loop
      'Do While GetMessage(@uMsg, NULL, 0, 0)
      '   If FF_PUMPHOOK(uMsg) = 0 Then
      '      If IsMDIForm = True Then
      '         If TranslateMDISysAccel(hWndForm, @uMsg) <> 0 Then Continue Do
      '      End If
      '      If bil < 62 AndAlso uMsg.message = WM_MOUSEWHEEL Then
      '         'WIn7 鼠标滚轮只在当前焦点窗口，WIn10系统是鼠标在什么窗口上滚轮在什么窗口
      '         GetCursorPos(@moua)
      '         mouh = WindowFromPoint(moua)
      '         If mouh <> uMsg.hWnd Then
      '            PostMessage(mouh, WM_MOUSEWHEEL, uMsg.wParam, uMsg.lParam)
      '            Continue Do
      '         End If
      '      End If
      '      If IsDialogMessageW(hWndForm, @uMsg) = 0 Then
      '         TranslateMessage @uMsg
      '         DispatchMessage @uMsg
      '      End If
      '   End If
      '   If IsWindow(hWndForm) = False Then Exit Do ' 如果窗口被销毁，则退出模态消息循环（重要）。
      'Loop
      Function        = Cast(hWnd, Cast(LONG_PTR, App.ReturnValue))
      App.ReturnValue = 0
   Else
      ShowWindow hWndForm, nFormShowState
      Function = hWndForm
   End If
End Function

Sub FLY_VFB_Layout_hWndForm(hWndForm As HWND) '处理控件布局
   DIM rcParent AS RECT, rcChild AS RECT
   DIM x        AS LONG, y       AS LONG, xWidth AS LONG, yHeight AS LONG
   GetClientRect(hWndForm, @rcParent)
   rcParent.Right  = DpiUnScaleI(rcParent.Right) ' 为自动响应DPI，全部调整为 100%DPI 时的数值
   rcParent.Bottom = DpiUnScaleI(rcParent.Bottom)
   '真实控件
   Dim zWnd  As HWND = GetWindow(hWndForm, GW_CHILD)
   Dim nHDWP As HDWP = BeginDeferWindowPos(1) '同时更新控件位置
   While zWnd
      Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(zWnd)
      If fp <> 0 AndAlso fp->anchor > 0 Then
         GetWindowRect(zWnd, @rcChild)
         FLY_VFB_Layout_Handle(fp, rcParent.Right, rcParent.Bottom, DpiUnScaleI(rcChild.Right - rcChild.Left), DpiUnScaleI(rcChild.Bottom - rcChild.Top), x, y, xWidth, yHeight)
         fp->nLeft   = x
         fp->nTop    = y
         fp->nWidth  = xWidth
         fp->nHeight = yHeight
         nHDWP       = DeferWindowPos(nHDWP, zWnd, 0, DpiScaleI(x), DpiScaleI(y), DpiScaleI(xWidth), DpiScaleI(yHeight), SWP_NOZORDER Or SWP_NOACTIVATE)
      End If
      zWnd = GetWindow(zWnd, GW_HWNDNEXT)
   Wend
   
   '虚拟控件
   Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(hWndForm)
   While fp '
      If fp->anchor > 0 Then
         if fp->CtrlFocus Then '非 CW创建的控件，因为不 fp 指针不内置入窗口，真实控件查不到
            GetWindowRect(fp->CtrlFocus, @rcChild)
            FLY_VFB_Layout_Handle(fp, rcParent.Right, rcParent.Bottom, DpiUnScaleI(rcChild.Right - rcChild.Left), DpiUnScaleI(rcChild.Bottom - rcChild.Top), x, y, xWidth, yHeight)
            nHDWP = DeferWindowPos(nHDWP, fp->CtrlFocus, 0, DpiScaleI(x), DpiScaleI(y), DpiScaleI(xWidth), DpiScaleI(yHeight), SWP_NOZORDER Or SWP_NOACTIVATE)
         Else
            FLY_VFB_Layout_Handle(fp, rcParent.Right, rcParent.Bottom, fp->nWidth, fp->nHeight, x, y, xWidth, yHeight)
         End if
         fp->nLeft   = x
         fp->nTop    = y
         fp->nWidth  = xWidth
         fp->nHeight = yHeight
      End if
      Dim sfp As FormControlsPro_TYPE Ptr = fp->VrControls
      fp = sfp
   Wend
   EndDeferWindowPos nHDWP
End Sub

Sub FLY_VFB_Layout_Handle(fp As FormControlsPro_TYPE Ptr, pWidth As Long, pHeight As Long, nWidth As Long, nHeight As Long, ByRef x As Long, ByRef y As Long, ByRef xWidth As Long, ByRef yHeight As Long)
   '处理控件布局
   x = 0 : y = 0 : xWidth = 0 : yHeight = 0
   If fp->nParentFormWidth = 0 AndAlso fp->nParentFormHeight = 0 Then
      fp->nParentFormWidth  = pWidth
      fp->nParentFormHeight = pHeight
      fp->nOrgWidth         = nWidth
      fp->nOrgHeight        = nHeight
      fp->nOrgLeft          = fp->nLeft
      fp->nOrgTop           = fp->nTop
   End If
   Select Case fp->anchor
      Case 0 'AFX_ANCHOR_NONE
         x       = fp->nLeft
         y       = fp->nTop
         xWidth  = nWidth
         yHeight = nHeight
      Case 1 'AFX_ANCHOR_WIDTH
         x       = fp->nLeft
         y       = fp->nTop
         xWidth  = max(pWidth - fp->nLeft - fp->nRight, 0)
         yHeight = nHeight
      CASE 2 'AFX_ANCHOR_RIGHT
         x       = pWidth - nWidth - fp->nRight
         y       = fp->nTop
         xWidth  = nWidth
         yHeight = nHeight
      CASE 3 'AFX_ANCHOR_CENTER_HORZ
         x       = (pWidth \ 2) + fp->centerX
         y       = fp->nTop
         xWidth  = nWidth
         yHeight = nHeight
      CASE 4 'AFX_ANCHOR_HEIGHT
         x       = fp->nLeft
         y       = fp->nTop
         xWidth  = nWidth
         yHeight = MAX(pHeight - fp->nTop - fp->nBottom, 0)
      CASE 5 'AFX_ANCHOR_HEIGHT_WIDTH
         x       = fp->nLeft
         y       = fp->nTop
         xWidth  = MAX(pWidth - fp->nLeft - fp->nRight, 0)
         yHeight = MAX(pHeight - fp->nTop - fp->nBottom, 0)
      CASE 6 'AFX_ANCHOR_HEIGHT_RIGHT
         x       = pWidth - nWidth - fp->nRight
         y       = fp->nTop
         xWidth  = nWidth
         yHeight = MAX(pHeight - fp->nTop - fp->nBottom, 0)
      CASE 7 'AFX_ANCHOR_BOTTOM
         x       = fp->nLeft
         y       = pHeight - fp->nBottom - nHeight
         xWidth  = nWidth
         yHeight = nHeight
      CASE 8 'AFX_ANCHOR_BOTTOM_WIDTH
         x       = fp->nLeft
         y       = pHeight - fp->nBottom - nHeight
         xWidth  = MAX(pWidth - fp->nLeft - fp->nRight, 0)
         yHeight = nHeight
      CASE 9 'AFX_ANCHOR_BOTTOM_RIGHT
         x       = pWidth  - nWidth      - fp->nRight
         y       = pHeight - fp->nBottom - nHeight
         xWidth  = nWidth
         yHeight = nHeight
      CASE 10 'AFX_ANCHOR_CENTER_HORZ_BOTTOM
         x       = (pWidth \ 2) + fp->centerX
         y       = pHeight      - fp->nBottom - nHeight
         xWidth  = nWidth
         yHeight = nHeight
      Case 11 'AFX_ANCHOR_CENTER_VERT
         x       = fp->nLeft
         y       = (pHeight \ 2) + fp->centerY
         xWidth  = nWidth
         yHeight = nHeight
      Case 12 'AFX_ANCHOR_CENTER_VERT_RIGHT
         x       = pWidth        - nWidth - fp->nRight
         y       = (pHeight \ 2) + fp->centerY
         xWidth  = nWidth
         yHeight = nHeight
      Case 13 'AFX_ANCHOR_CENTER
         x       = (pWidth \ 2)  + fp->centerX
         y       = (pHeight \ 2) + fp->centerY
         xWidth  = nWidth
         yHeight = nHeight
      Case 14
         Dim As Double wPercent, hPercent
         wPercent = pWidth        / fp->nParentFormWidth
         hPercent = pHeight       / fp->nParentFormHeight
         x        = fp->nOrgLeft  * wPercent
         y        = fp->nOrgTop   * hPercent
         xWidth   = fp->nOrgWidth * wPercent
         yHeight  = fp->nOrgHeight *hPercent
   END SELECT
End Sub





'[SourceDB:0-195547]
Function DpiScaleI(xy As Long) As Long  
   Static bb As Single
   If bb = 0 Then
      Dim HDC As HDC
      HDC = GetDC(HWND_DESKTOP)
      bb  = GetDeviceCaps(HDC, LOGPIXELSX) / 96
      ReleaseDC HWND_DESKTOP, hDC
   End If
   Function = Int(xy * bb)
End Function
'[SourceDB:0-195549]
Function DpiUnScaleI(xy As Long) As Long
   Static bb As Single
   If bb = 0 Then
      Dim HDC As HDC
      hDC = GetDC(HWND_DESKTOP)
      bb  = GetDeviceCaps(HDC, LOGPIXELSX) / 96
      ReleaseDC HWND_DESKTOP, hDC
   End If
   Function = Int(xy / bb)
End Function
'[SourceDB:2-17]
'GDI常用封装类，其它API 可以直接用 xx.m_Dc 调用API
'为了加速GDI 画画速度，增加了 内存DC 用来缓存，不然画太多东西屏幕会闪，
'调用中不需要知道内存DC，只是其它API操作，用 xx.m_Dc 内存DC来画

'WM_PAINT 消息里用  Dim gg As yGDI = yGDI(窗口句柄,GetSysColor(COLOR_WINDOW),True)
'其它地方画画用    Dim gg As yGDI = 窗口句柄
'GDI分为：笔、刷、字体、位图、

'注意：自绘状态下预防闪耀和鼠标移出检测要在 _CUSTOM 事件里加以下代码
'Dim entTrack As tagTRACKMOUSEEVENT
'Select Case wMsg
'Case WM_MOUSELEAVE   '鼠标出窗口
'If AnNiuID <> 0 Then
'AnNiuID = 0
'AnNiuZ = 0
'FF_Redraw(hWndForm) '重绘控件
'End If
'Case WM_NCHITTEST        '启用鼠标出窗口检查
'entTrack.cbSize = SizeOf(tagTRACKMOUSEEVENT)
'entTrack.dwFlags = TME_LEAVE
'entTrack.hwndTrack = hWndForm
'entTrack.dwHoverTime = HOVER_DEFAULT
'TrackMouseEvent @entTrack
'Case WM_ERASEBKGND
'Return True   '防止擦除背景
'End Select



' #include Once "public\graphics\yGDIResourcePool .bi" '已经搬到定义文件处
' Type yGDI '勇芳GDI类 '已经搬到定义文件处
'    Private :  '已经搬到定义文件处
'    m_ps        As PAINTSTRUCT      '绘画范围，就是排除被遮挡部分，系统处理，我们只要这么写就可以了。 '已经搬到定义文件处
'    m_hBmp2     As HBITMAP          ' 内存DC的位图句柄 '已经搬到定义文件处
'    tFont       As HFONT            '字体句柄，已经使用GDI资源池，千万不要 用 DeleteObject tFont '已经搬到定义文件处
'    nPen        As HPEN             'GDI 画笔句柄，已经使用GDI资源池，千万不要 用 DeleteObject nPen 销毁 '已经搬到定义文件处
'    nBrush      As HBRUSH           'GDI 刷子句柄，已经使用GDI资源池，千万不要 用 DeleteObject nBrush '已经搬到定义文件处
'    matrix      As GpMatrix Ptr     'GDI+ 矩阵，为了实现 缩放+平移+旋转 '已经搬到定义文件处
'    nfontFamily As GpFontFamily Ptr 'GDI+ 字体句柄 '已经搬到定义文件处
'    nfontSize   As Single           'GDI+ 字体大小 '已经搬到定义文件处
'    nFontStyle  As Long             'GDI+ 字体 加粗，斜体等 '已经搬到定义文件处
'     '已经搬到定义文件处
'    Declare Function IconFileToBitmap(IconFile As Wstring, ByVal Background As ULong, ImgType As Integer = IMAGE_ICON) As HBITMAP '已经搬到定义文件处
'     '已经搬到定义文件处
'    Public :  '已经搬到定义文件处
'    nGpPen    As GpPen Ptr   'GDI+ 笔 '已经搬到定义文件处
'    nGpBrush  As GpBrush Ptr 'GDI+ 刷 '已经搬到定义文件处
'    nGpimage  As GpImage Ptr 'GDI+ 位图，用来画图，加载图片存在这里 '已经搬到定义文件处
'    nPath     As GpPath Ptr  'GDI+ 路径 '已经搬到定义文件处
'    m_Bmp     As HBITMAP     ' yGDI的位图句柄 '已经搬到定义文件处
'    m_Dc      As HDC         ' yGDI的主DC '已经搬到定义文件处
'    m_bDc     As HDC         ' 辅助DC 加载文件或资源里的图像画到这DC，用于拷贝到主DC '已经搬到定义文件处
'    m_nDC     As HDC         ' 目标DC，与控件或窗口关联的DC，一般不使用 '已经搬到定义文件处
'    m_GpDC    As GpGraphics Ptr ' 主DC 的 GDI+句柄 '已经搬到定义文件处
'    m_WndForm As hWnd ' 目标控件或窗口的句柄 '已经搬到定义文件处
'    m_Width   As Long ' 目标控件或窗口的客户区画画矩形的大小 '已经搬到定义文件处
'    m_Height  As Long ' 目标控件或窗口的客户区画画矩形的大小 '已经搬到定义文件处
'    m_X       As Long ' 目标控件或窗口的开始画画位置 '已经搬到定义文件处
'    m_Y       As Long ' 目标控件或窗口的开始画画位置 '已经搬到定义文件处
'    m_YN      As Long ' 是绘图消息还是普通的画画 '已经搬到定义文件处
'    '{代码不提示} '已经搬到定义文件处
'    m_DpiX      As Single ' DPI比率，DpiScaleF(1)，默认支持高DPI，画画时按100%写，自动转换支持高DPI，设置 =1 不支持 '已经搬到定义文件处
'    m_DpiY      As Single ' DPI比率，DpiScaleF(1)， '已经搬到定义文件处
'    m_ImgWidth  As Long   ' 加载GDI图像后，图像的尺寸 '已经搬到定义文件处
'    m_ImgHeight As Long   ' 加载GDI图像后，图像的尺寸 '已经搬到定义文件处
'    '{代码可提示} '已经搬到定义文件处
'    Declare Constructor(ByVal hWndForm As hWnd = 0, clrBkg As Long = -1, ByVal YN_WM_PAINT As Long = False, x As Long = 0, y As Long = 0, w As Long = 0, h As Long = 0, win As Long = 0) '已经搬到定义文件处
'    Declare Constructor(nDC As HDC, nDpi As Long = 0, x As Long = 0, y As Long = 0, w As Long = 0, h As Long = 0) '已经搬到定义文件处
'    Declare Destructor '已经搬到定义文件处
'    Declare Property Dpi() As Single '返回/设置 DPI比率 ,设置少于或等于零，就设置为当前系统屏幕的DPI。 '已经搬到定义文件处
'    Declare Property Dpi(ByVal nDpi As Single) '已经搬到定义文件处
'    Declare Sub MemDC(w As Long, h As Long, nDpi As Long = 0) ' 创建内存DC，并不画画输出 可以使用 gg.m_Dc 来使用这个DC ,注意：全局变量时，不要创建，否则类结束执行 GdipDeleteGraphics(m_GpDC)  就奔溃 '已经搬到定义文件处
'    Declare Function SaveBitmap(ByRef wszFileName As Wstring, ByRef wszMimeType As Wstring = "image/bmp") As Long ' {2."image/bmp" Bitmap图像格式(bmp)."image/gif" = GIF图像格式(gif)."image/jpeg" = JPEG图像格式(jpg)."image/png" = PNG图像格式(png)."image/tiff" = TIFF图像格式(tiff)} '已经搬到定义文件处
'     '已经搬到定义文件处
'    Declare Sub Redraw() '立即刷新显示画面，不然要等销毁本类时才显示 '已经搬到定义文件处
'    Declare Sub Cls(ByVal clrBkg As Long = -1) '清除屏幕    '已经搬到定义文件处
'    'GDI 画图 '已经搬到定义文件处
'    Declare Sub Pen(ByVal cWidth As Long, ByVal crColor As Long, ByVal iStyle As Long = PS_SOLID) '设置笔，画框线用 {3.PS_NULL 无线.PS_SOLID 实线.PS_DASH 虚线.PS_DOT 点线.PS_DASHDOT 点划线.PS_DASHDOTDOT 点-点划线.PS_INSIDEFRAME 由椭圆、矩形、圆角矩形、饼图以及弦等生成的封闭对象框时，画线宽度向内扩展。如指定的准确RGB颜色不存在，就进行抖动处理} '已经搬到定义文件处
'    Declare Sub Brush(ByVal crColor As Long = -1) '设置刷子，用于填充颜色 -1为空刷子 '已经搬到定义文件处
'    Declare Sub BrushHatch(fnStyle As Long, crColor As Long = 0) '设置 样式 刷子，用于填充 {1.HS_BDIAGONAL 从右到左45度 斜纹.HS_CROSS 十字线.HS_DIAGCROSS 45度十字线.HS_FDIAGONAL 从左到右45度 斜纹.HS_HORIZONTAL 水平纹.HS_VERTICAL 垂直纹} '已经搬到定义文件处
'    Declare Sub DrawLine(ByVal X1 As Long, ByVal Y1 As Long, ByVal X2 As Long, ByVal Y2 As Long) '画线条，位置1到位置2 '已经搬到定义文件处
'    Declare Sub DrawArc(ByVal X As Long, ByVal Y As Long, ByVal W As Long, ByVal H As Long, ByVal StartAngle As Single, ByVal EndAngle As Single) '画圆弧，x y w h 一个假想的圆，位置和宽度高度 , StartAngle 相对于x轴的起始角度（以度为单位）。0度为原的右边中部 , EndAngle 顺时针转了多少角度 '已经搬到定义文件处
'    Declare Sub DrawFrame(ByVal X As Long, ByVal Y As Long, ByVal W As Long = 0, ByVal H As Long = 0) '画框 位置和宽度高度 '已经搬到定义文件处
'    Declare Sub DrawCircleFrame(ByVal X As Long, ByVal Y As Long, ByVal W As Long, ByVal H As Long, ByVal wC As Long, ByVal hC As Long) '描绘一个圆角矩形，位置和宽度高度、宽圆和高度圆 '已经搬到定义文件处
'    Declare Sub DrawEllipse(ByVal X As Long, ByVal Y As Long, ByVal W As Long, ByVal H As Long) '描绘一个椭圆，位置和宽度高度 '已经搬到定义文件处
'    Declare Sub DrawPolygon(POINTS() As Point) '描绘多边形 顶点数必须大于或等于2。 '已经搬到定义文件处
'    'GDI 文字 '已经搬到定义文件处
'    Declare Sub Font(fName As Wstring = "Microsoft YaHei", ByVal fSize As Long = 9, ByVal Bold As UByte = False, Italic As UByte = False, ByVal Underline As UByte = False, ByVal StrikeOut As UByte = False) '设置字体{3.True.False}{4.True.False}{5.True.False}{6.True.False} {1."Arial"."SimSun" 宋体."SimHei" 黑体."FangSong" 仿宋."KaiTi" 楷体."Consolas"."Tahoma"} '已经搬到定义文件处
'    Declare Sub FontEx(fName As Wstring = "Microsoft YaHei", fSizeH As Long = 9, fSizeW As Long = 0, Angle As Single = 0, ByVal Bold As Long = FW_NORMAL, Italic As UByte = False, ByVal Underline As UByte = False, ByVal StrikeOut As UByte = False) '设置字体扩展，带宽度和旋转角度。{3.True.False}{4.True.False}{5.True.False}{6.True.False}{1."Arial"."SimSun" 宋体."SimHei" 黑体."FangSong" 仿宋."KaiTi" 楷体."Consolas"."Tahoma"} '已经搬到定义文件处
'    Declare Sub SetColor(ByVal tColor As Long, ByVal bColor As Long = -1)      '设置文本颜色，字色和字的背景色，背景值-1为透明背景。 '已经搬到定义文件处
'    Declare Sub DrawString(ByVal X As Long, ByVal Y As Long, nText As Wstring) '描绘制指定的文本字符串 '已经搬到定义文件处
'    Declare Sub DrawStringFC(ByVal X As Long, ByVal Y As Long, nText As Wstring, tColor As Long, nName As Wstring = "Microsoft YaHei", ByVal fSize As Long = 9, ByVal Bold As UByte = False) '描绘制指定的文本字符串，带字体和颜色 '已经搬到定义文件处
'    Declare Function DrawTextS(X As Long, Y As Long, W As Long, H As Long, nText As Wstring, uFormat As ULong = 0) As Long '指定的矩形中绘制格式化的文本，样式为组合，见VFB帮助。 '已经搬到定义文件处
'    Declare Function DrawTextFC(X As Long, Y As Long, W As Long, H As Long, nText As Wstring, uFormat As ULong = 0, tColor As Long, nName As Wstring = "Microsoft YaHei", ByVal fSize As Long = 9, ByVal Bold As UByte = False) As Long '指定的矩形中绘制格式化的文本，带字体和颜色，样式为组合，见VFB帮助。 '已经搬到定义文件处
'    Declare Sub DrawFrameStr(ByVal X As Long, ByVal Y As Long, nText As Wstring) '描绘描边字，轮廓字，轮廓先设置笔，字为正常字 '已经搬到定义文件处
'    Declare Sub DrawFrameStrR(ByVal X As Long, ByVal Y As Long, nText As Wstring, bColor As Long) '绕写方式的轮廓字 '已经搬到定义文件处
'    Declare Sub DrawFrameText(X As Long, Y As Long, W As Long, H As Long, nText As Wstring, uFormat As ULong = 0) '描绘描边字，轮廓字，轮廓先设置笔，字为正常字 '已经搬到定义文件处
'    Declare Sub DrawFrameTextR(X As Long, Y As Long, W As Long, H As Long, nText As Wstring, bColor As Long, uFormat As ULong = 0) '绕写方式的轮廓字 '已经搬到定义文件处
'    Declare Function GetTextWidth(nText As Wstring)  As Long '获取文本显示宽度，自动支持DPI感知，为 100% DPI 时的数字。假如 DPI比率=1 则是实际像素值 '已经搬到定义文件处
'    Declare Function GetTextHeight(nText As Wstring) As Long '获取文本显示高度，自动支持DPI感知，为 100% DPI 时的数字。假如 DPI比率=1 则是实际像素值 '已经搬到定义文件处
'    'GDI 位图 '已经搬到定义文件处
'    Declare Sub InvertPixels(X As Long, Y As Long, W As Long, H As Long) '将指定的矩形中像素颜色翻转 '已经搬到定义文件处
'    Declare Function GetPixel(ByVal x As Long, ByVal y As Long) As Long '获取像素点颜色 '已经搬到定义文件处
'    Declare Function SetPixel(ByVal x As Long, ByVal y As Long, ByVal crColor As Long) As Long '设置像素点颜色 '已经搬到定义文件处
'     '已经搬到定义文件处
'    Declare Sub DrawImgRes(hInst As HINSTANCE, ResName As String, X As Long, Y As Long, W As Long = 0, H As Long = 0, dimPercent As Long = 0, bGrayScale As Long = False) '直接画资源里的图片或ICO，必须是格式为.png，.jpg，.gif，.tiff，.ani, .ico, .cur 的图 {8.True 转换成灰度.False}{7.0 调高亮度百分比.50 从1到99.99 最高99} '已经搬到定义文件处
'    Declare Sub DrawImgFile(FileName As Wstring, X As Long, Y As Long, W As Long = 0, H As Long = 0, dimPercent As Long = 0, bGrayScale As Long = False) '直接画文件的图片 {7.True 转换成灰度.False}{6.0 调高亮度百分比.50 从1到99.99 最高99} '已经搬到定义文件处
'    Declare Sub DrawImgBuffer(Buffer As Any Ptr, BufferSize As ULong, X As Long, Y As Long, W As Long = 0, H As Long = 0, dimPercent As Long = 0, bGrayScale As Long = False) '直接内存中文件数据的图片 {7.True 转换成灰度.False}{6.0 调高亮度百分比.50 从1到99.99 最高99} '已经搬到定义文件处
'    Declare Sub LoadImgFile(FileName As Wstring, dimPercent As Long = 0, bGrayScale As Long = False, clrBackground As Long = 0) '加载文件图像到 m_bDc ，便于后面重复使用，再次加载将消耗前面加载的。 {3.True 转换成灰度.False}{2.0 调高亮度百分比.50 从1到99.99 最高99} '已经搬到定义文件处
'    Declare Function LoadImgRes(hInst As HINSTANCE, ResName As Wstring, dimPercent As Long = 0, bGrayScale As Long = False, clrBackground As Long = 0) As HANDLE '加载资源图像到 m_bDc ，便于后面重复使用，成功返回图像句柄，失败返回0(再次加载将消耗前面加载的句柄)  {4.True 转换成灰度.False}{3.0 调高亮度百分比.50 从1到99.99 最高99} '已经搬到定义文件处
'    Declare Sub LoadBmpRes(hInst As HINSTANCE, ResName As Wstring, dimPercent As Long = 0, bGrayScale As Long = False) '加载资源中BMP图像到 m_bDc ，便于后面重复使用，再次加载将消耗前面加载的。 {4.True 转换成灰度.False}{3.0 调高亮度百分比.50 从1到99.99 最高99} '已经搬到定义文件处
'    Declare Sub DrawCopyImg(xDest As Long, yDest As Long, wDest As Long, hDest As Long, xSrc As Long, ySrc As Long, wSrc As Long, hSrc As Long, rop As DWORD = SRCCOPY) '描绘由LoadImg加载来的图,主要用来像画工具栏里的小按钮{9.SRCAND AND合并(光栅操作代码).SRCCOPY 直接拷贝.SRCERASE 目标取反合并.SRCINVERT Xor合并.SRCPAINT Or合并.WHITENESS 调色板1索引.BLACKNESS 调色板0索引.DSTINVERT 目标取反.MERGECOPY And源模式组合.MERGEPAINT Or反向源.NOTSRCCOPY 源取反拷贝 .NOTSRCERASE Or组合源，合成后取反.PATCOPY 模式拷贝.PATPAINT Or源取反与模式并.PATINVERT Xor源合并} '已经搬到定义文件处
'    Declare Sub DrawCopyImgAlpha(xDest As Long, yDest As Long, wDest As Long, hDest As Long, xSrc As Long, ySrc As Long, wSrc As Long, hSrc As Long, TeMeDu As Long)    '半透明 描绘由LoadImg加载来的图，TeMeDu为透明度 '已经搬到定义文件处
'    Declare Sub DrawCopyImgColor(xDest As Long, yDest As Long, wDest As Long, hDest As Long, xSrc As Long, ySrc As Long, wSrc As Long, hSrc As Long, tColor As Long)    '扣色 描绘由LoadImg加载来的图 '已经搬到定义文件处
'    Declare Sub DrawCopyImgRotate(xDest As Long, yDest As Long, wDest As Long, hDest As Long, xSrc As Long, ySrc As Long, wSrc As Long, hSrc As Long, angle As Long)    '旋转描绘由LoadImg加载来的图,angle=角度0--360 '已经搬到定义文件处
'    Declare Sub DrawCopyImgPlgBlt(tlX As Long, tlY As Long, rlX As Long, rlY As Long, lbX As Long, lbY As Long, xSrc As Long, ySrc As Long, wSrc As Long, hSrc As Long) '异形描绘由LoadImg加载来的图,就是将正常四边形的三个角画到下面坐标产生异形： tlX,tlY=左上角, rlX,rlY=右上角, lbX,lbY=左下角 '已经搬到定义文件处
'    Declare Sub LoadImgBuffer(Buffer As Any Ptr, BufferSize As ULong, dimPercent As Long = 0, bGrayScale As Long = False, clrBackground As Long = 0) '从内存中文件数据加载图片到像到 m_bDc ，便于后面重复使用，再次加载将销毁前面加载的。 {4.True 转换成灰度.False}{3.0 调高亮度百分比.50 从1到99.99 最高99} '已经搬到定义文件处
'    'GDI+ 画图  ------------------------- '已经搬到定义文件处
'    '坐标体系 '已经搬到定义文件处
'    Declare Sub GpRotate(angle As Single, centerX As Single, centerY As Single) '旋转画布，此代码后，所有绘画都被旋转，之前的绘画不会。centerX,centerY 是旋转中心点 ，问了AI说，频繁旋转，性能消耗很大，一个绘画中只使用几次就好。 '已经搬到定义文件处
'    '轮廓、外框 '已经搬到定义文件处
'    Declare Sub GpPen(nWidth As REAL, nColor As ARGB = &HFF000000, endW As REAL = 0, endH As REAL = 0, isFilled As BOOL = 0, startW As REAL = 0, startH As REAL = 0, startCap As GpLineCap = 0, endCap As GpLineCap = 0) 'GDI+ 设置笔，画框线用,参数1：宽度=0（不画线）,参数2：颜色，带透明度 A 用RGBA (r, g, b, a),参数34：终点箭头宽高，参数5：{5.True 填充箭头.False 不填充箭头}，参数67：起点箭头宽高，参数89：起点和终点键帽，设置了箭头，键帽就不生效{8.LineCapFlat 平的.LineCapSquare 正方.LineCapRound 圆形.LineCapTriangle 三角.LineCapNoAnchor}{9.LineCapFlat 平的.LineCapSquare 正方.LineCapRound 圆形.LineCapTriangle 三角.LineCapNoAnchor} '已经搬到定义文件处
'    Declare Sub GpArrowCap(W As REAL, H As REAL, isFilled As BOOL, W2 As REAL = 0, H2 As REAL = 0) 'GDI+ 给笔设置箭头 终点(w h) 起点(w2 h2) 的箭头键帽，和填充， 先设置笔后才能设置键帽 '已经搬到定义文件处
'    Declare Sub GpCap(startCap As GpLineCap, endCap As GpLineCap) 'GDI+ 给笔设置键帽 起点和终点{1.LineCapFlat 平的.LineCapSquare 正方.LineCapRound 圆形.LineCapTriangle 三角.LineCapNoAnchor}{2.LineCapFlat 平的.LineCapSquare 正方.LineCapRound 圆形.LineCapTriangle 三角.LineCapNoAnchor} '已经搬到定义文件处
'    '填充 '已经搬到定义文件处
'    Declare Sub GpBrush(GDIplue_Color As ARGB = 0) 'GDI+ 设置纯色刷子，用于填充颜色 0为空刷子  GDIplue（GDI+）颜色，带透明度 A ，用：RGBA (r, g, b, a) '已经搬到定义文件处
'    Declare Sub GpBrushGradient(X1 As Long, Y1 As Long, X2 As Long, Y2 As Long, Color1 As ARGB, Color2 As ARGB, WrapMode As Long) 'GDI+ 渐变刷子 {7.WrapModeTile =0 平铺而不翻转.WrapModeTileFlipX =1 平铺水平翻转.WrapModeTileFlipY =2 平铺垂直翻转.WrapModeTileFlipXY =3 平铺垂直翻转，平铺水平翻转.WrapModeClamp =4 不进行平铺} '已经搬到定义文件处
'    '描绘 '已经搬到定义文件处
'    Declare Sub GpDrawLine(X1 As Single, Y1 As Single, X2 As Single, Y2 As Single) 'GDI+ 画线 '已经搬到定义文件处
'    Declare Sub GpDrawArc(X As Single, Y As Single, W As Single, H As Single, StartAngle As Single, sweepAngle As Single) 'GDI+ 画圆弧，x y w h 一个假想的圆，位置和宽度高度 , StartAngle 相对于x轴的起始角度。0度为原的右边中部 , EndAngle 顺时针转了多少角度 '已经搬到定义文件处
'    Declare Sub GpDrawFrame(X As Single, Y As Single, W As Single, H As Single) 'GDI+ 画框 '已经搬到定义文件处
'    Declare Sub GpDrawCircleFrame(X As Single, Y As Single, W As Single, H As Single, wC As Single, hC As Single, yu As ULong = 1 Or 2 Or 4 Or 8) 'GDI+ 描绘一个圆角矩形，位置和宽度高度、宽圆和高度圆{7.1 左上角.2 左下角.4 右上角.8 右下角} '已经搬到定义文件处
'    Declare Sub GpDrawEllipse(X As Single, Y As Single, W As Single, H As Single) 'GDI+ 描绘一个椭圆 '已经搬到定义文件处
'    Declare Sub GpDrawPolygon(POINTS() As GpPointF, FillMode As Long = 0)         'GDI+ 描绘一个多边形 顶点数必须大于或等于2。封闭区域填充模式 {2.0 指定根据偶数奇偶校验规则填充区域.1 指定根据非零绕组规则填充区域} {3.0 折线拐角：尖角} '已经搬到定义文件处
'    '路径 '已经搬到定义文件处
'    Declare Sub GpPathNew(brushMode As Long = FillModeAlternate) 'GDI+ 开始新的路径，如果有上次的路径将会被销毁，然后可以添加各种路径 {1.FillModeAlternate 奇偶校验规则填充区域.FillModeWinding 非零绕组规则填充区域} '已经搬到定义文件处
'    Declare Sub GpPathDraw() 'GDI+ 描绘路径，新路径需要先添加路径 '已经搬到定义文件处
'    Declare Sub GpPathLine(X1 As Single, Y1 As Single, X2 As Single, Y2 As Single) 'GDI+ 路径上添加一个直线 '已经搬到定义文件处
'    Declare Sub GpPathArc(X As Single, Y As Single, W As Single, H As Single, StartAngle As Single, sweepAngle As Single) 'GDI+ 路径上添加一个圆弧，x y w h 一个假想的圆，位置和宽度高度 , StartAngle 相对于x轴的起始角度。0度为原的右边中部 , EndAngle 顺时针转了多少角度 '已经搬到定义文件处
'    Declare Sub GpPathBezier(X1 As Single, Y1 As Single, X2 As Single, Y2 As Single, X3 As Single, Y3 As Single, X4 As Single, Y4 As Single) 'GDI+ 路径上添加一个贝塞尔曲线，x1y1=起点 x4y4=终点 x2y2=第一个控制点 x3y3=第二个控制点 '已经搬到定义文件处
'    Declare Sub GpDrawTextPath(X As Single, Y As Single, W As Single, H As Single, nText As Wstring) 'GDI+ 路径方式绘制文本(xywh显示超过范围会被切割不显示，宽度不够会自动换行显示)用GpBrush设置文字颜色，GpPen设置文字轮廓 '已经搬到定义文件处
'    '文字 '已经搬到定义文件处
'    Declare Sub GpFont(fName As Wstring = "Microsoft YaHei", fSize As Single = 9, Bold As UByte = False, Italic As UByte = False, Underline As UByte = False, StrikeOut As UByte = False) '设置 GDI+ 字体（不支持符号字体）  fSize是GDI的字号{3.True.False}{4.True.False}{5.True.False}{6.True.False} {1."Arial"."SimSun" 宋体."SimHei" 黑体."FangSong" 仿宋."KaiTi" 楷体."Consolas"."Tahoma"} '已经搬到定义文件处
'    Declare Sub GpDrawFrameStr(X As Single, Y As Single, nText As Wstring, HFONT As Wstring = "Microsoft YaHei", hSize As Long = 9) '描绘描边字，轮廓字，轮廓先设置笔，字为正常字，默认9号字 '已经搬到定义文件处
'    '图像 '已经搬到定义文件处
'    Declare Function GpLoadImgFile(FileName As Wstring) As HANDLE '加载文件图像到 nGpimage ，便于后面重复使用，成功返回图像句柄，失败返回0(再次加载将销毁前面加载的句柄）。 '已经搬到定义文件处
'    Declare Function GpLoadImgRes(hInst As HINSTANCE, ResName As Wstring)    As HANDLE '加载资源图像到 nGpimage ，便于后面重复使用，成功返回图像句柄，失败返回0(再次加载将销毁前面加载的句柄）。 '已经搬到定义文件处
'    Declare Function GpLoadImgBuffer(Buffer As Any Ptr, BufferSize As ULong) As HANDLE '从内存中图像到 nGpimage ，成功返回图像句柄，失败返回0(再次加载将销毁前面加载的句柄）。 '已经搬到定义文件处
'    Declare Sub GpDrawCopyImg(xDest As Single, yDest As Single, wDest As Single, hDest As Single, xSrc As Single, ySrc As Single, wSrc As Single, hSrc As Single) '描绘由LoadImg加载来的图,主要用来像画工具栏里的小按钮 '已经搬到定义文件处
'    '矢量图标 '已经搬到定义文件处
'    Declare Sub GpDrawVectorIcon(x As Single, y As Single, w As Single, h As Single, VIco As String, VColor As String = "") 'GDI+ 描绘矢量图标，VIco=绘画描述字符串。VColor=颜色列表，替换VIco里的颜色,Name是图标名称，VIco里可能很多图标，用Name识别，没名就画第一个。 '已经搬到定义文件处
'     '已经搬到定义文件处
'     '已经搬到定义文件处
'     '已经搬到定义文件处
' End Type '已经搬到定义文件处

'--------------------------------------------------------------------------------
Private Constructor yGDI(ByVal hWndForm As hWnd = 0, clrBkg As Long = -1, ByVal YN_WM_PAINT As Long = False, x As Long = 0, y As Long = 0, w As Long = 0, h As Long = 0, win As Long = 0)
   'hWndForm     窗口句柄
   'clrBkg       初始底色
   'YN_WM_PAINT  是否 WM_PAINT 消息里
   'x,y,w,h      画画范围，画时按 X=0 Y=0 画，最后输出到这个 x y , w h 未指定将使用原来大小
   'win          客户区和非客户区，=0只是客户区，<>0 包含非客户区

   m_DpiX = 1 : m_DpiY = 1
   If IsWindow(hWndForm) Then
      m_WndForm = hWndForm
      Dim rc As Rect
      m_YN = YN_WM_PAINT
      If YN_WM_PAINT Then
         m_nDC = BeginPaint(hWndForm, @m_ps) '获取需要绘画DC，推荐此方法，绘图效率高
      Else
         If win = 0 Then m_nDC = GetDC(hWndForm) Else m_nDC = GetWindowDC(hWndForm)
      End If
      m_X = x
      m_Y = y
      If w > 0 And h > 0 Then
         m_Width = w  ' +1 是像素个数，画图是 0,0 -- w,h
         m_Height = h
      Else
         If win = 0 Then GetClientRect(hWndForm, @rc) Else GetWindowRect(hWndForm, @rc)
         m_Width = (rc.Right - rc.Left)  - x  ' +1 是像素个数，画图是 0,0 -- w,h
         m_Height = (rc.Bottom - rc.Top)  - y
      End If
      '// 创建一个兼容的位图
      m_Bmp = CreateCompatibleBitmap(m_nDC, m_Width, m_Height)
      
'      Dim bmpinfo As BITMAPINFO
'      bmpinfo.bmiHeader.biSize = sizeof(BITMAPINFOHEADER)
'      bmpinfo.bmiHeader.biWidth = rc.right - rc.left
'      bmpinfo.bmiHeader.biHeight = rc.bottom - rc.top
'      bmpinfo.bmiHeader.biPlanes = 1
'      bmpinfo.bmiHeader.biBitCount = 32   '32bpp
'      bmpinfo.bmiHeader.biCompression = BI_RGB
'      m_Bmp = CreateDIBSection(m_nDC, @Bmpinfo, DIB_RGB_COLORS, NULL, NULL, 0)
      
      '// 创建兼容的设备上下文
      m_Dc = CreateCompatibleDC(m_nDC)
      '// 将位图选择到兼容的设备上下文中
      If m_Dc Then DeleteObject SelectObject(m_Dc, m_Bmp)
      
      '// 绘制位图的背景
      If clrBkg = -1 Then
         m_hBmp2 = CreateCompatibleBitmap(m_nDC, m_Width, m_Height)
         If m_hBmp2 Then
            m_bDc = CreateCompatibleDC(m_Dc)
            DeleteObject SelectObject(m_bDc, m_hBmp2)
         End If
         
         BitBlt m_bDc, 0, 0, m_Width, m_Height, m_nDC, m_X, m_Y, SRCCOPY '将原内容获取到内存DC
         BitBlt m_Dc, 0, 0, m_Width, m_Height, m_nDC, m_X, m_Y, SRCCOPY '将原内容获取到内存DC
      Else
         This.Cls clrBkg
      End If
      SetBkMode m_Dc, 1  '设置这个后，画上的字是透明的
      GdipCreateFromHDC(m_Dc, @m_GpDC)
      GdipSetSmoothingMode m_GpDC, SmoothingModeAntiAlias
      m_DpiX = GetDeviceCaps(m_nDC, LOGPIXELSX) / 96
      m_DpiY = GetDeviceCaps(m_nDC, LOGPIXELSY) / 96
      'GDI+ 使用缩放矩阵
      GdipCreateMatrix(@matrix)
      GdipScaleMatrix(matrix, m_DpiX, m_DpiY, MatrixOrderAppend) 
      GdipSetWorldTransform(m_GpDC, matrix)  
      
      This.Font("Microsoft YaHei")

   End If
   
   This.GpPen(1) '设置默认笔
   'This.Brush(-1) '默认不填充
End Constructor
Private Constructor yGDI(nDC As HDC, nDpi As Long = 0, x As Long = 0, y As Long = 0, w As Long = 0, h As Long = 0)
   'nDpi  0：自动响应DPI  1：不响应DPI
   'x y w h  画画范围，画时按 X=0 Y=0 画，最后输出到这个 x y , w h 未指定将使用原来大小
   m_WndForm = 0
   Dim rc As Rect
   
   m_nDC = nDC
   m_X   = x
   m_Y   = y
   If w > 0 And h > 0 Then
      m_Width  = w ' +1 是像素个数，画图是 0,0 -- w,h
      m_Height = h
   Else
      m_Width = 0 : m_Height = 0
      ' 1. 尝试获取窗口DC的尺寸
      Dim ck As hWnd = WindowFromDC(nDC)
      If ck Then
         Dim r As RECT
         If GetClientRect(ck, @r) Then
            m_Width  = r.Right  - r.Left
            m_Height = r.bottom - r.top
         End If
      End If
      If m_Width = 0 And m_Height = 0 Then
         ' 2. 检查是否为内存DC(通过检查当前对象是否为位图)
         Dim bb As hBitmap = GetCurrentObject(nDC, OBJ_BITMAP)
         If bb <> 0 AndAlso bb <> Cast(HBITMAP, HGDI_ERROR) Then
            Dim bm As BITMAP
            If GetObject(bb, SizeOf(bm), @bm) Then
               m_Width  = bm.bmWidth
               m_Height = bm.bmHeight
            End If
         End If
      End If
      If m_Width = 0 And m_Height = 0 Then
         ' 3. 作为最后手段，使用设备能力
         m_Width  = GetDeviceCaps(nDC, HORZRES)
         m_Height = GetDeviceCaps(nDC, VERTRES)
      End If
      
      'Dim s As Rect
      'GetClipBox(nDC, @s)
      'm_Width  = s.Right  - s.Left
      'm_Height = s.bottom - s.top
   End If
   '// 创建一个兼容的位图
   m_Bmp = CreateCompatibleBitmap(m_nDC, m_Width, m_Height)
   '      Dim bmpinfo As BITMAPINFO
   '      bmpinfo.bmiHeader.biSize = sizeof(BITMAPINFOHEADER)
   '      bmpinfo.bmiHeader.biWidth = m_Width
   '      bmpinfo.bmiHeader.biHeight = m_Height
   '      bmpinfo.bmiHeader.biPlanes = 1
   '      bmpinfo.bmiHeader.biBitCount = 32   '32bpp
   '      bmpinfo.bmiHeader.biCompression = BI_RGB
   '      m_Bmp = CreateDIBSection(m_nDC, @Bmpinfo, DIB_RGB_COLORS, NULL, NULL, 0)
   
   
   '// 创建兼容的设备上下文
   m_Dc = CreateCompatibleDC(m_nDC)
   '// 将位图选择到兼容的设备上下文中
   If m_Dc Then DeleteObject SelectObject(m_Dc, m_Bmp)
   BitBlt m_Dc, 0, 0, m_Width, m_Height, m_nDC, m_X, m_Y, SrcCopy '复制原图
   SetBkMode m_Dc, 1 '设置这个后，画上的字是透明的
   GdipCreateFromHDC(m_Dc, @m_GpDC)
   GdipSetSmoothingMode m_GpDC, SmoothingModeAntiAlias
   If nDpi = 0 Then
      m_DpiX = GetDeviceCaps(m_nDC, LOGPIXELSX) / 96
      m_DpiY = GetDeviceCaps(m_nDC, LOGPIXELSY) / 96
   Else
      m_DpiX = 1 : m_DpiY = 1
   End If
   'GDI+ 使用缩放矩阵
   GdipCreateMatrix(@matrix)
   GdipScaleMatrix(matrix, m_DpiX, m_DpiY, MatrixOrderAppend)
   GdipSetWorldTransform(m_GpDC, matrix)
   This.Font("Microsoft YaHei")
   This.GpPen(1)   '设置默认笔
   This.Brush( -1) '默认不填充
End Constructor
Destructor yGDI
   'Print "销毁GDI"
   This.Redraw
   '// 销毁位图和内存设备上下文
   'If nGpPen      Then GdipDeletePen nGpPen      : nGpPen   = 0
   'If nGpBrush    Then GdipDeleteBrush nGpBrush  : nGpBrush = 0 'GDI+ 刷
   If nGpimage    Then GdipDisposeImage nGpimage : nGpimage = 0
   If nPath       Then GdipDeletePath nPath      : nPath    = 0
   'If nfontFamily Then GdipDeleteFontFamily(nfontFamily) : nfontFamily = 0 '销毁指定FontFamily对象，释放资源
   If m_GpDC      Then GdipDeleteGraphics(m_GpDC)        : m_GpDC      = 0
   
   If IsWindow(m_WndForm) Then
      If m_YN Then
         EndPaint(m_WndForm, @m_ps) '完成绘图
      Else
         ReleaseDC m_WndForm, m_nDC
      End If
   End If
   If m_Bmp   Then DeleteObject m_Bmp      : m_Bmp   = 0
   If m_hBmp2 Then DeleteObject m_hBmp2    : m_hBmp2 = 0
   If m_Dc    Then DeleteDC m_Dc           : m_Dc    = 0
   If m_bDc   Then DeleteDC m_bDc          : m_bDc   = 0
   'If tFont   Then DeleteObject tFont      : tFont   = 0
   'If nPen    Then DeleteObject nPen       : nPen    = 0 '画笔
   'If nBrush  Then DeleteObject nBrush     : nBrush  = 0
   'If matrix  Then GdipDeleteMatrix matrix : matrix  = 0
End Destructor
Sub yGDI.MemDC(w As Long, h As Long, nDpi As Long = 0) '
   'nDpi  0：自动响应DPI  1：不响应DPI
   'x y w h  画画范围，画时按 X=0 Y=0 画，最后输出到这个 x y , w h 未指定将使用原来大小
   m_WndForm = 0
   m_nDC = 0
   Dim nDC As HDC = GetDC(NULL)
   m_X      = 0
   m_Y      = 0
   m_Width  = w ' +1 是像素个数，画图是 0,0 -- w,h
   m_Height = h
   
   '// 创建一个兼容的位图
   m_Bmp = CreateCompatibleBitmap(nDC, w, h)

   '// 创建兼容的设备上下文
   m_Dc = CreateCompatibleDC(nDC)
   '// 将位图选择到兼容的设备上下文中
   If m_Dc Then DeleteObject SelectObject(m_Dc, m_Bmp)
   SetBkMode m_Dc, 1 '设置这个后，画上的字是透明的
   GdipCreateFromHDC(m_Dc, @m_GpDC)
   GdipSetSmoothingMode m_GpDC, SmoothingModeAntiAlias
   If nDpi = 0 Then
      m_DpiX = GetDeviceCaps(nDC, LOGPIXELSX) / 96
      m_DpiY = GetDeviceCaps(nDC, LOGPIXELSY) / 96
   Else
      m_DpiX = 1 : m_DpiY = 1
   End If
      'GDI+ 使用缩放矩阵
      GdipCreateMatrix(@matrix)
      GdipScaleMatrix(matrix, m_DpiX, m_DpiY, MatrixOrderAppend) 
      GdipSetWorldTransform(m_GpDC, matrix) 
   This.Font("Microsoft YaHei")
   This.GpPen(1)   '设置默认笔
   This.Brush( -1) '默认不填充
   ReleaseDC(NULL, nDC)

End Sub
'--------------------------------------------------------------------------------
Private Sub yGDI.Redraw()
   If m_nDC Then BitBlt m_nDC, m_X, m_Y, m_Width, m_Height, m_Dc, 0, 0, SRCCOPY '将内存DC，输出到控件
   '   TransparentBlt(m_nDC,  m_X, m_Y, m_Width, m_Height, m_Dc, 0, 0, m_Width, m_Height, &HFF00FF)
End Sub
'--------------------------------------------------------------------------------
Private Sub yGDI.Cls(ByVal clrBkg As Long = -1)      '清除屏幕
   
   If clrBkg = -1 Then
      
      BitBlt m_Dc, 0, 0, m_Width, m_Height, m_bDc, 0, 0, SRCCOPY '将原内容获取到内存DC
   Else
      Dim COORD As Rect
      SetRect(@coord, 0, 0, m_Width, m_Height)
      
      Dim HBRUSH As HBRUSH = CreateSolidBrush(clrBkg)
      If hBRush Then
         FillRect(m_Dc, @coord, HBRUSH)
         DeleteObject HBRUSH
      End If
   End If
   
End Sub
Sub yGDI.GpRotate(angle As Single, centerX As Single, centerY As Single) '
   '直接使用 API 函数，写法简单，但问了AI后，AI推荐自己操作，效率提高 75%
   'GdipResetWorldTransform  重置变换矩阵
   'GdipScaleWorldTransform 缩放矩阵
   'GdipTranslateWorldTransform 平移矩阵
   'GdipRotateWorldTransform 旋转矩阵
   'GdipResetWorldTransform(m_GpDC)
   'GdipScaleWorldTransform(m_GpDC, m_DpiX, m_DpiY, 0) '缩放
   'GdipTranslateWorldTransform(m_GpDC, centerX,centerY,0)
   'GdipRotateWorldTransform(m_GpDC, angle, 0) ' 旋转矩阵
   'GdipTranslateWorldTransform(m_GpDC, -centerX,-centerY,0)
   '自己直接操作 矩阵，提高执行效率
   If matrix Then GdipDeleteMatrix matrix : matrix = 0
   'GDI+ 使用缩放矩阵
   GdipCreateMatrix(@matrix)
   GdipScaleMatrix(matrix, m_DpiX, m_DpiY, MatrixOrderAppend)
   If (angle Mod 360) <> 0 Then
      '平移旋转中心到原点
      GdipTranslateMatrix(matrix, - centerX * m_DpiX, - centerY * m_Dpiy, MatrixOrderAppend)
      ' 设置旋转
      GdipRotateMatrix(matrix, angle, MatrixOrderAppend)
      ' 平移回旋转中心
      GdipTranslateMatrix(matrix, centerX * m_DpiX, centerY * m_DpiY, MatrixOrderAppend)
   End If
   ' 应用变换
   GdipSetWorldTransform(m_GpDC, matrix)
   
End Sub

'--------------------------------------------------------------------------------
Private Sub yGDI.Pen(ByVal cWidth As Long, ByVal crColor As Long = 0, ByVal iStyle As Long = PS_SOLID) '设置笔，画框线用
   'nPenStyle ------ Long，指定画笔样式，可以是下述常数之一
   'PS_SOLID        画笔画出的是实线
   'PS_DASH         画笔画出的是虚线（nWidth必须不大于1）
   'PS_DOT          画笔画出的是点线（nWidth必须不大于1）
   'PS_DASHDOT      画笔画出的是点划线（nWidth必须不大于1）
   'PS_DASHDOTDOT   画笔画出的是点-点-划线（nWidth必须不大于1）
   'PS_NULL         画笔不能画图
   'PS_INSIDEFRAME  由椭圆、矩形、圆角矩形、饼图以及弦等生成的封闭对象框时，画线宽度向内扩展。如指定的准确RGB颜色不存在，就进行抖动处理
   Dim hOldPen As HGDIOBJ
   If cWidth = 0 Then iStyle = PS_NULL
   nPen = CreatePen_yGDIResourcePool(iStyle, cWidth * m_DpiX, crColor) '创建新画笔
   'nPen = CreatePen(iStyle, cWidth, crColor) '创建新画笔
   hOldPen = SelectObject(m_Dc, nPen)    '画笔存入DC

End Sub
'--------------------------------------------------------------------------------
Private Sub yGDI.Brush(ByVal crColor As Long) '设置刷子，用于填充颜色
   'crColor 颜色，=-1 创建空画刷子，才能画出空心来
   Dim hOldBrush As HGDIOBJ
   
   nBrush = CreateSolidBrush_yGDIResourcePool(crColor)
   'If crColor=-1 Then  nBrush = GetStockObject(NULL_BRUSH )  Else nBrush =  CreateSolidBrush(crColor)
   hOldBrush = SelectObject(m_Dc, nBrush)
   'DeleteObject hOldBrush
End Sub
'--------------------------------------------------------------------------------
Private Sub yGDI.BrushHatch(fnStyle As Long, crColor As Long = 0) '设置 样式 刷子，用于填充
   'fnStyle
   'HS_BDIAGONAL     从右到左45度 斜纹
   'HS_CROSS         十字线
   'HS_DIAGCROSS    45度十字线
   'HS_FDIAGONAL     从左到右45度 斜纹
   'HS_HORIZONTAL   水平纹
   'HS_VERTICAL     垂直纹
   'crColor 颜色
   Dim hOldBrush As HGDIOBJ
   nBrush =CreateSolidBrush_yGDIResourcePool(crColor,fnStyle)
   'nBrush = CreateHatchBrush(fnStyle, crColor)
   hOldBrush = SelectObject(m_Dc, nBrush)
   'DeleteObject hOldBrush
End Sub

'--------------------------------------------------------------------------------
Private Sub yGDI.DrawLine(ByVal X1 As Long, ByVal Y1 As Long, ByVal X2 As Long, ByVal Y2 As Long)
   Dim nP(1) As Point
   'MoveToEx m_Dc,X1,Y1,@lpPoint             '设置起点
   'LineTo m_Dc,X2,Y2                      '画到终点
   nP(0).x = X1 * m_DpiX
   nP(0).y = Y1 * m_DpiY
   nP(1).x = X2 * m_DpiX
   np(1).y = y2 * m_DpiY
   Polyline m_Dc, @nP(0), 2
End Sub
'--------------------------------------------------------------------------------
Private Sub yGDI.DrawArc(ByVal X As Long, ByVal Y As Long, ByVal W As Long, ByVal H As Long, ByVal StartAngle As Single, ByVal EndAngle As Single) '画圆弧
   'x y w h 一个假象的圆，位置和宽度高度
   'StartAngle  相对于x轴的起始角度（以度为单位）。0度为原的右边中部，
   'EndAngle    顺时针转了多少角度
   '
   Dim As Long nXStartArc, nYStartArc, nXEndArc, nYEndArc
   Dim ppi As Double = 3.1415926535897932 / 180
   Dim As Long zx, zy
   'x=中心x + w半径 * Cos(角度)
   'y=中心y + h半径 * Sin(角度)
   zx = (x + w / 2)
   zy = (Y + H / 2)
   nXStartArc = zx + (W / 2) *Cos(StartAngle * ppi )
   nYStartArc = zy + (H / 2) *Sin(StartAngle * ppi )
   nXEndArc = (X + W / 2) + (W / 2) *Cos(EndAngle * ppi )
   nYEndArc = (Y + H / 2) + (H / 2) *Sin(EndAngle * ppi )
   
   Arc m_Dc, X * m_DpiX, Y * m_DpiY, (X + W) * m_DpiX, (Y + H) * m_DpiY, nXStartArc, nYStartArc, nXEndArc, nYEndArc
   'AngleArc m_Dc, x, y, x+w,y+h, nXStartArc, nYStartArc,nXEndArc,nYEndArc
   
End Sub
'--------------------------------------------------------------------------------
Private Sub yGDI.DrawFrame(ByVal X As Long, ByVal Y As Long, ByVal W As Long = 0, ByVal H As Long = 0)
   If w = 0 And h = 0 Then
      Rectangle m_Dc, X * m_DpiX, Y * m_DpiY, m_Width , m_Height 
   Else
      Rectangle m_Dc, X * m_DpiX, Y * m_DpiY, (X + W) * m_DpiX, (Y + H) * m_DpiY
   End If   
End Sub
'--------------------------------------------------------------------------------
Private Sub yGDI.DrawEllipse(ByVal X As Long, ByVal Y As Long, ByVal W As Long, ByVal H As Long)
   Ellipse m_Dc, X * m_DpiX, Y * m_DpiY, (X + W) * m_DpiX, (Y + H) * m_DpiY
End Sub
'--------------------------------------------------------------------------------
Private Sub yGDI.DrawCircleFrame(ByVal X As Long, ByVal Y As Long, ByVal W As Long, ByVal H As Long, ByVal wC As Long, ByVal hC As Long) '描绘一个圆角矩形
   RoundRect m_Dc, X * m_DpiX, Y * m_DpiY, (X + W) * m_DpiX, (Y + H) * m_DpiY, wC * m_DpiX, hC * m_DpiY
End Sub
Private Sub yGDI.DrawPolygon(Points() As Point) 'GDI+ 描绘一个多边形
   Dim i As Long, u As Long
   u = UBound(Points)
   ReDim gppp(u) As Point
   For i = 0 To U
      gppp(i).x = Points(i).x *m_DpiX
      gppp(i).y = Points(i).y *m_Dpiy
   Next
   Polygon m_Dc, @gppp(0), u + 1
End Sub
'--------------------------------------------------------------------------------
Private Sub yGDI.Font(fName As WString = "Microsoft YaHei", ByVal fSize As Long = 9, ByVal Bold As UByte = False, Italic As UByte = False, ByVal Underline As UByte = False, ByVal StrikeOut As UByte = False)
   'ByRef wszFaceName As WString, ByVal lPointSize As Long, ByVal DPI As Long = 96, _
   '      ByVal lWeight    As Long  = 0, ByVal bItalic      As UByte = False, ByVal bUnderline As UByte = False, _
   '      ByVal bStrikeOut As UByte = False, ByVal bCharSet As UByte = DEFAULT_CHARSET, lfWidth As Long = 0
   '      , lfEscapement As Long, lfOrientation As Long) As HFONT
   
   Dim oFont As HGDIOBJ
   Dim nBold As Long
   If Bold Then nBold = FW_BOLD Else nBold = FW_NORMAL
   'If tFont   Then DeleteObject tFont      : tFont   = 0
   tFont = CreateFont_yGDIResourcePool(fName, m_DpiX * fSize, 0, 0, nBold, Italic, Underline, StrikeOut)
   oFont = SelectObject(m_Dc, tFont)
   'DeleteObject oFont '销毁老字体
   
End Sub

Private Sub yGDI.DrawStringFC(ByVal X As Long, ByVal Y As Long, nText As WString, tColor As Long, nName As WString = "Microsoft YaHei", ByVal fSize As Long = 9, ByVal Bold As UByte = False) '描绘制指定的文本字符串，带字体和颜色
   This.SetColor tColor
   This.Font nName, fSize, Bold
   This.DrawString X, Y, nText
End Sub
Private Sub yGDI.DrawString(ByVal X As Long, ByVal Y As Long, wText As WString) '描绘制指定的文本字符串
   TextOutW m_Dc, X * m_DpiX, Y * m_DpiY, wText, Len(wText)

End Sub

'--------------------------------------------------------------------------------
Private Function yGDI.DrawTextFC(X As Long, Y As Long, W As Long, H As Long, nText As WString, uFormat As ULong = 0, tColor As Long, nName As WString = "Microsoft YaHei", ByVal fSize As Long = 9, ByVal Bold As UByte = False) As Long  '指定的矩形中绘制格式化的文本，带字体和颜色，样式为组合，见VFB帮助。
   This.SetColor tColor
   This.Font nName, fSize, Bold
   Function = This.DrawTexts(X, Y, w, h, nText, uFormat)
End Function
Private Function yGDI.DrawTexts(X As Long, Y As Long, W As Long, H As Long, nText As WString, uFormat As ULong = 0) As Long  '指定的矩形中绘制格式化的文本
   'uFormat 指定格式化文本的方法。
   'DT_BOTTOM  将文本对齐到矩形的底部。该值仅与DT_SINGLELINE值一起使用。
   'DT_LEFT    将文本对准左侧。(默认)
   'DT_RIGHT   将文本对齐到右侧。
   'DT_TOP     将文本对齐到矩形的顶部。(默认)
   'DT_CENTER  在矩形中居中文字。
   
   'DT_CALCRECT     返回格式化文本的高度，但不绘制文本。
   'DT_EDITCONTROL  复制多行编辑控件的文本显示特性。具体而言，以与编辑控件相同的方式计算平均字符宽度，并且该函数不显示部分可见的最后一行。
   'DT_END_ELLIPSIS 如果字符串的末尾不适合矩形，则会被截断，并添加省略号。
   'DT_HIDEPREFIX   忽略文本中的＆符号（&）前缀字符。
   'DT_NOPREFIX     关闭前缀字符的处理。
   'DT_INTERNAL     使用系统字体来计算文本度量。
   'DT_MODIFYSTRING 修改指定的字符串以匹配显示的文本。
   'DT_PATH_ELLIPSIS 对于显示的文本，用椭圆替换字符串中间的字符，以使结果符合指定的矩形。
   'DT_RTLREADING   右向左阅读顺序布局
   'DT_SINGLELINE   仅在一行上显示文字。
   'DT_TABSTOP      设置制表位。
   'DT_VCENTER      纵向中心文本。该值仅与DT_SINGLELINE值一起使用。
   'DT_WORDBREAK    自动换行
   'DT_WORD_ELLIPSIS 截断任何不适合矩形的单词并添加省略号。
   
   Dim rr As Rect
   rr.Left = X *m_DpiX
   rr.top = y * m_DpiY
   rr.Right = (x + w) *m_DpiX
   rr.bottom = (y + h) * m_DpiY
   Function = DrawTextW (m_Dc, nText, -1, @rr, uFormat)
End Function

'--------------------------------------------------------------------------------
Private Sub yGDI.DrawFrameStr(ByVal X As Long, ByVal Y As Long, nText As WString) '描绘描边字，轮廓字，轮廓先设置笔，字为正常字
   BeginPath(m_Dc) ';//开始轨迹
   TextOutW  m_Dc, X * m_DpiX, Y * m_DpiY, nText, Len(nText)
   'FlattenPath(m_Dc) ';//用直线封闭轨迹
   EndPath(m_Dc) ';//结束轨迹
   StrokePath(m_Dc) ' ;  //画出轨迹
   'FillPath(gg.m_Dc) ' ;  //画出轨迹
   TextOutW  m_Dc, X * m_DpiX, Y * m_DpiY, nText, Len(nText) '再画字
End Sub
'--------------------------------------------------------------------------------
Private Sub yGDI.DrawFrameStrR(ByVal X As Long, ByVal Y As Long, nText As WString, ByVal bColor As Long) '绕写方式的轮廓字
   
   Dim xi As Long, yi As Long, tColor As Long
   Dim As Long tX, tY
   tx = X * m_DpiX
   ty = Y * m_DpiY
   tColor = GetTextColor(m_Dc)
   SetTextColor m_Dc, bColor
   For xi = -1 To 1
      For yi = -1 To 1
         TextOutW  m_Dc, tX + xi, tY + yi, nText, Len(nText) '再画字
      Next
   Next
   SetTextColor m_Dc, tColor
   TextOutW  m_Dc, tX, tY, nText, Len(nText) '再画字
   
End Sub
'--------------------------------------------------------------------------------
Private Sub yGDI.DrawFrameText(X As Long, Y As Long, W As Long, H As Long, nText As WString, uFormat As ULong = 0) '描绘描边字，轮廓字，轮廓先设置笔，字为正常字
   Dim rr As rect
   SetRect @rr, x *m_DpiX, y * m_DpiY, (x + w) *m_DpiX, (y + h) * m_DpiY
   BeginPath(m_Dc) ';//开始轨迹
   DrawTextW  m_Dc, nText, Len(nText), @rr, uFormat
   'FlattenPath(m_Dc) ';//用直线封闭轨迹
   EndPath(m_Dc) ';//结束轨迹
   StrokePath(m_Dc) ' ;  //画出轨迹
   'FillPath(gg.m_Dc) ' ;  //画出轨迹
   DrawTextW  m_Dc, nText, Len(nText), @rr, uFormat '再画字
End Sub
'--------------------------------------------------------------------------------
Private Sub yGDI.DrawFrameTextR(X As Long, Y As Long, W As Long, H As Long, nText As WString, bColor As Long, uFormat As ULong = 0) '绕写方式的轮廓字
   Dim rr As rect
   Dim xi As Long, yi As Long, tColor As Long
   Dim As Long tX, tY, nX, nY
   tx = X * m_DpiX
   ty = Y * m_DpiY
   nx = (x + w) *m_DpiX
   ny = (y + h) * m_DpiY
   tColor = GetTextColor(m_Dc)
   SetTextColor m_Dc, bColor
   For xi = -1 To 1
      For yi = -1 To 1
         SetRect @rr, tx + xi, ty + yi, nx + xi, ny + yi
         DrawTextW  m_Dc, nText, Len(nText), @rr, uFormat '画字
      Next
   Next
   SetTextColor m_Dc, tColor
   SetRect @rr, tx, ty, nx, ny
   DrawTextW  m_Dc, nText, Len(nText), @rr, uFormat '再画字
End Sub
'--------------------------------------------------------------------------------
Private Sub yGDI.SetColor(ByVal tColor As Long, ByVal bColor As Long = -1)
   'bColor=-1  文字背景不设置，画字是透明的。
   SetTextColor m_Dc, tColor
   If bColor = -1 Then
      SetBkMode m_Dc, TRANSPARENT  '背景保持不变,设置这个后，画上的字是透明的
   Else
      SetBkMode m_Dc, OPAQUE  '在绘制文本，阴影画笔或钢笔之前，背景填充当前的背景颜色。
      SetBkColor m_Dc, bColor
      
   End If
End Sub
'--------------------------------------------------------------------------------
Private Sub yGDI.InvertPixels(X As Long, Y As Long, W As Long, H As Long) '将指定的矩形中像素颜色翻转
   Dim rr As Rect
   SetRect @rr, X *m_DpiX, Y * m_DpiY, (X + W) *m_DpiX, (Y + H) * m_DpiY
   InvertRect m_Dc, @rr
   
End Sub
'--------------------------------------------------------------------------------
Private Function yGDI.GetPixel(ByVal x As Long, ByVal y As Long) As Long
   Function = .GetPixel(m_Dc,  x *m_DpiX, y * m_DpiY)
End Function
'--------------------------------------------------------------------------------
Private Function yGDI.SetPixel(ByVal x As Long, ByVal y As Long, ByVal crColor As Long) As Long
   Function = .SetPixel(m_Dc,  x *m_DpiX, y * m_DpiY, crColor) '返回原来像素点的颜色
End Function
'--------------------------------------------------------------------------------
Private Sub yGDI.DrawImgRes(hInst As HINSTANCE ,ResName As String ,X As Long ,Y As Long ,W As Long = 0 ,H As Long = 0 ,dimPercent As Long = 0 ,bGrayScale As Long = False) '画资源里的图片
   'ResName  图像库中图像的名称。只有嵌入为原始数据（RCDATA类型）的图像才有效。 必须是格式为.png，.jpg，.gif，.tiff的图
   'dimPercent     [in] 调光的百分比 (1-99)
   'bGrayScale     [in] True 或 False. 转换成灰度.
   
   Dim nIcon As HICON
   Dim ResImg As String = ResName
   Dim ffi   As Long = InStr(ResImg ,"|")
   if ffi > 0 Then ResImg = Mid(ResImg ,ffi + 1)
   if Left(ResImg ,7) = "BITMAP_" Then
      Dim nBmp As HBITMAP = LoadImageA(hInst ,ResImg ,IMAGE_BITMAP ,W *m_DpiX ,H * m_DpiY ,LR_DEFAULTCOLOR)
      Dim po   As ICONINFO
      po.fIcon    = True
      po.hbmColor = nBmp
      po.hbmMask  = nBmp
      nIcon       = CreateIconIndirect(@po)
      DeleteObject nBmp
   ElseIf Left(ResImg ,5) = "ICON_" Or ResImg = "AAAAA_APPICON" Then
      nIcon = LoadImageA(hInst ,ResImg ,IMAGE_ICON ,W *m_DpiX ,H * m_DpiY ,LR_DEFAULTCOLOR) '从资源里加载图标
   Else 
      nIcon = AfxGdipIconFromRes(hInst , ResName ,dimPercent ,bGrayScale)
   End if   
   If nIcon Then
      DrawIconEx m_Dc ,X *m_DpiX ,Y * m_DpiY ,nIcon ,W *m_DpiX ,H * m_DpiY ,NULL ,NULL ,DI_NORMAL
      DestroyIcon nIcon
   End If
                                                             
End Sub
'--------------------------------------------------------------------------------
Private Sub yGDI.DrawImgFile(FileName As WString, X As Long, Y As Long, W As Long = 0, H As Long = 0, dimPercent As Long = 0, bGrayScale As Long = False) '画资源里的图片
   'FileName  文件的绝对路径 必须是格式为.png，.jpg，.gif，.tiff的图
   'dimPercent     [in] 调光的百分比 (1-99)
   'bGrayScale     [in] True 或 False. 转换成灰度.
   Dim nWidth As Long, nHeight As Long, bm As BITMAP
   '将图像加载为位图
   Dim hbmp As HICON
   Dim kzm As WString *10 =  LCase(Right(FileName,4))

   If kzm = ".ico" Then
      hbmp = LoadImageW(0 ,FileName ,IMAGE_ICON , W *m_DpiX, H * m_DpiY ,LR_LOADFROMFILE) 
   ElseIf kzm = ".cur" Or   kzm = ".ani" Then 
      hbmp = LoadImageW(0 ,FileName ,IMAGE_CURSOR ,W *m_DpiX, H * m_DpiY ,LR_LOADFROMFILE Or LR_DEFAULTSIZE ) 
   Else    
      hbmp = AfxGdipIconFromFile( FileName ,dimPercent ,bGrayScale)
   End If 
   If hbmp Then
      DrawIconEx m_Dc, X *m_DpiX, Y * m_DpiY, hbmp, W *m_DpiX, H * m_DpiY, NULL, NULL, DI_NORMAL
      DestroyIcon hbmp
   End If
   
End Sub

Private Sub yGDI.DrawImgBuffer(Buffer As Any Ptr, bufferSize As ULong, X As Long, Y As Long, W As Long = 0, H As Long = 0, dimPercent As Long = 0, bGrayScale As Long = False) '画数组里的图片
   'PicPtr  图像数组指针。 必须是格式为.png，.jpg，.gif，.tiff的图
   'PicSize 图像数组大小
   'dimPercent     [in] 调光的百分比 (1-99)
   'bGrayScale     [in] True 或 False. 转换成灰度.
   Dim nWidth As Long, nHeight As Long, bm As BITMAP
   '将图像加载为位图
   Dim hbmp As HICON = AfxGdipIconFromBuffer(Buffer, bufferSize, dimPercent, bGrayScale)
   If hbmp Then
      DrawIconEx m_Dc, x *m_DpiX, y * m_DpiY, hbmp, w *m_DpiX, h * m_DpiY, Null, Null, DI_NORMAL
      DestroyIcon hbmp
   End If
   
End Sub

Private Sub yGDI.LoadImgBuffer(Buffer As Any Ptr, bufferSize As ULong, dimPercent As Long = 0, bGrayScale As Long = False, clrBackground As Long = 0)
   
   Dim bm As BITMAP

   '将图像加载为位图
   If m_hBmp2 Then DeleteObject m_hBmp2
   If m_bDc Then DeleteDC m_bDc
      '把GDI颜色转换为GDI+颜色
      Dim As UInteger c1 = (&H00FF0000 And clrBackground) ,c2 = (&H000000FF And clrBackground) ,c3 = (&HFF00FF00 And clrBackground)
      c1      Shr= 16
      c2      Shl= 16
      c1      = c1 Or c2 Or c3 Or &HFF000000   
   m_hBmp2 = AfxGdipImageFromBuffer(Buffer, bufferSize, dimPercent, bGrayScale, IMAGE_BITMAP, c1)
   If m_hBmp2 Then
      '检索位图的宽度和高度
      
      If GetObject(m_hBmp2, SizeOf(BITMAP), @bm) Then
         m_ImgWidth = bm.bmWidth
         m_ImgHeight = bm.bmHeight
         
      End If
      
      m_bDc = CreateCompatibleDC(m_Dc)
      DeleteObject SelectObject(m_bDc, m_hBmp2)
      DeleteObject m_hBmp2
   End If
End Sub
'========================================================================================
'将位图保存到文件。
'参数:
'- wszFileName = 要保存的图像的路径名称。
'- wszMimeType = MIME类型 (默认: "image/bmp").
'"image/bmp" = Bitmap (.bmp)
'"image/gif" = GIF (.gif)
'"image/jpeg" = JPEG (.jpg)
'"image/png" = PNG (.png)
'"image/tiff" = TIFF (.tiff)
'返回值:
'如果方法成功，则返回Ok，它是Status枚举的一个元素。
'如果方法失败，它将返回Status枚举的其他元素之一。
'========================================================================================
Private Function yGDI.SaveBitmap(wszFileName As WString,  wszMimeType As WString = "image/bmp") As Long
   Function = AfxGdipSaveHBITMAPToFile(m_Bmp, wszFileName, wszMimeType)
End Function
'--------------------------------------------------------------------------------
Private Function yGDI.LoadImgRes(hInst As HINSTANCE, ResName As WString, dimPercent As Long = 0, bGrayScale As Long = False, clrBackground As Long = 0) As HANDLE '加载图像到 m_bDc ，便于后面重复使用，再次加载将消耗前面加载的。
   'FileName  文件的绝对路径 必须是格式为.png，.jpg，.gif，.tiff的图
   'dimPercent     [in] 调光的百分比 (1-99)
   'bGrayScale     [in] True 或 False. 转换成灰度.
   Dim bm As BITMAP
   '将图像加载为位图
   If m_hBmp2 Then DeleteObject m_hBmp2
   If m_bDc Then DeleteDC m_bDc
      '把GDI颜色转换为GDI+颜色
      Dim As UInteger c1 = (&H00FF0000 And clrBackground) ,c2 = (&H000000FF And clrBackground) ,c3 = (&HFF00FF00 And clrBackground)
      c1      Shr= 16
      c2      Shl= 16
      c1      = c1 Or c2 Or c3 Or &HFF000000   
   m_hBmp2 = AfxGdipBitmapFromRes(hInst, ResName, dimPercent, bGrayScale, c1)
   If m_hBmp2 Then
      '检索位图的宽度和高度
      If GetObject(m_hBmp2, SizeOf(BITMAP), @bm) Then
         m_ImgWidth = bm.bmWidth
         m_ImgHeight = bm.bmHeight
      End If
      m_bDc = CreateCompatibleDC(m_Dc)
      DeleteObject SelectObject(m_bDc, m_hBmp2)
   End If
   Function = m_hBmp2
End Function
Private Sub yGDI.LoadBmpRes(hInst As HINSTANCE, ResName As WString, dimPercent As Long = 0, bGrayScale As Long = False) '加载图像到 m_bDc ，便于后面重复使用，再次加载将消耗前面加载的。
   'FileName  文件的绝对路径 必须是格式为.png，.jpg，.gif，.tiff的图
   'dimPercent     [in] 调光的百分比 (1-99)
   'bGrayScale     [in] True 或 False. 转换成灰度.
   Dim bm As BITMAP
   '将图像加载为位图
   If m_hBmp2 Then DeleteObject m_hBmp2
   If m_bDc Then DeleteDC m_bDc
   m_hBmp2 = LoadImageW(hInst, ResName, IMAGE_BITMAP, 0, 0, LR_DEFAULTCOLOR Or LR_DEFAULTSIZE Or IIf(bGrayScale, LR_MONOCHROME, 0))
     If m_hBmp2 Then
      '检索位图的宽度和高度
      If GetObject(m_hBmp2, SizeOf(BITMAP), @bm) Then
         m_ImgWidth = bm.bmWidth
         m_ImgHeight = bm.bmHeight
      End If
      m_bDc = CreateCompatibleDC(m_Dc)
      DeleteObject SelectObject(m_bDc, m_hBmp2)
   End If
End Sub
'--------------------------------------------------------------------------------
Private Sub yGDI.LoadImgFile(FileName As WString ,dimPercent As Long = 0 ,bGrayScale As Long = False ,clrBackground As Long = 0) '加载图像到 m_bDc ，便于后面重复使用，再次加载将消耗前面加载的。
   'FileName  文件的绝对路径 必须是格式为.png，.jpg，.gif，.tiff的图
   'dimPercent     [in] 调光的百分比 (1-99)
   'bGrayScale     [in] True 或 False. 转换成灰度.
   
   '将图像加载为位图
   If m_hBmp2 Then DeleteObject m_hBmp2
   If m_bDc   Then DeleteDC m_bDc
   Dim kzm As String = LCase(Right(FileName ,4))
   If kzm = ".ico" Then
      m_hBmp2 = IconFileToBitmap(FileName ,clrBackground,IMAGE_ICON)
   ElseIf   kzm = ".ani" or kzm = ".cur"  then 
      m_hBmp2 = IconFileToBitmap(FileName ,clrBackground, IMAGE_CURSOR)      
   Else
      '把GDI颜色转换为GDI+颜色
      Dim As UInteger c1 = (&H00FF0000 And clrBackground) ,c2 = (&H000000FF And clrBackground) ,c3 = (&HFF00FF00 And clrBackground)
      c1      Shr= 16
      c2      Shl= 16
      c1      = c1 Or c2 Or c3 Or &HFF000000
      m_hBmp2 = AfxGdipBitmapFromFile( FileName ,dimPercent ,bGrayScale ,c1)
   End If
   If m_hBmp2 Then
      '检索位图的宽度和高度   
      Dim bm As BITMAP
      If GetObject(m_hBmp2 ,SizeOf(BITMAP) ,@bm) Then
         m_ImgWidth  = bm.bmWidth
         m_ImgHeight = bm.bmHeight
      End If
      'print "检索位图的宽度和高度", m_ImgWidth,m_ImgHeight
      m_bDc = CreateCompatibleDC(m_Dc)
      DeleteObject SelectObject(m_bDc ,m_hBmp2)
   End If
End Sub
'--------------------------------------------------------------------------------
Private Sub yGDI.DrawCopyImg(xDest As Long, yDest As Long, wDest As Long, hDest As Long, xSrc As Long, ySrc As Long, wSrc As Long, hSrc As Long, rop As DWORD = SRCCOPY) '描绘由LoadImg加载来的图
   'xywh Dest 目标  xywh Src 源
   'rop 光栅操作代码
   'BLACKNESS：表示使用与物理调色板的索引0相关的色彩来填充目标矩形区域，（对缺省的物理调色板而言，该颜色为黑色）。
   'DSTINVERT：表示使目标矩形区域颜色取反。
   'MERGECOPY：表示使用布尔型的And（与）操作符将源矩形区域的颜色与特定模式组合一起。
   'MERGEPAINT：通过使用布尔型的Or（或）操作符将反向的源矩形区域的颜色与目标矩形区域的颜色合并。
   'NOTSRCCOPY：将源矩形区域颜色取反，于拷贝到目标矩形区域。
   'NOTSRCERASE：使用布尔类型的Or（或）操作符组合源和目标矩形区域的颜色值，然后将合成的颜色取反。
   'PATCOPY：将特定的模式拷贝到目标位图上。
   'PATPAINT：通过使用布尔Or（或）操作符将源矩形区域取反后的颜色值与特定模式的颜色合并。然后使用Or（或）操作符将该操作的结果与目标矩形区域内的颜色合并。
   'PATINVERT：通过使用Xor（异或）操作符将源和目标矩形区域内的颜色合并。
   'SRCAND：通过使用And（与）操作符来将源和目标矩形区域内的颜色合并。
   'SRCCOPY：将源矩形区域直接拷贝到目标矩形区域。
   'SRCERASE：通过使用And（与）操作符将目标矩形区域颜色取反后与源矩形区域的颜色值合并。
   'SRCINVERT：通过使用布尔型的Xor（异或）操作符将源和目标矩形区域的颜色合并。
   'SRCPAINT：通过使用布尔型的Or（或）操作符将源和目标矩形区域的颜色合并。
   'WHITENESS：使用与物理调色板中索引1有关的颜色填充目标矩形区域。（对于缺省物理调色板来说，这个颜色就是白色）。
   SetStretchBltMode m_Dc, HALFTONE  ' COLORONCOLOR BLACKONWHITE

   StretchBlt(m_Dc, xDest *m_DpiX, yDest *m_DpiY, wDest *m_DpiX, hDest *m_DpiY, m_bDc, xSrc, ySrc, wSrc, hSrc, rop)
End Sub
Private Sub yGDI.DrawCopyImgRotate(xDest As Long, yDest As Long, wDest As Long, hDest As Long, xSrc As Long, ySrc As Long, wSrc As Long, hSrc As Long, angle As Long)
   Dim pt(3) As Point, defPt(3) As Point
   Dim notPI As Double = 3.14 / 180
   Dim As Double thetS, thetC
   Dim As Long   ret
   
   pt(0).x = - wDest * 0.5
   pt(0).y = - hDest * 0.5
   
   pt(1).x = pt(0).x + wDest
   pt(1).y = pt(0).y
   
   pt(2).x = pt(0).x
   pt(2).y = pt(0).y + hDest
   
   thetS      = Sin(angle * notPI)
   thetC      = Cos(angle * notPI)
   defPt(0).x = ((pt(0).x * thetC - pt(0).y * thetS) + xDest + wDest * 0.5) * m_DpiX
   defPt(0).y = ((pt(0).x * thetS + pt(0).y * thetC) + yDest + hDest * 0.5) *m_DpiY
   
   defPt(1).x = ((pt(1).x * thetC - pt(1).y * thetS) + xDest + wDest * 0.5) *m_DpiX
   defPt(1).y = ((pt(1).x * thetS + pt(1).y * thetC) + yDest + hDest * 0.5) *m_DpiY
   
   defPt(2).x = ((pt(2).x * thetC - pt(2).y * thetS) + xDest + wDest * 0.5) *m_DpiX
   defPt(2).y = ((pt(2).x * thetS + pt(2).y * thetC) + yDest + hDest * 0.5) *m_DpiY
   
   PlgBlt(m_Dc, @defPt(0), m_bDc, xSrc, ySrc, wSrc, hSrc, 0, 0, 0)
   
End Sub
Private Sub yGDI.DrawCopyImgPlgBlt(tlX As Long, tlY As Long, rlX As Long, rlY As Long, lbX As Long, lbY As Long, xSrc As Long, ySrc As Long, wSrc As Long, hSrc As Long) '异形描绘由LoadImg加载来的图,就是将正常四边形的三个角画到下面坐标产生异形： tlX,tlY=左上角, rlX,rlY=右上角, lbX,lbY=左下角
   Dim defPt(3) As Point

   
   defPt(0).x = tlX * m_DpiX
   defPt(0).y = tlY *m_DpiY
   
   defPt(1).x = rlX *m_DpiX
   defPt(1).y = rlY *m_DpiY
   
   defPt(2).x = lbX *m_DpiX
   defPt(2).y = lbY *m_DpiY
   
   PlgBlt(m_Dc, @defPt(0), m_bDc, xSrc, ySrc, wSrc, hSrc, 0, 0, 0)
   
End Sub



'--------------------------------------------------------------------------------
Private Sub yGDI.DrawCopyImgAlpha(xDest As Long, yDest As Long, wDest As Long, hDest As Long, xSrc As Long, ySrc As Long, wSrc As Long, hSrc As Long, TeMeDu As Long) '半透明 描绘由LoadImg加载来的图
   'xywh Dest 目标  xywh Src 源
   'TeMeDu 透明度，百分比， 0 不透明 100 完成透明
   'Dim nAlpha As Long = (100-TeMeDu)*2.55
   Dim ftn As BLENDFUNCTION
   ftn.BlendOp = 0       '这个参数必须也只能为AC_SRC_OVER(0x00),意思就是把源图片覆盖到目标之上.
   ftn.BlendFlags = 0     '必须为0
   ftn.SourceConstantAlpha = (100 - TeMeDu) * 2.55 '简写为SCA,指定源图片的透明度,这个值是会和源图片的Alpha通道值合并计算的.，0为完全透明，255为完全不透明
   ftn.AlphaFormat = 0  '可以填两种,一种是0x00,一种是AC_SRC_ALPHA(0x01).
   AlphaBlend(m_Dc, xDest *m_DpiX, yDest *m_DpiY, wDest *m_DpiX, hDest *m_DpiY, m_bDc, xSrc, ySrc, wSrc, hSrc, ftn)
End Sub
'--------------------------------------------------------------------------------
Private Sub yGDI.DrawCopyImgColor(xDest As Long, yDest As Long, wDest As Long, hDest As Long, xSrc As Long, ySrc As Long, wSrc As Long, hSrc As Long, tColor As Long) '扣色 描绘由LoadImg加载来的图
   'xywh Dest 目标  xywh Src 源
   'tColor 将源位图中的RGB颜色视为透明，扣除此色
   TransparentBlt(m_Dc, xDest *m_DpiX, yDest *m_DpiY, wDest *m_DpiX, hDest *m_DpiY, m_bDc, xSrc, ySrc, wSrc, hSrc, tColor)
End Sub

'--------------------------------------------------------------------------------
Private Sub yGDI.GpPen(nWidth As REAL, nColor As ARGB = &HFF000000, endW As REAL = 0, endH As REAL = 0, isFilled As BOOL = 0, startW As REAL = 0, startH As REAL = 0, startCap As GpLineCap = 0, endCap As GpLineCap = 0) 'GDI+ 设置笔，画框线用 基本笔，颜色和笔粗
   '宽度=0 不画线
   'If nGpPen Then GdipDeletePen nGpPen
   'If nWidth < 0.01 Then
   '   nGpPen = 0
   'Else
   '   GdipCreatePen1 nColor, nWidth, 2, @nGpPen
   'End If
   nGpPen = GdipCreatePen_yGDIResourcePool(nWidth, nColor, endW, endH, isFilled, startW, startH, startCap, endCap)
End Sub
'--------------------------------------------------------------------------------
Private Sub yGDI.GpArrowCap(W As REAL, H As REAL, isFilled As BOOL, W2 As REAL = 0, H2 As REAL = 0) 'GDI+ 给笔设置起点或终点的箭头键帽，宽高和填充，
   If nGpPen Then
      Dim As GpCustomLineCap Ptr sGpCap,eGpCap  '创建键帽
      If W2 > 0 And H2 > 0 Then
         GdipCreateAdjustableArrowCap W2, H2, isFilled, Cast(Any Ptr, @sGpCap)
         GdipSetPenCustomStartCap nGpPen, sGpCap
         GdipDeleteCustomLineCap sGpCap
      Else
         GdipSetPenCustomStartCap nGpPen, NULL
      End If
      If W > 0 And H > 0 Then
         GdipCreateAdjustableArrowCap W, H, isFilled, Cast(Any Ptr, @eGpCap)
         GdipSetPenCustomEndCap nGpPen, eGpCap
         GdipDeleteCustomLineCap eGpCap
      end if
   End If
End Sub
Sub yGDI.GpCap(startCap As GpLineCap, endCap As GpLineCap)
   If nGpPen Then
      GdipSetPenStartCap(nGpPen, startCap)
      GdipSetPenEndCap(nGpPen, endCap)
   End If
End Sub

'--------------------------------------------------------------------------------
Private Sub yGDI.GpBrush(ByVal nColor As ARGB = 0) 'GDI+ 设置刷子，用于填充颜色 0为空刷子
   '当nColor=0 空刷子,取消填充,就是不填充
   'If nGpBrush Then GdipDeleteBrush nGpBrush 'GDI+ 纯色刷
   nGpBrush =GdipCreateBrush_yGDIResourcePool(nColor,0,0,0,0,0,0,0)
End Sub
'--------------------------------------------------------------------------------
Private Sub yGDI.GpBrushGradient(X1 As Long, Y1 As Long, X2 As Long, Y2 As Long, Color1 As ARGB, Color2 As ARGB, WrapMode As Long = WrapModeTileFlipXY) 'GDI+ 渐变
   '从 XY1 到 XY2 渐变，颜色是 Color1 到 Color2，当不够填充目标时，WrapMode 设置平铺方式
   'WrapMode 平铺
   'WrapModeTile        =0 平铺而不翻转
   'WrapModeTileFlipX   =1 平铺水平翻转
   'WrapModeTileFlipY   =2 平铺垂直翻转
   'WrapModeTileFlipXY  =3 平铺垂直翻转，平铺水平翻转
   'WrapModeClamp       =4 不进行平铺
   'If nGpBrush Then GdipDeleteBrush nGpBrush 'GDI+ 刷
   'Dim As GpPointF point1, point2
   'point1.x = X1
   'point1.y = Y1
   'point2.x = X2
   'point2.y = Y2
   'GdipCreateLineBrush @point1, @point2, Color1, Color2, WrapMode, Cast(GpLineGradient Ptr Ptr, @nGpBrush)
   nGpBrush = GdipCreateBrush_yGDIResourcePool(0, X1, Y1, X2, Y2, Color1, Color2, WrapMode)
End Sub
'--------------------------------------------------------------------------------
Private Sub yGDI.GpDrawLine(X1 As Single, Y1 As Single, X2 As Single, Y2 As Single) 'GDI+ 画线
   '假如坐标和尺寸有小数时，输出画面会变虚化，因此需要整数化处理。roundf()
   If nGpPen Then GdipDrawLine m_GpDC, nGpPen, X1, Y1, X2, Y2
End Sub
'--------------------------------------------------------------------------------
Private Sub yGDI.GpDrawArc(X As Single, Y As Single, W As Single, H As Single, StartAngle As Single, sweepAngle As Single) 'GDI+ 画圆弧
   'x y w h 一个假象的圆，位置和宽度高度
   'StartAngle  相对于x轴的起始角度。0度为圆的右边中部，
   'sweepAngle  指定弧线起始点和终点之间的角度。
   If nGpBrush Then GdipFillPie m_GpDC, nGpBrush, X, Y, W, H, StartAngle, sweepAngle
   If nGpPen   Then GdipDrawArc m_GpDC, nGpPen, X, Y, W, H, StartAngle, sweepAngle
End Sub

'--------------------------------------------------------------------------------
Private Sub yGDI.GpDrawFrame(X As Single, Y As Single, W As Single, H As Single)
   If nGpBrush Then GdipFillRectangle m_GpDC, nGpBrush, X, Y, W, H
   If nGpPen Then GdipDrawRectangle m_GpDC, nGpPen, X, Y, W, H
End Sub
'--------------------------------------------------------------------------------
Private Sub yGDI.GpDrawCircleFrame(X As Single ,Y As Single ,W As Single ,H As Single ,wC As Single ,hC As Single ,yu As ULong = 15) 'GDI+ 描绘一个圆角矩形
   'wC hC 是圆角半径，像素
   'yu 画4个圆  1 左上角 Or 2 左下角 Or 4 右上角 Or 8 右下角
   If wC = 0 And hC = 0 then 
      This.GpDrawFrame(X, Y, W, H)
      Return 
   End If    
   This.GpPathNew
   '画矩形左上角的圆角
   If (yu And 1) <> 0 Then
      This.GpPathArc X ,Y ,wC ,hC ,180 ,90
   Else
      This.GpPathLine X ,Y ,X ,Y
   End If
   '画矩形右上角的圆角
   If (yu And 4) <> 0 Then
      This.GpPathArc X + W - wC ,Y ,wC ,hC ,270 ,90
   Else
      This.GpPathLine X + W ,Y ,X + W ,Y
   End If
   '画矩形右下角的圆角
   If (yu And 8) <> 0 Then
      This.GpPathArc X + W - wC ,Y + H - hC ,wC ,hC ,0 ,90
   Else
      This.GpPathLine X + W ,Y + H ,X + W ,Y + H
   End If
   '画矩形左下角的圆角
   If (yu And 2) <> 0 Then
      This.GpPathArc X ,Y + H - hC ,wC ,hC ,90 ,90
   Else
      This.GpPathLine X ,Y + H ,X ,Y + H
   End If
  If nPath Then GdipClosePathFigure(nPath) '封闭当前路径 就是头尾相连
   This.GpPathDraw
End Sub
'--------------------------------------------------------------------------------
Private Sub yGDI.GpDrawEllipse(X As Single, Y As Single, W As Single, H As Single) 'GDI+ 描绘一个椭圆
   If nGpBrush Then GdipFillEllipse m_GpDC, nGpBrush, X, Y, W, H
   If nGpPen   Then GdipDrawEllipse m_GpDC, nGpPen, X, Y, W, H
End Sub
'--------------------------------------------------------------------------------
Private Sub yGDI.GpDrawPolygon(Points() As GpPointF, FillMode As Long = 0) 'GDI+ 描绘一个多边形
   Dim u As Long  = UBound(Points)
   If nGpBrush Then GdipFillPolygon m_GpDC, nGpBrush, @Points(0), u + 1, FillMode
   If nGpPen   Then GdipDrawPolygon m_GpDC, nGpPen, @Points(0), u   + 1
End Sub
'--------------------------------------------------------------------------------
Private Function yGDI.GpLoadImgFile(FileName As WString) As HANDLE '加载文件图像到 nGpimage ，便于后面重复使用，再次加载将消耗前面加载的。
   If nGpimage Then GdipDisposeImage nGpimage :nGpimage=0
   If GdipLoadImageFromFile(FileName, @nGpimage) =0 Then 
      Function = nGpimage
   End If 
End Function
'--------------------------------------------------------------------------------
Private Function yGDI.GpLoadImgRes(hInst As HINSTANCE, ResName As WString) As HANDLE '加载资源图像到 nGpimage ，便于后面重复使用，再次加载将消耗前面加载的。
   If nGpimage Then GdipDisposeImage nGpimage :nGpimage=0
   Dim hRes As HRSRC, pResData As HRSRC, wID As WORD, dwID As DWORD, imageSize As DWORD
   Dim pImageStream As IStream Ptr, hGlobal As HGLOBAL, pGlobalBuffer As LPVOID
   '找资源
   If Left( ResName, 1) = "#" Then
      wID = Val(Mid( ResName, 2))
      dwID = MAKELONG(wID, 0)
      hRes = FindResourceW(hInst, Cast(LPCWSTR, MAKEINTRESOURCEW(dwID)), Cast(LPCWSTR, RT_RCDATA))
   Else
      hRes = FindResourceW(hInst, @ResName, Cast(LPCWSTR, RT_RCDATA)) '查找资源
   End If
   If hRes Then '检索图像的大小
      imageSize = SizeofResource(hInst, hRes) '获取长度
      If imageSize Then
         '加载资源并获取指向资源数据的指针。
         pResData = LockResource(LoadResource(hInst, hRes))
         If pResData Then
            hGlobal = GlobalAlloc(GMEM_MOVEABLE, imageSize) '分配内存以保存图像
            If hGlobal Then
               pGlobalBuffer = GlobalLock(hGlobal) '锁定内存
               If pGlobalBuffer Then
                  CopyMemory(pGlobalBuffer, pResData, imageSize) '将图像从二进制字符串文件复制到全局内存
                  If CreateStreamOnHGlobal(hGlobal, True, @pImageStream) = S_OK Then '在全局内存中创建一个流
                     If pImageStream Then
                       If GdipCreateBitmapFromStream(pImageStream, Cast(GpBitmap Ptr Ptr, @nGpimage)) =0 Then  '根据流中包含的数据创建一个位图
                          Function = nGpimage
                        End if 
                        pImageStream->lpVtbl->Release(pImageStream)
                     End If
                  End If
                  GlobalUnlock pGlobalBuffer '解锁内存
               End If
               'GlobalFree hGlobal '释放内存  CreateStreamOnHGlobal 函数第2个参数 TRUE 为自动释放，不然 JPG 图像无法显示。
            End If
         End If
      End If
   End If
   '成功 返回=0  ，失败
   
End Function
Private Function yGDI.GpLoadImgBuffer(Buffer As Any Ptr ,BufferSize As ULong) As HANDLE
   If nGpimage Then GdipDisposeImage nGpimage :nGpimage=0
   Dim pImageStream As IStream Ptr ,HGLOBAL As HGLOBAL ,pGlobalBuffer As LPVOID
   HGLOBAL = GlobalAlloc(GMEM_MOVEABLE ,BufferSize) '分配内存以保存图像
   If HGLOBAL Then
      pGlobalBuffer = GlobalLock(HGLOBAL) '锁定内存
      If pGlobalBuffer Then
         CopyMemory(pGlobalBuffer ,Buffer ,BufferSize) '将图像从二进制字符串文件复制到全局内存
         If CreateStreamOnHGlobal(HGLOBAL ,True ,@pImageStream) = S_OK Then '在全局内存中创建一个流
            If pImageStream Then
               If GdipCreateBitmapFromStream(pImageStream ,Cast(GpBitmap Ptr Ptr ,@nGpimage)) = 0 Then '根据流中包含的数据创建一个位图
                  Function = nGpimage
               End If
               pImageStream->lpVtbl->Release(pImageStream)
            End If
         End If
         GlobalUnlock pGlobalBuffer '解锁内存
      End If
      'GlobalFree hGlobal '释放内存  CreateStreamOnHGlobal 函数第2个参数 TRUE 为自动释放，不然 JPG 图像无法显示。
   End If
   '成功 返回=0  ，失败
End Function

'--------------------------------------------------------------------------------
Private Sub yGDI.GpDrawCopyImg(xDest As Single, yDest As Single, wDest As Single, hDest As Single, xSrc As Single, ySrc As Single, wSrc As Single, hSrc As Single) '描绘由LoadImg加载来的图
   GdipDrawImageRectRect m_GpDC, nGpimage, _
      xDest, yDest, wDest , hDest, _
      xSrc, ySrc, wSrc, hSrc, _
      2, NULL, NULL, NULL
   'srcunit  [in]单位枚举的元素，用于指定图像的度量单位。默认值为UnitPixel.
   'imageAttributes  [in]指向ImageAttributes结构的指针，用于指定要绘制的图像的颜色和大小属性。默认值为NULL。
   'callback        [in]用于取消正在进行的绘图的回调函数。默认值为NULL。
   'callbackData     [in]指向由回调参数指定的函数使用的附加数据的指针。默认值为NULL。
   '如果函数成功，则返回Ok，它是状态枚举的一个元素
   
End Sub
'--------------------------------------------------------------------------------
Private Sub yGDI.GpDrawFrameStr(X As Single, Y As Single, nText As WString, HFONT As WString = "Microsoft YaHei", hSize As Long = 9) '描绘带轮廓文本字符串
   'hSize GDI+里的度量与 GDI的字体不同，9号字大概等于 12 emSize
   'emSize= lp* 1.5208
   'lp=emSize/1.5208
   Dim nPath      As GpPath Ptr
   'Dim fontFamily As GpFontFamily Ptr
   Dim rc         As Rect
   rc.Left   = X
   rc.top    = Y
   rc.Right  = X + m_Width  / m_DpiX
   rc.bottom = Y + m_Height / m_DpiY
   
   'GdipCreateFontFamilyFromName HFONT, NULL, @fontFamily '创建一个基于指定的字体系列的FontFamily对象
   ''Dim nFormat As GpStringFormat Ptr
   ''GdipCreateStringFormat(0, 0, @nformat) '创建一个基于字符串的格式标志和语言的 StringFormat 对象
   ''GdipSetStringFormatAlign(nformat, StringAlignmentNear)  '设置文本对齐方式
   
   GdipCreatePath FillModeAlternate, @nPath '创建路径
   
   '把文字植入路径里
   'GdipAddPathStringI(nPath, nText, Len(nText), fontFamily, FontStyleRegular, hSize * 1.5208, Cast(Any Ptr, @rc), NULL)
   If nGpPen   Then GdipDrawPath(m_GpDC, nGpPen, nPath)
   If nGpBrush Then GdipFillPath m_GpDC, nGpBrush, nPath
   
   'GdipDeleteStringFormat(nFormat) '销毁指定StringFormat对象，释放资源
   'GdipDeleteFontFamily(fontFamily) '销毁指定FontFamily对象，释放资源
   GdipDeletePath nPath
End Sub
Private Function yGDI.GetTextWidth(nText As WString) As Long '获取文本显示宽度，自动支持DPI感知，为 100% DPI 时的数字。假如 DPI比率=1 则是实际像素值
   Dim s As SIZE
   GetTextExtentPoint32W m_Dc, nText, Len( nText), @s
   If m_DpiX = 1 Then
      Function = s.cx
   Else
      Function = s.cx/m_DpiX
   end if
End Function
Private Function yGDI.GetTextHeight(nText As WString) As Long '获取文本显示高度，自动支持DPI感知，为 100% DPI 时的数字。假如 DPI比率=1 则是实际像素值
   Dim s As SIZE
   GetTextExtentPoint32W m_Dc, nText, Len(nText), @s
   If m_DpiX = 1 Then
      Function = s.CY
   Else
      Function = s.CY/m_DpiX
   End If
End Function
Private Function yGDI.IconFileToBitmap(IconFile As WString ,ByVal Background As ULong ,ImgType As Integer = IMAGE_ICON) As HBITMAP
   
   '读取图标文件，先分析出图标，最大尺寸，就加载最大的 ----------------------------------------
   Dim txt   As String
   Dim HFILE As HANDLE = CreateFileW(IconFile ,GENERIC_READ ,FILE_SHARE_READ ,NULL ,OPEN_EXISTING ,FILE_ATTRIBUTE_NORMAL ,NULL)
   If HFILE <> INVALID_HANDLE_VALUE Then
      Dim bErrorFlag As WINBOOL ,dwBytesWritten As ULong
      'SetFilePointer HFILE ,6 ,NULL ,FILE_BEGIN 'API 位置从0开始
      Dim nLen As Long = 16 * 50 + 8 '最多50个图标
      txt        = String(nLen ,0)
      bErrorFlag = ReadFile(HFILE ,StrPtr(txt) ,Len(txt) ,@nLen ,NULL)
      If bErrorFlag = False Then txt = ""
      CloseHandle(HFILE)
   End If
   Dim As ULong hBmp ,w ,h
   If Len(txt) > 9 Then
      Dim u As Long = txt[4]
      If u Then
         If u > 50 Then u = 50
         Dim aa As Long ,i As Long ,wa As Long ,ha As Long
         For i = 0 To u -1
            aa = i * 16 + 6
            wa = txt[aa] : ha = txt[aa + 1]
            If wa = 0 Then wa = 256
            If ha = 0 Then ha = 256
            If wa > w Then w  = wa
            If ha > h Then h  = ha
         Next
      End If
   End If
   
   Dim HICON As HICON = LoadImageW(0 ,IconFile ,ImgType ,w ,h ,LR_LOADFROMFILE Or LR_DEFAULTSIZE)
   Dim ret   As Integer
   Dim pif   As ICONINFO ,rt   As Rect    ,HBRUSH As HBRUSH
   Dim DC    As HDC      ,hDib As HBITMAP ,bi     As BITMAPINFO ,lpBits As Integer ,oldobj As HGDIOBJ ,Bmp as Bitmap
   If HICON Then
      GetIconInfo(HICON ,@pif)
      GetObject(pif.hbmMask ,SizeOf(BITMAP) ,@Bmp)
      w                        = bmp.bmWidth ' = pif.xHotspot * 2
      h                        = IIf(pif.hbmColor ,bmp.bmHeight ,bmp.bmHeight / 2)
      bi.bmiHeader.biSize      = SizeOf(bi.bmiHeader)
      bi.bmiHeader.biPlanes    = 1
      bi.bmiHeader.biBitCount  = 24
      bi.bmiHeader.biWidth     = w
      bi.bmiHeader.biHeight    = h
      bi.bmiHeader.biSizeImage = 4 * ((w * bi.bmiHeader.biBitCount + 31) \ 32) * h
      
      DC = CreateCompatibleDC(0)
      
      hDib      = CreateDIBSection(DC ,@bi ,DIB_RGB_COLORS ,CPtr(Any Ptr ,@lpBits) ,0 ,0)
      oldobj    = SelectObject(DC ,hDib)
      rt.Right  = w
      rt.Bottom = h
      hBrush    = CreateSolidBrush(Background)
      FillRect(DC ,@rt ,hBrush)
      DrawIconEx(DC ,0 ,0 ,HICON ,0 ,0 ,0 ,0 ,DI_NORMAL)
      
      hDib = SelectObject(DC ,oldobj)
      
      DeleteObject(HBRUSH)
      DeleteDC(DC)
      DeleteObject(pif.hbmMask)
      DeleteObject(pif.hbmColor)
      DeleteObject(HICON)
      
      Function = hDib
   End If
End Function
Private Property yGDI.Dpi() As Single
   Property=m_DpiX
End Property
Private Property yGDI.Dpi(ByVal nDpi As Single)
   If CLng( nDpi) = 0 Then
      m_DpiX = GetDeviceCaps(m_Dc, LOGPIXELSX) / 96
      m_DpiY = GetDeviceCaps(m_Dc, LOGPIXELSY) / 96
   Else
      m_DpiX = nDpi
      m_DpiY = nDpi
   End If
   'GdipResetWorldTransform(m_GpDC)
   'GdipScaleWorldTransform(m_GpDC, m_DpiX, m_DpiY, 0) '缩放
   '重置矩阵为单位矩阵(清除所有变换)
   GdipSetMatrixElements(matrix, 1, 0, 0, 1, 0, 0)
   GdipScaleMatrix(matrix, m_DpiX, m_DpiY, MatrixOrderAppend)
   GdipSetWorldTransform(m_GpDC, matrix)
End Property
Private Sub yGDI.GpPathNew(brushMode As Long = FillModeAlternate) 'GDI+ 开始新的路径，如果有上次的路径将会被销毁，然后可以添加各种路径
   If nPath Then GdipDeletePath nPath : nPath = 0
   GdipCreatePath brushMode, @nPath '创建路径
End Sub
Private Sub yGDI.GpPathLine(X1 As Single, Y1 As Single, X2 As Single, Y2 As Single) 'GDI+ 路径上添加一个直线
   If nPath = 0 Then GdipCreatePath(FillModeAlternate, @nPath) '创建路径
   GdipAddPathLine nPath, X1, Y1, X2, Y2
End Sub
Private Sub yGDI.GpPathArc(X As Single, Y As Single, W As Single, H As Single, StartAngle As Single, sweepAngle As Single) 'GDI+ 路径上添加一个圆弧，x y w h 一个假想的圆，位置和宽度高度 , StartAngle 相对于x轴的起始角度。0度为原的右边中部 , EndAngle 顺时针转了多少角度
   If nPath = 0 Then GdipCreatePath(FillModeAlternate, @nPath) '创建路径
   GdipAddPathArc nPath, X, Y, W, H, StartAngle, sweepAngle
End Sub
Private Sub yGDI.GpPathBezier(X1 As Single, Y1 As Single, X2 As Single, Y2 As Single, X3 As Single, Y3 As Single, X4 As Single, Y4 As Single) 'GDI+ 路径上添加一个贝塞尔曲线，x1y1=起点 x4y4=终点 x2y2=第一个控制点 x3y3=第二个控制点
   If nPath = 0 Then GdipCreatePath(FillModeAlternate, @nPath) '创建路径
   GdipAddPathBezier nPath, X1, Y1, X2, Y2, X3, Y3, X4, Y4
End Sub
Private Sub yGDI.GpPathDraw() 'GDI+ 描绘路径，新路径需要先添加路径
   If nPath Then
      'GdipClosePathFigures(nPath) '封闭所有路径
      If nGpBrush Then
         'GdipClosePathFigure(nPath) '封闭当前路径 就是头尾相连
         GdipFillPath(m_GpDC, nGpBrush, nPath)
      End If
      If nGpPen Then GdipDrawPath(m_GpDC, nGpPen, nPath)
   End If
End Sub
Sub yGDI.GpFont(fName As WString = "Microsoft YaHei", fSize As Single = 9, Bold As UByte = False, Italic As UByte = False, Underline As UByte = False, StrikeOut As UByte = False) '设置 GDI+ 字体
   'If nfontFamily Then GdipDeleteFontFamily(nfontFamily) '销毁指定FontFamily对象，释放资源
   'Dim wfName As WString * 100 = fName
   'If wfName="" Then wfName="Microsoft YaHei"
   'GdipCreateFontFamilyFromName(@wfName, NULL, @nfontFamily) '创建一个基于指定的字体系列的FontFamily对象
   nfontFamily=CreateFontFamily_yGDIResourcePool(fName)
   nfontSize  = fSize * 1.5208 'GDI的字号转换到 GDI+ 里的尺寸
   nFontStyle = FontStyleRegular '指定字体的正常重量或厚度。
   If Bold <> 0 And Italic <> 0 Then
      nFontStyle Or= FontStyleBoldItalic '将字体指定为粗体和斜体。
   Else
      If Bold   Then nFontStyle Or= FontStyleBold   '指定粗体字体。粗体重量或厚度较重。
      If Italic Then nFontStyle Or= FontStyleItalic '指定斜体字体,产生一个明显的倾斜到字符的垂直句柄。
   End If
   If Underline Then nFontStyle Or= FontStyleStrikeout '指定其显示通过中间字符绘制的水平线。
   If StrikeOut Then nFontStyle Or= FontStyleUnderline '指定下划线,显示字符基线下方的一行。
End Sub
Sub yGDI.GpDrawTextPath(X As Single, Y As Single, W As Single, H As Single, nText As WString)
   Dim rc As RectF
   rc.X      = X
   rc.Y      = Y
   rc.Width  = X + W
   rc.Height = Y + H
   If nfontSize = 0   Then nfontSize = 9 * 1.5208
   If nfontFamily = 0 Then  nfontFamily=CreateFontFamily_yGDIResourcePool("") ' GdipCreateFontFamilyFromName "Microsoft YaHei", NULL, @nfontFamily '创建一个基于指定的字体系列的FontFamily对象
   
   Dim tePath As GpPath Ptr
   '创建路径
   GdipCreatePath FillModeAlternate, @tePath
   '把文字植入路径里
   GdipAddPathString(tePath, @nText, Len(nText), nfontFamily, nFontStyle, nfontSize, Cast(Any Ptr, @rc), NULL)
   GdipWindingModeOutline tePath, NULL, FlatnessDefault
   
   If nGpPen   Then GdipDrawPath(m_GpDC, nGpPen, tePath)
   If nGpBrush Then GdipFillPath m_GpDC, nGpBrush, tePath
   GdipDeletePath tePath
   
   
End Sub

Private Sub yGDI.FontEx(fName As WString = "Microsoft YaHei", fSizeH As Long = 9, fSizeW As Long = 0, Angle As Single = 0, ByVal Bold As Long = FW_NORMAL, Italic As UByte = False, ByVal Underline As UByte = False, ByVal StrikeOut As UByte = False) '设置字体扩展，最后的是1/10度。{3.True.False}{4.True.False}{5.True.False}{6.True.False}
   'ByRef wszFaceName As WString, ByVal lPointSize As Long, ByVal DPI As Long = 96, _
   '      ByVal lWeight    As Long  = 0, ByVal bItalic      As UByte = False, ByVal bUnderline As UByte = False, _
   '      ByVal bStrikeOut As UByte = False, ByVal bCharSet As UByte = DEFAULT_CHARSET, lfWidth As Long = 0
   '      , lfEscapement As Long, lfOrientation As Long) As HFONT
   
   Dim oFont As HGDIOBJ
   'Dim tlfw  As LOGFONTW
   '
   'tlfw.lfHeight         = - MulDiv(fSizeH *m_DpiX, 96, 72) ' logical font height
   'tlfw.lfWidth          = fSizeW *m_DpiX ' 指定逻辑单位的字体字符的平均宽度。
   'tlfw.lfEscapement     = Int(Angle * 10) ' 指定每行文本输出时相对于设备x轴的角度，其单位为1/10度。
   'tlfw.lfOrientation    = 0                   ' 指定字符基线相对于设备x轴的角度，其单位为1/10度。此值在Win9X中和lfEscapement具有相同的值，而在WinNT下有时候可能不同。
   'tlfw.lfWeight         = Bold                ' 指定字体的重量，Windows中字体重量表示字体的粗细程度，其范围在0～1000之间，正常为400，粗体为700，若此值为空，则使用默认的字体重量。
   'tlfw.lfItalic         = Italic              ' italic(CTRUE/FALSE)
   'tlfw.lfUnderline      = Underline           ' underline(CTRUE/FALSE)
   'tlfw.lfStrikeOut      = StrikeOut           ' strikeout(CTRUE/FALSE)
   'tlfw.lfCharSet        = DEFAULT_CHARSET     ' 指定所使用的字符集，如GB2312_CHARSET,CHINESEBIG5_CHARSET等。
   'tlfw.lfOutPrecision   = OUT_TT_PRECIS       ' 指定输出精度，它定义了输出与所要求的字体高度、宽度、字符方向及字体类型等相接近的程度。
   'tlfw.lfClipPrecision  = CLIP_DEFAULT_PRECIS ' 指定剪辑精度，它定义了当字符的一部分超过剪辑区域时对字符的剪辑方式。
   'tlfw.lfQuality        = IIf(fSizeH > 16, ANTIALIASED_QUALITY, DEFAULT_QUALITY) ' 指定输出质量，它定义了GDI在匹配逻辑字体属性到实际的物理字体时所使用的方式。
   'tlfw.lfPitchAndFamily = FF_DONTCARE ' 指定字体的字符间距和族。
   'tlfw.lfFaceName       = fName       ' typeface name
   
   tFont = CreateFont_yGDIResourcePool(fName, fSizeH*m_DpiX, fSizeW*m_DpiX, Angle, Bold, Italic, Underline, StrikeOut)
   oFont = SelectObject(m_Dc, tFont)
   'DeleteObject oFont '销毁老字体

End Sub

Sub yGDI.GpDrawVectorIcon(x As Single, y As Single, w As Single, h As Single, VIco As String, VColor As String = "") 'GDI+ 描绘矢量图标，VIco=绘画描述字符串。VColor=颜色列表，替换VIco里的颜色
   '绘画描述字符串结构，标记区分大小写，结构为：(颜色表)绘图元素+绘图元素+绘图元素+...
   '颜色表 (FFFF0000,FF00E500,...)   16进制，GDI+ 的颜色 ARGB 值列表(最多16个颜色)，可以没列表，就按照下面默认：主色黑FF000000,副色红FFFF0000,次色绿FF00FF00,蓝FF0000FF,黄FFFFFF00,青FF00FFFF,紫FFFF00FF,白FFFFFFFF
   '绘图元素，用 "+"分隔，从左到右绘画，第1条画在最底面，最后1条最上面。
   '下面用到的：粗细、尺寸、坐标等数值都是相对于“WH”的千分比值，坐标从负1000到正2000，其它从0到2000,
   '“绘图元素” 结构为：第1字符是  abcdef..表示绘图类型，从第2个字符开始是绘图参数
   ''          参数结构为：,填充色,填充模式,闭合路径,折线拐角,线框色,线粗,x,y .............
   ''由于直接使用10进制参数，造成字符个数比较长，为了压缩字符，使用了一下方法
   '参数都是数字，数字分为短数字和长数字
   '短数字: 从 0 到 16 ，用 字符 0123...@   ASCII 字符代码 48到64 表示 0 -16
   '长数字：  -1000 到 2000 ，换成55进制，共3000，用2个字符表示，55*55=3025 ，字符“ABC...x”   ASCII 字符代码 65到120 表示 0-55
   ''      编码：Chr(Int((a+1000) / 55), (a+1000) mod 55) )
   ''      解码：  (asc(A,1)-65)*55+(asc(A,2)-65) - 1000
   '为了进一步压缩字符串，就对上面产生的进一步处理（不处理也不影响正常使用）
   '处理1：对 重复 0 字符合成2个字符，如：00000 5个0  处理成  .5  代码：Chr(46, 个数 + 48)
   '处理2：和上一个元素有相同，比方相同 5个， 处理成 *4    代码：Chr(42, 相同数 + 47)
   '处理3：是上一个元素克隆，只是坐标偏移，那么最后坐标 %???  代码：Chr(37,坐标数 + 48) & 偏移XY
   
   '描绘线条 <a,填充色,填充模式,闭合路径,折线拐角,线框色,线粗,起点线帽,终点线帽,终点箭头w,终点箭头h,箭头填充,起点箭头w,起点箭头h,x1,y1,x2,y2,....xn,yn>
   '   例题："a00001@0000000[`XM`T]e"
   '描绘矩形 <b,填充色,线框色,线粗,圆角w,圆角h,圆角位置1 Or 2 Or 4 Or 8（1 左上角.2 左下角.4 右上角.8 右下角）,x,y,w,h>
   '   例题："b10000?XOWLYTYK"
   '描绘椭圆 <c,填充色,线框色,线粗,x,y,w,h>
   '   例题："c100XOWLYTYK"
   '描绘圆弧 <d,填充色,填充模式,闭合路径,折线拐角,线框色,线粗,起点线帽,终点线帽,终点箭头w,终点箭头h,箭头填充,起点箭头w,起点箭头h,x,y,w,h,相对于x轴的起始角度(0度为原的右边中部),顺时针转了多少角度>     (一个假想的圆位置和宽度高度)
   '   例题："d00001@0000000[`XM`T]e09"
   '描绘多边形 <e,填充色,线框色,线粗,圆角w,圆角h,折线拐角,几个边,旋转角度,x,y,w,h>
   '   例题："e10000050XOWLYTYK"
   '描绘贝塞尔曲线 <f,填充色,填充模式,闭合路径,折线拐角,线框色,线粗,起点线帽,终点线帽,终点箭头w,终点箭头h,箭头填充,起点箭头w,起点箭头h,x1,y1,x2,y2,x3,y3,x4,y4...[xn,yn]>
   '贝塞尔曲线 全部由贝塞尔组成，坐标最小4个，就是一个贝塞尔，后面一组是3个坐标，贝塞尔是4个参数，缺少的是第一个是前一组的最后一个参数。
   '   例题："f10000050XOWLYTYK"
   '描绘曲线 <g,填充色,填充模式,闭合路径,折线拐角,线框色,线粗,起点线帽,终点线帽,终点箭头w,终点箭头h,箭头填充,起点箭头w,起点箭头h,曲度,x1,y1,x2,y2,....xn,yn>
   '   例题："g00101@0000000QUZ_Xb[^]MWO\["
   '描绘路径 <h,填充色,填充模式,闭合路径,折线拐角,线框色,线粗,起点线帽,终点线帽,终点箭头w,终点箭头h,箭头填充,起点箭头w,起点箭头h,n,x1,y1,x2,y2,x3,y3,x4,y4...[xn,yn]>
   '   例题："h00001@0000000TdT[0VtWI"
   '描绘文字 描绘文字 <i,填充色,线框色,线粗,折线拐角,尺寸,加粗,倾斜,下划线,删除线,x,y,长度(字体名和文字总长度),字体名,文字>
   '字体名和文字，由“&”开头，前一个数字参数为长度
   '   例题："i12TF2UA0000UkXG7&,中国"
   
   'GDI+ 几何绘图全部API
   'GdipDrawArc  圆弧
   'GdipDrawBezier  一个贝塞尔
   'GdipDrawBeziers  多个贝塞尔
   'GdipDrawClosedCurve 闭合曲线   GdipDrawClosedCurve2 坐标而弯曲的程度
   'GdipFillClosedCurve            GdipFillClosedCurve2
   'GdipDrawCurve       曲线      GdipDrawCurve2  坐标弯曲
   'GdipDrawEllipse  椭圆
   'GdipFillEllipse
   'GdipDrawLine     线
   'GdipDrawLines   连线
   'GdipDrawPath   路径
   'GdipFillPath
   'GdipDrawPie   馅饼
   'GdipFillPie
   'GdipDrawPolygon 多边形
   'GdipFillPolygon
   'GdipDrawRectangle 矩形   GdipDrawRectangles 多矩形
   'GdipFillRectangle
   '
   If Len(VIco) = 0 Or w < 1 Or h < 1 Then Return
   If Len(VIco) > 9999 Then Return ' Print "异常长度" :
   
   GdipSetClipRect(m_GpDC, x, y, w, h, CombineModeReplace) '剪切区域
   Dim VicoF  As Long '正在处理的VICO 字符串当前位置
   Dim VicoFt As Long '正在处理的VICO 字符串下一个位置
   Dim i      As Long, u As Long, ci As Long
   
   
   Dim sColor(16) As Long '= {0, &HFF000000, &HFFFF0000, &HFF00FF00, &HFF0000FF, &HFFFFFF00, &HFF00FFFF, &HFFFF00FF, &HFFFFFFFF, &HFFC0C0C0, &HFF808080, &HFF008080, &HFF008000, &HFF808000, &HFF800080, &HFF800000, &HFF000080}
   sColor(1)  = GDIP_ARGB(255, 0, 0, 0)       ' 黑色
   sColor(2)  = GDIP_ARGB(255, 255, 0, 0)     ' 红色
   sColor(3)  = GDIP_ARGB(255, 0, 255, 0)     ' 绿色
   sColor(4)  = GDIP_ARGB(255, 0, 0, 255)     ' 蓝色
   sColor(5)  = GDIP_ARGB(255, 255, 255, 0)   ' 黄色
   sColor(6)  = GDIP_ARGB(255, 255, 0, 255)   ' 品红
   sColor(7)  = GDIP_ARGB(255, 0, 255, 255)   ' 青色
   sColor(8)  = GDIP_ARGB(255, 255, 255, 255) ' 白色
   sColor(9)  = GDIP_ARGB(255, 128, 0, 0)     ' 深红色
   sColor(10) = GDIP_ARGB(255, 0, 128, 0)     ' 深绿色
   sColor(11) = GDIP_ARGB(255, 0, 0, 128)     ' 深蓝色
   sColor(12) = GDIP_ARGB(255, 128, 128, 0)   ' 深黄色
   sColor(13) = GDIP_ARGB(255, 128, 0, 128)   ' 深品红
   sColor(14) = GDIP_ARGB(255, 0, 128, 128)   ' 深青色
   sColor(15) = GDIP_ARGB(255, 192, 192, 192) ' 银色
   sColor(16) = GDIP_ARGB(255, 128, 128, 128) ' 灰色
   
   '色彩列表 ----------------------------
   VicoF = 1 'VIco 绘图处理位置，可能有色彩列表，就向后移动。
   
   If Left(VIco, 1) = "{" Then
      VicoF = InStr(VIco, "}")
      If VicoF = 0 Then VicoF = Len(VIco) + 1
      VicoF += 1
   End If
   If Mid(VIco, VicoF, 1) = "(" Then
      ci = 1 '颜色索引号
      For i = VicoF To Len(VIco) -1
         If VIco[i] = 44 Or VIco[i] = 41 Or i = Len(VIco) -1 Then '遇到 ,)
            If ci < 17 Then
               If i - VicoF > 0 Then
                  sColor(ci) = ValInt("&H" & Mid(VIco, VicoF + 1, i - VicoF))
               End If
            End If
            VicoF = i + 1
            If VIco[i] = 41 Then Exit For
            ci += 1
         End If
      Next
      VicoF += 1
   End If
   '定制颜色 -------------------------------------------
   u = Len(VColor)
   If u Then
      ci = 1 '颜色索引号
      i  = 1
      Do
         VicoFt = InStr(i, VColor, ",")
         If VicoFt = 0 Then VicoFt = u + 1
         If ci < 17 Then
            sColor(ci) = ValInt("&H" & Mid(VColor, i, VicoFt - i))
            ci         += 1
         End If
         i = VicoFt + 1
         If i >= u Then Exit Do
      Loop
   End If
   
   '描绘
   Dim Cm()     As Long, aa As Long, bb As Long
   Dim Points() As GpPointF
   '为了不重复设置绘图参数，加快绘图效率
   Dim sTc    As Long = -1 '上次使用的填充色
   Dim sKc    As Long = -1 '上次使用的线框色
   Dim sKz    As Long = -1 '上次使用的线粗
   Dim sGw    As Long = -1 '上次使用的折线拐角
   Dim sKQd   As Long = -1 ' 起点线帽
   Dim sKzd   As Long = -1 ' 终点线帽
   Dim sXue   As Long = -1 '虚线
   Dim sJt(4) As Long = { -1, -1, -1, -1, -1} ' 终点箭头w, 终点箭头h, 箭头填充, 起点箭头w, 起点箭头h
   Dim vs     As String '本此的绘图元素
   Dim svs    As String '上一次的绘图元素，用来还原重复的字符
   Dim vu     As Long, kf As Long 'vs字符窜长度-1
   Do
      '寻找一个描绘命令
      VicoFt = InStr(VicoF, VIco, "+")
      If VicoFt = 0 Then VicoFt = Len(VIco) + 1
      vs = Mid(VIco, VicoF, VicoFt - VicoF)
      If Len(svs) Then
         If Mid(vs, 2, 1) = "*" Then vs = Left(vs, 1) & Mid(svs, 2, Asc(vs, 3) -47) & Mid(vs, 4) '遇到重复的
         If Asc(vs, 1) = 105    Then kf = 0 Else kf = InStr(vs, "%") '除文字以外，寻找克隆体
         If kf Then '克隆体
            Dim As Long ku, ki, kx, ky, kt, kax, kay
            Dim ks As String
            ku = Asc(vs, kf + 1) -48 '坐标个数
            'x 偏移值
            kt = Asc(vs, kf + 2)
            If kt <= 64 Then
               kx = kt -48
               kf += 3
            Else
               kx = (kt -65) * 55 + (Asc(vs, kf + 3) -65) -1000
               kf += 4
            End If
            'y 偏移值
            kt = Asc(vs, kf)
            If kt <= 64 Then
               ky = kt -48
            Else
               ky = (kt -65) * 55 + (Asc(vs, kf + 1) -65) -1000
            End If
            '去上一个获取坐标值
            For ki = Len(svs) - ku * 4 + 1 To Len(svs) -3 Step 4
               '解码数字要 -1000 ，加码数字要 + 1000  因此相互抵消，没有 1000 处理
               kax = (Asc(svs, ki) -65)     * 55 + (Asc(svs, ki + 1) -65) + kx
               kay = (Asc(svs, ki + 2) -65) * 55 + (Asc(svs, ki + 3) -65) + ky
               ks  &= Chr(Int(kax / 55) + 65, (kax Mod 55) + 65, Int(kay / 55) + 65, (kay Mod 55) + 65)
            Next
            kf = InStr(vs, "%")
            vs = Left(vs, kf -1) & ks '恢复数据
         End If
      End If
      
      ReDim Cm(100)
      Cm(0) = Asc(vs, 1) '是绘画元素编号
      '提取参数
      ci = 1
      vu = Len(vs) -1
      For i = 1 To vu
         Select Case vs[i]
            Case 46 '. 包括多个0
               If i + 1 < Len(vs) Then
                  ci += vs[i + 1] -48
                  If ci > UBound(Cm) Then ReDim Preserve Cm(ci + 30)
                  i += 1
               End If
            Case 38 ' & 文字
               If ci > UBound(Cm) Then ReDim Preserve Cm(ci + 30)
               Cm(ci) = i          + 2 '表示文字开始位置，从1开始
               i      += Cm(ci -1) + 2 'Cm(ci-1) 是文字长度
            Case 48 To 64 '短数值，从 0 -- 16
               If ci > UBound(Cm) Then ReDim Preserve Cm(ci + 30)
               Cm(ci) = vs[i] -48
               ci     += 1
            Case 65 To 120 '长数值，从 0 -- 55 需要2个字符组成
               aa = vs[i] - 65
               i  += 1
               If i <= vu AndAlso vs[i] >= 65 AndAlso vs[i] <= 120 Then
                  bb = vs[i] - 65
               Else
                  bb = 0
               End If
               If ci > UBound(Cm) Then ReDim Preserve Cm(ci + 30)
               Cm(ci) = aa * 55 + bb - 1000 '合成数值，55进制
               ci     += 1
         End Select
      Next
      svs = vs '留给下一个使用，可能会遇到重复的
      u   = ci -1 '参数个数
      '先处理配置，方便相同配置的可以重复使用  ------------------------------
      Select Case Cm(0)
         Case 97, 100, 102, 103, 104 '线条<a,填充色,填充模式,闭合路径,折线拐角/虚线,线框色,线粗,起点线帽,终点线帽,终点箭头w,终点箭头h,箭头填充,起点箭头w,起点箭头h,x1,y1,x2,y2,....xn,yn>
            '圆弧 <d,填充色,填充模式,闭合路径,折线拐角,线框色,线粗,起点线帽,终点线帽,终点箭头w,终点箭头h,箭头填充,起点箭头w,起点箭头h,x,y,w,h,相对于x轴的起始角度(0度为原的右边中部),顺时针转了多少角度>
            '贝塞尔曲线 <f,填充色,填充模式,闭合路径,折线拐角,线框色,线粗,起点线帽,终点线帽,终点箭头w,终点箭头h,箭头填充,起点箭头w,起点箭头h,x1,y1,x2,y2,x3,y3,x4,y4...[xn,yn]>             '填充色
            '描绘曲线 <g,填充色,填充模式,闭合路径,折线拐角,线框色,线粗,起点线帽,终点线帽,终点箭头w,终点箭头h,箭头填充,起点箭头w,起点箭头h,曲度,x1,y1,x2,y2,....xn,yn>
            '描绘路径 <h,填充色,填充模式,闭合路径,折线拐角,线框色,线粗,起点线帽,终点线帽,终点箭头w,终点箭头h,箭头填充,起点箭头w,起点箭头h,n,x1,y1,x2,y2,x3,y3,x4,y4...[xn,yn]>
            ci = Cm(1)
            If ci < 0 Then ci = 0
            If ci > UBound(sColor) Then ci  = UBound(sColor)
            If sTc <> ci           Then sTc = ci : This.GpBrush sColor(ci)
            '填充模式
            '闭合路径
            '线框色 线粗
            ci = Cm(5)
            If ci < 0 Then ci = 0
            If ci > UBound(sColor) Then ci = UBound(sColor)
            If sKc <> ci Or sKz <> Cm(6) Then
               sKc    = ci : sKz    = Cm(6)
               sGw    = -1 : sKQd   = -1 : sKzd   = -1
               sJt(0) = -1 : sJt(1) = -1 : sJt(2) = -1 : sJt(3) = -1 : sJt(4) = -1
               sXue   = -1
               
            End If
            
            ''起点线帽
            If Cm(7) <> sKQd Then sKQd = Cm(7) ': GdipSetPenStartCap(nGpPen, sKQd)
            ''终点线帽
            If Cm(8) <> sKzd Then sKzd = Cm(8) ': GdipSetPenEndCap(nGpPen, sKzd)
            '终点箭头w 终点箭头h  箭头填充 起点箭头w 起点箭头h
            If Cm(9) <> sJt(0) Or Cm(10) <> sJt(1) Or Cm(11) <> sJt(2) Or Cm(12) <> sJt(3) Or Cm(13) <> sJt(4) Then
               sJt(0) = Cm(9) : sJt(1) = Cm(10) : sJt(2) = Cm(11) : sJt(3) = Cm(12) : sJt(4) = Cm(13)
               'If Cm(9) = 0 And Cm(10) = 0  Then GdipSetPenStartCap(nGpPen, sKQd) '需要恢复
               'If Cm(12) = 0 And Cm(13) = 0 Then GdipSetPenEndCap(nGpPen, sKzd)   '需要恢复
               'This.GpArrowCap(Cm(9) / 10, Cm(10) / 10, Cm(11), Cm(12) / 10, Cm(13) / 10)
            End If
            This.GpPen(sKz / 1000 *w, sColor(ci), sJt(0) / 10, sJt(1) / 10, sJt(2), sJt(3) / 10, sJt(4) / 10, sKQd, sKzd)
            
            '虚线
            If Int(Cm(4) / 3) <> sXue Then sXue = Int(Cm(4) / 3) : GdipSetPenDashStyle nGpPen, sXue
            '折线拐角
            If (Cm(4) Mod 3) <> sGw Then sGw = (Cm(4) Mod 3) : GdipSetPenLineJoin(nGpPen, sGw)
         Case 98, 99, 101, 105 '矩形 <b,填充色,线框色,线粗,圆角w,圆角h,圆角位置1 Or 2 Or 4 Or 8（1 左上角.2 左下角.4 右上角.8 右下角）,x,y,w,h>
            ''              1      2     3     4     5      6                                                            7 8 9 10
            '椭圆 <c,填充色,线框色,线粗,x,y,w,h>
            '描绘多边形 <e,填充色,线框色,线粗,几个边,旋转角度,x,y,w,h>
            '描绘文字 <i,填充色,线框色,线粗,折线拐角,尺寸,加粗,倾斜,下划线,删除线,x,y,长度(字体名和文字总长度),字体名,文字>
            '填充色
            ci = Cm(1)
            If ci < 0 Then ci = 0
            If ci > UBound(sColor) Then ci  = UBound(sColor)
            If sTc <> ci           Then sTc = ci : This.GpBrush sColor(ci)
            '线框色 线粗
            ci = Cm(2)
            If ci < 0 Then ci = 0
            If ci > UBound(sColor) Then ci = UBound(sColor)
            If sKc <> ci Or sKz <> Cm(3) Then
               sKc    = ci : sKz    = Cm(3)
               sGw    = -1 : sKQd   = -1 : sKzd   = -1
               sJt(0) = -1 : sJt(1) = -1 : sJt(2) = -1 : sJt(3) = -1 : sJt(4) = -1
               This.GpPen sKz / 1000 *w, sColor(ci)
            End If
            
      End Select
      '绘画操作 --------------------------------
      Select Case Cm(0)
         Case 97 '<a,填充色,填充模式,闭合路径,折线拐角,线框色,线粗,起点线帽,终点线帽,终点箭头w,终点箭头h,箭头填充,起点箭头w,起点箭头h,x1,y1,x2,y2,....xn,yn>
            ''         1      2         3        4         5   6      7         8       9        10         11       12       13      14 15 16 17
            If u < 16 Then
            ElseIf u <= 18 Then
               This.GpDrawLine(Cm(14) / 1000 *w + x, Cm(15) / 1000 *h + y, Cm(16) / 1000 *w + x, Cm(17) / 1000 *h + y)
            Else
               ReDim Points((u -13) / 2 -1)
               
               For i = 0 To UBound(Points)
                  Points(i).x = Cm(i * 2 + 14) / 1000 *w + x
                  Points(i).y = Cm(i * 2 + 15) / 1000 *h + y
               Next
               If Cm(3) Then '闭合路径，就是不规则多边形
                  This.GpDrawPolygon(Points(), Cm(2))
               Else '不闭合就是多线条
                  If nGpPen Then GdipDrawLines(m_GpDC, nGpPen, @Points(0), UBound(Points) + 1)
               End If
            End If
         Case 98 '矩形 <b,填充色,线框色,线粗,圆角w,圆角h,圆角位置1 Or 2 Or 4 Or 8（1 左上角.2 左下角.4 右上角.8 右下角）,x,y,w,h>
            ''              1      2     3     4     5      6                                                            7 8 9 10
            If Cm(6) > 0 And (Cm(4) > 0 Or Cm(5) > 0) Then
               If Cm(4) = 0 Then Cm(4) = 1
               If Cm(5) = 0 Then Cm(5) = 1
               This.GpDrawCircleFrame(Cm(7) / 1000 *w + x, Cm(8) / 1000 *h + y, Cm(9) / 1000 *w, Cm(10) / 1000 *h, Cm(9) / 1000 *w * (Cm(4) / 100), Cm(10) / 1000 *h * (Cm(5) / 100), Cm(6))
            Else
               This.GpDrawFrame(Cm(7) / 1000 *w + x, Cm(8) / 1000 *h + y, Cm(9) / 1000 *w, Cm(10) / 1000 *h)
            End If
         Case 99 '椭圆 <c,填充色,线框色,线粗,x,y,w,h>
            This.GpDrawEllipse(Cm(4) / 1000 *w + x, Cm(5) / 1000 *h + y, Cm(6) / 1000 *w, Cm(7) / 1000 *h)
         Case 100
            '圆弧 <d,填充色,填充模式,闭合路径,折线拐角,线框色,线粗,起点线帽,终点线帽,终点箭头w,终点箭头h,箭头填充,起点箭头w,起点箭头h,x,y,w,h,相对于x轴的起始角度(0度为原的右边中部),顺时针转了多少角度>
            ''         1       2        3        4       5     6       7        8       9         10      11        12         13     14 15 16 17 18 19
            If Cm(3) Then '闭合路径
               'GdipDrawPie   馅饼
               'GdipFillPie
               If nGpBrush Then GdipFillPie m_GpDC, nGpBrush, Cm(14) / 1000 *w + x, Cm(15) / 1000 *h + y, Cm(16) / 1000 *w, Cm(17) / 1000 *h, Cm(18), Cm(19)
               If nGpPen   Then GdipDrawPie m_GpDC, nGpPen, Cm(14)   / 1000 *w + x, Cm(15) / 1000 *h + y, Cm(16) / 1000 *w, Cm(17) / 1000 *h, Cm(18), Cm(19)
            Else
               This.GpDrawArc(Cm(14) / 1000 *w + x, Cm(15) / 1000 *h + y, Cm(16) / 1000 *w, Cm(17) / 1000 *h, Cm(18), Cm(19))
            End If
         Case 101 '描绘多边形 <e,填充色,线框色,线粗,圆角w,圆角h,折线拐角,几个边,旋转角度,x,y,w,h>
            
            '虚线
            If Int(Cm(6) / 3) <> sXue Then sXue = Int(Cm(6) / 3) : GdipSetPenDashStyle nGpPen, sXue
            '折线拐角
            If (Cm(6) Mod 3) <> sGw Then sGw = (Cm(6) Mod 3) : GdipSetPenLineJoin(nGpPen, sGw)
            
            Dim POINTS() As GpPointF
            Dim bb       As Long = Cm(7), rr As Double = Cm(8)
            Dim As Double nx = Cm(9) / 1000 *w + x, ny = Cm(10) / 1000 *h + y, nw = Cm(11) / 1000 *w, nh = Cm(12) / 1000 *h
            Dim As Double rx = nw    / 2, ry            = nh / 2 '半径
            Dim As Double cx = nx    + rx, cy           = ny + ry, rrt '圆心坐标
            Dim As Double jx = (100 - Cm(4)) * 0.01, jy = (100 - Cm(5)) * 0.01
            If bb < 3   Then bb = 3
            If bb > 360 Then bb = 360
            Dim As Double nPI = 3.1415926 / 180, rt = 360 / bb
            ReDim POINTS(bb -1)
            For i = 0 To UBound(POINTS)
               If rr > 360 Then rr -= 360
               rrt = rr *nPI
               rr  += rt
               If i Mod 2 = 0 Then
                  POINTS(i).x = (cx + rx * Cos(rrt))
                  POINTS(i).y = (cy + ry * Sin(rrt))
               Else
                  POINTS(i).x = (cx + rx *jx * Cos(rrt))
                  POINTS(i).y = (cy + ry *jy * Sin(rrt))
               End If
            Next
            This.GpDrawPolygon(POINTS(), 0)
         Case 102 '描绘贝塞尔曲线 <f,填充色,填充模式,闭合路径,折线拐角,线框色,线粗,起点线帽,终点线帽,终点箭头w,终点箭头h,箭头填充,起点箭头w,起点箭头h,x1,y1,x2,y2,x3,y3,x4,y4...[xn,yn]>
            ''                         1      2           3      4      5      6        7        8         9        10      11       12       13      14 15 16 17 18 19 20 21 ..
            This.GpPathNew(Cm(2))
            'For i = 14 To u -1 Step 6
            '   If i + 7 > u Then Exit For
            '   This.GpPathBezier(Cm(i) / 1000 *w + x, Cm(i + 1) / 1000 *h + y, Cm(i + 2) / 1000 *w + x, Cm(i + 3) / 1000 *h + y, Cm(i + 4) / 1000 *w + x, Cm(i + 5) / 1000 *h + y, Cm(i + 6) / 1000 *w + x, Cm(i + 7) / 1000 *h + y)
            'Next
            ReDim POINTS((u -13) / 2 -1)
            For i = 0 To UBound(POINTS)
               POINTS(i).x = Cm(i * 2 + 14) / 1000 *w + x
               POINTS(i).y = Cm(i * 2 + 15) / 1000 *h + y
            Next
            GdipAddPathBeziers nPath, @POINTS(0), UBound(POINTS) + 1
            If nPath <> 0 And Cm(3) <> 0 Then GdipClosePathFigure(nPath) '封闭当前路径 就是头尾相连
            This.GpPathDraw()
         Case 103 ''描绘曲线 <g,填充色,填充模式,闭合路径,折线拐角,线框色,线粗,起点线帽,终点线帽,终点箭头w,终点箭头h,箭头填充,起点箭头w,起点箭头h,曲度,x1,y1,x2,y2,....xn,yn>
            ''                    1      2         3        4         5   6      7         8       9        10         11       12       13      14   15 16 17 17 18
            ReDim POINTS((u -14) / 2 -1)
            For i = 0 To UBound(POINTS)
               POINTS(i).x = Cm(i * 2 + 15) / 1000 *w + x
               POINTS(i).y = Cm(i * 2 + 16) / 1000 *h + y
            Next
            If nGpBrush Then GdipFillClosedCurve2(m_GpDC, nGpBrush, @POINTS(0), UBound(POINTS) + 1, Cm(14) / 100, Cm(2))
            If nGpPen Then
               If Cm(3) Then '闭合路径
                  GdipDrawClosedCurve2(m_GpDC, nGpPen, @POINTS(0), UBound(POINTS) + 1, Cm(14) / 100)
               Else '不闭合
                  GdipDrawCurve2(m_GpDC, nGpPen, @POINTS(0), UBound(POINTS) + 1, Cm(14) / 100)
               End If
            End If
         Case 104 '描绘路径 <h,填充色,填充模式,闭合路径,折线拐角,线框色,线粗,起点线帽,终点线帽,终点箭头w,终点箭头h,箭头填充,起点箭头w,起点箭头h,x1,y1,n, x2,y2,x3,y3,x4,y4...[xn,yn]>
            ''                   1        2      3       4       5       6         7       8         9       10         11       12      13     14 15 16 17
            If u > 17 Then
               Dim As Single sx = Cm(14) / 1000 *w + x, sy = Cm(15) / 1000 *h + y, tx, ty '起始坐标
               '后面绘图前一个最后坐标是后面的第一个坐标，做到首尾相连
               This.GpPathNew(Cm(2))
               For i = 16 To u
                  Select Case Cm(i)
                     Case 0 '路径:直线  a;x1;y1;x2;y2
                        If i + 2 > u Then Exit For
                        tx = Cm(i + 1) / 1000 *w + x
                        ty = Cm(i + 2) / 1000 *h + y
                        GdipAddPathLine nPath, sx, sy, tx, ty
                        sx = tx : sy = ty
                        i  += 2
                     Case 1 '路径:曲线
                        If i + 4 > u Then Exit For
                        ReDim POINTS(2)
                        POINTS(0).x = sx
                        POINTS(0).y = sy
                        POINTS(1).x = Cm(i + 1) / 1000 *w + x
                        POINTS(1).y = Cm(i + 2) / 1000 *h + y
                        POINTS(2).x = Cm(i + 3) / 1000 *w + x
                        POINTS(2).y = Cm(i + 4) / 1000 *h + y
                        GdipAddPathCurve(nPath, @POINTS(0), 3)
                        sx = POINTS(2).x : sy = POINTS(2).y
                        i  += 4
                     Case 2 '路径:贝塞尔 c;x1;y1;x2;y2;x3;y3;x4;y4  x1y1=起点 x4y4=终点 x2y2=第一个控制点 x3y3=第二个控制点
                        If i + 6 > u Then Exit For
                        tx = Cm(i + 5) / 1000 *w + x
                        ty = Cm(i + 6) / 1000 *h + y
                        GdipAddPathBezier(nPath, sx, sy, Cm(i + 1) / 1000 *w + x, Cm(i + 2) / 1000 *h + y, Cm(i + 3) / 1000 *w + x, Cm(i + 4) / 1000 *h + y, tx, ty)
                        sx = tx : sy = ty
                        i  += 6
                     Case 3 '矩形 ;x;y;w;h
                        If i + 4 > u Then Exit For
                        tx = Cm(i + 1) / 1000 *w     + x
                        ty = Cm(i + 2) / 1000 *h     + y
                        Dim nx As Single = Cm(i + 3) / 1000 *w + x
                        Dim ny As Single = Cm(i + 4) / 1000 *h + y
                        If tx > nx Then Swap tx, nx
                        If ty > ny Then Swap ty, ny
                        GdipAddPathRectangle(nPath, tx, ty, nx - tx, ny - ty)
                        i += 4
                     Case 4 '椭圆 ;x;y;w;h
                        If i + 4 > u Then Exit For
                        tx = Cm(i + 1) / 1000 *w     + x
                        ty = Cm(i + 2) / 1000 *h     + y
                        Dim nx As Single = Cm(i + 3) / 1000 *w + x
                        Dim ny As Single = Cm(i + 4) / 1000 *h + y
                        If tx > nx Then Swap tx, nx
                        If ty > ny Then Swap ty, ny
                        GdipAddPathEllipse(nPath, tx, ty, nx - tx, ny - ty)
                        i += 4
                  End Select
               Next
               If nPath <> 0 And Cm(3) <> 0 Then GdipClosePathFigure(nPath) '封闭当前路径 就是头尾相连
               This.GpPathDraw()
            End If
         Case 105 ' 描绘文字 <i,填充色,线框色,线粗,折线拐角,尺寸,加粗,倾斜,下划线,删除线,x,y,长度(字体名和文字总长度),字体名,文字>
            ''                    1      2     3     4       5    6     7      8   9     10 11    12                  13
            Dim tcm As String = Mid(vs, Cm(13), Cm(12))
            Dim tf  As Long   = InStr(tcm, ",")
            '虚线
            If Int(Cm(4) / 3) <> sXue Then sXue = Int(Cm(4) / 3) : GdipSetPenDashStyle nGpPen, sXue
            '折线拐角
            If (Cm(4) Mod 3) <> sGw Then sGw = Cm(4) Mod 3 : GdipSetPenLineJoin(nGpPen, sGw)
            'Print tcm,tf,Left(tcm, tf -1), Mid(tcm, tf + 1)
            This.GpFont(Left(tcm, tf -1), Cm(5) / 500 *w, Cm(6), Cm(7), Cm(9), Cm(8))
            This.GpDrawTextPath((Cm(10) -50) / 1000 *w + x, (Cm(11) -50) / 1000 *h + y, w * 3, h * 3, Mid(tcm, tf + 1))
            
            
      End Select
      
      If VicoFt >= Len(VIco) Then Exit Do
      VicoF = VicoFt + 1
   Loop
   GdipResetClip(m_GpDC)
End Sub


'[SourceDB:0-171270]
'registry key
'从 Windows 注册表中返回一个字符串。
'   hLocation:  HKEY_CLASSES_ROOT
'               HKEY_CURRENT_USER
'               HKEY_LOCAL_MACHINE
'               HKEY_USERS
'   sSubKeys： 要打开的子项的名称。
'   sValueName： 要查询的值的名称。
'   sDefault: 默认值返回如果找不到键。
'   Returns:  String value from the specified Registry.
Function FF_GetRegistryString(ByVal hLocation As HANDLE, sSubKeys As CWSTR , sValueName As CWSTR ,  sDefault As CWSTR ) As CWSTR 
   
   Dim hKey As HKEY
   Dim zRegVal As wString * 1024
   Dim dwType As ULong 
   Dim dwSize As ULong
   
   If hLocation = 0 Then hLocation = HKEY_CURRENT_USER
   
   zRegVal = sDefault
   If (RegOpenKeyExW(hLocation, Rtrim(**sSubKeys, "\"), 0, KEY_READ, @hKey) = ERROR_SUCCESS) Then
      dwType = REG_SZ
      dwSize = Sizeof(zRegVal)
      RegQueryValueExW hKey, **sValueName, 0, @dwType,Cast(any ptr, @zRegVal), @dwSize
      RegCloseKey hKey
   End If
   Return  zRegVal
End Function


'[SourceDB:0-171133]
'兼容VB，返回 是数组的个数，一维数组下标从零开始，它包含指定数目的子字符串。
'vbSplit( SourceStr as String,delimeter as String, StrArray() as String) as Long
Function vbSplit(SourceStr as String, delimeter as String, StrArray() as String) as Long
   Dim as Integer f1,f2,u,umax,ld
   If SourceStr = "" Then Return  0
   ld = Len(delimeter)
   f1 = 1 - ld
   u = -1
   umax = 100  '加速数组操作
   ReDim StrArray(umax)
   Do
      f2 = InStr(f1 + ld, SourceStr, delimeter)
      u += 1
      If u > umax Then
         umax += 100
         ReDim Preserve StrArray(umax)
      End If
      If f2 = 0 Then '没有分割符合了
         StrArray(u) = Mid(SourceStr, f1 + ld)
         Exit Do
      End If
      StrArray(u) = Mid(SourceStr, f1 + ld, f2 - f1 - ld)
      f1 = f2
   Loop
   ReDim Preserve StrArray(u)
   
   Function = u + 1
End Function

'[SourceDB:0-171289]
'分离成域名与路径
'网络调用里使用，因为多要把 URL 分成：域名或者IP地址与页面路径使用
Sub URL_FenLiYuMinLuJing(URL as String, domain as String, path as String, ByRef port as UShort) '分离成域名与路径
   '域名 as String ,路径 as String ,ByRef 端口
   Dim as String  tob,ltob
   Dim as Long  aa,bb
   tob = Trim(URL)
   ltob = LCase(tob)
   If Left(ltob, 7) = "http://" Then '去除
      tob = Mid(tob, 8)
      port = 80
      bb = 1
   ElseIf Left(ltob, 8) = "https://" Then
      tob = Mid(tob, 9)
      port = 80
      bb = 1
   Else
      If port = 0 Then port = 80
      bb = 0
   End If
   If bb = 1 Or Len(domain) = 0 Then  '带域名或 没有原域名
      '分离域名
      aa = InStr(tob, "/")
      If aa = 0 Then
         domain = Trim(tob)
         path = ""
      Else
         domain = Trim(Left(tob, aa -1))
         path = Trim(Mid(tob, aa + 1))
      End If
   Else   ' "HTTP/1.0 30" '转向 ，就用原域名
      tob = Trim(tob)
      If Left(tob, 1) = "/" Then
         path = Mid(tob, 2)
      Else
         path = tob
      End If
   End If
   aa = InStr(domain, ":")
   If aa > 0 Then  '指定了端口
      port = ValInt(mid(domain, aa+1))
      domain = Left(domain, aa -1)
   End If   
End Sub
'[SourceDB:0-171288]
'网址转换成数字IP地址
' #include Once "win/winsock2.bi" '已经搬到定义文件处
Function resolveHost(ByRef hostname as String) as Long
   '网址转换成数字IP地址
   Dim ia as in_addr
   Dim hostentry as hostent Ptr
   Dim ip as Integer
   '' 检查它是否是一个IP地址
   ia.S_addr = inet_addr(hostname)
   If (ia.S_addr = INADDR_NONE) Then
      
      '' 如果没有，假设它是一个名字，解决它
      hostentry = gethostbyname(hostname)
      If (hostentry = 0) Then
         Exit Function
      End If
      'AfxMsg hostname & " " & Hex( hostentry)
      ip = *Cast(Long Ptr, *hostentry->h_addr_list)
      'AfxMsg Str(ip)
      Function = ip
   Else
      '' 只是返回地址
      Function = ia.S_addr
   End If
   
End Function
'[SourceDB:0-171228]
'获取当前时间字符串
'参数，是获取样式
' #Include Once "vbcompat.bi" '已经搬到定义文件处
Function NowString(ByVal aa as Long = 0) as String
   Select Case aa
      Case 0
         Function = Format(Now, "yyyy-mm-dd hh:mm:ss")
      Case 1
         Function = Format(Now, "yyyymmddhhmmss")
   End Select
End Function
'[SourceDB:0-170991]
'check checkmark
'   获取复选框控件的选中状态。
'   hWndControl: 控件的句柄 (例如  HWND_FORM1_CHECK1)
'   Returns:     TRUE if checked or FALSE if unchecked
Function FF_Control_GetCheck( ByVal hWndControl As HWND ) As Long
    
    '检查窗口句柄是否有效
    If IsWindow(hWndControl) Then  
       
       ' Get the check state
         If SendMessage( hWndControl, BM_GETCHECK, 0, 0) = BST_CHECKED Then
            Function = True
         End If   
       
    End If
       
End Function


'[SourceDB:0-171272]
'registry key
'将一个字符串值设置为 Windows 注册表中。
'   hLocation:  HKEY_CLASSES_ROOT
'               HKEY_CURRENT_USER
'               HKEY_LOCAL_MACHINE
'               HKEY_USERS
'   sSubKeys：  要将保存的子项的名称。
'   sValueName：要查询的值的名称。
'   sData:      要存储的值。
'   Returns:    %TRUE if successful, %FALSE if failed.
Function FF_SetRegistryString(ByVal hLocation as HKEY, sSubKeys as CWSTR, sValueName as CWSTR, sData as CWSTR) as Long
   
   Dim hKey as HKEY
   Dim zRegName as wString * 1024
   Dim zRegVal as wString * 1024
   Dim dwType as UInteger
   Dim dwSize as UInteger

   zRegVal = sData
   zRegName = sValueName
   If hLocation = 0 Then hLocation = HKEY_CURRENT_USER
   If RegCreateKeyExW(hLocation, RTrim( **sSubKeys,wchr(92) ), 0,wchr(0) , 0, KEY_WRITE, ByVal 0, @hKey, ByVal 0) = ERROR_SUCCESS Then
      dwSize = Len(zRegVal)*2
      dwType = REG_SZ
      If RegSetValueExW(hKey, @zRegName, 0, dwType, cast(Any Ptr, @zRegVal), dwSize) = ERROR_SUCCESS Then Function = True
      RegCloseKey hKey
   End If
End Function


'[SourceDB:0-171268]
'registry key
'从注册表中删除一个值或键。
'   hLocation:  HKEY_CLASSES_ROOT
'               HKEY_CURRENT_USER
'               HKEY_LOCAL_MACHINE
'               HKEY_USERS
'  sSubKeys： 要删除的子项的名称。
'  sValueName： 将值的名称删除。
'   Returns:    TRUE if successful, FALSE if failed.
Function FF_DeleteRegistryKey(ByVal hLocation as HANDLE, sSubKeys as CWSTR, sValueName as CWSTR) as Long
   
   Dim hKey as HKEY
   Dim zRegVal as wString * 1024
   zRegVal = sValueName
   If hLocation = 0 Then hLocation = HKEY_CURRENT_USER
   If sValueName <> "" Then
      If RegOpenKeyW(hLocation, RTrim(**sSubKeys, "\"), @hKey) = ERROR_SUCCESS Then
         If RegDeleteValueW(hKey, @zRegVal) = ERROR_SUCCESS Then Function = True
         
      End If
   Else
      zRegVal = sSubKeys
      If RegDeleteKeyW(hLocation, @zRegVal) = ERROR_SUCCESS Then Function = True
   End If
End Function


'[SourceDB:0-197430]
Function LenW(wszStr As StringW) As Integer  '返回宽字符长度（Unicode编码）一个中文算一个字符，一个英文算一个字符
   Return wszStr.WstrLen 
End Function
'[SourceDB:0-171237]
'刷新窗口
Sub FF_Redraw(HWND_F as HWnd )
   if IsWindow(HWND_F) Then
   InvalidateRect (HWND_F , Null, True)
   UpdateWindow (HWND_F)
   end if 
End Sub
'[SourceDB:0-171072]
'画线 DrawLine(ByVal hDc As Long , ByVal X1 As Long ,ByVal Y1 As Long ,ByVal X2 As Long ,ByVal Y2 As Long ,_
'             ByVal nPenStyle As Long, ByVal nWidth As Long, ByVal crColor As Long)
'需要支持高DPI，请代码中加 AfxScaleX(X), AfxScaleY(Y)  
'nPenStyle ------ Long，指定画笔样式，可以是下述常数之一
'PS_SOLID        画笔画出的是实线
'PS_DASH         画笔画出的是虚线（nWidth必须不大于1）
'PS_DOT          画笔画出的是点线（nWidth必须不大于1）
'PS_DASHDOT      画笔画出的是点划线（nWidth必须不大于1）
'PS_DASHDOTDOT   画笔画出的是点-点-划线（nWidth必须不大于1）
'PS_NULL         画笔不能画图
'PS_INSIDEFRAME  由椭圆、矩形、圆角矩形、饼图以及弦等生成的封闭对象框时，画线宽度向内扩展。如指定的准确RGB颜色不存在，就进行抖动处理
'颜色用 BGR(0, 0, 255) 创建  不能用 RGB
Sub DrawLine(ByVal hDC as hDC, ByVal X1 as Integer, ByVal Y1 as Integer, ByVal X2 as Integer, ByVal Y2 as Integer, _
      ByVal nPenStyle as Integer, ByVal nWidth as Integer, ByVal crColor as Long) '画线
   '线条类型 nPenStyle
   '实线 = 0
   '虚线 = 1
   '点线 = 2
   '点划线 = 3
   '双点划线 = 4
   '无线 = 5
   '内收实线 = 6
   Dim hOldPen as HGDIOBJ, hPen as HGDIOBJ, lpPoint as Point
   hPen = CreatePen(nPenStyle, nWidth, crColor) '创建新画笔
   hOldPen = SelectObject(hDC, hPen)            '画笔存入DC
   MoveToEx hDC, X1, Y1, @lpPoint             '设置起点
   LineTo hDC, X2, Y2                      '画到终点
   SelectObject hDC, hOldPen            '销毁
   DeleteObject hPen
   
End Sub
'[SourceDB:0-171071]
'画框 DrawFrame(DC,X1,Y1,X2,Y2,填充色彩,线条类型,线条色彩,线条宽)
'需要支持高DPI，请代码中加 AfxScaleX(X), AfxScaleY(Y)  
'nPenStyle ------ Long，指定画笔样式，可以是下述常数之一
'PS_SOLID        画笔画出的是实线
'PS_DASH         画笔画出的是虚线（nWidth必须不大于1）
'PS_DOT          画笔画出的是点线（nWidth必须不大于1）
'PS_DASHDOT      画笔画出的是点划线（nWidth必须不大于1）
'PS_DASHDOTDOT   画笔画出的是点-点-划线（nWidth必须不大于1）
'PS_NULL         画笔不能画图
'PS_INSIDEFRAME  由椭圆、矩形、圆角矩形、饼图以及弦等生成的封闭对象框时，画线宽度向内扩展。如指定的准确RGB颜色不存在，就进行抖动处理
'颜色用 BGR(0, 0, 255) 创建  不能用 RGB
Sub DrawFrame(DC as hDC, X1 as Long, Y1 as Long, X2 as Long, Y2 as Long, C as Long, L as Long = PS_NULL, cL as Long = 0, wL as Long = 1)
   '画框                                                                   填充色彩  线条类型     线条色彩
   
   Dim hBrush as HBRUSH, hPen as HPEN
   Dim hOldBrush as HGDIOBJ, hOldPen as HGDIOBJ
   
   If c <> -1 Then
      hBrush = CreateSolidBrush(c)
   Else
      hBrush = GetStockObject(HOLLOW_BRUSH) '创建空画笔，才能画出空心来
   End If
   hOldBrush = SelectObject(DC, hBrush)
   
   hPen = CreatePen(L, wl, cl)
   
   hOldPen = SelectObject(DC, hPen)
   
   Rectangle DC, X1, Y1, X2, Y2
   
   SelectObject DC, hOldPen
   
   DeleteObject hPen
   
   SelectObject DC, hOldBrush
   DeleteObject hBrush
   
   
End Sub
'[SourceDB:0-171069]
'圆角矩形 
' DrawCircleFrame(DC,X,Y,W,H,x圆角,y圆角,框线粗细,线条类型 ,边框色,填充色)
'需要支持高DPI，请代码中加 AfxScaleX(X), AfxScaleY(Y)  
'nPenStyle ------ Long，指定画笔样式，可以是下述常数之一
'PS_SOLID        画笔画出的是实线
'PS_DASH         画笔画出的是虚线（nWidth必须不大于1）
'PS_DOT          画笔画出的是点线（nWidth必须不大于1）
'PS_DASHDOT      画笔画出的是点划线（nWidth必须不大于1）
'PS_DASHDOTDOT   画笔画出的是点-点-划线（nWidth必须不大于1）
'PS_NULL         画笔不能画图
'PS_INSIDEFRAME  由椭圆、矩形、圆角矩形、饼图以及弦等生成的封闭对象框时，画线宽度向内扩展。如指定的准确RGB颜色不存在，就进行抖动处理
'颜色用 BGR(0, 0, 255) 创建  不能用 RGB
Sub DrawCircleFrame(ByVal sDC as hDC, ByVal X as Long, ByVal Y as Long, ByVal hWidth as Long, ByVal hHeight as Long, ByVal xCircle as Long, ByVal yCircle as Long, _
      ByVal LineWidth as Long, ByVal LineType as Long , ByVal bColor as Long, ByVal tColor as Long)'圆角矩形
   
   '(ByVal sDC As Long, ByVal X As Long, ByVal Y As Long, ByVal 宽度 As Long, ByVal 高度 As Long, X圆角 As Long, Y圆角 As Long, _
   'ByVal 框线粗细 As Long, ByVal 线条类型 As 线条类型_m, ByVal 边框色 As Long, ByVal 填充色 As Long) '圆角矩形
   '以支持高DPI，以DPI100%设置坐标就可以了
   
   Dim hBrush as HBRUSH, hPen as HPEN
   Dim hOldBrush as HGDIOBJ, hOldPen as HGDIOBJ
   
   If tColor <> -1 Then
      hBrush = CreateSolidBrush(tColor)
   Else
      hBrush = GetStockObject(HOLLOW_BRUSH) '创建空画笔，才能画出空心来
   End If
   hOldBrush = SelectObject(sDC, hBrush)
   
   hPen = CreatePen(LineType, LineWidth, bColor)
   
   hOldPen = SelectObject(sDC, hPen)
   
   RoundRect sDC, X, Y, X + hWidth, Y + hHeight, xCircle, yCircle
   
   SelectObject sDC, hOldPen
   
   DeleteObject hPen
   
   SelectObject sDC, hOldBrush
   DeleteObject hBrush
   
   '参数表
   '参数 类型及说明
   'sDC Long，用于绘图的设备场景
   'X1,Y1 Long，对矩形左上角位置进行说明的X，Y坐标
   'X2,Y2 Long，对矩形右下角位置进行说明的X，Y坐标
   'X3 Long，用于生成圆角效果的一个椭圆的宽度。取值范围从零（表示不加圆角），一直到矩形的宽度（全圆）
   'Y3 Long，用于生成圆角效果的一个椭圆的高度。取值范围从零（表示不加圆角），一直到矩形的高度（全圆）
   
   
End Sub
'[SourceDB:0-171070]
'描绘一个椭圆 
'DrawEllipse(Dc,X,Y,宽度 ,高度,线条类型,框线粗细,边框色,填充色)
'需要支持高DPI，请代码中加 AfxScaleX(X), AfxScaleY(Y)  
'nPenStyle ------ Long，指定画笔样式，可以是下述常数之一
'PS_SOLID        画笔画出的是实线
'PS_DASH         画笔画出的是虚线（nWidth必须不大于1）
'PS_DOT          画笔画出的是点线（nWidth必须不大于1）
'PS_DASHDOT      画笔画出的是点划线（nWidth必须不大于1）
'PS_DASHDOTDOT   画笔画出的是点-点-划线（nWidth必须不大于1）
'PS_NULL         画笔不能画图
'PS_INSIDEFRAME  由椭圆、矩形、圆角矩形、饼图以及弦等生成的封闭对象框时，画线宽度向内扩展。如指定的准确RGB颜色不存在，就进行抖动处理
'颜色用 BGR(0, 0, 255) 创建  不能用 RGB
Sub DrawEllipse(ByVal hDC as hDC, ByVal X as Integer, ByVal Y as Integer, ByVal hWidth as Integer, ByVal hHeight as Integer, _
      ByVal LineType as Integer ,ByVal LineWidth as Integer, ByVal bColor as  Integer , ByVal tColor as  Integer )'描绘一个椭圆
   
   '(ByVal hDc As Long, ByVal X As Long, ByVal Y As Long, ByVal 宽度 As Long, ByVal 高度 As Long, _
   'ByVal 框线粗细 As Long, ByVal 线条类型 As 线条类型_m, ByVal 边框色 As Long, ByVal 填充色 As Long) '圆角矩形
   
   
   Dim hBrush as HGDIOBJ, hPen as HGDIOBJ
   Dim hOldBrush as HGDIOBJ, hOldPen as HGDIOBJ
   
   If tColor <> -1 Then
      hBrush = CreateSolidBrush(tColor)
   Else
      hBrush = GetStockObject(HOLLOW_BRUSH)
   End If
   hOldBrush = SelectObject(hDC, hBrush)
   
   
   'SetBkMode hdc,TRANSPARENT
   '设置这个后，画上的字是透明的
   
   hPen = CreatePen(LineType, LineWidth, bColor)
   
   hOldPen = SelectObject(hDC, hPen)
   
   Ellipse hDC, X, Y, X + hWidth, Y + hHeight
   
   SelectObject hDC, hOldPen
   
   DeleteObject hPen
   
   SelectObject hDC, hOldBrush
   DeleteObject hBrush
   
   '参数表
   
   'X1，Y1 Long，约束矩形采用逻辑坐标的左上角位置
   'X2，Y2 Long，约束矩形采用逻辑坐标的右下角位置
   
   
End Sub

'[SourceDB:0-171078]
'获取文本显示宽度
Function GetTextWidth(ByVal DC as hDC, nText as String) as Long '获取文本显示宽度
   Dim s as SIZE
   GetTextExtentPoint32A DC, StrPtr(nText), Len(nText), @s
   Function = s.cx
End Function
'[SourceDB:0-171076]
'获取文本显示高度
Function GetTextHeight(ByVal DC as hDC, nText as String) as Long '获取文本显示高度
   Dim s as SIZE
   GetTextExtentPoint32A DC, StrPtr(nText), Len(nText), @s
   Function = s.cy
End Function