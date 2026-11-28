

'控件类
Type YFproTabData 'TAB数据
   vWnd     As .hWnd   '被控制的窗口
   vName    As StringW   '显示的名称
   vTip     As StringW   '要提示的文本
   vIco     As String    '矢量图标字符串
   State    As Long    '0=平常 1=不显示关闭 2=不显示关闭和不交换位置
   UserData As Integer '用户存放的自定义数据
   '{代码不提示}
   '控件内部处理用，用户不可以使用
   X As Single 'Tab 显示的开始位置 少于0 表示不显示，因为当项目太多不够显示时，有的就不显示了
   W As Single 'Tab 显示的宽度，由显示时计算设置
End Type
 W9RegisterClass("YFproTab")
Type Class_YFproTab Extends Class_Control
   Private : '私有区
   'Index    As Long = -1 '当前选择的TAB  需要使用私有化，避免窗口多开发生的问题
   TabAdd    As YFproTabData '新增TAB按钮
   TabDown   As YFproTabData 'Tab下拉列表按钮
   TabMouse  As Long         '鼠标在那个按钮上，0表示不在按钮上，1开始在按钮上。
   TabPress  As Long         '鼠标是不是按下
   TabClose  As Long         '鼠标是不是在关闭上
   ToolWnd   As .hWnd        '工具提示窗口句柄
   dragX     As Long         '拖动TAB时的鼠标位置
   dragY     As Long         '拖动TAB时的鼠标位置
   dragNewX  As Long         '拖动TAB时的鼠标位置
   dragNewY  As Long         '拖动TAB时的鼠标位置
   mSelStyle As Long
   mbi As Single 
   Declare Function Tab_GetAn(xPos As Long ,yPos As Long) As Long '根据鼠标位置，返回按钮，0表示不在按钮上，1开始在按钮上。
   Declare Sub DepictSelection(gg As yGDI ,x As Long ,y As Long ,w As Long ,h As Long ,cc As Long) '描绘选择
   Declare Sub TabPainting(vhWnd As .hWnd) ' 绘画（控件自用）
   Public : '公共区
   cBack       As Long = &HDA8A22 '背景色
   cWord       As Long = &HE0E0E0 '字色
   cMove       As Long = &H9C6319 '鼠标移动后背景色
   cSelBack    As Long = &H3B3B3B '选择背景色
   cSelWord    As Long = &HE0E0E0 '选择色
   mLeft       As Long '被控制的窗口，被切换到前台时，总是设置这些位置，相对于父窗口位置 hWndForm
   mTop        As Long '
   mWidth      As Long '
   mHeight     As Long '
   mTabH       As Long = 28 '标签区高度
   vAddButton  As Long = -1 '是否显示新增按钮
   vDownButton As Long = -1 '是否显示下拉按钮
   vLeftIndent As Long '左缩进,第一个标签的左边空白多少个像素。自动感知DPI缩放，数值为100%DPI。
   'TabData(Any) As YFproTabData 'TAB数据,不可以多线程读写，可能会发生崩溃的。多开窗口后发送共用数据现象，需要私有化（麻烦的操作，没办法）
   VicoColor As String '用于矢量图标的颜色显示，为 GDI+的16进制列表，用豆号分割，如："FF000000,FFFF0000" ,不设置为图标原始颜色。通常用于统一显示主题颜色，设置后需要加个刷新代码才立即显示新效果。
   VicoColorSel As String '用于矢量图标选择状态下的颜色显示，为 GDI+的16进制列表，用豆号分割，如："FF000000,FFFF0000" ,不设置为图标原始颜色。通常用于统一显示主题颜色，设置后需要加个刷新代码才立即显示新效果。
   Declare Sub SetColour(nBack As Long = -1 ,nWord As Long = -1 ,nMove As Long = -1 ,nSelBack As Long = -1 ,nSelWord As Long = -1) '设置颜色，设置-1为不修改
   Declare Sub SetPosAndSize(nLeft As Long ,nTop As Long ,nWidth As Long ,nHeight As Long) '设置被控制的窗口，被切换到前台时位置和大小
   Declare Function AddTab(vWnd As .hWnd ,vName As Wstring ,vTip As Wstring ="",vIco As String ="" ,State As Long = 0 ,UserData As Long = 0) As Long ' 添加一个新窗口，返回该TAB的索引，失败返回-1(参数：被管理的窗口,名称,提示,字体图标,状态){5.0 平常.1 不显示关闭.2 不显示关闭和不交换位置}
   Declare Property Selected() As Long '返回或设置 当前选择的TAB
   Declare Property Selected(vIndex As Long)
   Declare Property TabDatas(vIndex As Long) As YFproTabData '返回或设置 TAB的数据
   Declare Property TabDatas(vIndex As Long ,vv As YFproTabData) '
   Declare Property TabWnd(vIndex As Long) As .hWnd '返回或设置 被控制的窗口句柄
   Declare Property TabWnd(vIndex As Long ,vv As .hWnd) '
   Declare Property TabName(vIndex As Long) As StringW '返回或设置 显示的名称
   Declare Property TabName(vIndex As Long ,vv As Wstring) '
   Declare Property TabTip(vIndex As Long) As StringW '返回或设置 工具提示
   Declare Property TabTip(vIndex As Long ,vv As Wstring) '
   Declare Property TabIco(vIndex As Long) As String  '返回或设置 图标，矢量图标字符串
   Declare Property TabIco(vIndex As Long ,vv As String) '
   Declare Property TabState(vIndex As Long) As Long '返回或设置 状态 0=平常 1=不显示关闭 2=不显示关闭和不交换位置
   Declare Property TabState(vIndex As Long ,vv As Long) '
   Declare Property TabUserData(vIndex As Long) As Integer '返回或设置 返回用户存放的自定义数据
   Declare Property TabUserData(vIndex As Long ,vv As Integer) '
   
   Declare Function remove(vIndex As Long) As Long '删除一个TAB，只移除关联窗口句柄，不负责窗口句柄销毁(会产生关闭事件，在事件中自己写代码销毁窗口) ，成功返回非0，失败返回0
   Declare Function RemoveAll()            As Long '删除所有选项卡,如果成功返回删除个数，否则返回0。只移除关联窗口句柄，不负责窗口句柄销毁(会产生关闭事件，在事件中自己写代码销毁窗口)  ，成功返回非0，失败返回0
   Declare Property SelStyle()             As Long '设置或获取选择样式 {=.0 - 反圆角.1 - 反圆角2.2 - 上圆角.3 - 下标线.4 - 上标线}
   Declare Property SelStyle(bValue As Long) '给属性赋值
   Declare Function GetCount()      As Long '返回选项卡标签数量
   Declare Function GetMouseIndex() As Long '返回当前鼠标在那个标签上，没在返回 -1
   
Declare Sub PopupTabMenu()  ' 当有标签时，会弹出标签的菜单来选择标签



   '{代码不提示}
   Declare Function MsgProcedure(vhWnd As .hWnd ,wMsg As UInteger ,nwParam As wParam ,nlParam As lParam) As LResult '消息处理（控件自用）
   Declare Sub UnLoadControl() ' 当窗口被销毁时，最后需要清理的工作，由控件内部调用。
End Type
Sub Class_YFproTab.UnLoadControl() ' 当窗口被销毁时，最后需要清理的工作，由控件内部调用。
   Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(hWndControl)
   If fp Then
      Dim Button As YFproTabData Ptr = Cast(Any Ptr ,fp->CtlData(0)) '当前
      If Button Then Delete[] Button
      fp->CtlData(0) = 0  'TAB数据组指针
      fp->CtlData(1) = 0  'TAB数据组有多少个数据
      fp->CtlData(2) = -1 '当前选择的TAB
   End If   
   
End Sub

Function Class_YFproTab.MsgProcedure(vhWnd As .hWnd, wMsg As UInteger, nwParam As wParam, nlParam As lParam) As LResult
   Dim fp As FormControlsPro_TYPE Ptr
   Select Case wMsg
      Case WM_TIMER
         Select Case nwParam
            Case 1801 '延迟处理
               KillTimer(vhWnd, 1801)
               This.Refresh 
         End Select
      Case WM_PAINT
         This.TabPainting(vhWnd)
         Return True
      Case WM_USER + 200 '删除操作
         Dim vIndex As Long = nlParam
         fp = vfb_Get_Control_Ptr(vhWnd)
         If fp = 0 Then Return 0
         If vIndex > -1 AndAlso vIndex < fp->CtlData(1) Then ' If vIndex > -1 AndAlso vIndex <= UBound(TabData) Then
            If nwParam = 0 Then '有的不需要发送删除事件
               If SendMessage(vhWnd, WM_USER + 100, 0, vIndex) <> 0 Then Return 0 '发送删除事件
            End If
            Dim u       As Long = fp->CtlData(1) -1, i As Long ' UBound(TabData)
            Dim TabData As YFproTabData Ptr = Cast(Any Ptr, fp->CtlData(0))
            If vIndex < u Then
               For i = vIndex To u -1
                  TabData[i] = TabData[i + 1]
               Next
            End If
            If u = 0 Then
               'Erase TabData
               Delete[] TabData
               fp->CtlData(0) = 0
               fp->CtlData(1) = 0
            Else
               'u -= 1
               'ReDim Preserve TabData(u)
               fp->CtlData(1) = u
            End If
            'If nwParam = 0 Then vIndex = Index Else vIndex = 0
            'If vIndex > UBound(TabData) Then vIndex = UBound(TabData)
            If vIndex > fp->CtlData(1) -1 Then vIndex = fp->CtlData(1) -1
            Dim ss As Long = fp->CtlData(2)
            If ss > -1 AndAlso ss <= u Then
               If IsWindow(TabData[ss].vWnd) Then ShowWindow(TabData[ss].vWnd, SW_HIDE)
            End If
            fp->CtlData(2) = vIndex
            If IsWindow(TabData[vIndex].vWnd) <> 0 AndAlso mWidth > 0 AndAlso mHeight > 0 Then
               SetWindowPos(TabData[vIndex].vWnd, HWND_TOP, mLeft, mTop, mWidth, mHeight, SWP_NOACTIVATE Or SWP_SHOWWINDOW)
            End If
            
            SetTimer(vhWnd, 1801, 200, NULL) '延迟刷新
            Return -1
         Else
            Return 0
         End If
      Case WM_USER + 201 '删除所有
         Dim jj As Long
         fp = vfb_Get_Control_Ptr(vhWnd)
         If fp = 0 Then Return 0
         If fp->CtlData(1) > 0 Then ' If UBound(TabData) > -1 Then
            Dim u          As Long = fp->CtlData(1) -1, i As Long, ti As Long ' UBound(TabData)
            Dim TabData    As YFproTabData Ptr = Cast(Any Ptr, fp->CtlData(0))
            Dim sTabData() As YFproTabData
            ReDim sTabData(u)
            For i = 0 To u
               If SendMessage(vhWnd, WM_USER + 100, 0, i) <> 0 Then '发送删除事件
                  sTabData(ti) = TabData[i] '可能遇到不允许删除的项目
                  ti           += 1
               Else
                  jj += 1
               End If
            Next
            If ti Then '遇到不允许删除的项目
               Delete[] TabData
               TabData        = New YFproTabData[ti]
               fp->CtlData(0) = Cast(Integer, TabData)
               fp->CtlData(1) = ti
               ti -= 1
               'ReDim TabData(ti)
               For i = 0 To ti
                  TabData[i] = sTabData(i)
               Next
               This.Selected = 0
            Else
               'Erase TabData
               Delete[] TabData
               fp->CtlData(0) = 0
               fp->CtlData(1) = 0
            End If
         End If
         This.Selected = -1
         SetTimer(vhWnd, 1801, 200, NULL) '延迟刷新
         Return jj
      Case WM_USER + 202 '新增
         fp = vfb_Get_Control_Ptr(vhWnd)
         If fp = 0 Then Return -1
         'Print "新增", vhWnd,fp
         Dim n As YFproTabData Ptr = Cast(Any Ptr, nlParam)
         If n = 0 Then Return -1
         Dim TabData  As YFproTabData Ptr = Cast(Any Ptr, fp->CtlData(0))
         Dim u        As Long = fp->CtlData(1) -1, i As Long '  UBound(TabData)
         Dim sTabData As YFproTabData Ptr = New YFproTabData[u + 2]
         fp->CtlData(1) += 1
         If u > -1 Then
            For i = 0 To u
               If IsWindow(TabData[i].vWnd) Then ShowWindow(TabData[i].vWnd, SW_HIDE)
               sTabData[i] = TabData[i]
            Next
         End If
         i = u + 1
         'ReDim Preserve TabData(i)
         sTabData[i]    = *n
         fp->CtlData(0) = Cast(Integer, sTabData)
         Delete[] TabData
         If IsWindow(n->vWnd) <> 0 AndAlso mWidth > 0 AndAlso mHeight > 0 Then
            SetWindowPos(n->vWnd, HWND_TOP, mLeft, mTop, mWidth, mHeight, SWP_NOACTIVATE Or SWP_SHOWWINDOW)
         End If
         fp->CtlData(2) = i
         SetTimer(vhWnd, 1801, 200, NULL)
         Return i
      Case WM_USER + 203 '获取TAB数据
         fp = vfb_Get_Control_Ptr(vhWnd)
         If fp = 0 Then Return -1
         Dim TabData As YFproTabData Ptr = Cast(Any Ptr, fp->CtlData(0))
         Dim u       As Long = fp->CtlData(1)
         If u = 0 Or nwParam < 0 Or nwParam >= u Then Return -1
         If nlParam = 0 Then Return -1
          *CPtr(YFproTabData Ptr, nlParam) = TabData[nwParam]
      Case WM_USER + 204 '设置TAB数据
         fp = vfb_Get_Control_Ptr(vhWnd)
         If fp = 0 Then Return -1
         Dim TabData As YFproTabData Ptr = Cast(Any Ptr, fp->CtlData(0))
         Dim u       As Long = fp->CtlData(1)
         If u = 0 Or nwParam < 0 Or nwParam >= u Then Return -1
         If nlParam = 0 Then Return -1
         TabData[nwParam] = *CPtr(YFproTabData Ptr, nlParam)
      Case WM_USER + 205 '获取TAB数据,窗口句柄
         fp = vfb_Get_Control_Ptr(vhWnd)
         If fp = 0 Then Return 0
         Dim TabData As YFproTabData Ptr = Cast(Any Ptr, fp->CtlData(0))
         Dim u       As Long = fp->CtlData(1)
         If u = 0 Or nwParam < 0 Or nwParam >= u Then Return 0
         Return Cast(LResult, TabData[nwParam].vWnd)
      Case WM_USER + 206 '设置TAB数据,窗口句柄
         fp = vfb_Get_Control_Ptr(vhWnd)
         If fp = 0 Then Return 0
         Dim TabData As YFproTabData Ptr = Cast(Any Ptr, fp->CtlData(0))
         Dim u       As Long = fp->CtlData(1)
         If u = 0 Or nwParam < 0 Or nwParam >= u Then Return 0
         TabData[nwParam].vWnd = Cast(.hWnd, nlParam)
         Return -1
      Case WM_USER + 207 '获取TAB数据,显示文本
         fp = vfb_Get_Control_Ptr(vhWnd)
         If fp = 0 Then Return 0
         Dim TabData As YFproTabData Ptr = Cast(Any Ptr, fp->CtlData(0))
         Dim i       As Long
         Dim u       As Long = fp->CtlData(1)
         If u = 0 Or nwParam < 0 Or nwParam >= u Then Return 0
         If nlParam = 0 Then Return 0
         i = LenW(TabData[nwParam].vName)
         If i > 127 Then i = 127
         memcpy Cast(Any Ptr, nlParam), TabData[nwParam].vName.WstrPtr, i * 2
         Return -1
      Case WM_USER + 208 '设置TAB数据,显示文本
         fp = vfb_Get_Control_Ptr(vhWnd)
         If fp = 0 Then Return -1
         Dim TabData As YFproTabData Ptr = Cast(Any Ptr, fp->CtlData(0))
         Dim u       As Long = fp->CtlData(1)
         If u = 0 Or nwParam < 0 Or nwParam >= u Then Return -1
         If nlParam = 0 Then Return -1
         TabData[nwParam].vName = *CPtr(Wstring Ptr, nlParam)
         SetTimer(vhWnd, 1801, 200, NULL) '延迟刷新
      Case WM_USER + 209 '获取TAB数据,提示文本
         fp = vfb_Get_Control_Ptr(vhWnd)
         If fp = 0 Then Return 0
         Dim TabData As YFproTabData Ptr = Cast(Any Ptr, fp->CtlData(0))
         Dim i       As Long
         Dim u       As Long = fp->CtlData(1)
         If u = 0 Or nwParam < 0 Or nwParam >= u Then Return 0
         If nlParam = 0 Then Return 0
         i = LenW(TabData[nwParam].vTip)
         If i > 300 Then i = 300
         memcpy Cast(Any Ptr, nlParam), TabData[nwParam].vTip.WstrPtr, i * 2
         Return 1
      Case WM_USER + 210 '设置TAB数据,提示文本
         fp = vfb_Get_Control_Ptr(vhWnd)
         If fp = 0 Then Return -1
         Dim TabData As YFproTabData Ptr = Cast(Any Ptr, fp->CtlData(0))
         Dim u       As Long = fp->CtlData(1)
         If u = 0 Or nwParam < 0 Or nwParam >= u Then Return -1
         If nlParam = 0 Then Return -1
         TabData[nwParam].vTip = *CPtr(Wstring Ptr, nlParam)
      Case WM_USER + 211 '获取TAB数据,图标
         fp = vfb_Get_Control_Ptr(vhWnd)
         If fp = 0 Then Return 0
         Dim TabData As YFproTabData Ptr = Cast(Any Ptr, fp->CtlData(0))
         Dim u       As Long = fp->CtlData(1)
         If u = 0 Or nwParam < 0 Or nwParam >= u Then Return 0
         Dim ss As String = TabData[nwParam].vIco
         Return Cast(LResult, @ss)
      Case WM_USER + 212 '设置TAB数据,图标
         fp = vfb_Get_Control_Ptr(vhWnd)
         If fp = 0 Then Return 0
         Dim TabData As YFproTabData Ptr = Cast(Any Ptr, fp->CtlData(0))
         Dim u       As Long = fp->CtlData(1)
         If u = 0 Or nwParam < 0 Or nwParam >= u Then Return 0
         TabData[nwParam].vIco = *CPtr(String Ptr, nlParam)
         SetTimer(vhWnd, 1801, 200, NULL) '延迟刷新
         Return -1
      Case WM_USER + 213 '获取TAB数据,状态
         fp = vfb_Get_Control_Ptr(vhWnd)
         If fp = 0 Then Return 0
         Dim TabData As YFproTabData Ptr = Cast(Any Ptr, fp->CtlData(0))
         Dim u       As Long = fp->CtlData(1)
         If u = 0 Or nwParam < 0 Or nwParam >= u Then Return 0
         Return Cast(LResult, TabData[nwParam].State)
      Case WM_USER + 214 '设置TAB数据,状态
         fp = vfb_Get_Control_Ptr(vhWnd)
         If fp = 0 Then Return 0
         Dim TabData As YFproTabData Ptr = Cast(Any Ptr, fp->CtlData(0))
         Dim u       As Long = fp->CtlData(1)
         If u = 0 Or nwParam < 0 Or nwParam >= u Then Return 0
         TabData[nwParam].State = Cast(Long, nlParam)
         SetTimer(vhWnd, 1801, 200, NULL) '延迟刷新
         Return -1
      Case WM_USER + 215 '获取TAB数据,用户数据
         fp = vfb_Get_Control_Ptr(vhWnd)
         If fp = 0 Then Return 0
         Dim TabData As YFproTabData Ptr = Cast(Any Ptr, fp->CtlData(0))
         Dim u       As Long = fp->CtlData(1)
         If u = 0 Or nwParam < 0 Or nwParam >= u Then Return 0
         Return Cast(LResult, TabData[nwParam].UserData)
      Case WM_USER + 216 '设置TAB数据,用户数据
         fp = vfb_Get_Control_Ptr(vhWnd)
         If fp = 0 Then Return 0
         Dim TabData As YFproTabData Ptr = Cast(Any Ptr, fp->CtlData(0))
         Dim u       As Long = fp->CtlData(1)
         If u = 0 Or nwParam < 0 Or nwParam >= u Then Return 0
         TabData[nwParam].UserData = Cast(Integer, nlParam)
         Return -1
      Case WM_MOUSEMOVE
         Dim entTrack As tagTRACKMOUSEEVENT
         entTrack.cbSize      = SizeOf(tagTRACKMOUSEEVENT)
         entTrack.dwFlags     = TME_LEAVE
         entTrack.hwndTrack   = vhWnd
         entTrack.dwHoverTime = HOVER_DEFAULT
         TrackMouseEvent @entTrack
         fp = vfb_Get_Control_Ptr(vhWnd)
         If fp = 0 Then Return 0
         Dim As Long xPos = GET_X_LPARAM(nlParam), yPos = GET_Y_LPARAM(nlParam), MouseFlags = nwParam
         Dim mm      As Long = TabClose
         Dim aa      As Long = Tab_GetAn(xPos, yPos)
         Dim bb      As Long = MouseFlags = 1
         Dim TabData As YFproTabData Ptr = Cast(Any Ptr, fp->CtlData(0))
         Dim u       As Long = fp->CtlData(1)
         Dim index   As Long = fp->CtlData(2)
         If bb Then
            dragNewX = DpiUnScaleI(xPos)
            dragNewY = DpiUnScaleI(yPos)
            If dragX < 1 Then
               If index > -1 And index < u Then ' UBound(TabData)
                  If TabData[index].State = 0 AndAlso aa < 100000 AndAlso aa -1 < u Then
                     dragX = dragNewX - TabData[index].X
                     dragY = dragNewY
                     If dragX < 0 Or dragX > TabData[index].W Then dragX = 0
                  End If
               End If
            End If
            Dim As Long ww, hh
            FF_Control_GetSize vhWnd, ww, hh
            If dragX > 0 AndAlso (dragNewX < -10 Or dragNewX > DpiUnScaleI(ww) + 10 Or dragNewY < -10 Or dragNewY > DpiUnScaleI(hh) + 10) Then
               If SendMessage(vhWnd, WM_USER + 107, 0, index) Then '标签拖出到外面事件，返回非零将会移除这个标签，但不发生删除标签事件
                  ReleaseCapture
                  TabMouse = 0
                  TabPress = 0
                  TabClose = 0
                  dragX    = 0
                  dragY    = 0
                  SendMessage(vhWnd, WM_USER + 200, 1, index) '为了避免多线程操作控件发生崩溃，需要走消息，简单又方便解决这问题
               End If
            End If
            This.Refresh
         Else
            dragX = 0
            dragY = 0
            If aa <> TabMouse Or TabPress <> bb Or mm <> TabClose Then
               TabMouse = aa
               TabPress = bb
               This.Refresh
               aa -= 1
               If IsWindow(ToolWnd)  Then DestroyWindow ToolWnd
               If aa >= 0 And aa < u Then '  UBound(TabData)
                  if TabClose then
                     ToolWnd = FF_AddTooltip(vhWnd, "关闭这个标签", 0)
                  Else
                     If LenW(TabData[aa].vTip) Then
                        ToolWnd = FF_AddTooltip(vhWnd, TabData[aa].vTip, fp->ToolTipBalloon)
                     End If
                  End If
                  'ElseIf aa = 10000 Then
                  '   ToolWnd = FF_AddTooltip(vhWnd ,"新增" ,1)
                  'ElseIf aa = 10001 Then
                  '   ToolWnd = FF_AddTooltip(vhWnd ,"下拉列表" ,1)
               End If
            End If
         End If
      Case WM_MOUSELEAVE
         TabMouse = 0
         TabPress = 0
         TabClose = 0
         dragX    = 0
         dragY    = 0
         This.Refresh
         If IsWindow(ToolWnd) Then DestroyWindow ToolWnd
      Case WM_LBUTTONDOWN, WM_LBUTTONDBLCLK
         fp = vfb_Get_Control_Ptr(vhWnd)
         If fp = 0 Then Return 0
         Dim As Long xPos = GET_X_LPARAM(nlParam), yPos = GET_Y_LPARAM(nlParam), MouseFlags = nwParam
         Dim aa As Long = Tab_GetAn(xPos, yPos)
         Dim bb As Long = True
         dragX = 0
         dragY = 0
         ReleaseCapture
         SetCapture vhWnd
         If aa <> TabMouse Or TabPress <> bb Then
            TabMouse = aa
            TabPress = bb
            If aa < 10000 Then
               If aa > 0 And aa <= fp->CtlData(1) Then ' UBound(TabData) + 1
                  If TabClose Then
                     'If SendMessage(vhWnd ,WM_USER + 105 ,0 ,aa -1) = 0 Then '即将关闭标签事件，返回非零不允许切换
                     '   This.remove(aa -1)
                     'End If
                  Else
                     Dim As Long sIndex = fp->CtlData(2), vIndex = aa -1
                     If sIndex <> vIndex Then
                        TabMouse = 0
                        TabPress = 0
                        If SendMessage(vhWnd, WM_USER + 101, sIndex, vIndex) = 0 Then '即将切换标签事件，返回非零不允许切换
                           This.Selected = vIndex
                           SendMessage(hWndControl, WM_USER + 102, sIndex, vIndex) '切换标签后事件
                        End If
                     End If
                  End If
               End If
            EndIf
            This.Refresh
         End If
         
      Case WM_LBUTTONUP
         fp = vfb_Get_Control_Ptr(vhWnd)
         If fp = 0 Then Return 0
         ReleaseCapture
         Dim As Long xPos = GET_X_LPARAM(nlParam), yPos = GET_Y_LPARAM(nlParam), MouseFlags = nwParam
         Dim aa      As Long = Tab_GetAn(xPos, yPos), bb As Long, i As Long
         Dim TabData As YFproTabData Ptr = Cast(Any Ptr, fp->CtlData(0))
         Dim u       As Long = fp->CtlData(1) -1
         Dim index   As Long = fp->CtlData(2)
         If dragX > 0 Then
            bb = Tab_GetAn(xPos, mTabH) -1
            If bb < 0 Then bb = 0
            If bb > u Then bb = u
            'Print index ,bb
            
            If index <> bb And bb > -1 Then
               If index > -1 And index <= u Then
                  If TabData[index].State < 2 And TabData[bb].State < 2 Then
                     If SendMessage(vhWnd, WM_USER + 106, Index, bb) = 0 Then '即将交换标签位置事件，返回非零不允许切换
                        If index > bb Then
                           For i = index To bb + 1 Step -1
                              Swap TabData[i], TabData[i -1]
                           Next
                        Else
                           For i = index To bb -1
                              Swap TabData[i], TabData[i + 1]
                           Next
                        End If
                        index          = bb
                        fp->CtlData(2) = bb
                     End If
                  end if
               End If
            End If
         End If
         bb    = 0
         dragX = 0
         dragY = 0
         If aa = TabMouse And TabPress <> 0 Then
            If aa < 10000 Then
               If aa > 0 And aa <= u + 1 Then
                  If TabClose Then
                     If SendMessage(vhWnd, WM_USER + 105, 0, aa -1) = 0 Then '即将关闭标签事件，返回非零不允许切换
                        This.remove(aa -1)
                     End If
                  Else
                     'If SendMessage(vhWnd ,WM_USER + 101 ,Index ,aa -1) = 0 Then '即将切换标签事件，返回非零不允许切换
                     '   This.Selected = aa -1
                     'End If
                  End If
               End If
            ElseIf aa = 10000 Then
               SendMessage(vhWnd, WM_USER + 103, 0, 0) '点击了新增按钮事件
            ElseIf aa = 10001 Then
               This.PopupTabMenu()
               
            End If
            TabMouse = 0
            TabPress = 0
            This.Refresh
         Else
            If aa <> TabMouse Or TabPress <> bb Then
               TabMouse = aa
               TabPress = bb
               This.Refresh
            End If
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
         '         Case TTN_SHOW
         '            Dim A As Point
         '            GetCursorPos @a
         '            SetWindowPos(nn->hwndFrom ,NULL ,A.x ,A.y + GetSystemMetrics(SM_CYCURSOR) ,0 ,0 ,SWP_NOSIZE Or SWP_NOZORDER Or SWP_NOACTIVATE)
         '            Return True
         '      End Select
         '   End If
   End Select
   Function = 0
End Function

Sub Class_YFproTab.TabPainting(vhWnd As .hWnd) ' 绘画
   Dim gg As yGDI = yGDI(vhWnd, cBack, True) 'WM_PAINT事件里必须用这行初始化 yGDI
   Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(hWndControl)
   If fp = 0 Then Return
   Dim TabData As YFproTabData Ptr = Cast(Any Ptr, fp->CtlData(0))
   Dim u       As Long = fp->CtlData(1) -1
   'If u = -1 Then Return
   Dim ww     As Long = DpiUnScaleI(gg.m_Width), hh As Long = DpiUnScaleI(gg.m_Height)
   Dim i      As Long, x    As Single, y As Long, aw As Single, bw As Single, tw As Long = ww
   Dim pvv(5) As String, ff As Long, zz  As String = fp->nFont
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
   gg.Font(pvv(0), ValInt(pvv(1)), ValInt(pvv(2)), ValInt(pvv(3)), ValInt(pvv(4)), ValInt(pvv(5)))

   If mTabH < 10 Then mTabH = 10
   y = hh - mTabH
   
   x = vLeftIndent
   gg.SetColor cWord
   gg.Pen 1, cWord
   gg.Brush
   Dim index As Long = fp->CtlData(2)
   If u > -1 And index > -1 And index <= u Then
      If TabData[index].State = 0 Then tw -= 12
   End If
   Dim bi As Single = (ValInt(pvv(1)) / 9)
   mbi=bi
   Dim icozip As Long   = 20 * bi '图标尺寸  
   If vAddButton  Then tw -= 25 *bi
   If vDownButton Then tw -= 15 *bi
   
   bw = tw / (u + 1) '平均宽度，当有标签超过平均，就限制为平均宽度
   If bw < 25 Then bw = 25

   If u > -1 Then
      For i = 0 To u
         aw = gg.GetTextWidth(TabData[i].vName)
         If Len(TabData[i].vIco) Then aw += icozip
         aw += 15 * bi '这里是标签2边空边
         If TabData[i].State = 0 Then aw += 15 * bi '关闭按钮位置
         If aw > bw Then aw = bw
         'If i = index And TabData[i].State = 0 Then aw += 12 '关闭按钮位置
         TabData[i].W = aw
         TabData[i].x = x
         'If x + aw > tw +3 Then
         '   For ii As Long = i To u
         '      TabData[ii].x = -1
         '   Next
         '   Exit For
         'End If
         
         If i = index Then
            If dragX > 0 Then
               x += aw
               Continue For '拖动中，到最后画拖动画面
            End If
            gg.SetColor cSelWord
            This.DepictSelection(gg, x, y, aw, mTabH, ColorGdiToGDIplue(cSelBack))
         Else
            If i + 1 = TabMouse Then
               gg.SetColor IIf(TabPress, cSelWord, cWord)
               This.DepictSelection(gg, x, y, aw, mTabH, ColorGdiToGDIplue(IIf(TabPress, cSelBack, cMove)))
            End If
         End If
         Dim vx As Long = 7 * bi
         If Len(TabData[i].vico) Then vx = icozip + 5 * bi
         gg.DrawTextS x + vx, y, aw - (vx + IIf(i = index And TabData[i].State = 0, 10, 0)), mTabH, TabData[i].vName, DT_VCENTER Or DT_SINGLELINE Or DT_NOPREFIX Or DT_WORD_ELLIPSIS
         If Len(TabData[i].vico) Then gg.GpDrawVectorIcon(x + 3, y + (mTabH - icozip) / 2, icozip, icozip, TabData[i].vico, IIf(i = index, VicoColorSel, VicoColor))
         x += aw
         If i = index Then
            If TabData[i].State = 0 Then
               Dim As Single yunX = (x -16 * bi), yunY = (y + (mTabH / 2 -8 * bi))
               If TabClose Then
                  gg.gpPen 0, 0
                  gg.gpBrush ColorGdiToGDIplue(IIf(TabPress, cBack, cSelWord))
                  gg.gpDrawEllipse yunX, yunY, 15 * bi, 15 * bi
                  'gg.gpPen 2, ColorGdiToGDIplue(IIf(TabPress, cWord, cSelBack))
                  gg.SetColor IIf(TabPress, cWord, cSelBack)
               Else
                  'gg.gpPen 2, ColorGdiToGDIplue(cSelWord)
                  gg.SetColor cSelWord
               End If
               'gg.gpDrawLine yunX + 4, yunY + 4, yunX  + 11, yunY + 11
               'gg.gpDrawLine yunX + 4, yunY + 11, yunX + 11, yunY + 4
               gg.Font "Arial", ValInt(pvv(1)) * (14 / 9)
               gg.DrawTextS yunX, yunY, 16 * bi, 16 * bi, WChr(&HD7), DT_CENTER Or DT_VCENTER Or DT_SINGLELINE Or DT_NOPREFIX
               gg.Font(pvv(0), ValInt(pvv(1)), ValInt(pvv(2)), ValInt(pvv(3)), ValInt(pvv(4)), ValInt(pvv(5)))
            End If
            gg.SetColor cWord
            gg.Pen 1, cWord
            gg.Brush
         Else
            If i + 1 = TabMouse Then
               gg.Pen 1, cWord
               gg.Brush
            Else
               If i + 2 <> TabMouse then
                  If i + 1 <> index And (i < u Or vAddButton <> 0) Then '分割线
                     gg.GpPen 1, ColorGdiToGDIplue(cWord, 128)
                     gg.gpDrawLine x, y + (mTabH / 2 -6), x, y + (mTabH / 2 + 6)
                  End If
               End If
            End If
         End If
      Next
   End If
   x += 6 * bi
   If vAddButton Then '是否显示新增按钮
      TabAdd.W = 22 * bi
      TabAdd.x = x -3
      Dim As Single yunX = (x -4), yunY = (y + (mTabH / 2 -11* bi))
      If TabMouse = 10000 Then
         gg.gpPen 0, 0
         gg.gpBrush ColorGdiToGDIplue(IIf(TabPress, cSelBack, cMove))
         gg.gpDrawEllipse yunX, yunY, 22 * bi, 22 * bi
         'gg.gpPen 2, ColorGdiToGDIplue(IIf(TabPress, cSelWord, cWord))
         gg.SetColor IIf(TabPress, cSelWord, cWord)
      Else
         'gg.gpPen 2, ColorGdiToGDIplue(cWord)
         gg.SetColor cWord
      End If
      'gg.gpDrawLine yunX + 6, yunY  + 11, yunX + 17, yunY + 11
      'gg.gpDrawLine yunX + 11, yunY + 5, yunX  + 11, yunY + 17
      gg.Font "Arial", ValInt(pvv(1)) * (16 / 9)
      gg.DrawTextS yunX, yunY, 23 * bi, 22 * bi, "+", DT_CENTER Or DT_VCENTER Or DT_SINGLELINE Or DT_NOPREFIX
   Else
      TabAdd.W = 0
      TabAdd.x = 0
   End If
   If vDownButton <> 0 And u > 0 Then '是否显示下拉按钮
      TabDown.W = 16 * bi
      TabDown.x = ww -16 * bi
      gg.gpPen 0, 0
      If TabMouse = 10001 Then
         gg.gpBrush ColorGdiToGDIplue(IIf(TabPress, cSelBack, cMove))
         gg.GpDrawFrame TabDown.x + 1*bi, y, TabDown.W-2 * bi, mTabH
         gg.gpBrush ColorGdiToGDIplue(IIf(TabPress, cSelWord, cWord))
      Else
         gg.GpBrush ColorGdiToGDIplue(cWord)
      End If
      
      Dim POINTS(2) As GpPointF
      POINTS(0).x =TabDown.x + 2 * bi
      POINTS(0).y = y  + (mTabH -13 * bi)
      POINTS(1).x = TabDown.x + TabDown.W- 2 * bi
      POINTS(1).y = y  + (mTabH -13 * bi)
      POINTS(2).x = TabDown.x + TabDown.W/2 
      POINTS(2).y = y + (mTabH -4 * bi)
      gg.GpDrawPolygon POINTS()
   Else
      TabDown.W = 0
      TabDown.x = 0
   End If
   '画拖动画面
   If dragX > 0 Then
      gg.Font(pvv(0), ValInt(pvv(1)), ValInt(pvv(2)), ValInt(pvv(3)), ValInt(pvv(4)), ValInt(pvv(5)))
      i  = index
      aw = TabData[i].W
      x  = dragNewX - dragX
      gg.SetColor cSelWord
      This.DepictSelection(gg, x, y, aw, mTabH, ColorGdiToGDIplue(cSelBack))
      Dim vx As Long = 7 * bi
      If Len(TabData[i].vIco) Then vx = icozip + 5 * bi
      gg.DrawTextS x + vx, y, aw - (vx + IIf(TabData[i].State = 0, 10, 0)), mTabH, TabData[i].vName, DT_VCENTER Or DT_SINGLELINE Or DT_NOPREFIX Or DT_WORD_ELLIPSIS
      If Len(TabData[i].vIco) Then gg.GpDrawVectorIcon(x + 3, y + (mTabH -20 * bi) / 2, 20 * bi, 20 * bi, TabData[i].vIco, VicoColorSel)
      
   End If
End Sub

Sub Class_YFproTab.DepictSelection(gg As yGDI ,x As Long ,y As Long ,w As Long ,h As Long ,cc As Long) '描绘选择
   Dim i As Long ,cl As Long
   Select Case mSelStyle
      Case 1
         gg.GpPathNew
         gg.GpPathArc x -24 ,y + (mTabH -23) ,24 ,24 ,90 , -90
         gg.GpPathArc x ,y ,16 ,16 ,180 ,90
         gg.GpPathArc x + w -16 ,y ,16 ,16 ,270 ,90
         gg.GpPathArc x + w ,y + (mTabH -23) ,24 ,24 ,180 , -90
         gg.gpPen 0 ,0
         gg.gpBrush cc
         gg.GpPathDraw
      Case 2
         gg.GpPathNew
         gg.GpPathArc x ,y ,10 ,10 ,180 ,90
         gg.GpPathArc x  + w -10   ,y   ,10 ,10 ,270 ,90
         gg.GpPathLine x + w ,y + h         ,x  ,y + h
         gg.GpPathLine x ,y + h ,x ,y + 5
         gg.gpBrush 0
         For i = 6 To 2 Step -2
            cl = RGBA(0 ,0 ,0 ,(9 - i) * 2 + 20)
            gg.gpPen i ,cl
            gg.GpPathDraw
         Next
         gg.gpPen 0 ,0
         gg.gpBrush cc
         gg.GpPathDraw         
      Case 3
         gg.GpPathNew
         gg.GpPathArc x ,y ,10 ,10 ,180 ,90
         gg.GpPathArc x  + w -10   ,y   ,10 ,10 ,270 ,90
         gg.GpPathLine x + w ,y + h         ,x  ,y + h
         gg.GpPathLine x ,y + h ,x ,y + 5
         gg.gpPen 0 ,0
         gg.gpBrush cc
         gg.GpPathDraw 
      Case 4
         gg.GpPathNew
         gg.GpPathArc x ,y ,10 ,10 ,180 ,90
         gg.GpPathArc x  + w -10   ,y   ,10 ,10 ,270 ,90
         gg.GpPathLine x + w ,y + h         ,x  ,y + h
         gg.GpPathLine x ,y + h ,x ,y + 5
         gg.gpPen 0 ,0
         gg.gpBrush ColorGdiToGDIplue(cMove)
         gg.GpPathDraw
         gg.gpBrush cc
         gg.GpDrawFrame x,y+h-4,w,4
      Case 5
         gg.GpPathNew
         gg.GpPathArc x ,y ,10 ,10 ,180 ,90
         gg.GpPathArc x  + w -10   ,y   ,10 ,10 ,270 ,90
         gg.GpPathLine x + w ,y + h         ,x  ,y + h
         gg.GpPathLine x ,y + h ,x ,y + 5
         gg.gpPen 0 ,0
         gg.gpBrush ColorGdiToGDIplue(cMove)
         gg.GpPathDraw
         gg.gpBrush cc
         gg.GpDrawFrame x+4,y,w-8,3                   
      Case Else
         gg.GpPathNew
         gg.GpPathArc x -18 ,y + (mTabH -17) ,18 ,18 ,90 , -90
         gg.GpPathArc x ,y ,16 ,16 ,180 ,90
         gg.GpPathArc x + w -16 ,y ,16 ,16 ,270 ,90
         gg.GpPathArc x + w ,y + (mTabH -17) ,18 ,18 ,180 , -90
         gg.gpBrush 0
         For i = 6 To 2 Step -2
            cl = RGBA(0 ,0 ,0 ,(9 - i) * 2 + 20)
            gg.gpPen i ,cl
            gg.GpPathDraw
         Next
         gg.gpPen 0 ,0
         gg.gpBrush cc
         gg.GpPathDraw
   End Select
   
End Sub

Sub Class_YFproTab.SetColour(nBack As Long = -1 ,nWord As Long = -1 ,nMove As Long = -1 ,nSelBack As Long = -1 ,nSelWord As Long = -1) '设置颜色
   If nBack <> -1    Then cBack    = nBack
   If nWord <> -1    Then cWord    = nWord
   If nMove <> -1    Then cMove    = nMove
   If nSelBack <> -1 Then cSelBack = nSelBack
   If nSelWord <> -1 Then cSelWord = nSelWord
   SetTimer(hWndControl, 1801, 200, NULL) '延迟刷新
End Sub

Sub Class_YFproTab.SetPosAndSize(nLeft As Long ,nTop As Long ,nWidth As Long ,nHeight As Long) '设置被控制的窗口，被切换到前台时位置和大小
   mLeft   = nLeft
   mTop    = nTop
   mWidth  = nWidth
   mHeight = nHeight
   Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(hWndControl)
   If fp = 0 Then Return
   Dim TabData As YFproTabData Ptr = Cast(Any Ptr ,fp->CtlData(0))
   Dim u       As Long             = fp->CtlData(1) -1
   Dim index   As Long             = fp->CtlData(2)
   If u = -1 Then Return
   If index > -1 AndAlso index <= u Then
      If IsWindow(TabData[index].vWnd)<>0 AndAlso mWidth > 0 AndAlso mHeight > 0 Then
         SetWindowPos(TabData[index].vWnd ,HWND_TOP ,mLeft ,mTop ,mWidth ,mHeight ,SWP_NOACTIVATE Or SWP_SHOWWINDOW)
      End If
   End If
End Sub
Function Class_YFproTab.AddTab(vWnd As .hWnd ,vName As WString ,vTip As WString ="",vIco As String ="" ,State As Long = 0 ,UserData As Long = 0) As Long ' 添加一个新窗口，返回该TAB的索引，失败返回-1
   If IsWindow(hWndControl) = 0 Then Return -1
   Dim n As YFproTabData
   n.vWnd     = vWnd
   n.vName    = vName
   n.vTip     = vTip
   n.vIco     = vIco
   n.State    = State
   n.UserData = UserData
   Function   = SendMessage(hWndControl ,WM_USER + 202 ,0 ,Cast(lParam ,@n)) '为了避免多线程操作控件发生崩溃，需要走消息，简单又方便解决这问题
   
End Function
Property Class_YFproTab.Selected() As Long
   Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(hWndControl)
   If fp = 0 Then Return 0
   If fp->CtlData(1)=0 Then Return -1
   Property = fp->CtlData(2)
End Property
Property Class_YFproTab.Selected(vIndex As Long) '给属性赋值
   Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(hWndControl)
   If fp = 0 Then Return
   Dim TabData As YFproTabData Ptr = Cast(Any Ptr ,fp->CtlData(0))
   Dim u As Long = fp->CtlData(1) -1  
   Dim index As Long = fp->CtlData(2)
   If  u = -1 Then Return 
   If vIndex > -1 AndAlso vIndex <= u Then
      Dim ss As Long = index
      If ss > -1 AndAlso ss <= u Then 
          If IsWindow(TabData[ss].vWnd) Then ShowWindow(TabData[ss].vWnd, SW_HIDE) 
      End If 
      index = vIndex
      fp->CtlData(2) = index 
      If IsWindow(TabData[vIndex].vWnd)<>0 AndAlso mWidth>0 AndAlso mHeight>0  Then
         SetWindowPos(TabData[vIndex].vWnd ,HWND_TOP ,mLeft ,mTop ,mWidth ,mHeight ,SWP_NOACTIVATE Or SWP_SHOWWINDOW)
      End If    
      SetTimer(hWndControl, 1801, 200, NULL) '延迟刷新
   End If
   
End Property
Function Class_YFproTab.remove(vIndex As Long) As Long '删除一个TAB
   If IsWindow(hWndControl) = 0 Then Return 0
   Function = SendMessage(hWndControl ,WM_USER + 200 ,0 ,vIndex) '为了避免多线程操作控件发生崩溃，需要走消息，简单又方便解决这问题
End Function
Function Class_YFproTab.RemoveAll() As Long '删除
   If IsWindow(hWndControl) = 0 Then Return 0
   Function = SendMessage(hWndControl ,WM_USER + 201 ,0 ,0) '为了避免多线程操作控件发生崩溃，需要走消息，简单又方便解决这问题   
End Function
Function Class_YFproTab.GetCount() As Long        '返回选项卡标签数量
   Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(hWndControl)
   If fp = 0 Then Return 0  
   Function=fp->CtlData(1)
End Function
Function Class_YFproTab.Tab_GetAn(xPos As Long, yPos As Long) As Long
   If IsWindow(hWndControl) = 0 Then Return 0
   Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(hWndControl)
   If fp = 0 Then Return 0
   Dim TabData As YFproTabData Ptr = Cast(Any Ptr, fp->CtlData(0))
   Dim u       As Long = fp->CtlData(1) -1
   'If u = -1 Then Return 0
   Dim i As Long
   Dim As Long ww, hh
   FF_Control_GetSize hWndControl, ww, hh
   xPos     = DpiUnScaleI(xPos)
   yPos     = DpiUnScaleI(yPos)
   ww       = DpiUnScaleI(ww)
   hh       = DpiUnScaleI(hh)
   TabClose = 0
   if u > -1 then
      If yPos < hh - mTabH Or yPos > hh Then
         If xPos > TabData[u].X + TabData[u].W Then Return u + 2 '这样可以明确自动是在所有TAB的最后面
         Return 0
      End If
   End If
   If TabAdd.X > 0 And xPos >= TabAdd.X And xPos <= TabAdd.X + TabAdd.W     Then Return 10000
   If TabDown.X > 0 And xPos >= TabDown.X And xPos <= TabDown.X + TabDown.W Then Return 10001
   If u = -1 Then Return 0
   If xPos < TabData[0].X Then Return 0
   If TabData[u].X >= 0 And xPos > TabData[u].X + TabData[u].W Then Return u + 2 '这样可以明确自动是在所有TAB的最后面
   For i = 0 To u
      If TabData[i].X >= 0 And xPos >= TabData[i].X And xPos <= TabData[i].X + TabData[i].W Then
         If xPos > TabData[i].X + TabData[i].W -13*mbi AndAlso i = fp->CtlData(2) AndAlso TabData[i].State = 0 Then TabClose = -1
         Return i + 1
      End If
   Next
   
End Function
Property Class_YFproTab.TabDatas(vIndex As Long) As YFproTabData '返回属性  
   Dim n As YFproTabData
   If IsWindow(hWndControl) = 0 Then Return n
   SendMessage(hWndControl ,WM_USER + 203 ,vIndex ,Cast(lParam ,@n)) '为了避免多线程操作控件发生崩溃，需要走消息，简单又方便解决这问题
   Return n   
End Property
Property Class_YFproTab.TabDatas(vIndex As Long,vv As YFproTabData) '给属性赋值 
   If IsWindow(hWndControl) = 0 Then Return 
   SendMessage(hWndControl ,WM_USER + 204 ,vIndex ,Cast(lParam ,@vv)) '为了避免多线程操作控件发生崩溃，需要走消息，简单又方便解决这问题
End Property
Property Class_YFproTab.SelStyle() As Long '返回属性 
     Return mSelStyle
End Property
Property Class_YFproTab.SelStyle(bValue As Long) '给属性赋值
   mSelStyle = bValue
   SetTimer(hWndControl, 1801, 200, NULL) '延迟刷新
End Property
Property Class_YFproTab.TabWnd(vIndex As Long) As .hWnd '返回或设置 被控制的窗口句柄 
   If IsWindow(hWndControl) = 0 Then Return 0
   Return Cast(.hWnd, SendMessage(hWndControl ,WM_USER + 205 ,vIndex ,0)) '为了避免多线程操作控件发生崩溃，需要走消息，简单又方便解决这问题
End Property
Property Class_YFproTab.TabWnd(vIndex As Long ,vv As .hWnd) '
   If IsWindow(hWndControl) = 0 Then Return 
   SendMessage(hWndControl ,WM_USER + 206 ,vIndex ,Cast(lParam ,vv)) '为了避免多线程操作控件发生崩溃，需要走消息，简单又方便解决这问题
End Property
Property Class_YFproTab.TabName(vIndex As Long) As StringW '返回或设置 显示的名称
   If IsWindow(hWndControl) = 0 Then Return ""
   Dim ccww As Wstring * 128
   SendMessage(hWndControl ,WM_USER + 207 ,vIndex ,Cast(lParam ,@ccww)) '为了避免多线程操作控件发生崩溃，需要走消息，简单又方便解决这问题
   Return ccww
End Property
Property Class_YFproTab.TabName(vIndex As Long ,vv As WString) '
   If IsWindow(hWndControl) = 0 Then Return 
   SendMessage(hWndControl ,WM_USER + 208 ,vIndex ,Cast(lParam ,@vv)) '为了避免多线程操作控件发生崩溃，需要走消息，简单又方便解决这问题
End Property
Property Class_YFproTab.TabTip(vIndex As Long) As StringW '返回或设置 工具提示
   If IsWindow(hWndControl) = 0 Then Return ""
   Dim ccww As WString * 301
   SendMessage(hWndControl ,WM_USER + 209 ,vIndex ,Cast(lParam ,@ccww)) '为了避免多线程操作控件发生崩溃，需要走消息，简单又方便解决这问题
   Return ccww
End Property
Property Class_YFproTab.TabTip(vIndex As Long ,vv As WString)
   If IsWindow(hWndControl) = 0 Then Return 
   SendMessage(hWndControl ,WM_USER + 210 ,vIndex ,Cast(lParam ,@vv)) '为了避免多线程操作控件发生崩溃，需要走消息，简单又方便解决这问题
End Property
Property Class_YFproTab.TabIco(vIndex As Long) As String '返回或设置 字体图标，字体名是 ICONFONT
   If IsWindow(hWndControl) = 0 Then Return ""
   Dim ss As String Ptr = Cast(Any Ptr, SendMessage(hWndControl, WM_USER + 211, vIndex, 0)) '为了避免多线程操作控件发生崩溃，需要走消息，简单又方便解决这问题
   If ss Then Return *ss
   Return ""
End Property
Property Class_YFproTab.TabIco(vIndex As Long, vv As String) '
   If IsWindow(hWndControl) = 0 Then Return
   SendMessage(hWndControl, WM_USER + 212, vIndex, Cast(lParam, @vv)) '为了避免多线程操作控件发生崩溃，需要走消息，简单又方便解决这问题
End Property
Property Class_YFproTab.TabState(vIndex As Long) As Long '返回或设置 状态 0=平常 1=不显示关闭 2=不显示关闭和不交换位置
   If IsWindow(hWndControl) = 0 Then Return 0
   Return SendMessage(hWndControl, WM_USER + 213, vIndex, 0) '为了避免多线程操作控件发生崩溃，需要走消息，简单又方便解决这问题
End Property
Property Class_YFproTab.TabState(vIndex As Long, vv As Long) '
   If IsWindow(hWndControl) = 0 Then Return
   SendMessage(hWndControl, WM_USER + 214, vIndex, Cast(lParam, vv)) '为了避免多线程操作控件发生崩溃，需要走消息，简单又方便解决这问题
End Property
Property Class_YFproTab.TabUserData(vIndex As Long) As Integer '返回用户存放的自定义数据,vIndex=Tab索引
   If IsWindow(hWndControl) = 0 Then Return 0
   Return SendMessage(hWndControl, WM_USER + 215, vIndex, 0) '为了避免多线程操作控件发生崩溃，需要走消息，简单又方便解决这问题
End Property
Property Class_YFproTab.TabUserData(vIndex As Long, vv As Integer) '设置用户存放的自定义数据,vIndex=Tab索引
   If IsWindow(hWndControl) = 0 Then Return
   SendMessage(hWndControl, WM_USER + 216, vIndex, Cast(lParam, vv)) '为了避免多线程操作控件发生崩溃，需要走消息，简单又方便解决这问题
End Property
Function Class_YFproTab.GetMouseIndex() As Long '返回当前鼠标在那个标签上，没在返回 -1
   Function = TabMouse -1
End Function
Sub Class_YFproTab.PopupTabMenu() ' 当有标签时，会弹出标签的菜单来选择标签
   If IsWindow(hWndControl) = 0 Then Return
   Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(hWndControl)
   If fp = 0 Then Return
   Dim TabData As YFproTabData Ptr = Cast(Any Ptr, fp->CtlData(0))
   Dim u       As Long = fp->CtlData(1) -1
   If SendMessage(hWndControl, WM_USER + 104, 0, 0) = 0 Then '点击了下拉列表按钮事件，返回非零不允许显示下拉列表
      If u > -1 Then
         Dim zMenu As HMENU = CreatePopupMenu
         Dim tFont As HFONT
         If IsVista Then
            If DpiScaleI(1) = 1 Then
               tFont = W9CreateFont("ICONFONT", 12, -1)
            Else
               tFont = W9CreateFont("ICONFONT", 11, -1)
            End If
         Else
            tFont = W9CreateFont("ICONFONT", 10, -1)
         End If
         Dim i     As Long
         Dim index As Long = fp->CtlData(2)
         For i = 0 To u
            AddMenuTextVico(zMenu, i + 100, TabData[i].vName, TabData[i].vIco)
            If i = index Then FF_Menu_SetState(hWndControl, zMenu, i + 100, MFS_CHECKED)
         Next
         Dim Pm As Point
         GetCursorPos @Pm
         Dim id As Long = TrackPopupMenu(zMenu, TPM_RETURNCMD Or TPM_NONOTIFY, Pm.x - DpiScaleI(20), Pm.y + DpiScaleI(20), 0, hWndControl, NULL) '比方说弹出菜单
         if id > 99 Then
            If SendMessage(hWndControl, WM_USER + 101, index, id -100) = 0 Then '即将切换标签事件，返回非零不允许切换
               This.Selected = id -100
               SendMessage(hWndControl, WM_USER + 102, index, id -100) '切换标签后事件
            End If
         End if
         DeleteObject tFont
         DestroyMenu zMenu
      End If
   End If
End Sub



