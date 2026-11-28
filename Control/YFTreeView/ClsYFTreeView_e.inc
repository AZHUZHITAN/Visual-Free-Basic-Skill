'控件类
W9RegisterClass("YFTreeView")
#include Once "YFscroll\ClsYFscroll_e.inc"
Type YFTreeViewData '数据
   IconIndex  As UInteger '图标索引，0=不显示图标，1--9999=矢量图标字符  10000-&HFFFF 表示字体图标 字体名是“iconfont”，由主软件先加载字体 ，其它值是图标位图句柄。
   iconExp    As UInteger '图标索引，0=不显示图标，1--9999=矢量图标字符  10000-&HFFFF 表示字体图标 字体名是“iconfont”，由主软件先加载字体 ，其它值是图标位图句柄。
   sText      As Wstring * 100 '最多显示99个文字
   DataValue  As Integer '用户附加数据
   ColorText  As Long = -1 'GDI色 文字显示的颜色，-1时显示控件前景色
   ColorBack  As Long = -1 'GDI色 背景色，-1时默认背景色
   Sel        As Long '是否被选择{=.True.False}
   Children   As Long '这个是父级目录，但不一定有子成员，
   Level      As Long '项目的级别。根项被假定为零级。(不要随意修改，会造成软件崩溃)
   Expand     As Long '有子成员后，是否被展开
   hParent    As YFTreeViewData Ptr '父目录句柄，=0 表示根目录(不要随意修改，会造成软件崩溃)
   hList(Any) As YFTreeViewData Ptr '子成员列表(不能随意修改，会造成软件崩溃)
   hCount     As Long '子成员数量  列表数组永远多点，避免新增时频繁刷新数组，造成效率低下(不要随意修改，会造成软件崩溃)
   ShowWidth  As Long '显示宽度（在显示中赋值）
End Type
Type YFTreeViewDataList '数据
   Root       As YFTreeViewData     '根目录
   pList(Any) As YFTreeViewData Ptr '显示列表
   pCount     As Long '显示列表数量  列表数组永远多点，避免新增时频繁刷新数组，造成效率低下
   nSel       As YFTreeViewData Ptr '选择，
   MaxWidth   As Long '当前显示的中最大宽度（在显示中赋值）
End Type
Type Class_YFTreeView Extends Class_Control
   Private : '私有区
   kMouse      As Long    '鼠标在那个按钮上，0表示不在按钮上，1开始在按钮上。
   kPress      As Long    '鼠标是不是按下
   dragX       As Long    '拖动时的鼠标位置
   dragX2      As Long    '拖动时的鼠标位置
   dragY       As Long    '拖动时的鼠标位置
   dragY2      As Long    '拖动时的鼠标位置
   dragYc      As Long    '拖动延续
   mItemHeight As Long    '行高
   mMoveColor  As Long    '鼠标在项目上移动时的底色
   mSelFore    As Long    '选择项目的文字色
   mSelBack    As Long    '选择项目的背景色
   mFocusLine  As Long    '是否显示焦点线
   mCheck      As Long    '是否显示复选框
   mGridLines  As Long    '是否显示网格线
   mLinesColor As Long    '网格线颜色
   mIndent     As Long    '子项目和父项目的缩进距离，100%DPI时的像素单位，自动感知DPI缩放，数值为100%DPI。
   mHasLines   As Long    '使用线条显示项目的层次结构
   mNoHScroll  As Long    '禁用控件中的水平滚动。控件不会显示水平滚动条，而且不会发生水平滚动。
   EventProc   As Any Ptr '自绘事件指针
   EventProc2  As Any Ptr '删除事件指针
   EventIndex  As Long    '控件数组
   Declare Function GetAn(nTv As YFTreeViewDataList Ptr, xPos As Long, yPos As Long) As Long '根据鼠标位置，返回按钮，0表示不在按钮上，1开始在按钮上。
   Declare Function SetDisplayList(zTv As YFTreeViewData Ptr, DList() As YFTreeViewData Ptr, ByRef di As Long) As Long '设置显示列表，递归调用，返回总数量, di=-1只返回数量，并不设置显示列表
   Declare Function ClearDataList(zTv As YFTreeViewData Ptr, ByRef nSel As YFTreeViewData Ptr, yClear As Long) As Long '清理数据，归还内存，递归调用，清理所有相关子目录，方法被清理数量,yClear=0清理,=1统计全部,=2统计选择,=3折叠所有，=4展开所有
   Declare Function FindDataList(zTv As YFTreeViewData Ptr, nFind As YFTreeViewData Ptr, Motion As Long)       As Long '查找数据，递归调用，找到返回 非0，Motion=1相关父目录设置展开 Motion=2删除，没找到返回0，
   Declare Sub QuickSortYFTreeViewData(Arr() As YFTreeViewData Ptr, ByVal LB As Long, ByVal UB As Long) '快速排序算法
   Declare Sub TabPainting(vhWnd As .hWnd) ' 绘画（控件自用）
   Public : '公共区
   VicoColor As String '用于矢量图标的颜色显示，为 GDI+的16进制列表，用豆号分割，如："FF000000,FFFF0000" ,不设置为图标原始颜色。通常用于统一显示主题颜色，设置后需要加个刷新代码才立即显示新效果。
   VicoColorSel As String '用于矢量图标选择状态下的颜色显示，为 GDI+的16进制列表，用豆号分割，如："FF000000,FFFF0000" ,不设置为图标原始颜色。通常用于统一显示主题颜色，设置后需要加个刷新代码才立即显示新效果。
   Vico(Any) As String '矢量图标字符串列表，UTF8格式（无中文可以忽视，有中文才转换）索引从 1 开始 到 9999 ，0 表示不使用图标
   Declare Function AddItem(hParent As YFTreeViewData Ptr, TheText As Wstring, DataValue As Long = 0, nIco As UInteger = 0, iconExp As UInteger = 0, Children As Long = 0, ColorText As Long = -1, ColorBack As Long = -1, Sel As Long = 0) As YFTreeViewData Ptr '新增项目：父项句柄(根节点=0),文本,附加值,正常图标,展开图标,是父项目,图标颜色,文本颜色,文本背景,选择，返回创建的项目的句柄 （图标索引，0=不显示图标，1--9999=矢量图标字符  10000-&HFFFF 表示字体图标 字体名是“iconfont”，由主软件先加载字体 ，其它值是图标位图句柄。）
   Declare Function InsertItem(item As YFTreeViewData Ptr, TheText As Wstring, DataValue As Long = 0, nIco As UInteger = 0, iconExp As UInteger = 0, Children As Long = 0, ColorText As Long = -1, ColorBack As Long = -1, Sel As Long = 0) As YFTreeViewData Ptr '插入项目：在此项目前插入,文本,附加值,正常图标,展开图标,是父项目,图标颜色,文本颜色,文本背景,选择，返回创建的项目的句柄 （图标索引，0=不显示图标，1--9999=矢量图标字符  10000-&HFFFF 表示字体图标 字体名是“iconfont”，由主软件先加载字体 ，其它值是图标位图句柄。）
   Declare Property Selection() As YFTreeViewData Ptr '返回/设置选择指定的项，并将视图滚动到项。无选择返回 0
   Declare Property Selection(hItem As YFTreeViewData Ptr)
   Declare Function DeleteAllItems() As BOOLEAN '从树视图中删除所有项目。如果成功返回 TRUE 否则为 FALSE
   Declare Function DeleteItem(hItem As YFTreeViewData Ptr) As BOOLEAN '从树视图中删除项节点，包括所有子目录。如果成功返回 TRUE 否则为 FALSE
   Declare Property HasLines() As Long '返回/设置  使用线条显示项目的层次结构
   Declare Property HasLines(nValue As Long)
   Declare Function GetCount() As Long '检索框列表框中的所有项目数。
   Declare Property Indent()   As Long '子项目和父项目的缩进距离，100%DPI时的像素单位，自动感知DPI缩放，数值为100%DPI。
   Declare Property Indent(bValue As Long) '
   Declare Property NoHScroll() As Long '禁用控件中的水平滚动。控件不会显示水平滚动条，而且不会发生水平滚动。{=.True.False}
   Declare Property NoHScroll(bValue As Long) '
   Declare Property MoveColor() As Long '返回/设置鼠标移动的颜色：设置用：BGR(r, g, b)
   Declare Property MoveColor(bValue As Long) '
   Declare Property ForeColor() As Long '返回/设置前景色：设置用：BGR(r, g, b)
   Declare Property ForeColor(nColor As Long)
   Declare Property BackColor() As Long '返回/设置背景色：设置用：BGR(r, g, b)
   Declare Property BackColor(nColor As Long)
   Declare Property SelFore() As Long '返回/设置选择项目的文字色：设置用：BGR(r, g, b)
   Declare Property SelFore(nColor As Long) '
   Declare Property SelBack() As Long '返回/设置选择项目的背景色：设置用：BGR(r, g, b)
   Declare Property SelBack(nColor As Long) '
   Declare Property ScrollFore() As Long '返回/设置滚动条的前景颜色：设置用：BGR(r, g, b)
   Declare Property ScrollFore(nColor As Long) '
   Declare Property ScrollBack() As Long '返回/设置滚动条的背景色：设置用：BGR(r, g, b)
   Declare Property ScrollBack(nColor As Long) '
   Declare Property ScrollMove() As Long '返回/设置鼠标在滚动条上显示的颜色：设置用：BGR(r, g, b)
   Declare Property ScrollMove(nColor As Long) '
   Declare Property FocusLine() As Boolean '返回/设置 当控件得到焦点时，显示焦点线框。 {=.True.False}
   Declare Property FocusLine(bValue As Boolean) '
   Declare Property GridLines() As Long ' 是否显示网格线。 {=.True.False}
   Declare Property GridLines(bValue As Long) '
   Declare Property LinesColor() As Long '返回/设置网格线的颜色色：设置用：BGR(r, g, b)
   Declare Property LinesColor(bValue As Long) '
   Declare Function GetTopY()  As Long '获取顶部第一行显示的位置，像素单位
   Declare Property TopIndex() As YFTreeViewData Ptr '返回/设置 列表框中第一个可见项目。
   Declare Property TopIndex(hItem As YFTreeViewData Ptr)
   Declare Property ItemHeight() As Long '返回/设置每行的高度，100%DPI时的像素单位，自动感知DPI缩放，数值为100%DPI。
   Declare Property ItemHeight(nValue As Long)
   Declare Property Check() As Long '返回/设置 是否显示复选框。 {=.True.False}
   Declare Property Check(bValue As Long) '
   Declare Function SelCount() As Long '获取复选框模式下选定项目的总数。
   Declare Property Expand(hItem As YFTreeViewData Ptr) As BOOLEAN '返回/设置 展开或折叠要显示/隐藏子节点的节点。如果成功返回 TRUE 否则为 FALSE {=.True.False}
   Declare Property Expand(hItem As YFTreeViewData Ptr, nExpand As BOOLEAN)
   Declare Sub ExpandEx(hItem As YFTreeViewData Ptr, nExpand As Long) '更多功能， {2.TVE_COLLAPSE 折叠列表。.TVE_COLLAPSERESET 折叠列表并删除子项目。.TVE_EXPAND 展开列表.TVE_TOGGLE 切换折叠}
   Declare Sub CollapseAllItems() '折叠所有项目列表。
   Declare Sub ExpandAllItems()   '展开所有项目列表。
   Declare Function GetVisibleCount() As Long '可以完全可见的项目数，就是可以显示多少行。
   Declare Function GetChildCount(hItem As YFTreeViewData Ptr) As Long '获取指定项目子级别数量
   Declare Function GetRoot() As YFTreeViewData Ptr '返回根目录项，根不参与显示，其子列表项目是顶层项目 ，成功则返回该项目的句柄，否则返回NULL。
   Declare Function GetLevel(hItem As YFTreeViewData Ptr) As Long '返回项目的级别。根项被假定为零级。
   Declare Function GetChild(hItem As YFTreeViewData Ptr) As YFTreeViewData Ptr '获取树视图项目的第一个子项目，获取根目录参数为0即可。  如果成功，则返回该项目的句柄，否则返回NULL。
   Declare Function GetFirstVisible() As YFTreeViewData Ptr '树视图控件窗口中检索第一个可见项目 如果成功，则返回该项目的句柄，否则返回NULL。
   Declare Function GetLastVisible() As YFTreeViewData Ptr  '树视图控件窗口中检索最后一个可见项目 如果成功，则返回该项目的句柄，否则返回NULL。
   Declare Function GetNextSiblin(hItem As YFTreeViewData Ptr)  As YFTreeViewData Ptr        '检索指定项目的下一个同级项目 如果成功，则返回该项目的句柄，否则返回NULL。
   Declare Function GetNextVisible(hItem As YFTreeViewData Ptr) As YFTreeViewData Ptr        '检索指定项目后面的下一个可见项目 如果成功，则返回该项目的句柄，否则返回NULL。
   Declare Function GetParent(hItem As YFTreeViewData Ptr)      As YFTreeViewData Ptr        '检索指定项目的父项目， 如果成功，则返回该项目的句柄，否则返回NULL。
   Declare Function GetPrevSiblin(hItem As YFTreeViewData Ptr)  As YFTreeViewData Ptr        '检索指定项目的上一个同级项目， 如果成功，则返回该项目的句柄，否则返回NULL。
   Declare Function GetPrevVisible(hItem As YFTreeViewData Ptr) As YFTreeViewData Ptr        '检索指定项目的上一个可见项目， 如果成功，则返回该项目的句柄，否则返回NULL。
   Declare Function SortChildren(hItem As YFTreeViewData Ptr, recurse As Boolean) As Boolean '指定父项的子项进行排序。recurse {1.True.False} 排序所有子级项目，  如果成功则返回CTRUE，否则返回FALSE。
   
   '{代码不提示}
   Declare Function MsgProcedure(vhWnd As .hWnd, wMsg As UInteger, nwParam As wParam, nlParam As lParam) As LResult '消息处理（控件自用）
   Vscroll As Class_YFscroll '垂直滚动条控件
   Hscroll As Class_YFscroll '水平滚动条控件
   Declare Sub SetEventProc(tMsg As String, Index As Long, pProc As Any Ptr) '设置直接调用事件，不走消息，速度和效率快
   Declare Sub UnLoadControl() ' 当窗口被销毁时，最后需要清理的工作，由控件内部调用。
End Type

Sub Class_YFTreeView.UnLoadControl() ' 当窗口被销毁时，最后需要清理的工作，由控件内部调用。
   Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(hWndControl)
   If fp Then
      Dim nTV As YFTreeViewDataList Ptr = Cast(Any Ptr ,fp->CtlData(0)) '当前
      If nTV Then
         This.ClearDataList(@nTV->Root ,nTV->nSel ,0)
         Delete nTV
      End If
      fp->CtlData(0) = 0 '列表数据组指针
   End If
End Sub

Function Class_YFTreeView.ClearDataList(zTv As YFTreeViewData Ptr ,ByRef nSel As YFTreeViewData Ptr ,yClear As Long) As Long '清理数据，归还内存，递归调用，清理所有相关子目录
   'yClear=0清理,=1统计全部,=2统计选择,=3折叠所有，=4展开所有
   'PrintA "ClearDataList",1
   If zTv = 0 Then Return 0
   Dim i As Long, u As Long = UBound(zTv->hList), ju As Long
   'PrintA "ClearDataList",2,u
   If u = -1 Or zTv->hCount -1 > u Then Return 0
   For i = 0 To zTv->hCount -1
      If yClear = 1 Then ju += 1
      If zTv->hList(i) Then
         Select Case yClear
            Case 2 '2统计选择
               If zTv->hList(i)->Sel <> 0 Then ju += 1
            Case 3 '3折叠所有
               zTv->hList(i)->Expand = 0
            Case 4 '4展开所有
               If zTv->hList(i)->Children <> 0 Or zTv->hList(i)->hCount > 0 Then zTv->hList(i)->Expand = True
         End Select
         ju += This.ClearDataList(zTv->hList(i) ,nSel ,yClear)
         If yClear = 0 Then
            If zTv->hList(i) = nSel Then nSel = 0 '清除选择
            If EventProc2 Then
               If IsWindow(hWndControl) Then
                  If EventIndex = -1 Then
                     '父窗口，控件窗口，当前数据，xywh，是否选择，鼠标是否在上，鼠标是否按下
                     Dim ee As Sub(hF As .hWnd ,hC As .hWnd ,hItem As YFTreeViewData)
                     ee = EventProc2
                     ee(.GetParent(hWndControl) ,hWndControl , *zTv->hList(i))
                  Else
                     Dim ee As Sub(ii As Long ,hF As .hWnd ,hC As .hWnd ,hItem As YFTreeViewData)
                     ee = EventProc2
                     Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(hWndControl)
                     If fp Then ee(fp->Index ,.GetParent(hWndControl) ,hWndControl , *zTv->hList(i))
                  End If
               End If
            End If
            
            Delete zTv->hList(i)
            zTv->hList(i) = 0
         End If
      End If
   Next
   If yClear = 0 Then
      zTv->hCount = 0
      Erase zTv->hList
   End If
   Function = ju
End Function
            
Function Class_YFTreeView.MsgProcedure(vhWnd As .hWnd, wMsg As UInteger, nwParam As wParam, nlParam As lParam) As LResult
   Dim fp As FormControlsPro_TYPE Ptr
   Select Case wMsg
      Case WM_PAINT
         This.TabPainting(vhWnd)
         Return True
      Case WM_USER + 501 '新增 和插入
         fp = vfb_Get_Control_Ptr(vhWnd)
         If fp = 0 Then Return 0
         Dim nTV As YFTreeViewDataList Ptr = Cast(Any Ptr, fp->CtlData(0))
         If nTV = 0 Then
            nTV = New YFTreeViewDataList
            nTV->Root.Expand = 1 '根目录永远展开
            nTV->nSel        = 0
            nTV->Root.Level  = -1
            fp->CtlData(0)   = Cast(Integer, nTV)
         End If
         
         Dim tt As YFTreeViewData Ptr = Cast(Any Ptr, nlParam)
         If tt = 0 Then Return 0
         Dim pp As YFTreeViewData Ptr, pi As Long
         Dim nn As YFTreeViewData Ptr = New YFTreeViewData
         If nwParam = 1 Then
            '插入
            If tt->hParent = 0 Then '插入点是0，估计用户代码写错了，就插入到根目录
               pp = @nTV->Root '根目录
            Else
               pp = tt->hParent->hParent
               If pp = 0 Then pp = @nTV->Root '根目录
            End If
            pi = -1
            Dim i As Long
            If pp->hCount > 0 Then
               '查找到插入点
               For i = 0 To pp->hCount -1
                  If pp->hList(i) = tt->hParent Then
                     pi = i
                     Exit For
                  End If
               Next
               If pi >= -1 Then
                  pp->hCount += 1
                  If pp->hCount > UBound(pp->hList) Then ReDim Preserve pp->hList(pp->hCount + 100)
                  For i = pp->hCount -1 To pi + 1 Step -1
                     pp->hList(i) = pp->hList(i -1)
                  Next
                  pp->hList(pi) = nn
               End If
            End If
            If pi = -1 Then '无法找到插入点，估计用户写错了，就新增
               pi = pp->hCount
               If pi > UBound(pp->hList) Then ReDim Preserve pp->hList(pi + 100)
               pp->hList(pi) = nn
               pp->hCount    += 1
            End If
         Else
            '新增
            pp = tt->hParent
            If pp = 0 Then pp = @nTV->Root '根目录
            pi = pp->hCount
            If pi > UBound(pp->hList) Then ReDim Preserve pp->hList(pi + 100)
            pp->hList(pi) = nn
            pp->hCount    += 1
         End If
         nn->hParent   = pp '父目录句柄，=0 表示根目录
         nn->Level     = pp->Level + 1 '项目的级别。根项被假定为零级。
         nn->sText     = tt->sText
         nn->IconIndex = tt->IconIndex
         nn->iconExp   = tt->iconExp
         nn->DataValue = tt->DataValue
         nn->ColorText = tt->ColorText
         nn->ColorBack = tt->ColorBack
         nn->Sel       = tt->Sel
         nn->Children  = tt->Children
         KillTimer(vhWnd, 101)
         SetTimer(vhWnd, 101, 100, NULL) '延迟来设置滚动条和刷新显示列表，避免大量添加数据时比较卡
         Return Cast(LResult, nn)
      Case WM_USER + 502 'Selection 选择
         fp = vfb_Get_Control_Ptr(vhWnd)
         If fp = 0 Then Return 0
         Dim nTV As YFTreeViewDataList Ptr = Cast(Any Ptr, fp->CtlData(0))
         If nTV = 0     Then Return 0
         If nlParam = 0 Then Return Cast(LResult, nTV->nSel) '获取选择
         '设置当前选择
         Dim hitem As YFTreeViewData Ptr = Cast(Any Ptr, nlParam)
         Dim i     As Long, u As Long = nTV->pCount -1, ti As Long = -1
         KillTimer(vhWnd, 101) '预防新增项目后又设置选择，会跳动的情况
         KillTimer(vhWnd, 103)
         '先搜索显示列表
         For i = 0 To u
            If nTV->pList(i) = hitem Then
               ti = i
               Exit For
            End If
         Next
         '显示列表没有，就比较麻烦
         If ti = -1 Then
            If This.FindDataList(@nTV->Root, hitem, 1) Then
               i           = -1
               nTV->pCount = SetDisplayList(@nTV->Root, nTV->pList(), i)
               If nTV->pCount Then
                  ReDim nTV->pList(nTV->pCount)
                  i = 0
                  u = SetDisplayList(@nTV->Root, nTV->pList(), i)
               End If
               For i = 0 To nTV->pCount -1
                  If nTV->pList(i) = hitem Then
                     ti = i
                     Exit For
                  End If
               Next
            End If
         End If
         If ti = -1 Then nTV->nSel = 0 Else nTV->nSel = hItem '设置选择
         'SetTimer(vhWnd ,101 ,50 ,NULL)
         Dim rc As Rect
         GetClientRect(vhWnd, @rc)
         Dim As Long ww = (rc.Right - rc.Left), hh = (rc.Bottom - rc.Top)
         Dim As Long ah = DpiScaleI(mItemHeight)
         u = nTV->pCount
         '设置垂直滚动条
         
         This.Vscroll.hWndForm =fp->hWndParent ' .GetParent(vhWnd)
         If u * ah > hh Then '显示不够，启用滚动条
            If This.Vscroll.Visible = 0 Then
               This.Vscroll.Visible     = True
               This.Vscroll.LargeChange = hh
               This.Vscroll.nPage       = hh
            End If
            This.Vscroll.nMax = u *ah - hh + DpiScaleI(10)
            If ti > -1 Then
               Dim v As Long = This.Vscroll.Value
               If ti *ah - v < 1 Then
                  This.Vscroll.Value = ti *ah - hh * 0.2
               Else
                  If (ti + 1) *ah > v + hh Then
                     This.Vscroll.Value = (ti + 1) *ah - hh * 0.8
                  End If
               End If
            End If
         Else
            This.Vscroll.Visible = 0
            This.Vscroll.Value   = 0
         End If
         'Print "滚动条",u ,ah,hh , This.Vscroll.nMax
         KillTimer(vhWnd, 103)
         SetTimer(vhWnd, 103, 50, NULL) '延迟来设置滚动条和刷新显示列表，避免大量添加数据时比较卡
         Return 0
      Case WM_USER + 503 'DeleteAllItems 删除所有
         fp = vfb_Get_Control_Ptr(vhWnd)
         If fp = 0 Then Return 0
         Dim nTV As YFTreeViewDataList Ptr = Cast(Any Ptr, fp->CtlData(0))
         If nTV = 0 Then Return 0
         This.ClearDataList(@nTV->Root, nTV->nSel, 0) 'yClear=0清理,=1统计全部,=2统计选择。
         nTV->pCount           = 0
         nTV->nSel             = 0
         nTV->Root.hCount      = 0
         This.Vscroll.hWndForm = fp->hWndParent '.GetParent(vhWnd)
         This.Vscroll.Value    = 0
         This.Vscroll.Visible  = 0
         This.Hscroll.hWndForm = fp->hWndParent '.GetParent(vhWnd)
         This.Hscroll.Value    = 0
         This.Hscroll.Visible  = 0
         KillTimer(vhWnd, 103)
         SetTimer(vhWnd, 103, 100, NULL) '延迟刷新
         Return True
      Case WM_USER + 504 'DeleteItem 删除一个项目
         fp = vfb_Get_Control_Ptr(vhWnd)
         If fp = 0 Then Return 0
         Dim nTV As YFTreeViewDataList Ptr = Cast(Any Ptr, fp->CtlData(0))
         If nTV = 0 Then Return 0
         '清理数据并且清内存
         Dim hitem As YFTreeViewData Ptr = Cast(Any Ptr, nlParam)
         KillTimer(vhWnd, 101)
         'PrintA "删除一个项目",@nTV->Root,hitem
         If This.FindDataList(@nTV->Root, hitem, 2) = 0 Then Return 0
         SetTimer(vhWnd, 101, 50, NULL) '延迟刷新
         Return True
      Case WM_USER + 505 'GetCount
         fp = vfb_Get_Control_Ptr(vhWnd)
         Dim ju As Long
         If fp Then
            Dim nTV As YFTreeViewDataList Ptr = Cast(Any Ptr, fp->CtlData(0)) '当前
            If nTV Then ju = This.ClearDataList(@nTV->Root, nTV->nSel, 1) 'yClear=0清理,=1统计全部,=2统计选择。
         End If
         Return ju
      Case WM_USER + 506 '返回 TopIndex
         fp = vfb_Get_Control_Ptr(vhWnd)
         If fp = 0 Then Return 0
         Dim nTV As YFTreeViewDataList Ptr = Cast(Any Ptr, fp->CtlData(0))
         If nTV = 0 Then Return 0
         Dim ah As Long = DpiScaleI(mItemHeight) '行高
         Dim ai As Long
         This.Vscroll.hWndForm = fp->hWndParent '.GetParent(vhWnd)
         ai = Int(This.Vscroll.Value / ah)
         If ai < 0 Or ai > nTV->pCount -2 Then Return 0
         Return Cast(LResult, nTV->pList(ai))
      Case WM_USER + 507 '设置 TopIndex
         fp = vfb_Get_Control_Ptr(vhWnd)
         If fp = 0 Then Return 0
         Dim nTV As YFTreeViewDataList Ptr = Cast(Any Ptr, fp->CtlData(0))
         If nTV = 0 Then Return 0
         Dim i     As Long, u As Long = nTV->pCount -1, ti As Long = -1
         Dim hitem As YFTreeViewData Ptr = Cast(Any Ptr, nlParam)
         '先搜索显示列表
         For i = 0 To u
            If nTV->pList(i) = hitem Then
               ti = i
               Exit For
            End If
         Next
         '显示列表没有，就比较麻烦
         If ti = -1 Then
            If This.FindDataList(@nTV->Root, hitem, 1) Then
               i           = -1
               nTV->pCount = SetDisplayList(@nTV->Root, nTV->pList(), i)
               If nTV->pCount Then
                  ReDim nTV->pList(nTV->pCount)
                  i = 0
                  u = SetDisplayList(@nTV->Root, nTV->pList(), i)
               End If
               For i = 0 To nTV->pCount -1
                  If nTV->pList(i) = hitem Then
                     ti = i
                     Exit For
                  End If
               Next
            End If
         End If
         Dim rc As Rect
         GetClientRect(vhWnd, @rc)
         Dim As Long ww = (rc.Right - rc.Left), hh = (rc.Bottom - rc.Top)
         Dim As Long ah = DpiScaleI(mItemHeight)
         u = nTV->pCount
         '设置垂直滚动条
         This.Vscroll.hWndForm = fp->hWndParent '.GetParent(vhWnd)
         If u * ah > hh Then '显示不够，启用滚动条
            If This.Vscroll.Visible = 0 Then
               This.Vscroll.Visible     = True
               This.Vscroll.LargeChange = hh
               This.Vscroll.nPage       = hh
            End If
            This.Vscroll.nMax  = u *ah - hh + DpiScaleI(10)
            This.Vscroll.Value = ti * ah
         Else
            This.Vscroll.Visible = 0
            This.Vscroll.Value   = 0
         End If
         This.Vscroll.Refresh
         FF_Redraw vhWnd
         Return 0
      Case WM_USER + 508 'SelCount
         fp = vfb_Get_Control_Ptr(vhWnd)
         If fp = 0 Then Return 0
         Dim nTV As YFTreeViewDataList Ptr = Cast(Any Ptr, fp->CtlData(0))
         If nTV = 0 Then Return 0
         Return This.ClearDataList(@nTV->Root, nTV->nSel, 2) 'yClear=0清理,=1统计全部,=2统计选择。
      Case WM_USER + 509 '返回Expand
         fp = vfb_Get_Control_Ptr(vhWnd)
         If fp = 0 Then Return 0
         Dim nTV As YFTreeViewDataList Ptr = Cast(Any Ptr, fp->CtlData(0))
         If nTV = 0 Then Return 0
         Dim hitem As YFTreeViewData Ptr = Cast(Any Ptr, nlParam)
         If hitem = 0 Then Return 0
         Return hitem->Expand
      Case WM_USER + 510 '设置Expand
         fp = vfb_Get_Control_Ptr(vhWnd)
         If fp = 0 Then Return 0
         Dim nTV As YFTreeViewDataList Ptr = Cast(Any Ptr, fp->CtlData(0))
         If nTV = 0 Then Return 0
         Dim hitem As YFTreeViewData Ptr = Cast(Any Ptr, nlParam)
         If hitem = 0 Then Return 0
         Dim nExpand As Long = nwParam
         If hitem <> 0 And IsWindow(vhWnd) <> 0 Then
            If SendMessage(vhWnd, WM_USER + 105, Cast(wParam, hitem), IIf(nExpand, 2, 0)) = 0 Then
               hitem->Expand = nExpand
               SendMessage(vhWnd, WM_USER + 104, Cast(wParam, hItem), IIf(nExpand, 2, 0))
               KillTimer(vhWnd, 101)
               SetTimer(vhWnd, 101, 50, NULL) '延迟来设置滚动条和刷新显示列表，避免大量添加数据时比较卡
            End If
         End If
         Return 0
      Case WM_USER + 511 'ExpandEx
         fp = vfb_Get_Control_Ptr(vhWnd)
         If fp = 0 Then Return 0
         Dim nTV As YFTreeViewDataList Ptr = Cast(Any Ptr, fp->CtlData(0))
         If nTV = 0 Then Return 0
         Dim hitem As YFTreeViewData Ptr = Cast(Any Ptr, nlParam)
         If hitem = 0 Then Return 0
         Dim nExpand As Long = nwParam
         ''             0  折叠列表。
         ''             1  折叠列表并删除子项。
         ''             2  展开列表。
         ''             3  如果列表被展开，则折叠该列表；如果该列表被折叠，则展开该列表。
         If hitem->hCount = 0 And hitem->Children = 0 Then Return 0 '这不是目录
         Dim action As Long
         Select Case nExpand
            Case TVE_COLLAPSE '折叠列表
               action = 0
               If hitem->Expand = 0 Then Return 0
               If SendMessage(vhWnd, WM_USER + 105, Cast(wParam, hitem), action) Then Return 0
               hItem->Expand = 0
            Case TVE_COLLAPSERESET '折叠列表并删除子项目
               If hitem->hCount = 0 Then Return 0
               action = 1
               If SendMessage(vhWnd, WM_USER + 105, Cast(wParam, hitem), action) Then Return 0
               hItem->Children = True
               hitem->Expand   = 0
               If IsWindow(vhWnd) <> 0 Then
                  Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(vhWnd)
                  If fp Then
                     Dim nTV As YFTreeViewDataList Ptr = Cast(Any Ptr, fp->CtlData(0))
                     If nTV Then This.ClearDataList(hitem, nTV->nSel, 0)
                  End If
               End If
               hItem->hCount = 0
            Case TVE_EXPAND '展开列表
               If hitem->Expand Then Return 0
               action = 2
               If SendMessage(vhWnd, WM_USER + 105, Cast(wParam, hitem), action) Then Return 0
               hitem->Expand = True
            Case TVE_TOGGLE '切换折叠
               action = 3
               If SendMessage(vhWnd, WM_USER + 105, Cast(wParam, hitem), action) Then Return 0
               hitem->Expand = hitem->Expand = 0
         End Select
         SendMessage(vhWnd, WM_USER + 104, Cast(wParam, hitem), action)
         KillTimer(vhWnd, 101)
         SetTimer(vhWnd, 101, 50, NULL) '延迟来设置滚动条和刷新显示列表，避免大量添加数据时比较卡
         Return 0
      Case WM_USER + 512 'CollapseAllItems() '折叠所有项目列表。
         fp = vfb_Get_Control_Ptr(vhWnd)
         If fp = 0 Then Return 0
         Dim nTV As YFTreeViewDataList Ptr = Cast(Any Ptr, fp->CtlData(0))
         If nTV = 0 Then Return 0
         This.ClearDataList(@nTV->Root, nTV->nSel, 3) 'yClear=0清理,=1统计全部,=2统计选择,=3折叠所有，=4展开所有
         KillTimer(vhWnd, 101)
         SetTimer(vhWnd, 101, 50, NULL) '延迟来设置滚动条和刷新显示列表，避免大量添加数据时比较卡
      Case WM_USER + 513 'ExpandAllItems() '展开所有项目列表。
         fp = vfb_Get_Control_Ptr(vhWnd)
         If fp = 0 Then Return 0
         Dim nTV As YFTreeViewDataList Ptr = Cast(Any Ptr, fp->CtlData(0))
         If nTV = 0 Then Return 0
         This.ClearDataList(@nTV->Root, nTV->nSel, 4) 'yClear=0清理,=1统计全部,=2统计选择,=3折叠所有，=4展开所有
         KillTimer(vhWnd, 101)
         SetTimer(vhWnd, 101, 50, NULL) '延迟来设置滚动条和刷新显示列表，避免大量添加数据时比较卡
      Case WM_USER + 514 'GetChildCount(hItem As YFTreeViewData Ptr) As Long '获取指定项目子级别数量
         fp = vfb_Get_Control_Ptr(vhWnd)
         If fp = 0 Then Return 0
         Dim nTV As YFTreeViewDataList Ptr = Cast(Any Ptr, fp->CtlData(0))
         If nTV = 0 Then Return 0
         Dim hitem As YFTreeViewData Ptr = Cast(Any Ptr, nlParam)
         If hitem = 0 Then Return 0
         Return hitem->hCount
      Case WM_USER + 515 'GetRoot() As YFTreeViewData Ptr '返回根目录项
         fp = vfb_Get_Control_Ptr(vhWnd)
         If fp = 0 Then Return 0
         Dim nTV As YFTreeViewDataList Ptr = Cast(Any Ptr, fp->CtlData(0))
         If nTV = 0 Then Return 0
         Return Cast(LResult, @nTV->Root)
      Case WM_USER + 516 'GetLevel
         fp = vfb_Get_Control_Ptr(vhWnd)
         If fp = 0 Then Return 0
         Dim nTV As YFTreeViewDataList Ptr = Cast(Any Ptr, fp->CtlData(0))
         If nTV = 0 Then Return 0
         Dim hitem As YFTreeViewData Ptr = Cast(Any Ptr, nlParam)
         If hitem = 0 Then Return 0
         Return hitem->Level
      Case WM_USER + 517 'GetChild
         fp = vfb_Get_Control_Ptr(vhWnd)
         If fp = 0 Then Return 0
         Dim nTV As YFTreeViewDataList Ptr = Cast(Any Ptr, fp->CtlData(0))
         If nTV = 0 Then Return 0
         Dim hitem As YFTreeViewData Ptr = Cast(Any Ptr, nlParam)
         If hitem = 0 Then
            hitem = This.GetRoot
            If hitem = 0 Then Return 0
         End If
         If hitem->hCount = 0 Then Return 0
         Return Cast(LResult, hitem->hList(0))
      Case WM_USER + 518 'GetFirstVisible
         fp = vfb_Get_Control_Ptr(vhWnd)
         If fp = 0 Then Return 0
         Dim nTV As YFTreeViewDataList Ptr = Cast(Any Ptr, fp->CtlData(0))
         If nTV = 0         Then Return 0
         If nTV->pCount = 0 Then Return 0
         Dim ah As Long = DpiScaleI(mItemHeight) '行高
         Dim ai As Long '列表框中第一个可见项目
         Dim i  As Long, x As Long, y As Long
         This.Vscroll.hWndForm = fp->hWndParent '.GetParent(vhWnd)
         y  = This.Vscroll.Value
         ai = Int(y / ah)
         If ai < 0 Or ai > nTV->pCount -2 Then Return 0
         Return Cast(LResult, nTV->pList(ai))
      Case WM_USER + 519 'GetLastVisible
         fp = vfb_Get_Control_Ptr(vhWnd)
         If fp = 0 Then Return 0
         Dim nTV As YFTreeViewDataList Ptr = Cast(Any Ptr, fp->CtlData(0))
         If nTV = 0         Then Return 0
         If nTV->pCount = 0 Then Return 0
         Dim ah As Long = DpiScaleI(mItemHeight) '行高
         Dim ai As Long '列表框中第一个可见项目
         Dim i  As Long, x As Long, y As Long
         This.Vscroll.hWndForm = fp->hWndParent '.GetParent(vhWnd)
         y  = This.Vscroll.Value
         ai = Int(y / ah)
         Dim rc As Rect
         GetClientRect(vhWnd, @rc)
         Dim As Long ww = (rc.Right - rc.Left), hh = (rc.Bottom - rc.Top)
         ai += Int(hh / ah)
         If ai < 0 Then Return 0
         If ai > nTV->pCount -2 Then ai = nTV->pCount -1
         Return Cast(LResult, nTV->pList(ai))
      Case WM_USER + 520 'GetLastVisible
         fp = vfb_Get_Control_Ptr(vhWnd)
         If fp = 0 Then Return 0
         Dim nTV As YFTreeViewDataList Ptr = Cast(Any Ptr, fp->CtlData(0))
         If nTV = 0 Then Return 0
         Dim hitem As YFTreeViewData Ptr = Cast(Any Ptr, nlParam)
         If hitem = 0 Then Return 0
         Dim fItem As YFTreeViewData Ptr = hitem->hParent
         If fItem = 0 Then Return 0
         Dim i As Long
         For i = 0 To fItem->hCount -1
            If fItem->hList(i) = hItem Then
               If i < fItem->hCount -1 Then Return Cast(LResult, fItem->hList(i + 1))
               Return 0
            End If
         Next
         Return 0
      Case WM_USER + 521 'GetNextVisible
         fp = vfb_Get_Control_Ptr(vhWnd)
         If fp = 0 Then Return 0
         Dim nTV As YFTreeViewDataList Ptr = Cast(Any Ptr, fp->CtlData(0))
         If nTV = 0 Then Return 0
         Dim hitem As YFTreeViewData Ptr = Cast(Any Ptr, nlParam)
         If hitem = 0       Then Return 0
         If nTV->pCount = 0 Then Return 0
         Dim i As Long
         For i = 0 To nTV->pCount -1
            If nTV->pList(i) = hItem Then
               If i < nTV->pCount -1 Then Return Cast(LResult, nTV->pList(i + 1))
               Return 0
            End If
         Next
         Return 0
      Case WM_USER + 522 '.GetParent
         fp = vfb_Get_Control_Ptr(vhWnd)
         If fp = 0 Then Return 0
         Dim nTV As YFTreeViewDataList Ptr = Cast(Any Ptr, fp->CtlData(0))
         If nTV = 0 Then Return 0
         Dim hitem As YFTreeViewData Ptr = Cast(Any Ptr, nlParam)
         If hitem = 0 Then Return 0
         Return Cast(LResult, hItem->hParent)
      Case WM_USER + 523 'GetPrevSiblin
         fp = vfb_Get_Control_Ptr(vhWnd)
         If fp = 0 Then Return 0
         Dim nTV As YFTreeViewDataList Ptr = Cast(Any Ptr, fp->CtlData(0))
         If nTV = 0 Then Return 0
         Dim hitem As YFTreeViewData Ptr = Cast(Any Ptr, nlParam)
         If hitem = 0 Then Return 0
         Dim fItem As YFTreeViewData Ptr = hitem->hParent
         If fItem = 0 Then Return 0
         Dim i As Long
         For i = 0 To fItem->hCount -1
            If fItem->hList(i) = hItem Then
               If i > 0 Then Return Cast(LResult, fItem->hList(i -1))
               Return 0
            End If
         Next
         Return 0
      Case WM_USER + 524 'GetPrevVisible
         fp = vfb_Get_Control_Ptr(vhWnd)
         If fp = 0 Then Return 0
         Dim nTV As YFTreeViewDataList Ptr = Cast(Any Ptr, fp->CtlData(0))
         If nTV = 0 Then Return 0
         Dim hitem As YFTreeViewData Ptr = Cast(Any Ptr, nlParam)
         If hitem = 0       Then Return 0
         If nTV->pCount = 0 Then Return 0
         Dim i As Long
         For i = 0 To nTV->pCount -1
            If nTV->pList(i) = hItem Then
               If i > 0 Then Return Cast(LResult, nTV->pList(i - 1))
               Return 0
            End If
         Next
         Return 0
      Case WM_USER + 525 'SortChildren
         fp = vfb_Get_Control_Ptr(vhWnd)
         If fp = 0 Then Return 0
         Dim nTV As YFTreeViewDataList Ptr = Cast(Any Ptr, fp->CtlData(0))
         If nTV = 0 Then Return 0
         Dim hitem As YFTreeViewData Ptr = Cast(Any Ptr, nlParam)
         If hitem = 0         Then Return 0
         If hitem->hCount = 0 Then Return 0
         This.QuickSortYFTreeViewData(hitem->hList(), 0, hitem->hCount -1)
         Dim recurse As Long = nwParam
         If recurse Then
            Dim i As Long
            For i = 0 To hItem->hCount -1
               This.SortChildren(hitem->hList(i), recurse)
            Next
         End If
         Return True
         
      Case WM_TIMER
               fp = vfb_Get_Control_Ptr(vhWnd)
               If fp = 0 Then Return -1         
         
         Select Case nwParam
            Case 101 '延迟来设置滚动条和刷新显示列表
               KillTimer(vhWnd, 101)

               Dim nTV As YFTreeViewDataList Ptr = Cast(Any Ptr, fp->CtlData(0))
               If nTV = 0 Then
                  nTV = New YFTreeViewDataList
                  nTV->Root.Expand = 1 '根目录永远展开
                  nTV->nSel        = 0
                  nTV->Root.Level  = -1
                  fp->CtlData(0)   = Cast(Integer, nTV)
               End If
               Dim i As Long, u As Long, zTv As YFTreeViewData Ptr
               '检查出多少个显示
               i           = -1
               nTV->pCount = SetDisplayList(@nTV->Root, nTV->pList(), i)
               If nTV->pCount Then
                  ReDim nTV->pList(nTV->pCount)
                  i = 0
                  u = SetDisplayList(@nTV->Root, nTV->pList(), i)
               End If
               Dim rc As Rect
               GetClientRect(vhWnd, @rc)
               Dim As Long ww = (rc.Right - rc.Left), hh = (rc.Bottom - rc.Top), ah = DpiScaleI(mItemHeight)
               If u * ah > hh Then '显示不够，启用滚动条
                  This.Vscroll.hWndForm = fp->hWndParent '.GetParent(vhWnd)
                  If This.Vscroll.Visible = 0 Then
                     This.Vscroll.Visible     = True
                     This.Vscroll.LargeChange = hh
                     This.Vscroll.nPage       = hh
                  End If
                  This.Vscroll.nMax = u *ah - hh + DpiScaleI(10)
                  ww -= DpiScaleI(10)
               Else
                  This.Vscroll.hWndForm = fp->hWndParent '.GetParent(vhWnd)
                  If This.Vscroll.Visible Then
                     This.Vscroll.Visible = 0
                     This.Vscroll.Value   = 0
                     This.Vscroll.nMax    = 0
                  End If
               End If
               FF_Redraw vhWnd
               This.Vscroll.Refresh
               This.Hscroll.hWndForm = fp->hWndParent '.GetParent(vhWnd)
               This.Hscroll.Move 0, hh - DpiScaleI(10), ww, DpiScaleI(10)+1
               If mNoHScroll = 0 Then This.Hscroll.Refresh
               
            Case 102 '实现快速拖动后，鼠标放开还能滑行一段距离
               If dragYc = 0 Then
                  KillTimer(vhWnd, 102)
               Else
                  This.Vscroll.hWndForm = fp->hWndParent '.GetParent(vhWnd)
                  Dim v As Long = This.Vscroll.Value
                  If dragYc > 0 Then
                     v      += dragYc * DpiScaleI(8)
                     dragYc -= 1
                  Else
                     v      += dragYc * DpiScaleI(8)
                     dragYc += 1
                     
                  End If
                  This.Vscroll.Value = v
                  FF_Redraw vhWnd
                  This.Vscroll.Refresh
                  If mNoHScroll = 0 Then
                     This.Hscroll.hWndForm = fp->hWndParent '.GetParent(vhWnd)
                     This.Hscroll.Refresh
                  End If
               End If
            Case 103 '延迟刷新，大量添加数据时，加快速度
               KillTimer(vhWnd, 103)
               FF_Redraw vhWnd
               This.Vscroll.hWndForm = fp->hWndParent '.GetParent(vhWnd)
               This.Vscroll.Refresh
               If mNoHScroll = 0 Then
                  This.Hscroll.hWndForm = fp->hWndParent '.GetParent(vhWnd)
                  This.Hscroll.Refresh
               End If
               'FF_Redraw vhWnd
         End Select
      Case WM_SIZE
         Dim ww As Long = LoWord(nlParam), hh As Long = HiWord(nlParam)
         fp = vfb_Get_Control_Ptr(vhWnd)
         If fp = 0 Then Return 0
         This.Vscroll.hWndForm = fp->hWndParent '.GetParent(vhWnd)
         This.Vscroll.Move ww - DpiScaleI(10), 0, DpiScaleI(10), hh         
         
         Dim nTV As YFTreeViewDataList Ptr = Cast(Any Ptr, fp->CtlData(0))
         Dim u   As Long
         If nTV Then u = nTV->pCount '多少数据
         Dim ah As Long = DpiScaleI(mItemHeight)
         This.Vscroll.nMax        = u *ah - hh + DpiScaleI(10)
         This.Vscroll.Visible     = u *ah > hh
         This.Vscroll.LargeChange = hh
         This.Vscroll.nPage       = hh
         This.Vscroll.Refresh
         'Print "WM_SIZE",u ,ah,hh,This.Vscroll.nMax 
         If u *ah > hh Then ww -= DpiScaleI(10)
         This.Hscroll.hWndForm = fp->hWndParent '.GetParent(vhWnd)
         If nTV <> 0 AndAlso nTV->MaxWidth > ww Then
            This.Hscroll.nMax        = nTV->MaxWidth - ww + DpiScaleI(20)
            This.Hscroll.LargeChange = ww * 0.7
            This.Hscroll.nPage       = ww
            If mNoHScroll = 0 Then This.Hscroll.Visible = True
         Else
            This.Hscroll.Visible = 0
            This.Hscroll.Value   = 0
         End If
         This.Hscroll.Move 0, hh - DpiScaleI(10), ww, DpiScaleI(10)+1
         
         
      Case WM_USER + 301 '垂直 V滚动条值改变
         FF_Redraw vhWnd
      Case WM_USER + 302 '水平 H滚动条值改变
         FF_Redraw vhWnd
      Case WM_MOUSEWHEEL
         Dim WheelDelta As Long = GET_WHEEL_DELTA_WPARAM(nwParam), MouseFlags As Long = GET_KEYSTATE_WPARAM(nwParam), xPos As Long = GET_X_LPARAM(nlParam), yPos As Long = GET_Y_LPARAM(nlParam)
         'WheelDelta 为旋转的距离，以倍数或分度表示，通常为120（具体看WIN系统设置），正值 120 表示向前旋转，负值 -120 表示向后旋转
          fp = vfb_Get_Control_Ptr(vhWnd)
          If fp = 0 Then Return 0
          This.Vscroll.hWndForm = fp->hWndParent '.GetParent(vhWnd)
         If This.Vscroll.Visible = True Then
            Dim v As Long = This.Vscroll.Value
            v -= DpiScaleI(WheelDelta / 120 * 15)
            This.Vscroll.Value = v
            FF_Redraw vhWnd
         End If
      Case WM_SETFOCUS, WM_KILLFOCUS
         If mFocusLine Then
            FF_Redraw vhWnd
            'This.Vscroll.Refresh
         End If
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
         Dim nTV As YFTreeViewDataList Ptr = Cast(Any Ptr, fp->CtlData(0))
         If nTV = 0 Then Return 0
         Dim As Long xPos = GET_X_LPARAM(nlParam), yPos = GET_Y_LPARAM(nlParam), MouseFlags = nwParam
         This.Vscroll.hWndForm = fp->hWndParent '.GetParent(vhWnd)
         Dim aa As Long = GetAn(nTV, xPos, yPos)
         Dim bb As Long = MouseFlags = 1
         If bb Then
            If dragY2 Then
               This.Vscroll.hWndForm = fp->hWndParent '.GetParent(vhWnd)
               If This.Vscroll.Visible = True Then
                  Dim v As Long = This.Vscroll.Value
                  dragYc = dragY - yPos
                  v      += dragYc
                  This.Vscroll.Value = v
                  dragY = yPos
                  If Abs(dragY2 - dragY) > DpiScaleI(10) Or dragY2 = -9999 Then
                     '当拖动时，不应该显示鼠标在项目上移动的色彩
                     '但经常有人点击项目会打滑造成假拖动，因此设定 DpiScaleI(10) 的范围为不拖动
                     aa     = 0
                     dragY2 = -9999
                  End If
               End If
            End If
            If dragX2 <> 0 And mNoHScroll = 0 Then
               This.Hscroll.hWndForm = fp->hWndParent '.GetParent(vhWnd)
               If This.Hscroll.Visible = True Then
                  Dim v As Long = This.Hscroll.Value
                  v += dragX - xPos
                  This.Hscroll.Value = v
                  dragX = xPos
                  If Abs(dragX2 - dragX) > DpiScaleI(10) Or dragX2 = -9999 Then
                     '当拖动时，不应该显示鼠标在项目上移动的色彩
                     '但经常有人点击项目会打滑造成假拖动，因此设定 DpiScaleI(10) 的范围为不拖动
                     aa     = 0
                     dragX2 = -9999
                  End If
               End If
            End If
            If aa = 0 Then FF_Redraw vhWnd
         End If
         If aa <> kMouse Or kPress <> bb Then
            kMouse = aa
            kPress = bb
            FF_Redraw vhWnd
         End If
         
      Case WM_MOUSELEAVE '处理移出
         kMouse = 0
         kPress = 0
         dragY2 = 0
         dragX2 = 0
         FF_Redraw vhWnd
      Case WM_LBUTTONDOWN

         fp = vfb_Get_Control_Ptr(vhWnd)
         If fp = 0 Then Return 0
         Dim nTV As YFTreeViewDataList Ptr = Cast(Any Ptr, fp->CtlData(0))
         If mFocusLine Then .SetFocus(vhWnd)
         If nTV = 0    Then Return 0
         Dim As Long xPos = GET_X_LPARAM(nlParam), yPos = GET_Y_LPARAM(nlParam), MouseFlags = nwParam
         This.Vscroll.hWndForm = fp->hWndParent '.GetParent(vhWnd)
         Dim aa As Long = GetAn(nTV, xPos, yPos)
         Dim bb As Long = True
         ReleaseCapture '取消鼠标绑定控件
         SetCapture vhWnd '绑定鼠标控件，让鼠标按下拖动到控件外面也能有鼠标移动消息
         dragY  = yPos
         dragY2 = yPos
         dragX  = xPos
         dragX2 = xPos
         dragYc = 0
         KillTimer(vhWnd, 102)
         This.Hscroll.hWndForm = fp->hWndParent '.GetParent(vhWnd)
         If aa <> kMouse Or kPress <> bb Then
            kMouse = aa
            kPress = bb
            FF_Redraw vhWnd
         End If
      Case WM_LBUTTONUP
         
         fp = vfb_Get_Control_Ptr(vhWnd)
         If fp = 0 Then Return 0
         Dim nTV As YFTreeViewDataList Ptr = Cast(Any Ptr, fp->CtlData(0))
         If nTV = 0 Then Return 0
         
         ReleaseCapture '取消鼠标绑定控件
         Dim As Long xPos = GET_X_LPARAM(nlParam), yPos = GET_Y_LPARAM(nlParam), MouseFlags = nwParam
         If dragYc Then
            If Abs(dragYc) > DpiScaleI(1) Then '实现快速拖动后，鼠标放开还能滑行一段距离
               SetTimer(vhWnd, 102, 20, NULL)
            End If
         End If
         dragY2 = 0
         dragY  = 0
         dragX2 = 0
         dragX  = 0
         This.Vscroll.hWndForm = fp->hWndParent '.GetParent(vhWnd)
         Dim aa As Long = GetAn(nTV, xPos, yPos)
         Dim bb As Long
         If aa = kMouse Then
            This.Hscroll.hWndForm = fp->hWndParent '.GetParent(vhWnd)
            Dim x As Long = DpiScaleI(16) - This.Hscroll.Value
            '是否点击在复选框
            If mCheck <> 0 And aa > 0 And xPos < x Then
               Dim u As Long = nTV->pCount '多少数据
               If aa <= u Then
                  nTV->pList(aa -1)->Sel = nTV->pList(aa -1)->Sel = 0
                  FF_Redraw vhWnd
                  SendMessage(vhWnd, WM_USER + 103, Cast(Integer, nTV->pList(aa -1)), nTV->pList(aa -1)->Sel)
               End If
            Else
               '是否点击在展开
               x = DpiScaleI(5) - This.Hscroll.Value
               If aa > 0 And aa <= nTV->pCount Then
                  x += nTV->pList(aa -1)->Level * DpiScaleI(mIndent + 13)
                  If mCheck Then x += DpiScaleI(17)
                  If xPos > x And xPos < x + DpiScaleI(13) Then
                     If nTV->pList(aa -1)->hCount > 0 Or nTV->pList(aa -1)->Children <> 0 Then
                        If SendMessage(vhWnd, WM_USER + 105, Cast(wParam, nTV->pList(aa -1)), IIf(nTV->pList(aa -1)->Expand, 0, 2)) = 0 Then
                           nTV->pList(aa -1)->Expand = nTV->pList(aa -1)->Expand = 0
                           SendMessage(vhWnd, WM_USER + 104, Cast(wParam, nTV->pList(aa -1)), IIf(nTV->pList(aa -1)->Expand, 2, 0))
                           KillTimer(vhWnd, 101)
                           SetTimer(vhWnd, 101, 10, NULL) '延迟来设置滚动条和刷新显示列表，避免大量添加数据时比较卡
                        End If
                     End If
                     Return -1
                  End If
               End If
               '点击了其它地方，选择
               Dim oldIndex As Integer, newIndex As Integer
               oldIndex = Cast(Integer, nTV->nSel)
               If aa > 0 And aa <= nTV->pCount Then newIndex = Cast(Integer, nTV->pList(aa -1))
               If oldIndex <> newIndex Then
                  If SendMessage(vhWnd, WM_USER + 102, oldIndex, newIndex) = 0 Then
                     nTV->nSel = Cast(Any Ptr, newIndex)
                     If aa Then
                        This.Vscroll.hWndForm = fp->hWndParent '.GetParent(vhWnd)
                        Dim v As Long = This.Vscroll.Value, ah As Long = DpiScaleI(mItemHeight)
                        If (aa -1) *ah - v < 1 Then
                           This.Vscroll.Value = (aa -1) *ah -1
                        Else
                           Dim rc As Rect
                           GetClientRect(vhWnd, @rc)
                           Dim As Long ww = (rc.Right - rc.Left), hh = (rc.Bottom - rc.Top)
                           If (aa) *ah > v + hh Then
                              This.Vscroll.Value = (aa) *ah - hh
                           End If
                        End If
                     End If
                     SendMessage(vhWnd, WM_USER + 101, 0, newIndex)
                  End If
               end if
            end If
         End If
         If aa <> kMouse Or kPress <> bb Then
            kMouse = aa
            kPress = bb
            
            FF_Redraw vhWnd
         End If
         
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
      Case WM_LBUTTONDBLCLK
         fp = vfb_Get_Control_Ptr(vhWnd)
         If fp = 0 Then Return 0
         Dim nTV As YFTreeViewDataList Ptr = Cast(Any Ptr, fp->CtlData(0))
         If nTV = 0 Then Return 0
         Dim As Long xPos = GET_X_LPARAM(nlParam), yPos = GET_Y_LPARAM(nlParam), MouseFlags = nwParam
         This.Vscroll.hWndForm = fp->hWndParent '.GetParent(vhWnd)
         Dim aa As Long = GetAn(nTV, xPos, yPos)
         If aa > 0 Then
            Dim u As Long = nTV->pCount '多少数据
            This.Hscroll.hWndForm = fp->hWndParent '.GetParent(vhWnd)
            Dim x As Long = DpiScaleI(16) - This.Hscroll.Value
            If mCheck <> 0 And aa > 0 And xPos < x Then
               '在复选框双击
               DpiScaleF(1)
            Else
               If aa <= u Then
                  aa -= 1
                  x  = DpiScaleI(5)           - This.Hscroll.Value
                  x += nTV->pList(aa)->Level * DpiScaleI(mIndent + 13)
                  If mCheck Then x += DpiScaleI(17)
                  If (xPos > x And xPos < x + DpiScaleI(13)) AndAlso (nTV->pList(aa)->hCount > 0 Or nTV->pList(aa)->Children <> 0) Then
                     '在展开双击
                  Else
                     If nTV->pList(aa)->Children <> 0 Or nTV->pList(aa)->hCount > 0 Then
                        If SendMessage(vhWnd, WM_USER + 105, Cast(wParam, nTV->pList(aa)), IIf(nTV->pList(aa)->Expand, 0, 2)) = 0 Then
                           nTV->pList(aa)->Expand = nTV->pList(aa)->Expand = 0
                           SendMessage(vhWnd, WM_USER + 104, Cast(wParam, nTV->pList(aa)), IIf(nTV->pList(aa)->Expand, 2, 0))
                           KillTimer(vhWnd, 101)
                           SetTimer(vhWnd, 101, 10, NULL) '延迟来设置滚动条和刷新显示列表，避免大量添加数据时比较卡
                        End If
                     End If
                  End If
               End If
            End If
         End If
      Case WM_ERASEBKGND
         Return True '防止擦除背景
         
   End Select
   Function = 0
End Function
Sub Class_YFTreeView.TabPainting(vhWnd As .hWnd) ' 绘画
   Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(vhWnd)
   If fp = 0 Then
      Dim gg As yGDI = yGDI(vhWnd, &HFFFFFF, True) 'WM_PAINT事件里必须用这行初始化 yGDI
      Return
   End If
   
   Dim BColor As Long   = GetCodeColorGDI(fp->BackColor) '背景色
   Dim fColor As Long   = GetCodeColorGDI(fp->ForeColor) '前景色
   Dim gg     As yGDI   = yGDI(vhWnd, BColor, True)      'WM_PAINT事件里必须用这行初始化 yGDI
   Dim dpi    As Single = gg.Dpi
   Dim ww     As Long   = gg.m_Width, hh As Long = gg.m_Height, maxW As Long
   Dim nTV    As YFTreeViewDataList Ptr = Cast(Any Ptr, fp->CtlData(0))
   Dim evv()  As String
   vbSplit(fp->nFont, ",", evv())
   ReDim Preserve evv(5)
   gg.dpi = 1
   If nTV Then
      Dim ah As Long = DpiScaleI(mItemHeight) '行高
      Dim ai As Long '列表框中第一个可见项目
      Dim i  As Long, x As Long, y As Long, u As Long = nTV->pCount, tIndent As Long = mIndent *dpi
      This.Vscroll.hWndForm = fp->hWndParent '.GetParent(vhWnd)
      y = This.Vscroll.Value
      If u * ah > hh Then ww -= 10 *dpi '有滚动条时
      This.Hscroll.hWndForm = fp->hWndParent '.GetParent(vhWnd)
      x = 5 *dpi - This.Hscroll.Value
      gg.SetColor fColor
      ai = Int(y / ah)
      y  = - y + ai *ah
      gg.Pen 0, 0
      gg.Brush mMoveColor
      gg.gpPen 1.5 *dpi, ColorGdiToGDIplue(fColor, 255)
      gg.GpBrush 0
      gg.Font evv(0), ValInt(evv(1)) *dpi, ValInt(evv(2)), ValInt(evv(3)), ValInt(evv(4)), ValInt(evv(5))
      Dim mm As YFTreeViewData Ptr, tx As Long
      Dim As Single ex1, ex2, ex3, ey1, ey2, ey3
      For i = ai To u -1
         mm = nTV->pList(i)
         If mm = 0 Then Exit For
         ''EventProc  As Any Ptr '事件指针
         ''EventIndex As Long    '控件数组
         If EventProc Then
            If EventIndex = -1 Then
               '父窗口，控件窗口，当前数据，xywh，是否选择，鼠标是否在上，鼠标是否按下
               Dim ee As Function(hF As .hWnd, hC As .hWnd, gg As yGDI, nL As YFTreeViewData, x As Long, y As Long, w As Long, h As Long, Sel As Long, kM As Long, kP As Long, ByRef maxW As Long) As LResult
               ee = EventProc
               If ee(.GetParent(vhWnd), vhWnd, gg, *mm, x, y, ww - x, ah, nTV->nSel = mm, i + 1 = kMouse, kPress, maxW) Then Continue For
            Else
               Dim ee As Function(ii As Long, hF As .hWnd, hC As .hWnd, gg As yGDI, nL As YFTreeViewData, x As Long, y As Long, w As Long, h As Long, Sel As Long, kM As Long, kP As Long, ByRef maxW As Long) As LResult
               ee = EventProc
               If ee(fp->Index, .GetParent(vhWnd), vhWnd, gg, *mm, x, y, ww - x, ah, nTV->nSel = mm, i + 1 = kMouse, kPress, maxW) Then Continue For
            End If
         End If
         tx = x + mm->Level * (tIndent + 13 *dpi)
         If nTV->nSel = mm Then
            gg.Brush mSelBack
            gg.SetColor mSelFore
            gg.gpPen 1.5 *dpi, ColorGdiToGDIplue(mSelFore, 255)
         Else
            gg.gpPen 1.5 *dpi, ColorGdiToGDIplue(fColor, 255)
         End If
         If i + 1 = kMouse Or nTV->nSel = mm Then
            gg.DrawFrame 0, y, ww, ah
         End If
         If mCheck Then
            gg.gpBrush
            gg.gpDrawFrame x, ah / 2 -6 *dpi + y, 10 *dpi, 10 *dpi
            If mm->Sel Then
               ex1 = x : ey1 = ah / 2 -4 *dpi + y
               ex2 = 4 *dpi  + x : ey2 = ah / 2 + 2 *dpi + y
               ex3 = 12 *dpi + x : ey3 = ah / 2 -8 *dpi + y
               gg.GpDrawLine ex1, ey1, ex2, ey2
               gg.GpDrawLine ex2, ey2, ex3, ey3
            End If
            gg.Brush mMoveColor
            tx += 17 *dpi
         End If
         If mm->Children Or mm->hCount > 0 Then '是个父目录
            If mm->Expand Then
               ex1 = tx : ey1 = ah / 2 -2 *dpi + y
               ex2 = tx + 4 *dpi : ey2 = ah / 2 + 3 *dpi + y
               ex3 = tx + 8 *dpi : ey3 = ah / 2 -2 *dpi + y
            Else
               ex1 = tx + 3 *dpi : ey1 = ah / 2 -4 *dpi + y
               ex2 = tx + 7 *dpi : ey2 = ah / 2 + y
               ex3 = tx + 3 *dpi : ey3 = ah / 2 + 4 *dpi + y
            End If
            gg.GpDrawLine ex1, ey1, ex2, ey2
            gg.GpDrawLine ex2, ey2, ex3, ey3
            tx += 13 *dpi
         End If
         If mm->IconIndex Then
            Dim icf As Integer = mm->IconIndex
            If mm->Expand <> 0 AndAlso mm->iconExp > 0 Then icf = mm->iconExp
            If icf <= 9999 Then
               If icf >= LBound(vico) And icf <= UBound(vico) Then
                  gg.GpDrawVectorIcon(tx -2 *dpi, ah / 2 -9 *dpi + y, DpiScaleI(16), DpiScaleI(16), vico(icf), IIf(nTV->nSel = mm, VicoColorSel, VicoColor))
               End If
            ElseIf icf <= &HFFFF Then
               gg.Font "iconfont", 12 *dpi '字体图标
               gg.DrawTextS(tx -1 *dpi, y, 20 *dpi, ah, WChr(icf), DT_VCENTER Or DT_SINGLELINE Or DT_NOPREFIX Or DT_WORD_ELLIPSIS)
            Else '图标句柄
               DrawIconEx gg.m_Dc, tx -2 *dpi, ah / 2 -9 *dpi + y, Cast(HICON, icf), DpiScaleI(16), DpiScaleI(16), NULL, NULL, DI_NORMAL
            End If
            gg.Font evv(0), ValInt(evv(1)) *dpi, ValInt(evv(2)), ValInt(evv(3)), ValInt(evv(4)), ValInt(evv(5))
            If mm->ColorText <> -1 Then    gg.SetColor mm->ColorText

            mm->ShowWidth = gg.GetTextWidth(mm->sText) + tx + 19 *dpi - x
            gg.DrawTextS(tx + 19 *dpi, y, ww -20 *dpi - tx, ah, mm->sText, DT_VCENTER Or DT_SINGLELINE Or DT_NOPREFIX Or DT_WORD_ELLIPSIS)
            If mm->ColorText <> -1 Then gg.SetColor fColor
         Else
            If mm->ColorText <> -1 Then gg.SetColor mm->ColorText
            gg.DrawTextS(tx, y, ww - tx, ah, mm->sText, DT_VCENTER Or DT_SINGLELINE Or DT_NOPREFIX Or DT_WORD_ELLIPSIS)
            If mm->ColorText <> -1 Then gg.SetColor fColor
            mm->ShowWidth = gg.GetTextWidth(mm->sText) + tx - x
         End If
         If maxW < mm->ShowWidth Then maxW = mm->ShowWidth
         If mHasLines Then
            '画结构线
            gg.Pen 1, mLinesColor, PS_DOT
            If i > 0 AndAlso (mm->Children Or mm->hCount > 0) Then
               '画父目录的 兄弟上下连接线
               ex1 = x + 4 *dpi + mm->Level * (tIndent + 13 *dpi) : ey1 = ah / 2 -6 *dpi + y
               If mCheck Then ex1 += 17 *dpi
               ey2 = ah / 2 + 6 *dpi + y - ah
               ex2 = 1
               For ii As Long = i -1 To 0 Step -1
                  If nTV->pList(ii) Then
                     If nTV->pList(ii)->Level = mm->Level Then
                        If nTV->pList(ii)->Expand = 0 Or (nTV->pList(ii)->Children = 0 And nTV->pList(ii)->hCount = 0) Then ex2 = 0
                        Exit For
                     end If
                     If nTV->pList(ii)->Level < mm->Level Then
                        ey2 += 4 *dpi
                        ex2 = 0
                        Exit For
                     End If
                  End If
                  ey2 -= ah
                  If ey2 < 0 Then Exit For
               Next
               If ex2 Then gg.DrawLine ex1, ey1, ex1, ey2
            End If
            If mm->Level > 0 Then
               ex1 = x + mm->Level * (tIndent + 13 *dpi) -3 *dpi : ey1 = ah / 2 + y
               If mCheck Then ex1 += 17 *dpi
               ex2 = ex1 - (tIndent + 13 *dpi) + 7 *dpi : ey2 = ey1
               'If mm->Level=1 Then ex2 += 2 *dpi
               ex3 = ex2
               ey3 = ah / 2 + 6 *dpi + y - ah
               For ii As Long = i -1 To 0 Step -1
                  If nTV->pList(ii) Then
                     If nTV->pList(ii)->Level = mm->Level Then
                        ey3 -= 4 *dpi
                        Exit For
                     end If
                     If nTV->pList(ii)->Level < mm->Level Then
                        'ey3 += 4 *dpi
                        Exit For
                     End If
                  End If
                  ey3 -= ah
                  If ey3 < 0 Then Exit For
               Next
               gg.DrawLine ex1, ey1, ex2, ey2
               gg.DrawLine ex2, ey2, ex3, ey3
            End If
            gg.Pen 0, 0
         End If
         y += ah
         If nTV->nSel = mm Then
            gg.Brush mMoveColor
            gg.SetColor fColor
            gg.gpPen 1.5 *dpi, ColorGdiToGDIplue(fColor, 255)
         End If
         If mGridLines Then
            gg.Pen 1, mLinesColor
            gg.DrawLine 0, y -1, ww, y -1
            gg.Pen 0, 0
         End If
         
         If y > hh Then Exit For
      Next
      
      If maxW <> nTV->MaxWidth Then
         nTV->MaxWidth         = maxW
         This.Hscroll.hWndForm = fp->hWndParent '.GetParent(vhWnd)
         If maxW > ww Then
            '超出显示范围
            'This.Hscroll.Value   = 0
            This.Hscroll.nMax        = maxW - ww + 20 *dpi
            This.Hscroll.LargeChange = ww   * 0.7
            This.Hscroll.nPage       = ww
            This.Hscroll.move 0, hh -10 *dpi, ww, 10 *dpi+1
            If mNoHScroll = 0 Then This.Hscroll.Visible = True
         Else
            '未超出显示范围
            If This.Hscroll.Visible Then
               This.Hscroll.Visible = 0
               This.Hscroll.Value   = 0
               This.Hscroll.nMax    = 0
            End If
         End If
         This.Hscroll.Refresh
      End If
   End If
   If mFocusLine Then
      If GetFocus() = vhWnd Then
         If maxW > ww And mNoHScroll = 0 Then hh -= 10 *dpi
         gg.Pen 1, mSelBack
         gg.Brush
         gg.DrawFrame 0, 0, ww, hh
      End If
   End If
   
End Sub
Function Class_YFTreeView.SetDisplayList(zTv As YFTreeViewData Ptr, DList() As YFTreeViewData Ptr, ByRef di As Long) As Long '设置显示列表，递归调用，返回总数量
   If zTv = 0 Then Return 0
   Dim ju As Long, i As Long
   Dim u  As Long = UBound(zTv->hList)
   If u = -1 Or zTv->hCount -1 > u Then Return 0
   For i = 0 To zTv->hCount -1
      ju += 1
      If di > -1 Then '当DI=-1 是统计数量，是为了先统计数量，然后 rdim DList(**) 避免频繁分配数组销毁大量时间。
         DList(di) = zTv->hList(i)
         di        += 1
      End If
      If zTv->hList(i)->Expand <> 0 Then ju += This.SetDisplayList(zTv->hList(i), DList(), di)
   Next
   Function = ju
End Function
Function Class_YFTreeView.GetAn(nTv As YFTreeViewDataList Ptr, xPos As Long, yPos As Long) As Long
   '获取鼠标在什么按钮
   Dim u As Long = nTv->pCount '列表数据组有多少个数据
   If u = 0 Then Return 0
   Dim y  As Long = This.Vscroll.Value
   Dim ah As Long = DpiScaleI(mItemHeight) '行高
   Dim i  As Long = Int((yPos + y) / ah) + 1
   If i > u Then i = 0
   Function = i
End Function
Function Class_YFTreeView.AddItem(hParent As YFTreeViewData Ptr, TheText As WString, DataValue As Long = 0, nIco As UInteger = 0, iconExp As UInteger = 0, Children As Long = 0, ColorText As Long = -1, ColorBack As Long = -1, Sel As Long = 0) As YFTreeViewData Ptr
   '父项句柄(根节点=0),文本,附加值,正常图标,展开图标,是父项目,图标颜色,文本颜色,文本背景,选择，返回创建的项目的句柄 （字体图标值，=0不显示图标，1-&HFFFF 表示字体图标 字体名是“iconfont”，由主软件先加载字体 ，其它值是图标句柄。）
   If IsWindow(hWndControl) = 0 Then Return 0
   Dim nn As YFTreeViewData
   nn.hParent   = hParent '父目录句柄，=0 表示根目录
   nn.Level     = 0       '项目的级别。根项被假定为零级。
   nn.sText     = TheText
   nn.IconIndex = nIco
   nn.iconExp   = iconExp
   nn.DataValue = DataValue
   nn.ColorText = ColorText
   nn.ColorBack = ColorBack
   nn.Sel       = Sel
   nn.Children  = Children
   Function     = Cast(Any Ptr, SendMessage(hWndControl, WM_USER + 501, 0, Cast(lParam, @nn)))
End Function
Function Class_YFTreeView.InsertItem(item As YFTreeViewData Ptr, TheText As WString, DataValue As Long = 0, nIco As UInteger = 0, iconExp As UInteger = 0, Children As Long = 0, ColorText As Long = -1, ColorBack As Long = -1, Sel As Long = 0) As YFTreeViewData Ptr
   If IsWindow(hWndControl) = 0 Then Return 0
   Dim nn As YFTreeViewData
   nn.hParent   = item '父目录句柄，=0 表示根目录
   nn.Level     = 0    '项目的级别。根项被假定为零级。
   nn.sText     = TheText
   nn.IconIndex = nIco
   nn.iconExp   = iconExp
   nn.DataValue = DataValue
   nn.ColorText = ColorText
   nn.ColorBack = ColorBack
   nn.Sel       = Sel
   nn.Children  = Children
   Function     = Cast(Any Ptr, SendMessage(hWndControl, WM_USER + 501, 1, Cast(lParam, @nn)))
End Function
Property Class_YFTreeView.HasLines() As Long '返回/设置  使用线条显示项目的层次结构
   Return mHasLines
End Property
Property Class_YFTreeView.HasLines(nValue As Long)
   mHasLines = nValue
   FF_Redraw hWndControl
End Property
Property Class_YFTreeView.ItemHeight() As Long '返回属性
   If IsWindow(hWndControl) = 0 Then Return 0
   Return mItemHeight
End Property
Property Class_YFTreeView.ItemHeight(nValue As Long) '给属性赋值
   If IsWindow(hWndControl) = 0 Then Return
   mItemHeight = nValue
   Dim rc As Rect
   GetClientRect(hWndControl, @rc)
   Dim As Long ww = (rc.Right - rc.Left), hh = (rc.Bottom - rc.Top)
   This.Vscroll.hWndForm =.GetParent(hWndControl) 
   This.Vscroll.nMin     = 0
   'This.Vscroll.Frame =True
   This.Vscroll.SmallChange = DpiScaleI(3)
   This.Vscroll.LargeChange = hh
   This.Vscroll.nPage       = hh
   This.Vscroll.Move ww - DpiScaleI(10), 0, DpiScaleI(10), hh
   This.Vscroll.Refresh
   
End Property
Property Class_YFTreeView.TopIndex() As YFTreeViewData Ptr '返回/设置 列表框中第一个可见项目(从零开始的索引)。
   If IsWindow(hWndControl) = 0 Then Return 0
   Property = Cast(Any Ptr, SendMessage(hWndControl, WM_USER + 506, 0, 0))
End Property
Property Class_YFTreeView.TopIndex(hItem As YFTreeViewData Ptr)
   If IsWindow(hWndControl) = 0 Then Return
   SendMessage(hWndControl, WM_USER + 507, 0, Cast(lParam, hItem))
End Property
Function Class_YFTreeView.SelCount() As Long '
   If IsWindow(hWndControl) = 0 Then Return 0
   Function = SendMessage(hWndControl, WM_USER + 508, 0, 0)
End Function
Function Class_YFTreeView.DeleteItem(hItem As YFTreeViewData Ptr) As BOOLEAN '从树视图中删除项节点。如果成功返回 TRUE 否则为 FALSE
   If IsWindow(hWndControl) = 0 Then Return 0
   Function = SendMessage(hWndControl, WM_USER + 504, 0, Cast(lParam, hItem))
End Function
Function Class_YFTreeView.DeleteAllItems() As BOOLEAN
   If IsWindow(hWndControl) = 0 Then Return 0
   Function = SendMessage(hWndControl, WM_USER + 503, 0, 0)
End Function
Property Class_YFTreeView.MoveColor() As Long '返回属性
   Return mMoveColor
End Property
Property Class_YFTreeView.MoveColor(bValue As Long) '给属性赋值
   mMoveColor = bValue
   FF_Redraw hWndControl '刷新控件
   
End Property
Property Class_YFTreeView.BackColor() As Long '返回/设置背景色： RGB 颜色值(用 BGR(r, g, b) 获取)
   Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(hWndControl)
   If fp Then
      Dim cc As Long = GetCodeColorGDI(fp->BackColor)
      If cc = -1 Then cc = GetSysColor(COLOR_BTNFACE)
      Return cc
   End If
End Property
Property Class_YFTreeView.BackColor(nColor As Long)
   If IsWindow(hWndControl) Then
      Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(hWndControl)
      If fp Then
         fp->BackColor = nColor
         FF_Redraw hWndControl '刷新控件
      End If
   End If
End Property
Property Class_YFTreeView.ForeColor() As Long '返回/设置前景色： RGB 颜色值(用 BGR(r, g, b) 获取)
   Dim fp As FormControlsPro_TYPE ptr = vfb_Get_Control_Ptr(hWndControl)
   if fp then
      Dim cc As Long = GetCodeColorGDI(fp->ForeColor)
      if cc = -1 then cc = GetSysColor(COLOR_BTNTEXT)
      Return cc
   end if
End Property
Property Class_YFTreeView.ForeColor(nColor As Long)
   If IsWindow(hWndControl) Then
      Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(hWndControl)
      if fp then
         fp->ForeColor = nColor
         FF_Redraw hWndControl '刷新控件
      End If
   End If
End Property
Property Class_YFTreeView.SelFore() As Long '返回属性
   Return mSelFore
End Property
Property Class_YFTreeView.SelFore(nColor As Long) '给属性赋值
   mSelFore = nColor
   FF_Redraw hWndControl
End Property
Property Class_YFTreeView.SelBack() As Long '返回属性
   Return mSelBack
End Property
Property Class_YFTreeView.SelBack(nColor As Long) '给属性赋值
   mSelBack = nColor
   FF_Redraw hWndControl
End Property
Property Class_YFTreeView.ScrollFore() As Long '返回属性
   Return This.Vscroll.ForeColor
End Property
Property Class_YFTreeView.ScrollFore(nColor As Long) '给属性赋值
   This.Vscroll.ForeColor = nColor
   This.Hscroll.ForeColor = nColor
End Property
Property Class_YFTreeView.ScrollBack() As Long '返回属性
   Return This.Vscroll.BackColor
End Property
Property Class_YFTreeView.ScrollBack(nColor As Long) '给属性赋值
   This.Vscroll.BackColor = nColor
   This.Hscroll.BackColor = nColor
End Property
Property Class_YFTreeView.ScrollMove() As Long '返回属性
   Return This.Vscroll.MoveColor
End Property
Property Class_YFTreeView.ScrollMove(nColor As Long) '给属性赋值
   This.Vscroll.MoveColor = nColor
   This.Hscroll.MoveColor = nColor
End Property
Property Class_YFTreeView.FocusLine() As Boolean '返回属性
   Return mFocusLine
End Property
Property Class_YFTreeView.FocusLine(bValue As Boolean) '给属性赋值
   mFocusLine = bValue
   FF_Redraw hWndControl
End Property
Property Class_YFTreeView.NoHScroll() As Long '禁用控件中的水平滚动。控件不会显示水平滚动条，而且不会发生水平滚动。{=.True.False}
   Return mNoHScroll
End Property
Property Class_YFTreeView.NoHScroll(bValue As Long) '
   mNoHScroll = bValue
   If IsWindow(hWndControl) Then
      This.Hscroll.hWndForm = .GetParent(hWndControl)
      If mNoHScroll Then
         
      Else
         If This.Hscroll.Visible Then
            This.Hscroll.Visible = 0
            This.Hscroll.Value   = 0
         End If
      End If
      FF_Redraw hWndControl
   End If
End Property

Property Class_YFTreeView.Check() As Long '返回/设置 是否显示复选框
   Return mCheck
End Property
Property Class_YFTreeView.Check(bValue As Long) '
   mCheck = bValue
   FF_Redraw hWndControl
End Property
Property Class_YFTreeView.GridLines() As Long '返回属性
   Return mGridLines
End Property
Property Class_YFTreeView.GridLines(bValue As Long) '给属性赋值
   mGridLines = bValue
   FF_Redraw hWndControl
End Property
Property Class_YFTreeView.LinesColor() As Long '返回属性
   Return mLinesColor
End Property
Property Class_YFTreeView.LinesColor(bValue As Long) '给属性赋值
   mLinesColor = bValue
   FF_Redraw hWndControl
End Property
Property Class_YFTreeView.Indent() As Long '返回属性
   Property = mIndent
End Property
Property Class_YFTreeView.Indent(bValue As Long) '给属性赋值
   mIndent = bValue
   FF_Redraw hWndControl
End Property
Sub Class_YFTreeView.SetEventProc(tMsg as String, Index As Long, pProc As Any Ptr) '
   EventIndex = Index '用来表示控件数组，没数组就是-1
   select Case tMsg
      Case "OWNERDRAW"
         EventProc = pProc
      Case "ITEMDELETE"
         EventProc2 = pProc
   end select
End Sub
Function Class_YFTreeView.GetCount() As Long '检索组合框列表框中的项目数。
   If IsWindow(hWndControl) = 0 Then Return 0
   Return SendMessage(hWndControl, WM_USER + 505, 0, 0)
End Function
Property Class_YFTreeView.Selection() As YFTreeViewData Ptr '
   If IsWindow(hWndControl) = 0 Then Return 0
   Return Cast(Any Ptr, SendMessage(hWndControl, WM_USER + 502, 0, 0))
End Property
Property Class_YFTreeView.Selection(hItem As YFTreeViewData Ptr)
   '设置当前选择
   If IsWindow(hWndControl) = 0 Then Return
   SendMessage(hWndControl, WM_USER + 502, 0, Cast(lParam, hitem))
End Property
Function Class_YFTreeView.FindDataList(zTv As YFTreeViewData Ptr, nFind As YFTreeViewData Ptr, Motion As Long) As Long '查找数据，递归调用，找到返回 非0，并且相关父目录设置展开，没找到返回0，
   'Motion=1相关父目录设置展开 Motion=2删除
   If zTv = 0 Then Return 0
   Dim i As Long, u As Long = zTv->hCount -1
   If u = -1 Then Return 0
   For i = 0 To u
      If zTv->hList(i) = nFind Then
         If Motion = 2 Then '2删除
            If IsWindow(hWndControl) <> 0 Then
               Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(hWndControl)
               If fp Then
                  Dim nTV As YFTreeViewDataList Ptr = Cast(Any Ptr, fp->CtlData(0))
                  'PrintA "FindDataList" ,nTV->nSel
                  If nTV Then This.ClearDataList(nFind, nTV->nSel, 0) '清除子项目
               End If
            End If
            Dim ii As Long
            If i < u Then
               For ii = i To u -1
                  zTv->hList(ii) = zTv->hList(ii + 1)
               Next
            End If
            zTv->hList(u) = 0
            zTv->hCount   -= 1
            If EventProc2 Then
               If IsWindow(hWndControl) Then
                  If EventIndex = -1 Then
                     '父窗口，控件窗口，当前数据，xywh，是否选择，鼠标是否在上，鼠标是否按下
                     Dim ee As Sub(hF As .hWnd, hC As .hWnd, hItem As YFTreeViewData)
                     ee = EventProc2
                     ee(.GetParent(hWndControl), hWndControl, *nFind)
                  Else
                     Dim ee As Sub(ii As Long, hF As .hWnd, hC As .hWnd, hItem As YFTreeViewData)
                     ee = EventProc2
                     Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(hWndControl)
                     If fp Then ee(fp->Index, .GetParent(hWndControl), hWndControl, *nFind)
                  End If
               End If
            End If
            
            Delete nFind
         ElseIf Motion = 1 Then
            zTv->Expand = 1
         End If
         Return 1
      Else
         If This.FindDataList(zTv->hList(i), nFind, Motion) Then
            If Motion = 1 Then zTv->Expand = 1
            Return 1
         End If
      End If
   Next
   Function = 0
End Function
Function Class_YFTreeView.GetTopY() As Long
   If IsWindow(hWndControl) = 0 Then Return 0
   This.Vscroll.hWndForm = .GetParent(hWndControl)
   Dim y As Long = This.Vscroll.Value
   Function = - y
   Dim ai As Long = Int(y / DpiScaleI(mItemHeight))
   If ai < 0 Then ai = 0
   Function = - y + ai *DpiScaleI(mItemHeight)
End Function
Property Class_YFTreeView.Expand(hItem As YFTreeViewData Ptr) As BOOLEAN '返回/设置 展开或折叠要显示/隐藏子节点的节点。如果成功返回 TRUE 否则为 FALSE {=.True.False}
   If IsWindow(hWndControl) = 0 Then Return 0
   Property = SendMessage(hWndControl, WM_USER + 509, 0, Cast(lParam, hItem))
   
End Property
Property Class_YFTreeView.Expand(hItem As YFTreeViewData Ptr, nExpand As BOOLEAN)
   If IsWindow(hWndControl) = 0 Then Return
   SendMessage(hWndControl, WM_USER + 510, nExpand, Cast(lParam, hItem))
End Property
Sub Class_YFTreeView.ExpandEx(hItem As YFTreeViewData Ptr, nExpand As Long) '更多功能， {2.TVE_COLLAPSE 折叠列表。.TVE_COLLAPSERESET 折叠列表并删除子项目。.TVE_EXPAND 展开列表.TVE_TOGGLE 切换折叠
   If IsWindow(hWndControl) = 0 Then Return
   SendMessage(hWndControl, WM_USER + 511, nExpand, Cast(lParam, hItem))
End Sub
Sub Class_YFTreeView.CollapseAllItems() '折叠所有项目列表。
   If IsWindow(hWndControl) <> 0 Then
      SendMessage(hWndControl, WM_USER + 512, 0, 0)
   End If
End Sub
Sub Class_YFTreeView.ExpandAllItems() '展开所有项目列表。
   If IsWindow(hWndControl) <> 0 Then
      SendMessage(hWndControl, WM_USER + 513, 0, 0)
   End If
End Sub
Function Class_YFTreeView.GetVisibleCount() As Long '可以完全可见的项目数，就是可以显示多少行。
   If IsWindow(hWndControl) = 0 Then Return 0
   Dim ah As Long = DpiScaleI(mItemHeight) '行高
   Dim rc As Rect
   GetClientRect(hWndControl, @rc)
   Dim As Long ww = (rc.Right - rc.Left), hh = (rc.Bottom - rc.Top)
   Function = Int(hh / ah)
End Function
Function Class_YFTreeView.GetChildCount(hItem As YFTreeViewData Ptr) As Long '获取指定项目子级别数量
   If IsWindow(hWndControl) = 0 Then Return 0
   Function = SendMessage(hWndControl, WM_USER + 514, 0, Cast(lParam, hItem))
End Function
Function Class_YFTreeView.GetRoot() As YFTreeViewData Ptr '返回根目录项，根不参与显示，其子列表项目是顶层项目，成功则返回该项目的句柄，否则返回NULL。
   If IsWindow(hWndControl) = 0 Then Return 0
   Function = Cast(Any Ptr, SendMessage(hWndControl, WM_USER + 515, 0, 0))
End Function
Function Class_YFTreeView.GetLevel(hItem As YFTreeViewData Ptr) As Long '返回项目的级别。根项被假定为零级。
   If IsWindow(hWndControl) = 0 Then Return 0
   Function = SendMessage(hWndControl, WM_USER + 516, 0, Cast(lParam, hItem))
End Function
Function Class_YFTreeView.GetChild(hItem As YFTreeViewData Ptr) As YFTreeViewData Ptr
   If IsWindow(hWndControl) = 0 Then Return 0
   Function = Cast(Any Ptr, SendMessage(hWndControl, WM_USER + 517, 0, Cast(lParam, hItem)))
End Function
Function Class_YFTreeView.GetFirstVisible() As YFTreeViewData Ptr '树视图控件窗口中检索第一个可见项目。 如果成功，则返回该项目的句柄，否则返回NULL。
   If IsWindow(hWndControl) = 0 Then Return 0
   Function = Cast(Any Ptr, SendMessage(hWndControl, WM_USER + 518, 0, 0))
End Function
Function Class_YFTreeView.GetLastVisible() As YFTreeViewData Ptr
   If IsWindow(hWndControl) = 0 Then Return 0
   Function = Cast(Any Ptr, SendMessage(hWndControl, WM_USER + 519, 0, 0))
End Function
Function Class_YFTreeView.GetNextSiblin(hItem As YFTreeViewData Ptr) As YFTreeViewData Ptr
   If IsWindow(hWndControl) = 0 Then Return 0
   Function = Cast(Any Ptr, SendMessage(hWndControl, WM_USER + 520, 0, Cast(lParam, hItem)))
End Function
Function Class_YFTreeView.GetNextVisible(hItem As YFTreeViewData Ptr) As YFTreeViewData Ptr
   If IsWindow(hWndControl) = 0 Then Return 0
   Function = Cast(Any Ptr, SendMessage(hWndControl, WM_USER + 521, 0, Cast(lParam, hItem)))
End Function
Function Class_YFTreeView.GetParent(hItem As YFTreeViewData Ptr) As YFTreeViewData Ptr
   If IsWindow(hWndControl) = 0 Then Return 0
   Function = Cast(Any Ptr, SendMessage(hWndControl, WM_USER + 522, 0, Cast(lParam, hItem)))
End Function
Function Class_YFTreeView.GetPrevSiblin(hItem As YFTreeViewData Ptr) As YFTreeViewData Ptr
   If IsWindow(hWndControl) = 0 Then Return 0
   Function = Cast(Any Ptr, SendMessage(hWndControl, WM_USER + 523, 0, Cast(lParam, hItem)))
End Function
Function Class_YFTreeView.GetPrevVisible(hItem As YFTreeViewData Ptr) As YFTreeViewData Ptr
   If IsWindow(hWndControl) = 0 Then Return 0
   Function = Cast(Any Ptr, SendMessage(hWndControl, WM_USER + 524, 0, Cast(lParam, hItem)))
End Function
Function Class_YFTreeView.SortChildren(hItem As YFTreeViewData Ptr, recurse As BOOLEAN) As BOOLEAN
   If IsWindow(hWndControl) = 0 Then Return 0
   Function = SendMessage(hWndControl, WM_USER + 524, recurse, Cast(lParam, hItem))
End Function
'数组快速排序 (递归算法) 顺序，从小到大
Sub Class_YFTreeView.QuickSortYFTreeViewData(Arr() As YFTreeViewData Ptr, ByVal LB As Long, ByVal UB As Long) '快速排序算法
   Dim As Long M1, M2, Tmp
   Dim Piv As YFTreeViewData Ptr '<- 调整类型在这里，当切换到不同于Long的东西
   
   If UB - LB = 1 Then
      M1 = LB : Goto there4
   Else
      Tmp = (LB + UB) \ 2
      If Arr(Tmp)->sText = Arr(LB)->sText Then
         
         M2  = UB
         Tmp = LB
         Do
            Tmp = Tmp + 1
            If Tmp > M2 Then Goto there3
         Loop Until Arr(Tmp)->sText <> Arr(LB)->sText
      End If
   End If
   
   M1  = LB
   M2  = UB
   Piv = Arr(Tmp) '创建数据透视元素
   
   Do
      Do While (Arr(M1)->sText < Piv->sText)
         M1 = M1 + 1
      Loop
      Do While (Arr(M2)->sText > Piv->sText)
         M2 = M2 - 1
      Loop
      
      If M1 <= M2 Then
         'Tmp = Arr(M1): Arr(M1) = Arr(M2): Arr(M2) = Tmp 'swap
         Swap Arr(M1), Arr(M2)
         M1 = M1 + 1
         M2 = M2 - 1
      End If
   Loop Until M1 > M2
   
   If LB < M2 Then This.QuickSortYFTreeViewData Arr(), LB, M2
   If M1 < UB Then This.QuickSortYFTreeViewData Arr(), M1, UB
   Exit Sub
   there3 : 
   For M1 = LB + 1 To UB - 1
      If Arr(M1)->sText <> Arr(LB)->sText Then Exit For
   Next M1
   
   If M1 < UB - 1 Then
      This.QuickSortYFTreeViewData Arr(), M1, UB
   ElseIf M1 < UB Then
      there4 : 
      If Arr(M1)->sText > Arr(UB)->sText Then Swap Arr(M1), Arr(UB) '  Tmp = Arr(M1): Arr(M1) = Arr(UB): Arr(UB) = Tmp
   Else
      If Arr(UB)->sText < Arr(LB)->sText Then Swap Arr(LB), Arr(UB) ' Tmp = Arr(LB): Arr(LB) = Arr(UB): Arr(UB) = Tmp
   End If
End Sub



