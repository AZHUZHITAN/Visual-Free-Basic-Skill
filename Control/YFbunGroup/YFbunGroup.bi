
Type YFbunGroup_date
   sText        As StringW '文本，无文本和无图标，那么就隐藏。
   sToolTip     As StringW '提示
   nData        As Integer '附加用户数据
   vIco         As String  ' 矢量图标字符串
   IcoHandle    As HICON   'ICO句柄，有句柄，则显示图标，否则显示字体图标
   zt           As Long    '状态(0普通按钮,1切换按钮,2文本显示,3分割线|+10选择|+20无效|+30隐藏)
   dq           As Long    '排列(0左或上,1右或下)根据工具栏是水平还是垂直的，按钮靠左右或上下
   bx           As Long    '按钮位置，由显示时自动获取，用来判断位置
   by           As Long
   bw           As Long
   bh           As Long
   tColorBack   As Long = -1 '非-1时，单独使用自己的色彩
   tColorFore   As Long = -1
   tColorSel    As Long = -1
   tColorSelTxt As Long = -1
   tColorMove   As Long = -1
   tBunSizeW    As Long = -1
   tBunSizeH    As Long = -1
   tBunForm     As Long = -1
   tBunCircular As Long = -1
   tCornerMark  As Long = -1 '角标，在按钮的右上角显示一个圆点，-1表示不显示，其它是为显示的颜色
   yNext        As YFbunGroup_date Ptr '下一个按钮
End Type
Function YFbunGroup_GetButton(hWndForm As hWnd, i As Long) As YFbunGroup_date Ptr '返回按钮索引的指针，无返回0
   If IsWindow(hWndForm) = 0 Then Return 0
   Dim fp As FormControlsPro_TYPE Ptr = GetProp(hWndForm, "vfb_Control_Ptr")
   If fp = 0 Then Return 0
   Dim aButton As YFbunGroup_date Ptr = Cast(Any Ptr, fp->CtlData(0)) ' 当前 ' 当前
   Dim nButton As YFbunGroup_date Ptr '    下一个
   Dim jj      As Long
   While aButton
      If jj = i Then Return aButton
      nButton = aButton->yNext
      jj      += 1
      aButton = nButton
   Wend
   Function = 0
End Function
Function YFbunGroup_Button_GetAn(hWndForm As hWnd, xPos As Long, yPos As Long) As Long
   Dim i As Long
   
   Dim fp As FormControlsPro_TYPE Ptr = GetProp(hWndForm, "vfb_Control_Ptr")
   If fp = 0 Then Return 0
   Dim aButton As YFbunGroup_date Ptr = Cast(Any Ptr, fp->CtlData(0)) ' 当前 
   Dim nButton As YFbunGroup_date Ptr
   If aButton = 0 Then Return 0
   xPos = DpiUnScaleI(xPos)
   yPos = DpiUnScaleI(yPos)
   While aButton
      If aButton->zt < 30 AndAlso (aButton->zt Mod 10) <> 3 Then
         If aButton->IcoHandle <> 0 OrElse aButton->vIco <> "" OrElse LenW(aButton->sText) > 0 Then
            If xPos >= aButton->bx And yPos >= aButton->by And xPos <= aButton->bx + aButton->bw And yPos <= aButton->by + aButton->bh Then
               Return i + 1
            End If
         End If
      End If
      
      nButton = aButton->yNext
      aButton = nButton
      i       += 1
   Wend
   
End Function
Function YFbunGroup_ChuLiMsg(hWndForm As .hWnd, wMsg As UInteger, nwParam As wParam, nlParam As lParam) As LResult '处理消息
   Static ButtonMouse As Long '鼠标在那个按钮上，0表示不在按钮上，1开始在按钮上。
   Static ButtonPress As Long '鼠标是不是按下
   
   Dim aButton As YFbunGroup_date Ptr
   Dim nButton As YFbunGroup_date Ptr ' 下一个
   Dim ReDraw  As Boolean = GetProp(hWndForm, "ReDraw") = 0 '是否允许刷新
   Dim fp      As FormControlsPro_TYPE Ptr
   Dim i       As Long
   
   
   Select Case wMsg
      Case WM_CREATE
         SetProp(hWndForm, "sBunSizeW", Cast(Any Ptr, -1))
         SetProp(hWndForm, "sBunSizeH", Cast(Any Ptr, -1))
         SetProp(hWndForm, "sSpace", Cast(Any Ptr, 5))
         Dim VicoColor As String Ptr = New String
         SetProp(hWndForm, "VicoColor", VicoColor) '用于矢量图标的颜色显示，为 GDI+的16进制列表，用豆号分割，如："FF000000,FFFF0000" ,不设置为图标原始颜色。通常用于统一显示主题颜色，设置后需要加个刷新代码才立即显示新效果。
         Dim VicoColorSel As String Ptr = New String
         SetProp(hWndForm, "VicoColorSel", VicoColorSel)
      Case WM_USER + 100 '新增一个按钮
         fp = GetProp(hWndForm, "vfb_Control_Ptr")
         If fp = 0      Then Return -1
         If nlParam = 0 Then Return -1
         aButton = Cast(Any Ptr, fp->CtlData(0)) ' 当前 ' 当前
         i       = 0
         If aButton = 0 Then '当前没有
            aButton        = New YFbunGroup_date
            fp->CtlData(0) = Cast(Integer, aButton)
         Else
            Do
               i       += 1
               nButton = aButton->yNext
               If nButton = 0 Then '遇到最后一个，就新增一个
                  nButton        = New YFbunGroup_date
                  aButton->yNext = nButton
                  aButton        = nButton
                  Exit Do
               End If
               aButton = nButton '循环
            Loop
         End If
          *aButton = *CPtr(YFbunGroup_date Ptr, nlParam)
         If ReDraw Then FF_Redraw hWndForm
         Return i
      Case WM_USER + 101 '插入一个按钮
         fp = GetProp(hWndForm, "vfb_Control_Ptr")
         If fp = 0      Then Return -1
         If nlParam = 0 Then Return -1
         aButton = Cast(Any Ptr, fp->CtlData(0)) ' 当前 ' 当前
         Dim nButton As YFbunGroup_date Ptr ' 下一个
         i = 0
         If aButton = 0 Then '第一个
            aButton = New YFbunGroup_date
             *aButton = *CPtr(YFbunGroup_date Ptr, nlParam)
            fp->CtlData(0) = Cast(Integer, aButton)
            If ReDraw Then FF_Redraw hWndForm
            Return 0
         Else
            If nwParam = 0 Then
               nButton = New YFbunGroup_date
                *nButton = *CPtr(YFbunGroup_date Ptr, nlParam)
               nButton->yNext = aButton
               fp->CtlData(0) = Cast(Integer, nButton)
               If ReDraw Then FF_Redraw hWndForm
               Return i
            Else
               Do
                  i       += 1
                  nButton = aButton->yNext
                  If nButton = 0 Then '遇到最后一个
                     nButton        = New YFbunGroup_date
                     aButton->yNext = nButton
                      *nButton = *CPtr(YFbunGroup_date Ptr, nlParam)
                     If ReDraw Then FF_Redraw hWndForm
                     Return i
                     Exit Do
                  End If
                  If i = nwParam Then '遇到插入点
                     Dim cButton As YFbunGroup_date Ptr = New YFbunGroup_date '插入
                      *cButton = *CPtr(YFbunGroup_date Ptr, nlParam)
                     aButton->yNext = cButton
                     cButton->yNext = nButton
                     If ReDraw Then FF_Redraw hWndForm
                     Return i
                     Exit Do
                  End If
                  aButton = nButton '循环
               Loop
            end if
         End If
         Return -1
      Case WM_USER + 102 '返回 关联的图标句柄
         aButton = YFbunGroup_GetButton(hWndForm, nwParam)
         If aButton = 0 Then Return 0
         Return Cast(LResult, aButton->IcoHandle)
      Case WM_USER + 103 '设置 关联的图标句柄
         aButton = YFbunGroup_GetButton(hWndForm, nwParam)
         If aButton = 0 Then Return -1
         aButton->IcoHandle = Cast(HICON, nlParam)
         If ReDraw Then FF_Redraw hWndForm
      Case WM_USER + 104 '返回
         aButton = YFbunGroup_GetButton(hWndForm, nwParam)
         If aButton = 0 Then Return 0
         Dim s As ZString Ptr = Cast(Any Ptr, nlParam)
          *s = aButton->vIco
         Return 1
      Case WM_USER + 105 '设置
         aButton = YFbunGroup_GetButton(hWndForm, nwParam)
         If aButton = 0 Then Return -1
         aButton->vIco = *CPtr(ZString Ptr, nlParam)
         If ReDraw Then FF_Redraw hWndForm
      Case WM_USER + 106 '返回
         aButton = YFbunGroup_GetButton(hWndForm, nwParam)
         If aButton = 0 Then Return 0
          *CPtr(Wstring Ptr, nlParam) = aButton->sText
         Return -1
      Case WM_USER + 107 '设置
         aButton = YFbunGroup_GetButton(hWndForm, nwParam)
         If aButton = 0 Then Return -1
         aButton->sText = *CPtr(Wstring Ptr, nlParam)
         If ReDraw Then FF_Redraw hWndForm
      Case WM_USER + 108 '返回
         aButton = YFbunGroup_GetButton(hWndForm, nwParam)
         If aButton = 0 Then Return 0
         Return Cast(LResult, aButton->zt)
      Case WM_USER + 109 '设置
         aButton = YFbunGroup_GetButton(hWndForm, nwParam)
         If aButton = 0 Then Return -1
         aButton->zt = nlParam
         If ReDraw Then FF_Redraw hWndForm
      Case WM_USER + 110 '返回
         aButton = YFbunGroup_GetButton(hWndForm, nwParam)
         If aButton = 0 Then Return 0
         Return Cast(LResult, aButton->dq)
      Case WM_USER + 111 '设置
         aButton = YFbunGroup_GetButton(hWndForm, nwParam)
         If aButton = 0 Then Return -1
         aButton->dq = nlParam
         If ReDraw Then FF_Redraw hWndForm
      Case WM_USER + 112 '返回
         aButton = YFbunGroup_GetButton(hWndForm, nwParam)
         If aButton = 0 Then Return 0
          *CPtr(Wstring Ptr, nlParam) = aButton->sToolTip
         Return -1
      Case WM_USER + 113 '设置
         aButton = YFbunGroup_GetButton(hWndForm, nwParam)
         If aButton = 0 Then Return -1
         aButton->sToolTip = *CPtr(Wstring Ptr, nlParam)
      Case WM_USER + 114 '设置按钮单独属性
         aButton = YFbunGroup_GetButton(hWndForm, nwParam)
         If aButton = 0 Then Return 0
         Dim kk As YFbunGroup_date Ptr = Cast(Any Ptr, nlParam)
         aButton->tColorBack   = kk->tColorBack
         aButton->tColorFore   = kk->tColorFore
         aButton->tColorSel    = kk->tColorSel
         aButton->tColorSelTxt = kk->tColorSelTxt
         aButton->tColorMove   = kk->tColorMove
         aButton->tBunSizeW    = kk->tBunSizeW
         aButton->tBunSizeH    = kk->tBunSizeH
         aButton->tBunForm     = kk->tBunForm
         aButton->tBunCircular = kk->tBunCircular
         If ReDraw Then FF_Redraw hWndForm
         Return -1
      Case WM_USER + 115 '删除按钮
         fp = GetProp(hWndForm, "vfb_Control_Ptr")
         If fp = 0 Then Return -1
         aButton = Cast(Any Ptr, fp->CtlData(0)) ' 当前 ' 当前
         i       = 0
         If aButton = 0 Then Return -1 '第一个
         If nwParam = 0 Then
            nButton = aButton->yNext
            Delete aButton
            aButton        = nButton
            fp->CtlData(0) = Cast(Integer, nButton)
         Else
            Do
               i       += 1
               nButton = aButton->yNext
               If nButton = 0 Then '遇到最后一个
                  Return 0
                  Exit Do
               End If
               If i = nwParam Then '遇到需要删除
                  aButton->yNext = nButton->yNext '把后面的接过来
                  Delete nButton
                  Exit Do
               End If
               aButton = nButton '循环
            Loop
         End If
         If ReDraw Then FF_Redraw hWndForm
         Return -1
      Case WM_USER + 116 '返回
         aButton = YFbunGroup_GetButton(hWndForm, nwParam)
         If aButton = 0 Then Return 0
         Return aButton->nData
      Case WM_USER + 117 '设置
         aButton = YFbunGroup_GetButton(hWndForm, nwParam)
         If aButton = 0 Then Return -1
         aButton->nData = nlParam
      Case WM_USER + 118 '返回
         aButton = YFbunGroup_GetButton(hWndForm, nwParam)
         If aButton = 0 Then Return -1
         Return aButton->tCornerMark
      Case WM_USER + 119 '设置
         aButton = YFbunGroup_GetButton(hWndForm, nwParam)
         If aButton = 0 Then Return -1
         aButton->tCornerMark = nlParam
         If ReDraw Then FF_Redraw hWndForm
      Case WM_USER + 120 '返回按钮坐标和大小
         aButton = YFbunGroup_GetButton(hWndForm, nwParam)
         If aButton = 0 Then Return 0
         Dim rr As Rect Ptr = Cast(Any Ptr, nlParam)
         If rr Then
            rr->Left   = DpiScaleI(aButton->bx)
            rr->top    = DpiScaleI(aButton->by)
            rr->Right  = DpiScaleI(aButton->bw + aButton->bx)
            rr->bottom = DpiScaleI(aButton->bh + aButton->by)
            
         End If
         Return -1
      Case WM_USER + 121 '清空所有按钮
         fp = GetProp(hWndForm, "vfb_Control_Ptr")
         If fp = 0 Then Return -1
         aButton = Cast(Any Ptr, fp->CtlData(0)) ' 当前 ' 当前
         Dim nButton As YFbunGroup_date Ptr '下一个
         fp->CtlData(0) = 0
         While aButton
            nButton = aButton->yNext
            Delete aButton
            aButton = nButton
         Wend
         If ReDraw Then FF_Redraw hWndForm
         Return -1
      Case WM_MOUSEMOVE
         Dim entTrack As tagTRACKMOUSEEVENT
         entTrack.cbSize      = SizeOf(tagTRACKMOUSEEVENT)
         entTrack.dwFlags     = TME_LEAVE
         entTrack.hwndTrack   = hWndForm
         entTrack.dwHoverTime = HOVER_DEFAULT
         TrackMouseEvent @entTrack
         
         Dim As Long xPos = GET_X_LPARAM(nlParam), yPos = GET_Y_LPARAM(nlParam), MouseFlags = nwParam
         Dim aa As Long = YFbunGroup_Button_GetAn(hWndForm, xPos, yPos)
         Dim bb As Long = MouseFlags = 1
         If bb Then
            
         Else
            If aa <> ButtonMouse Or ButtonPress <> bb Then
               ButtonMouse = aa
               ButtonPress = bb
               FF_Redraw hWndForm
               aa      -= 1
               aButton = YFbunGroup_GetButton(hWndForm, aa)
               If aButton Then
                  Dim sText As StringW
                  sText = aButton->sToolTip
                  Dim ToolWnd As hWnd = GetProp(hWndForm, "ToolWnd") ' 当前
                  If IsWindow(ToolWnd) Then DestroyWindow ToolWnd
                  If LenW(sText) Then
                     ToolWnd = FF_AddTooltip(hWndForm, sText, 0)
                     SetProp(hWndForm, "ToolWnd", ToolWnd)
                  End If
               End If
            End If
         End If
      Case WM_LBUTTONDOWN, WM_LBUTTONDBLCLK
         Dim As Long xPos = GET_X_LPARAM(nlParam), yPos = GET_Y_LPARAM(nlParam), MouseFlags = nwParam
         Dim aa As Long = YFbunGroup_Button_GetAn(hWndForm, xPos, yPos)
         Dim bb As Long = True
         If aa <> ButtonMouse Or ButtonPress <> bb Then
            ButtonMouse = aa
            ButtonPress = bb
            FF_Redraw hWndForm
         End If
      Case WM_LBUTTONUP
         Dim As Long xPos = GET_X_LPARAM(nlParam), yPos = GET_Y_LPARAM(nlParam), MouseFlags = nwParam
         Dim aa As Long = YFbunGroup_Button_GetAn(hWndForm, xPos, yPos), bb As Long
         aButton = YFbunGroup_GetButton(hWndForm, aa -1)
         If aa = ButtonMouse And aButton <> 0 Then
            Dim nn As NMHDR
            nn.hwndFrom = hWndForm
            nn.idFrom   = GetDlgCtrlID(hWndForm)
            nn.code     = aa -1
            If aButton->zt < 20 Then
               If SendMessage(GetParent(hWndForm), WM_NOTIFY, nn.idFrom, Cast(.lParam, @nn)) = 0 Then
                  If aButton->zt = 1 Then
                     aButton->zt = 11
                  ElseIf aButton->zt = 11 Then
                     aButton->zt = 1
                  End If
               End If
            end If
            ButtonMouse = 0
            ButtonPress = 0
            FF_Redraw hWndForm
         Else
            If aa <> ButtonMouse Or ButtonPress <> bb Then
               ButtonMouse = aa
               ButtonPress = bb
               FF_Redraw hWndForm
            End If
         End If
      Case WM_MOUSELEAVE
         ButtonMouse = 0
         ButtonPress = 0
         FF_Redraw hWndForm
         Dim ToolWnd As hWnd = GetProp(hWndForm, "ToolWnd") ' 当前
         If IsWindow(ToolWnd) Then
            DestroyWindow ToolWnd
            SetProp(hWndForm, "ToolWnd", 0)
         End If
      Case WM_PAINT
         Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(hWndForm)
         If fp = 0 Then Return 0
         Dim ccBack As Long = GetCodeColorGDI(fp->BackColor) '背景色
         If ccBack = -1 Then ccBack = GetSysColor(COLOR_BTNFACE)
         Dim ccFore As Long = GetCodeColorGDI(fp->ForeColor) '前景色
         If ccFore = -1 Then ccFore = GetSysColor(COLOR_BTNTEXT)
         Dim gg As yGDI = yGDI(hWndForm, ccBack, True) 'WM_PAINT事件里必须用这行初始化 yGDI
         Dim i  As Long
         aButton = Cast(Any Ptr, fp->CtlData(0))
         If aButton = 0 Then Return True
         Dim sSpace       As Long       = Cast(Integer, GetProp(hWndForm, "sSpace"))    '按钮和按钮之间的空白距离，像素（支持高DPI，按100%设置值即可）
         Dim sBunStyle    As Long       = Cast(Integer, GetProp(hWndForm, "sBunStyle")) '样式 00 - 水平 01 - 垂直
         Dim sBunSizeW    As Long       = Cast(Integer, GetProp(hWndForm, "sBunSizeW")) '按钮尺寸宽度,-1时为自动，像素（支持高DPI，按100%设置值即可）
         Dim sBunSizeH    As Long       = Cast(Integer, GetProp(hWndForm, "sBunSizeH")) '按钮尺寸高度,-1时为自动，像素（支持高DPI，按100%设置值即可）
         Dim IcoPos       As Long       = Cast(Integer, GetProp(hWndForm, "IcoPos"))
         Dim IcoSize      As Long       = Cast(Integer, GetProp(hWndForm, "IcoSize"))
         Dim sBunForm     As Long       = Cast(Integer, GetProp(hWndForm, "sBunForm"))     '按钮形状{=.0 - 无框.1 - 框线.2 - 下划线}
         Dim sBunCircular As Long       = Cast(Integer, GetProp(hWndForm, "sBunCircular")) '按钮形状圆角，像素（支持高DPI，按100%设置值即可）
         Dim sColorSel    As Long       = Cast(Integer, GetProp(hWndForm, "sColorSel"))    '被选择按钮的底色
         Dim sColorSelTxt As Long       = Cast(Integer, GetProp(hWndForm, "sColorSelTxt")) '被选择按钮的文字色
         Dim sColorMove   As Long       = Cast(Integer, GetProp(hWndForm, "sColorMove"))   '鼠标移动到按钮显示的底色
         Dim VicoColor    As String Ptr = GetProp(hWndForm, "VicoColor")    '用于矢量图标的颜色显示，为 GDI+的16进制列表，用豆号分割，如："FF000000,FFFF0000" ,不设置为图标原始颜色。通常用于统一显示主题颜色，设置后需要加个刷新代码才立即显示新效果。
         Dim VicoColorSel As String Ptr = GetProp(hWndForm, "VicoColorSel") '用于矢量图标选择状态下的颜色显示，为 GDI+的16进制列表，用豆号分割，如："FF000000,FFFF0000" ,不设置为图标原始颜色。通常用于统一显示主题颜色，设置后需要加个刷新代码才立即显示新效果。
         
         
         Dim ww        As Long = DpiUnScaleI(gg.m_Width) + 1, hh As Long = DpiUnScaleI(gg.m_Height) + 1
         Dim aj        As Long = sSpace, bj As Long = IIf(sBunStyle = 0, ww - sSpace, hh - sSpace) '先后开始位置
         Dim pvv()     As String
         Dim IsEnabled As Long = IsWindowEnabled(hWndForm) '控件被禁用或启用
         vbSplit(fp->nFont, ",", pvv())
         If UBound(pvv) <> 5   Then ReDim Preserve pvv(5)
         If ValInt(pvv(1)) = 0 Then pvv(1) = "9"
         If Len(pvv(0)) = 0    Then pvv(0) = "SimSun" '宋体
         gg.Font(pvv(0), ValInt(pvv(1)), ValInt(pvv(2)), ValInt(pvv(3)), ValInt(pvv(4)), ValInt(pvv(5)))
         Dim As Long x, y, w, h, tColorBack, tColorFore, tColorSel, tColorSelTxt, tColorMove, tBunSizeW, tBunSizeH, tBunForm, tBunCircular
         Dim As Long pBunSizeW, pBunSizeH '按钮默认宽高
         Dim As Long tx = 2, ty = 2, tw, th '当前按钮的位置和宽高
         If sBunStyle = 0 Then '水平
            pBunSizeW = sBunSizeW
            pBunSizeH = sBunSizeH
         Else
            pBunSizeW = sBunSizeW
            pBunSizeH = sBunSizeH
            If pBunSizeW = -1 Then pBunSizeW = ww - 6
         End If
         'If pBunSizeH = -1 Then pBunSizeH = IcoSize + 2
         'gg.GpBrush 0
         'gg.GpPen 5
         'gg.GpDrawArc -2,hh-8,20,20,90,90
         
         gg.SetColor ccFore
         Dim sww As Long   = ww '剩余宽度，用于水平模式，显示剩余空间，空间太少就不显示处理
         Dim wnc As String = IIf(GetRValue(ccBack) > 100 Or GetGValue(ccBack) > 100, "32000000,63000000", "32FFFFFF,64FFFFFF") '当无效时，图标显示的色彩
         
         While aButton
            tBunSizeW = IIf(aButton->tBunSizeW = -1, pBunSizeW, aButton->tBunSizeW)
            tBunSizeH = IIf(aButton->tBunSizeH = -1, pBunSizeH, aButton->tBunSizeH)
            If tBunSizeW > ww Then tBunSizeW = ww
            If tBunSizeH > hh Then tBunSizeH = hh
            Dim twh As tagSIZE '文字宽高
            If (aButton->zt Mod 10) = 3 Then '分割线
               If sBunStyle = 0 Then '水平
                  tBunSizeW = sSpace
                  If tBunSizeH = -1 Then tBunSizeH = hh - 4
               Else
                  If tBunSizeW = -1 Then tBunSizeW = ww - 4
                  tBunSizeH = sSpace
               End If
            Else
               If LenW(aButton->sText) Then
                  GetTextExtentPoint32W gg.m_Dc, aButton->sText.WStr, LenW(aButton->sText), @twh
                  twh.cx = DpiUnScaleI(twh.cx)
                  twh.CY = DpiUnScaleI(twh.CY)
               End If
               'IcoPos As Long '图标和文字的位置关系 0 - 左图右字,1 - 上图下字,2 - 左图右字下
               If aButton->IcoHandle <> 0 Or aButton->vIco <> "" Then '有图标 字体图标
                  If IcoPos = 1 Then
                     tw = IIf(twh.cx > IcoSize, twh.cx, IcoSize)
                     th = IcoSize + 2 + twh.CY
                  Else
                     tw = IcoSize + 3 + twh.Cx
                     th = IIf(twh.CY > IcoSize, twh.CY, IcoSize)
                  End If
               Else
                  tw = twh.cx '当前内容宽度
                  th = twh.CY '当前内容高度
               End If
               If tBunSizeW = -1 Then tBunSizeW = tw + 8
               If tBunSizeH = -1 Then tBunSizeH = th + 8
               If sBunStyle = 0  Then '水平
                  If tBunSizeH + 4 > hh Then tBunSizeH = hh -4
               Else
                  If tBunSizeW + 4 > ww Then tBunSizeW = ww -4
               End If
            End If
            aButton->bx = 0
            aButton->by = 0
            aButton->bw = 0
            aButton->bh = 0
            
            
            If aButton->zt < 30 And sww > tBunSizeW Then
               If (aButton->zt Mod 10) = 3 Then '画分割线
                  gg.gpPen 1, ColorGdiToGDIplue(ccFore, IIf(IsEnabled, 120, 20))
                  If aButton->dq = 0 Then '左或上
                     If sBunStyle = 0 Then '水平
                        x   = aj
                        sww -= sSpace + 1
                     Else
                        y = aj + 1
                     End If
                     aj += sSpace + 1
                  Else
                     If sBunStyle = 0 Then '水平
                        x   = bj      - 1
                        sww -= sSpace + 1
                     Else
                        y = bj
                     End If
                     bj -= sSpace + 1
                  End If
                  If sBunStyle = 0 Then '水平
                     y = 3
                     w = x
                     h = y + tBunSizeH -6
                  Else
                     x = 3
                     w = x + tBunSizeW -6
                     h = y
                  End If
                  gg.gpDrawLine x, y, w, h
                  aButton->bx = x
                  aButton->by = y
                  aButton->bw = 0
                  aButton->bh = 0
                  
               Else
                  '设置按钮的位置---------------------------
                  
                  If sBunStyle = 0 Then '水平
                     w = tBunSizeW
                     If w > sww - sSpace * 2 Then w = sww - sSpace * 2
                     If aButton->dq = 0 Then
                        aButton->bx = aj
                        aj          += w
                     Else
                        bj          -= w
                        aButton->bx = bj
                     End If
                     sww -= w + sSpace
                     'aButton->bx = x
                     aButton->by = 2
                     aButton->bw = w
                     aButton->bh = tBunSizeH
                     
                  Else '垂直
                     If aButton->dq = 0 Then
                        aButton->by = aj
                        aj          += tBunSizeH
                     Else
                        bj          -= tBunSizeH
                        aButton->by = bj
                     End If
                     aButton->bx = 2
                     'aButton->by = 2
                     aButton->bw = tBunSizeW
                     aButton->bh = tBunSizeH
                  End If
                  '设置按钮的颜色，样式等-------------------------------
                  tBunForm     = IIf(aButton->tBunForm = -1, sBunForm, aButton->tBunForm)
                  tBunCircular = IIf(aButton->tBunCircular = -1, sBunCircular, aButton->tBunCircular)
                  tColorFore   = IIf(aButton->tColorFore = -1, ccFore, aButton->tColorFore)
                  
                  If aButton->zt > 19 Or IsEnabled = 0 Then '无效状态
                     gg.SetColor sColorMove
                  ElseIf (aButton->zt Mod 10) = 2 Then '文本状态
                     If aButton->tColorBack <> -1 Then
                        If tBunCircular > 0 Then
                           gg.GpPen 0, 0
                           gg.GpBrush ColorGdiToGDIplue(aButton->tColorBack)
                           gg.GpDrawCircleFrame aButton->bx, aButton->by, aButton->bw -1, aButton->bh, tBunCircular, tBunCircular
                        Else
                           gg.Pen 0, 0
                           gg.Brush aButton->tColorBack
                           gg.DrawFrame aButton->bx, aButton->by, aButton->bw, aButton->bh
                        End If
                     End If
                     If aButton->tColorFore <> -1 Then gg.SetColor tColorFore
                  ElseIf ButtonMouse -1 = i Then '鼠标在上面
                     tColorSel    = IIf(aButton->tColorSel = -1, sColorSel, aButton->tColorSel)
                     tColorSelTxt = IIf(aButton->tColorSelTxt = -1, sColorSelTxt, aButton->tColorSelTxt)
                     tColorMove   = IIf(aButton->tColorMove = -1, sColorMove, aButton->tColorMove)
                     If tBunCircular > 0 Then
                        If tBunForm = 1 Then gg.GpPen(1, ColorGdiToGDIplue(tColorFore)) Else gg.GpPen(0, 0)
                        If ButtonPress Then
                           gg.GpBrush ColorGdiToGDIplue(tColorSel)
                           gg.SetColor tColorSelTxt
                        Else
                           gg.GpBrush ColorGdiToGDIplue(tColorMove)
                           If tColorFore <> ccFore Then gg.SetColor tColorFore
                        End If
                        'Print i ,aButton->bx ,aButton->by ,aButton->bw ,aButton->bh
                        gg.GpDrawCircleFrame aButton->bx, aButton->by, aButton->bw -1, aButton->bh, tBunCircular, tBunCircular
                     Else
                        If tBunForm = 1 Then gg.Pen(1, tColorFore) Else gg.Pen(0, 0)
                        If ButtonPress Then
                           gg.Brush tColorSel
                           gg.SetColor tColorSelTxt
                        Else
                           gg.Brush tColorMove
                           If tColorFore <> ccFore Then gg.SetColor tColorFore
                        End If
                        gg.DrawFrame aButton->bx, aButton->by, aButton->bw, aButton->bh
                     End If
                     If aButton->zt > 9 And ButtonPress = 0 Then '鼠标在选择状态上面
                        tColorSel    = IIf(aButton->tColorSel = -1, sColorSel, aButton->tColorSel)
                        tColorSelTxt = IIf(aButton->tColorSelTxt = -1, sColorSelTxt, aButton->tColorSelTxt)
                        gg.GpPen 0, 0
                        If tBunForm = 2 Then
                           Dim tbc As Single = tBunCircular
                           If tbc > aButton->bh * 0.15 / 2 Then tbc = aButton->bh * 0.15 / 2
                           gg.GpBrush ColorGdiToGDIplue(tColorSel)
                           gg.GpDrawCircleFrame aButton->bx, aButton->by + aButton->bh * 0.9, aButton->bw -1, aButton->bh * 0.15, tbc, tbc
                        Else
                           '颜色混合算法：Aa层在Bb层之上。tm是Aa色层的不透明度。
                           Dim aa As UByte Ptr = Cast(Any Ptr, @tColorSel)
                           Dim bb As UByte Ptr = Cast(Any Ptr, @tColorSelTxt)
                           Dim tm As Single    = 0.8 '不透明度
                           Dim rr As Long
                           Dim cc As UByte Ptr = Cast(Any Ptr, @rr)
                           Dim ee As Long      = aa[0] *tm + (1 - tm) *bb[0]
                           If ee > 255 Then ee = 255
                           cc[2] = ee 'GDI 和 GDI+ 颜色值需要 2 和 0 交换
                           ee    = aa[1] *tm + (1 - tm) *bb[1] : If ee > 255 Then ee = 255
                           cc[1] = ee
                           ee    = aa[2] *tm + (1 - tm) *bb[2] : If ee > 255 Then ee = 255
                           cc[0] = ee
                           cc[3] = 255 'GDI+ 颜色值的不透明值
                           gg.GpBrush(rr)
                           gg.SetColor tColorSelTxt
                           gg.GpDrawCircleFrame aButton->bx, aButton->by, aButton->bw -1, aButton->bh, tBunCircular, tBunCircular
                        End If
                        
                     End If
                  ElseIf aButton->zt > 9 Then '选择状态
                     tColorSel    = IIf(aButton->tColorSel = -1, sColorSel, aButton->tColorSel)
                     tColorSelTxt = IIf(aButton->tColorSelTxt = -1, sColorSelTxt, aButton->tColorSelTxt)
                     If tBunForm = 2 Then
                        Dim tbc As Single = tBunCircular
                        If tbc > aButton->bh * 0.15 / 2 Then tbc = aButton->bh * 0.15 / 2
                        gg.GpPen 0, 0
                        gg.GpBrush ColorGdiToGDIplue(tColorSel)
                        gg.GpDrawCircleFrame aButton->bx, aButton->by + aButton->bh * 0.9, aButton->bw -1, aButton->bh * 0.15, tbc, tbc
                     ElseIf tBunCircular > 0 Then
                        If tBunForm = 1 Then gg.GpPen(1, ColorGdiToGDIplue(tColorFore)) Else gg.GpPen(0, 0)
                        gg.GpBrush ColorGdiToGDIplue(tColorSel)
                        gg.SetColor tColorSelTxt
                        gg.GpDrawCircleFrame aButton->bx, aButton->by, aButton->bw -1, aButton->bh, tBunCircular, tBunCircular
                     Else
                        If tBunForm = 1 Then gg.Pen(1, tColorFore) Else gg.Pen(0, 0)
                        gg.Brush IIf(aButton->tColorSel = -1, sColorSel, aButton->tColorSel)
                        gg.DrawFrame aButton->bx, aButton->by, aButton->bw, aButton->bh
                        gg.SetColor IIf(aButton->tColorSelTxt = -1, sColorSelTxt, aButton->tColorSelTxt)
                     End If
                  Else
                     If aButton->tColorBack <> -1 Or tBunForm = 1 Then
                        If tBunCircular > 0 Then
                           If tBunForm = 1 Then
                              gg.GpPen(1, ColorGdiToGDIplue(tColorFore))
                              gg.GpBrush 0
                           Else gg.GpPen(0, 0)
                              gg.GpPen(0, 0)
                              gg.GpBrush ColorGdiToGDIplue(aButton->tColorBack)
                           End If
                           gg.GpDrawCircleFrame aButton->bx, aButton->by, aButton->bw -1, aButton->bh, tBunCircular, tBunCircular
                        Else
                           If tBunForm = 1 Then
                              gg.Pen(1, tColorFore)
                              gg.Brush -1
                           Else
                              gg.Pen(0, 0)
                              gg.Brush aButton->tColorBack
                           End If
                           gg.DrawFrame aButton->bx, aButton->by, aButton->bw, aButton->bh
                        End If
                     End If
                     If tColorFore <> ccFore Then gg.SetColor tColorFore
                  End If
                  h = IIf(ButtonMouse -1 = i AndAlso ButtonPress <> 0, 1, 0)
                  
                  If aButton->IcoHandle <> 0 Or aButton->vIco <> "" Then '有图标
                     If IcoPos = 0 Then '图标和文字的位置关系 0 - 左图右字,1 - 上图下字,2 - 左图右字下
                        x = (aButton->bw - tw)      / 2 + aButton->bx
                        y = (aButton->bh - IcoSize) / 2 + aButton->by
                     ElseIf IcoPos = 1 Then
                        x = (aButton->bw - IcoSize) / 2 + aButton->bx
                        y = (aButton->bh - th)      / 2 + aButton->by
                     Else
                        x = (aButton->bw - tw)      / 2 + aButton->bx + tw - IcoSize
                        y = (aButton->bh - IcoSize) / 2 + aButton->by
                     End If
                     If aButton->IcoHandle <> 0 Then
                        DrawIconEx gg.m_Dc, DpiScaleI(x), DpiScaleI(y), aButton->IcoHandle, DpiScaleI(IcoSize), DpiScaleI(IcoSize), NULL, NULL, DI_NORMAL
                        If aButton->zt > 19 Or IsEnabled = 0 Then '无效状态
                           Dim rr  As Long      = ColorGdiToGDIplue(ccBack)
                           Dim rra As UByte Ptr = Cast(Any Ptr, @rr)
                           rra[3] = 220
                           gg.GpBrush(rr)
                           gg.GpPen 0, 0
                           gg.GpDrawFrame x -1, y -1, IcoSize + 2, IcoSize + 2
                        End If
                     Else
                        Dim cc As String = IIf(aButton->zt > 19 Or IsEnabled = 0, wnc, IIf(aButton->zt > 9 Or h <> 0, _
                           IIf( *VicoColorSel = "", hex(ColorGdiToGDIplue(tColorSelTxt)), *VicoColorSel), _
                           IIf( *VicoColor = "", hex(ColorGdiToGDIplue(tColorFore)), *VicoColor)))
                        gg.GpDrawVectorIcon(x, y, IcoSize, IcoSize, aButton->vIco, cc)
                     End If
                  End If
                  If LenW(aButton->sText) Then
                     Dim iw As Long, nw As Long = twh.cx + 1
                     If nw > aButton->bw -3 Then nw = aButton->bw -3
                     If IcoPos = 0          Then '图标和文字的位置关系 0 - 左图右字,1 - 上图下字,2 - 左图右字下
                        iw = IIf(aButton->IcoHandle <> 0 Or aButton->vIco <> "", IcoSize + 3, 0)
                        x  = (aButton->bw - tw)     / 2 + aButton->bx + iw
                        y  = (aButton->bh - twh.CY) / 2 + aButton->by
                        If nw + iw > aButton->bw Then nw = aButton->bw - iw
                     ElseIf IcoPos = 1 Then
                        iw = IIf(aButton->IcoHandle <> 0 Or aButton->vIco <> "", IcoSize + 2, 0)
                        x  = (aButton->bw - nw) / 2 + aButton->bx
                        y  = (aButton->bh - th) / 2 + aButton->by + iw
                     Else
                        x = (aButton->bw - tw)     / 2 + aButton->bx
                        y = (aButton->bh - twh.CY) / 2 + aButton->by
                        If nw + iw > aButton->bw Then nw = aButton->bw - iw
                     End If
                     
                     gg.DrawTextS x, y, nw, twh.CY, aButton->sText, DT_NOPREFIX Or DT_WORD_ELLIPSIS
                  End If
                  If aButton->zt > 19 Or IsEnabled = 0 Then '无效状态
                     gg.SetColor ccFore
                  ElseIf (aButton->zt Mod 10) = 2 Then '文本状态
                     If aButton->tColorFore <> -1 Then gg.SetColor ccFore
                  ElseIf ButtonMouse -1 = i Then '鼠标在上面
                     gg.SetColor ccFore
                  ElseIf aButton->zt > 9 Then '选择状态
                     gg.SetColor ccFore
                  Else
                     If tColorFore <> ccFore Then gg.SetColor ccFore
                  End If
                  If aButton->tCornerMark <> -1 Then '有角标
                     gg.gpPen 0, 0
                     gg.GpBrush ColorGdiToGDIplue(aButton->tCornerMark, 200)
                     Dim jb As Long = IIf(aButton->bw > aButton->bh, aButton->bh * 0.3, aButton->bw * 0.3)
                     gg.GpDrawEllipse aButton->bx + aButton->bw - jb, aButton->by, jb, jb
                  End If
                  If aButton->dq = 0 Then aj += sSpace Else bj -= sSpace
               End If
            Else
               If sBunStyle = 0 Then aButton->bw = 0 Else aButton->bh = 0
            End If
            nButton = aButton->yNext
            aButton = nButton
            i       += 1
         Wend
         Function = True ' 告诉系统，我们自绘了（yGDI必须WM_PAINT初始化，若API必须用BeginPaint初始化），不需要系统绘画。
      Case WM_ERASEBKGND
         Return True '防止擦除背景
         'Case WM_NOTIFY
         '为了工具提示时，鼠标指针挡住了提示文字，因此需要我们自己调整显示位置。
         'Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(hWndForm)
         'If fp = 0 Then Return 0
         'If fp->ToolTipBalloon = 0 Then
         '   Dim nn As NMHDR Ptr = Cast(Any Ptr ,nlParam)
         '   Select Case nn->code
         '      Case TTN_SHOW
         '         Dim A As Point
         '         GetCursorPos @a
         '         SetWindowPos(nn->hwndFrom ,NULL ,A.x+ DpiScaleI(5) ,A.y + DpiScaleI(10) ,0 ,0 ,SWP_NOSIZE Or SWP_NOZORDER Or SWP_NOACTIVATE)
         '         Return True
         '   End Select
         'End If
   End Select
End Function

VFB_RegisterClass("YFbunGroup", App.HINSTANCE, @YFbunGroup_ChuLiMsg)

