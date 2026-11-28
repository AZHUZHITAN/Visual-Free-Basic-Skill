'控件类
W9RegisterClass("YFtable")
#include Once "YFscroll\ClsYFscroll_e.inc"
#include Once "TextBox\ClsTextBox_e.inc"

Type YFtableDataText '数据
   IconIndex As UInteger '图标索引，0=不显示图标，1--9999=矢量图标字符  10000-&HFFFF 表示字体图标 字体名是“iconfont”，由主软件先加载字体 ，其它值是图标位图句柄。
   sText     As StringW  'W文本数据 ，销毁时写代码简单点
   ColorText As Long = -1 'GDI色 文字显示的颜色，-1时显示控件前景色
   ColorBack As Long = -1 'GDI色 背景色，-1时默认背景色
   x         As Long '位置是显示时赋值的，用于鼠标点击和移动判断
   w         As Long
End Type
Type YFtableData '数据
   zData(Any)       As YFtableDataText
   ColumnWidth(Any) As Single  '列表宽度, >0 为实际数值宽度 <0 为窗口宽度的比例
   DataValue        As Integer '用户附加数据
   ColorText        As Long = -1 'GDI色 文字显示的颜色，-1时显示控件前景色  ,当前行的整行 颜色
   ColorBack        As Long = -1 'GDI色 背景色，-1时默认背景色 ,当前行的整行 颜色
   Sel              As Long '是否被选择{=.True.False}
   y                As Long '本行显示位置 显示时赋值
   h                As Long '本行显示高度 显示时赋值，=0时未显示，就按照 行高算
   
End Type
Type Class_YFtable Extends Class_Control
   Private : '私有区
   kMouse         As Long '鼠标在那个按钮上，0表示不在按钮上，xy
   kPress         As Long '鼠标是不是按下
   dragY          As Long '拖动时的鼠标位置
   dragY2         As Long '拖动时的鼠标位置
   dragX          As Long '拖动时的鼠标位置
   dragX2         As Long '拖动时的鼠标位置
   dragYc         As Long '拖动延续
   mItemHeight    As Long '行高
   mMoveColor     As Long '鼠标在项目上移动时的底色
   mGapFore       As Long '隔行文字色（双数行， 2 4 6 8 等行的颜色）
   mGapBack       As Long '隔行背景色（双数行， 2 4 6 8 等行的颜色）
   mSelFore       As Long '选择项目的文字色
   mSelBack       As Long '选择项目的背景色
   mTopFore       As Long '第一行文字色
   mTopBack       As Long '第一行背景色
   mLeftFore      As Long '第一列文字色
   mLeftBack      As Long '第一列背景色
   mTopLock       As Long '锁定第一行固定不动，当成表格头
   mLeftLock      As Long '锁定第一列固定不动，当成如行号一样使用
   mWordBreak     As Long '是否自动换行，当表格宽度不够显示文字后，自动回到下一行显示
   mFrameColor    As Long
   mFocusColor    As Long
   mCheck         As Long    '是否显示复选框
   mGridLines     As Long    '是否显示网格线
   mLinesColor    As Long    '网格线颜色
   mFullRowSelect As Long    ' 选择整行
   mEditable      As Long    '双击，可以编辑内容
   EventProc      As Any Ptr '事件指针
   EventIndex     As Long    '控件数组
   TooltipWnd     As .hWnd   '工具提示窗口，为显示不全的列表提供工具提示全部内容
   TooltipI       As Long    '正在提示的那个列表索引
   Mutex          As Any Ptr '用于同步线程执行的互斥体，避免多线程操作控件时发生数据破坏。
   sColumnX(100)  As Long    '显示时储存宽度位置，用于判断鼠标移动到上面可以显示指针 0--99 为100个列，第100为列数量
   sSor           As Long    '鼠标指针状态备份
   xysx           As Long    '需要刷新
   Declare Function GetAn(fp As FormControlsPro_TYPE Ptr, xPos As Long, yPos As Long) As Long '根据鼠标位置，返回按钮，0表示不在按钮上，1开始在按钮上。包含 XY
   Declare Sub TabPainting(vhWnd As .hWnd) ' 绘画（控件自用）
   Public : '公共区
   Declare Constructor
   Declare Destructor
   VicoColor    As String '用于矢量图标的颜色显示，为 GDI+的16进制列表，用豆号分割，如："FF000000,FFFF0000" ,不设置为图标原始颜色。通常用于统一显示主题颜色，设置后需要加个刷新代码才立即显示新效果。
   VicoColorSel As String '用于矢量图标选择状态下的颜色显示，为 GDI+的16进制列表，用豆号分割，如："FF000000,FFFF0000" ,不设置为图标原始颜色。通常用于统一显示主题颜色，设置后需要加个刷新代码才立即显示新效果。
   Vico(Any)    As String '矢量图标字符串列表，UTF8格式（无中文可以忽视，有中文才转换）索引从 1 开始 到 9999 ，0 表示不使用图标
   Declare Function AddItem(sText As Wstring, IconIndex As UInteger = 0, DataValue As Integer = 0, ColorText As Long = -1, Sel As Long = 0, ColorBack As Long = -1) As Long '新增项目，包括当前行的颜色，文字多列用 wchr(1) 分割，返回新添加的索引（从0开始）,失败返回 -1 ，例：YFtable1.AddItem(!"序号\&H01时间\&H01计次\&H01类型)   图标索引，0=不显示图标，1--9999=矢量图标字符  10000-&HFFFF 表示字体图标 字体名是“iconfont”，由主软件先加载字体 ，其它值是图标位图句柄。
   Declare Function InsertItem(yIndex As Long, TheText As Wstring, IconIndex As UInteger = 0, DataValue As Integer = 0, ColorText As Long = -1, Sel As Long = 0, ColorBack As Long = -1) As Long '插入项目，包括当前行的颜色，文字多列用 wchr(1) 分割，返回新添加的索引（从0开始）,失败返回CB_ERR 例：YFtable1.InsertItem(0,!"序号\&H01时间\&H01计次\&H01类型)   图标索引，0=不显示图标，1--9999=矢量图标字符  10000-&HFFFF 表示字体图标 字体名是“iconfont”，由主软件先加载字体 ，其它值是图标位图句柄。
   Declare Property List(yIndex As Long) As StringW '返回/设置项目文本，一整行文本，多列会用 wchr(1) 来分割
   Declare Property List(yIndex As Long, sText As Wstring)
   Declare Function ListCount() As Long '检索框列表框中的项目数。
   Declare Property ListIndex() As Long '返回/设置 当前y项目
   Declare Property ListIndex(yIndex As Long)
   Declare Property ListIndexXY() As Long '返回/设置 当前xy项目 xx = LoWord(rr)-1, yy = HiWord(rr)-1 | MAKELONG(xx+1, yy+1)
   Declare Property ListIndexXY(xyIndex As Long)
   Declare Property Item(yIndex As Long) As YFtableData '返回/设置 yIndex行的 数据
   Declare Property Item(yIndex As Long, nData As YFtableData)
   Declare Function ItemGetIcon(yIndex As Long, xIndex As Long) As UInteger '返回row行,col列 字体图标值，=0不显示图标，1-&HFFFF 表示字体图标（字体名是“iconfont”，由主软件先加载字体）其它值是图标句柄
   Declare Sub ItemSetIcon(yIndex As Long, xIndex As Long, nIcon As UInteger) '设置row行,col列 字体图标值，=0不显示图标，1-&HFFFF 表示字体图标（字体名是“iconfont”，由主软件先加载字体）其它值是图标句柄
   Declare Property ItemData(nIndex As Long) As Integer '返回/设置指定项的 附加数据 lParam
   Declare Property ItemData(nIndex As Long, nValue As Integer)
   Declare Property ItemColorText(nIndex As Long) As Long  '返回/设置 整行的文字颜色  GDI色 图标显示的颜色，-1 时默认色
   Declare Property ItemColorText(nIndex As Long, nValue As Long )
   Declare Property ItemColorBack(nIndex As Long) As Long  '返回/设置 整行的背景色  GDI色 图标显示的颜色，-1 时默认色
   Declare Property ItemColorBack(nIndex As Long, nValue As Long )
   Declare Function ItemGetColorText(yIndex As Long, xIndex As Long) As Long '返回 row行,col列 的单独文字颜色  GDI色 图标显示的颜色，-1 时默认色
   Declare Sub ItemSetColorText(yIndex As Long, xIndex As Long, nValue As Long) '设置 row行,col列  的单独文字颜色  GDI色 图标显示的颜色，-1 时默认色
   Declare Function ItemGetText(yIndex As Long, xIndex As Long) As StringW '返回 row行,col列 的单独文字
   Declare Sub ItemSetText(yIndex As Long, xIndex As Long, nTxt As Wstring) '设置 row行,col列  的单独文字
   Declare Function ItemGetColorBack(yIndex As Long, xIndex As Long) As Long '返回row行,col列 的单独背景色 GDI色 图标显示的颜色，-1 时默认色
   Declare Sub ItemSetColorBack(yIndex As Long, xIndex As Long, nValue As Long) '设置row行,col列 的单独背景色 GDI色 图标显示的颜色，-1 时默认色
   Declare Property ItemSel(nIndex As Long) As Long '返回/设置是否被选择（多选模式）  {=.True.False}
   Declare Property ItemSel(nIndex As Long, nValue As Long)
   Declare Property ItemHeight() As Long '返回/设置每行的高度，100%DPI时的像素单位，自动感知DPI缩放，数值为100%DPI。
   Declare Property ItemHeight(nValue As Long)
   Declare Property TopIndex() As Long '返回/设置 列表框中第一个可见项目(从零开始的索引)。假如项目，也会返回0。固定首行后，首行之后算顶行。
   Declare Property TopIndex(nIndex As Long)
   Declare Function SelCount() As Long '获取多选模式下选定项目的总数。
   Declare Function RemoveItem(nIndex As Long) As Long '删除一个项目，返回剩余项目数
   Declare Sub Clear() '删除所有项目。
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
   Declare Property GapFore() As Long '返回/设置选择项目的文字色：设置用：BGR(r, g, b) 当为 -1 时不显示
   Declare Property GapFore(nColor As Long) '
   Declare Property GapBack() As Long '返回/设置选择项目的背景色：设置用：BGR(r, g, b)  当为 -1 时不显示
   Declare Property GapBack(nColor As Long) '
   Declare Property TopFore() As Long '返回/设置选择项目的文字色：设置用：BGR(r, g, b)  当为 -1 时不显示
   Declare Property TopFore(nColor As Long) '
   Declare Property TopBack() As Long '返回/设置选择项目的背景色：设置用：BGR(r, g, b)  当为 -1 时不显示
   Declare Property TopBack(nColor As Long) '
   Declare Property LeftFore() As Long '返回/设置选择项目的文字色：设置用：BGR(r, g, b)  当为 -1 时不显示
   Declare Property LeftFore(nColor As Long) '
   Declare Property LeftBack() As Long '返回/设置选择项目的背景色：设置用：BGR(r, g, b)  当为 -1 时不显示
   Declare Property LeftBack(nColor As Long) '
   Declare Property TopLock() As Long '返回/设置锁定第一行固定不动，当成表格头  {=.True.False}
   Declare Property TopLock(nValue As Long)
   Declare Property LeftLock() As Long '返回/设置锁定第一列固定不动  {=.True.False}
   Declare Property LeftLock(nValue As Long)
   Declare Property ScrollFore() As Long '返回/设置滚动条的前景颜色：设置用：BGR(r, g, b)
   Declare Property ScrollFore(nColor As Long) '
   Declare Property ScrollBack() As Long '返回/设置滚动条的背景色：设置用：BGR(r, g, b)
   Declare Property ScrollBack(nColor As Long) '
   Declare Property ScrollMove() As Long '返回/设置鼠标在滚动条上显示的颜色：设置用：BGR(r, g, b)
   Declare Property ScrollMove(nColor As Long) '
   Declare Property FrameColor() As Long '返回/设置控件外框显示的颜色：设置用：BGR(r, g, b)
   Declare Property FrameColor(nColor As Long) '
   Declare Property FocusColor() As Long '返回/设置得到焦点显示外框的颜色：设置用：BGR(r, g, b)
   Declare Property FocusColor(nColor As Long) '
   
   Declare Property Check() As Long '返回/设置 是否显示复选框。 {=.True.False}
   Declare Property Check(bValue As Long) '
   Declare Property WordBreak() As Long '返回/设置 是否自动换行，当表格宽度不够显示文字后，自动回到下一行显示。 {=.True.False}
   Declare Property WordBreak(bValue As Long) '
   Declare Property GridLines() As Long ' 是否显示网格线。 {=.True.False}
   Declare Property GridLines(bValue As Long) '
   Declare Property LinesColor() As Long '返回/设置网格线的颜色色：设置用：BGR(r, g, b)
   Declare Property LinesColor(bValue As Long) '
   Declare Function GetTopY() As Long '获取顶部第一行显示的位置，像素单位
   Declare Function GetPosIndex(xPos As Long, yPos As Long) As Long ''返回 X Y 的点在列表框中的那个项目上(从零开始的索引)。-1为没有在项目上。xx = LoWord(rr)-1, yy = HiWord(rr)-1
   Declare Property ColumnWidth() As String '各列宽度，用英文豆号分割，数值是DPI=100%时的数值，后面带“%”为控件宽度比例，例："100,200,30%" ，假如未设置宽度，按字符的宽度显示
   Declare Property ColumnWidth(bValue As String) 'String
   Declare Property ColumnAlignment() As String '各列对齐，用英文豆号分割，0=左对齐(默认) 1=中对齐 2=右对齐 例："0,0,1,2"
   Declare Property ColumnAlignment(bValue As String) 'String
   Declare Property FullRowSelect() As Long '整行选择 0=每行每列独立选择 1=整行选择
   Declare Property FullRowSelect(bValue As Long) '
   Declare Property Editable() As Long '双击控件，可以编辑内容
   Declare Property Editable(bValue As Long) '
   Declare Sub BindArray(Array() As YFtableData, ArrayU As Long, Arrayi As Long) '绑定一个二维数组(用于高速新增)，ArrayU=0 解除绑定，ArrayU>0 绑定多少数组  Arrayi=数组开始位置（用于超过数组大小丢弃第一个，变成环形数组）
   
   '{代码不提示}
   Declare Function MsgProcedure(vhWnd As .hWnd, wMsg As UInteger, nwParam As wParam, nlParam As lParam) As LResult '消息处理（控件自用）
   Vscroll As Class_YFscroll '垂直滚动条控件
   Hscroll As Class_YFscroll '水平滚动条控件
   Text    As Class_TextBox  '控件
   Declare Sub SetEventProc(Index As Long, pProc As Any Ptr) '设置直接调用事件，不走消息，速度和效率快
   Declare Sub UnLoadControl() ' 当窗口被销毁时，最后需要清理的工作，由控件内部调用。
End Type
Constructor Class_YFtable()
   Mutex = MutexCreate()
End Constructor
Destructor Class_YFtable()
   MutexDestroy Mutex
End Destructor
Sub Class_YFtable.UnLoadControl() ' 当窗口被销毁时，最后需要清理的工作，由控件内部调用。
   Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(hWndControl)
   If fp Then
      MutexLock Mutex
      Dim nList As YFtableData Ptr = Cast(Any Ptr, fp->CtlData(0)) '当前
      If nList Then
         Delete[] nList
      End If
      fp->CtlData(0) = 0  '列表数据组指针
      fp->CtlData(1) = 0  '列表数据组有多少个数据
      fp->CtlData(2) = 0  '列表数据组实体多少个
      fp->CtlData(3) = 0 '当前选择的列表 MAKELONG(0, nIndex + 1) Dim As Long selX = LoWord(sel) -1, selY = HiWord(sel) -1    =-1时，没选择 
      Dim cw As Single Ptr = Cast(Any Ptr, fp->CtlData(4)) '列宽度,0=数量 >0列宽。小数是宽度比例，整数是 100% DPI 的像素，<0 为自动设置
      If cw Then Delete[] cw
      fp->CtlData(4) = 0 '列宽度，数组指针，数组第一个，表示有多少个数组，接下来是每个列的宽度（像素）
      Dim ali As Long Ptr = Cast(Any Ptr, fp->CtlData(5)) '各列对齐,0=数量 >0列对齐。0=左对齐(默认) 1=中对齐 2=右对齐
      If ali Then Delete[] ali
      fp->CtlData(5)  = 0
      fp->CtlData(6)  = 0
      fp->CtlData(7)  = 0 '绑定数组指针
      fp->CtlData(8)  = 0 '绑定数组个数
      fp->CtlData(9)  = 0 '绑定数组第一个开始位置（环形数组）
      fp->CtlData(10) = 0 '列表框中第一个可见项目(从零开始的索引)
      fp->CtlData(11) = 0 'EDit 编辑时，是在编辑那个XY组合
      fp->CtlData(12) = 0 '最多几个列，每一行都可以有不同数量的列，用于少于列表，显示补全
     
      MutexUnlock Mutex
   End If
End Sub

Function Class_YFtable.MsgProcedure(vhWnd As .hWnd, wMsg As UInteger, nwParam As wParam, nlParam As lParam) As LResult
   
   Dim fp As FormControlsPro_TYPE Ptr
   Select Case wMsg
      Case WM_PAINT
         This.TabPainting(vhWnd)
         Return True
      Case WM_TIMER
         fp = vfb_Get_Control_Ptr(vhWnd)
         If fp = 0 Then Return -1
         Select Case nwParam
            Case 1801 '延迟处理
               KillTimer(vhWnd, 1801)
               xysx = 0
               MutexLock Mutex
               Dim nList As YFtableData Ptr = Cast(Any Ptr, IIf(fp->CtlData(7), fp->CtlData(7), fp->CtlData(0))) '  '列表数据组指针
               Dim u     As Long = IIf(fp->CtlData(7), fp->CtlData(8), fp->CtlData(1)) '多少数据
               Dim rc    As Rect
               GetClientRect(vhWnd, @rc)
               Dim As Long ww = (rc.Right - rc.Left), hh = (rc.Bottom - rc.Top)
               Dim As Long ah = DpiScaleI(mItemHeight)
               Dim As Long mh, i
               If u > 0 And nList > 0 Then
                  For i = 0 To u -1
                     If nList[i].h = 0 Then nList[i].h = ah
                     mh += nList[i].h
                  Next
               End If
               MutexUnlock Mutex
               If mh > hh Then '显示不够，启用滚动条
                  This.Vscroll.hWndForm = fp->hWndParent ' GetParent(vhWnd)
                  If This.Vscroll.Visible = 0 Then
                     This.Vscroll.Visible     = True
                     This.Vscroll.LargeChange = hh
                     This.Vscroll.nPage       = hh
                  End If
                  Dim nkk As Long = This.Vscroll.Value = This.Vscroll.nMax
                  This.Vscroll.nMax = mh - hh * 0.8 + DpiScaleI(10)
                  This.Vscroll.Move ww - DpiScaleI(10) -1, 1, DpiScaleI(10), hh -2
                  If nkk Then This.Vscroll.Value = This.Vscroll.nMax
                  This.Vscroll.Refresh
               Else
                  This.Vscroll.hWndForm = fp->hWndParent 'GetParent(vhWnd)
                  If This.Vscroll.Visible Then
                     This.Vscroll.Visible = 0
                     This.Vscroll.Value   = 0
                     This.Vscroll.nMax    = 0
                  End If
               End If
               This.Hscroll.hWndForm = fp->hWndParent 'GetParent(vhWnd)
               If This.Vscroll.Visible Then
                  This.Hscroll.Move 1, hh - DpiScaleI(10) -1, ww - DpiScaleI(10) -2, DpiScaleI(10)
                  
               Else
                  This.Hscroll.Move 1, hh - DpiScaleI(10) -1, ww -2, DpiScaleI(10)
               End If
               This.hWndForm = fp->hWndParent 'GetParent(vhWnd)
               This.Refresh
            Case 1802 '实现快速拖动后，鼠标放开还能滑行一段距离
               If dragYc = 0 Then
                  KillTimer(vhWnd, 1802)
               Else
                  This.Vscroll.hWndForm = fp->hWndParent 'GetParent(vhWnd)
                  Dim v As Long = This.Vscroll.Value
                  If dragYc > 0 Then
                     v      += dragYc * DpiScaleI(8)
                     dragYc -= 1
                  Else
                     v      += dragYc * DpiScaleI(8)
                     dragYc += 1
                     
                  End If
                  This.Vscroll.Value = v
                  This.hWndForm      = fp->hWndParent 'GetParent(vhWnd)
                  This.Refresh
               End If
            Case 1803 '延迟刷新，大量添加数据时，加快速度
               KillTimer(vhWnd, 1803)
               xysx          = 0
               This.hWndForm = fp->hWndParent 'GetParent(vhWnd)
               This.Refresh
            Case 1804
               KillTimer(vhWnd, 1804)
               This.Text.hWndForm = fp->hWndParent 'GetParent(vhWnd)
               This.Text.SetFocus
            Case 1805
               KillTimer(vhWnd, 1805)
               This.Vscroll.hWndForm = fp->hWndParent 'GetParent(vhWnd)
               This.Vscroll.Value    = This.Vscroll.UserData(0)
               'Print This.Vscroll.Value , This.Vscroll.UserData(0)
               This.hWndForm = fp->hWndParent 'GetParent(vhWnd)
               This.Refresh
         End Select
      Case WM_COMMAND
         If HiWord(nwParam) = EN_CHANGE Then
            fp = vfb_Get_Control_Ptr(vhWnd)
            If fp Then
               If fp->CtlData(11) Then
                  This.Text.hWndForm = fp->hWndParent ' GetParent(vhWnd)
                  Dim ss As StringW = This.Text.text
                  MutexLock Mutex
                  Dim As Long xx = LoWord(fp->CtlData(11)), yy = HiWord(fp->CtlData(11))
                  Dim nList As YFtableData Ptr = Cast(Any Ptr, IIf(fp->CtlData(7), fp->CtlData(7), fp->CtlData(0)))
                  Dim u     As Long = IIf(fp->CtlData(7), fp->CtlData(8), fp->CtlData(1)) '多少数据
                  If yy <= u And nList <> 0 Then
                     Dim taa As Long = yy -1 '实际位置
                     If fp->CtlData(7) Then '环形数组转换成实际位置
                        taa += fp->CtlData(9) '增加开始位置
                        If taa >= fp->CtlData(8) Then taa -= fp->CtlData(8)
                     End If
                     Dim maxl As Long = fp->CtlData(12) -1
                     If UBound(nList[taa].zData) < maxl Then ReDim Preserve nList[taa].zData(maxl) '少于最大列数，就补齐
                     If xx > 0 And xx -1 <= UBound(nList[taa].zData) Then nList[taa].zData(xx -1).sText = ss
                     MutexUnlock Mutex
                     SendMessage(vhWnd, WM_USER + 104, xx -1, yy -1)
                  Else
                     MutexUnlock Mutex
                  End If
                  
               End If
            End If
         End If
      Case WM_SIZE
         KillTimer(vhWnd, 1802)
         Dim ww As Long = LoWord(nlParam), hh As Long = HiWord(nlParam)
         fp = vfb_Get_Control_Ptr(vhWnd)
         If fp = 0 Then Return 0
         This.Vscroll.hWndForm = fp->hWndParent 'GetParent(vhWnd)
         This.Vscroll.Move ww - DpiScaleI(10) -1, 1, DpiScaleI(10), hh -2
         MutexLock Mutex
         Dim nList As YFtableData Ptr = Cast(Any Ptr, IIf(fp->CtlData(7), fp->CtlData(7), fp->CtlData(0)))
         Dim u     As Long = IIf(fp->CtlData(7), fp->CtlData(8), fp->CtlData(1)) '多少数据
         Dim ah    As Long = DpiScaleI(mItemHeight)
         Dim As Long mh, i
         If u > 0 Then
            For i = 0 To u -1
               If nList[i].h = 0 Then nList[i].h = ah
               mh += nList[i].h
            Next
         End If
         MutexUnlock Mutex
         This.Vscroll.nMax        = mh - hh * 0.8 + DpiScaleI(10)
         This.Vscroll.Visible     = mh > hh
         This.Vscroll.LargeChange = hh
         This.Vscroll.nPage       = hh
         This.Vscroll.Refresh
         This.Hscroll.hWndForm = fp->hWndParent 'GetParent(vhWnd)
         If This.Vscroll.Visible Then
            This.Hscroll.Move 1, hh - DpiScaleI(10) -1, ww - DpiScaleI(10) -2, DpiScaleI(10)
         Else
            This.Hscroll.Move 1, hh - DpiScaleI(10) -1, ww -2, DpiScaleI(10)
         end If
      Case WM_USER + 301 '滚动条值改变
         fp = vfb_Get_Control_Ptr(vhWnd)
         If fp = 0 Then Return 0
         This.Text.hWndForm = fp->hWndParent 'GetParent(vhWnd)
         If This.Text.Visible Then
            This.Text.Visible = 0
            fp = vfb_Get_Control_Ptr(vhWnd)
            If fp Then
               Dim As Long xx = LoWord(fp->CtlData(11)), yy = HiWord(fp->CtlData(11))
               SendMessage(vhWnd, WM_USER + 105, xx -1, yy -1)
            End If
         End If
         SetTimer(hWndControl, 1803, 1, NULL) '延迟刷新
      Case WM_MOUSEWHEEL
         KillTimer(vhWnd, 1802)
         fp = vfb_Get_Control_Ptr(vhWnd)
         If fp = 0 Then Return 0
         This.Text.hWndForm = fp->hWndParent 'GetParent(vhWnd)
         If This.Text.Visible Then
            This.Text.Visible = 0
            fp = vfb_Get_Control_Ptr(vhWnd)
            If fp Then
               Dim As Long xx = LoWord(fp->CtlData(11)), yy = HiWord(fp->CtlData(11))
               SendMessage(vhWnd, WM_USER + 105, xx -1, yy -1)
            End If
         End If
         Dim WheelDelta As Long = GET_WHEEL_DELTA_WPARAM(nwParam), MouseFlags As Long = GET_KEYSTATE_WPARAM(nwParam), xPos As Long = GET_X_LPARAM(nlParam), yPos As Long = GET_Y_LPARAM(nlParam)
         'WheelDelta 为旋转的距离，以倍数或分度表示，通常为120（具体看WIN系统设置），正值 120 表示向前旋转，负值 -120 表示向后旋转
         This.Vscroll.hWndForm = fp->hWndParent 'GetParent(vhWnd)
         If This.Vscroll.Visible = True Then
            Dim v As Long = This.Vscroll.Value
            v -= DpiScaleI(WheelDelta / 120 * 15)
            This.Vscroll.Value = v
            This.hWndForm      = fp->hWndParent 'GetParent(vhWnd)
            This.Refresh
         End If
      Case WM_SETFOCUS, WM_KILLFOCUS
         This.hWndForm = GetParent(vhWnd)
         This.Refresh
         This.Vscroll.hWndForm = GetParent(vhWnd)
         This.Vscroll.Refresh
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
         This.Vscroll.hWndForm = fp->hWndParent 'GetParent(vhWnd)
         Dim aa As Long = GetAn(fp, xPos, yPos)
         Dim bb As Long = MouseFlags = 1
         If bb Then
            If sSor > 0 Then '拖动分割线
               This.Text.hWndForm = fp->hWndParent 'GetParent(vhWnd)
               If This.Text.Visible Then This.Text.Visible = 0
               
               Dim v As Long = dragX - xPos
               dragX = xPos
               MutexLock Mutex
               Dim cw As Single Ptr = Cast(Any Ptr, fp->CtlData(4)) '列宽度,0=数量 >0列宽。小数是宽度比例，整数是 100% DPI 的像素 ，<0 为自动设置
               Dim u  As Long       = sColumnX(100) + 1
               dim i  as long
               If cw = 0 Then '没有列表宽度数据，就自动创建默认宽度
                  cw    = New Single[u + 1]
                  cw[0] = u
                  For i = 1 To u
                     cw[i] = -1
                  Next
                  fp->CtlData(4) = Cast(Integer, cw)
               End If
               If ssor > cw[0] Then
                  '操作的列，超过列表宽度数据 ,创建新的数据，替换
                  Dim ncw As Single Ptr = New Single[ssor + 1]
                  ncw[0] = ssor
                  For i = 1 To ssor
                     ncw[i] = -1
                  Next
                  For i = 1 To cw[0]
                     ncw[i] = cw[i]
                  Next
                  Delete[] cw
                  cw = ncw
                  fp->CtlData(4) = Cast(Integer, cw)
               End If
               sColumnX(ssor -1) -= v
               If ssor = 1 Then
                  cw[ssor] = sColumnX(ssor -1)
                  This.Hscroll.hWndForm = fp->hWndParent 'GetParent(vhWnd)
                  'If This.Hscroll.Value = 0 Then
                  '   cw[ssor] += This.Hscroll.Value
                  'End If
               Else
                  'sColumnX(ssor -1) -= v
                  cw[ssor] = sColumnX(ssor -1) - sColumnX(ssor -2)
               End If
               If cw[ssor] < DpiScaleI(4) Then cw[ssor] = DpiScaleI(4)
               'Print ssor,sColumnX(0) ,v
               MutexUnlock Mutex
               This.hWndForm = fp->hWndParent 'GetParent(vhWnd)
               This.Refresh
            ElseIf dragY2 Or dragX2 Then
               This.Vscroll.hWndForm = fp->hWndParent 'GetParent(vhWnd)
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
               This.Hscroll.hWndForm = fp->hWndParent 'GetParent(vhWnd)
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
               If dragX2 = -9999 Or dragY2 = -9999 Then
                  This.Text.hWndForm = fp->hWndParent 'GetParent(vhWnd)
                  If This.Text.Visible Then
                     This.Text.Visible = 0
                     Dim As Long xx = LoWord(fp->CtlData(11)), yy = HiWord(fp->CtlData(11))
                     SendMessage(vhWnd, WM_USER + 105, xx -1, yy -1)
                  End If
               end if
               This.hWndForm = fp->hWndParent 'GetParent(vhWnd)
               This.Refresh
            End If
         Else
            Dim u As Long = IIf(fp->CtlData(7), fp->CtlData(8), fp->CtlData(1)) '多少数据
            If u Then
               Dim xr  As Long = DpiScaleI(2)
               Dim sor As Long = 0
               For i As Long = 0 To sColumnX(100)
                  If sColumnX(i) >= sColumnX(0) And xPos >= sColumnX(i) - xr And xPos <= sColumnX(i) + xr Then
                     '当固定首列后，sColumnX(i) 就可一比 sColumnX(0)小，那不允许
                     sor = i + 1
                     Exit For
                  End If
               Next
               If sSor <> sor Then
                  sSor = sor
                  This.MousePointer = IIf(sSor, 11, 0)
               End If
            End If
         End If
         
         If aa <> kMouse Or kPress <> bb Then
            kMouse        = aa
            kPress        = bb
            This.hWndForm = fp->hWndParent 'GetParent(vhWnd)
            This.Refresh
            If aa = 0 Then
               TooltipI = 0
               If IsWindow(TooltipWnd) Then DestroyWindow TooltipWnd
            End If
         End If
         
      Case WM_MOUSELEAVE '处理移出
         kMouse   = 0
         kPress   = 0
         dragY2   = 0
         dragX2   = 0
         TooltipI = 0
         If IsWindow(TooltipWnd) Then DestroyWindow TooltipWnd
         This.hWndForm = GetParent(vhWnd)
         This.Refresh
      Case WM_LBUTTONDOWN
         
         fp = vfb_Get_Control_Ptr(vhWnd)
         If fp = 0 Then Return 0
         Dim As Long xPos = GET_X_LPARAM(nlParam), yPos = GET_Y_LPARAM(nlParam), MouseFlags = nwParam
         ReleaseCapture '取消鼠标绑定控件
         SetCapture vhWnd '绑定鼠标控件，让鼠标按下拖动到控件外面也能有鼠标移动消息
         dragY  = yPos
         dragY2 = yPos
         dragX  = xPos
         dragX2 = xPos
         dragYc = 0
         If sSor Then Return 0
         Dim aa As Long = GetAn(fp, xPos, yPos)
         Dim bb As Long = True
         Dim As Long xx = LoWord(aa), yy = HiWord(aa)
         KillTimer(vhWnd, 1802)
         .SetFocus(vhWnd)
         This.Text.hWndForm = fp->hWndParent 'GetParent(vhWnd)
         If This.Text.Visible Then
            This.Text.Visible = 0
            fp = vfb_Get_Control_Ptr(vhWnd)
            Dim As Long xx = LoWord(fp->CtlData(11)), yy = HiWord(fp->CtlData(11))
            SendMessage(vhWnd, WM_USER + 105, xx -1, yy -1)
         End If
         If aa <> kMouse Or kPress <> bb Then
            If mCheck <> 0 And yy > 0 And xPos < DpiScaleI(16) Then
               MutexLock Mutex
               Dim nList As YFtableData Ptr = Cast(Any Ptr, IIf(fp->CtlData(7), fp->CtlData(7), fp->CtlData(0)))
               Dim u     As Long = IIf(fp->CtlData(7), fp->CtlData(8), fp->CtlData(1)) '多少数据
               If yy <= u And nList <> 0 Then
                  Dim taa As Long = yy -1 '实际位置
                  If fp->CtlData(7) Then '环形数组转换成实际位置
                     taa += fp->CtlData(9) '增加开始位置
                     If taa >= fp->CtlData(8) Then taa -= fp->CtlData(8)
                  End If
                  nList[taa].Sel = nList[taa].Sel = 0
                  MutexUnlock Mutex
                  This.hWndForm = fp->hWndParent 'GetParent(vhWnd)
                  This.Refresh
                  SendMessage(vhWnd, WM_USER + 103, taa, nList[taa].Sel)
               Else
                  MutexUnlock Mutex
               End If
            Else
               If SendMessage(vhWnd, WM_USER + 102, fp->CtlData(3), aa) = 0 Then
                  If fp->CtlData(3) = aa Then
                     If mEditable Then
                        MutexLock Mutex
                        Dim nList As YFtableData Ptr = Cast(Any Ptr, IIf(fp->CtlData(7), fp->CtlData(7), fp->CtlData(0)))
                        Dim u     As Long = IIf(fp->CtlData(7), fp->CtlData(8), fp->CtlData(1)) '多少数据
                        If yy <= u And nList <> 0 Then
                           Dim taa As Long = yy -1 '实际位置
                           If fp->CtlData(7) Then '环形数组转换成实际位置
                              taa += fp->CtlData(9) '增加开始位置
                              If taa >= fp->CtlData(8) Then taa -= fp->CtlData(8)
                           End If
                           xx -= 1
                           Dim maxl As Long = fp->CtlData(12) -1
                           If UBound(nList[taa].zData) < maxl Then ReDim Preserve nList[taa].zData(maxl) '少于最大列数，就补齐
                           If taa >= 0 AndAlso xx > -1 AndAlso xx <= UBound(nList[taa].zData) Then
                              Dim ali As Long Ptr = Cast(Any Ptr, fp->CtlData(5)) '各列对齐,0=数量 >0列对齐。0=左对齐(默认) 1=中对齐 2=右对齐
                              Dim dq  As Long
                              If ali Then
                                 If xx < ali[0] Then dq = ali[xx + 1]
                              End If
                              fp->CtlData(11) = 0
                              '操作控件前，先解开线程锁，避免造成死锁。
                              Dim st As StringW = nList[taa].zData(xx).sText
                              Dim As Long x = nList[taa].zData(xx).x, y = nList[taa].y, w = nList[taa].zData(xx).w, h = nList[taa].h
                              MutexUnlock Mutex
                              This.Text.hWndForm = fp->hWndParent 'GetParent(vhWnd)
                              SetWindowLongPtrW(This.Text.hWnd, GWL_STYLE, &H54011044 + dq)
                              This.Text.text = st
                              This.Text.Move x + 1, y, w -1, h -1
                              This.Text.Visible = True
                              This.Text.SelEnd  = Len(st)
                              fp->CtlData(11)   = aa
                           Else
                              MutexUnlock Mutex
                           End If
                           
                        Else
                           MutexUnlock Mutex
                        End If
                     End If
                  Else
                     MutexLock Mutex
                     fp->CtlData(3) = aa
                     MutexUnlock Mutex
                  End If
                  'This.ListIndexXY = aa
                  
                  SendMessage(vhWnd, WM_USER + 101, 0, aa)
               End If
            End If
            kMouse        = aa
            kPress        = bb
            This.hWndForm = fp->hWndParent 'GetParent(vhWnd)
            This.Refresh
            KillTimer(vhWnd, 1805)
         End If
      Case WM_LBUTTONUP
         ReleaseCapture '取消鼠标绑定控件
         If sSor > 0 Then
            sSor = 0
            This.MousePointer = 0
            Return 0
         End If
         fp = vfb_Get_Control_Ptr(vhWnd)
         If fp = 0 Then Return 0
         This.Text.hWndForm = fp->hWndParent 'GetParent(vhWnd)
         If This.Text.Visible Then SetTimer(hWndControl, 1804, 200, NULL) '延迟刷新
         Dim As Long xPos = GET_X_LPARAM(nlParam), yPos = GET_Y_LPARAM(nlParam), MouseFlags = nwParam
         If dragYc Then
            If Abs(dragYc) > DpiScaleI(1) Then '实现快速拖动后，鼠标放开还能滑行一段距离
               SetTimer(vhWnd, 1802, 20, NULL)
            End If
         End If
         dragY2 = 0
         dragY  = 0
         dragX2 = 0
         dragX  = 0
         This.Vscroll.hWndForm = fp->hWndParent 'GetParent(vhWnd)
         Dim aa As Long = GetAn(fp, xPos, yPos)
         Dim bb As Long
         Dim As Long xx = LoWord(aa), yy = HiWord(aa)
         If aa = kMouse Then
         End If
         If aa <> kMouse Or kPress <> bb Then
            kMouse        = aa
            kPress        = bb
            This.hWndForm = fp->hWndParent 'GetParent(vhWnd)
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
         DpiScaleF(1) '无用代码，为了滚动条里使用生效
      Case WM_SETCURSOR
         ' '加载自定义鼠标指针,这里使用系统提供的十字指针
         'Dim SOR As HCURSOR = LoadCursor(NULL, IDC_CROSS)
         ''设置鼠标指针
         ' SetCursor(SOR)
         ''返回 TRUE 表示已处理该消息
         ' Return True
      Case WM_KEYDOWN
         Dim chCharCode As Long = nwParam, lKeyData As Long = nlParam
         'nVirtKey 虚拟键代码。详细看微软的 https://docs.microsoft.com/zh-cn/windows/win32/inputdev/virtual-key-codes
         'lKeyData 键盘数据：0-15重复计数、16-23扫描代码、24-24扩展键标志、25-28保留；不使用、29-29上下文代码、30-30先前的键状态标志、31-31过渡状态标志
         ''        重复计数 = LoWord(lKeyData)                 : 当前消息的重复计数。该值是由于用户按住键而自动重复击键的次数。如果按键保持足够长的时间，则会发送多条消息。但是，重复计数不是累积的。
         ''        扫描代码 = (lKeyData And &hFF0000) Shr 16   : 该值取决于OEM。
         ''        扩展标志 = (lKeyData And &h1000000) Shr 24  : 指示该键是否为扩展键，例如出现在增强型101键或102键键盘上的右侧ALT和CTRL键。如果是扩展键，则值为1；否则为0
         ''        上下文   = (lKeyData And &h20000000) Shr 29 : 对于WM_KEYDOWN消息，该值始终为0 。
         ''        先前状态 = (lKeyData And &h40000000) Shr 30 : 如果在发送消息之前该键被按下，则值为1，未按下，则该值为0。
         ''        过渡状态 = (lKeyData And &h80000000) Shr 31 : 对于WM_KEYDOWN消息，该值始终为0 。
         '上下左右= 38 40 37 39  回车= 13  home= 36 End=35  up=33 dn=34
         If chCharCode >= 33 And chCharCode <= 40 Or chCharCode = 13 Then
            kMouse = 0
            kPress = 0
            fp     = vfb_Get_Control_Ptr(vhWnd)
            If fp = 0 Then Return 0
            MutexLock Mutex
            Dim u   As Long = IIf(fp->CtlData(7), fp->CtlData(8), fp->CtlData(1)) '多少数据
            Dim sel As Long = fp->CtlData(3) '当前选择的列表
            Dim As Long selX = LoWord(sel) -1, selY = HiWord(sel) -1
            Dim As Long tx = selX, ty = selY
            MutexUnlock Mutex
            If u = 0 Then Return 0
            Select Case chCharCode
               Case 35, 36, 33, 34
                  This.Vscroll.hWndForm = fp->hWndParent 'GetParent(vhWnd)
                  Dim v As Long
                  select case chCharCode
                     Case 33
                        v  = This.Vscroll.Value  - This.Vscroll.nPage
                        ty -= This.Vscroll.nPage / DpiScaleI(mItemHeight)
                        If ty < 0 Then ty = 0
                        If mTopLock <> 0 And ty < 1 Then ty = 1
                     Case 34
                        v  = This.Vscroll.Value  + This.Vscroll.nPage
                        ty += This.Vscroll.nPage / DpiScaleI(mItemHeight)
                        If ty >= u Then ty = u -1
                     Case 35
                        v  = This.Vscroll.nMax
                        ty = u -1
                     Case 36
                        v  = 0
                        ty = 0
                        If mTopLock Then ty = 1
                  End Select
                  If tx <> selX Or ty <> selY Then
                     If SendMessage(vhWnd, WM_USER + 102, MAKELONG(selX + 1, selY + 1), MAKELONG(tx + 1, ty + 1)) = 0 Then
                        fp->CtlData(3) = MAKELONG(tx + 1, ty + 1)
                        SendMessage(vhWnd, WM_USER + 101, 0, MAKELONG(tx + 1, ty + 1))
                        'This.hWndForm    = GetParent(vhWnd)
                        'This.ListIndexXY = MAKELONG(tx + 1, ty + 1)
                     End If
                  End If
                  This.Vscroll.Value = v
                  This.hWndForm      = fp->hWndParent 'GetParent(vhWnd)
                  This.Refresh
               Case 13
                  If mEditable Then
                     MutexLock Mutex
                     Dim nList As YFtableData Ptr = Cast(Any Ptr, IIf(fp->CtlData(7), fp->CtlData(7), fp->CtlData(0)))
                     
                     If selY < u And nList <> 0 Then
                        If fp->CtlData(7) Then '环形数组转换成实际位置
                           selY += fp->CtlData(9) '增加开始位置
                           If selY >= fp->CtlData(8) Then selY -= fp->CtlData(8)
                        End If
                        If selY >= 0 AndAlso selX > -1 AndAlso selX <= UBound(nList[selY].zData) Then
                           Dim ali As Long Ptr = Cast(Any Ptr, fp->CtlData(5)) '各列对齐,0=数量 >0列对齐。0=左对齐(默认) 1=中对齐 2=右对齐
                           Dim dq  As Long
                           If ali Then
                              If selX < ali[0] Then dq = ali[selX + 1]
                           End If
                           fp->CtlData(11) = 0
                           '操作控件前，先解开线程锁，避免造成死锁。
                           Dim st As StringW = nList[selY].zData(selX).sText
                           Dim As Long x = nList[selY].zData(selX).x, y = nList[selY].y, w = nList[selY].zData(selX).w, h = nList[selY].h
                           MutexUnlock Mutex
                           This.Text.hWndForm = fp->hWndParent 'GetParent(vhWnd)
                           SetWindowLongPtrW(This.Text.hWnd, GWL_STYLE, &H54011044 + dq)
                           This.Text.text = st
                           This.Text.Move x + 1, y, w -1, h -1
                           This.Text.Visible = True
                           This.Text.SelEnd  = Len(st)
                           This.Text.SetFocus
                           fp->CtlData(11) = MAKELONG(selX + 1, selY + 1)
                        Else
                           MutexUnlock Mutex
                        End If
                        
                     Else
                        MutexUnlock Mutex
                     End If
                  End If
               Case 37 To 40
                  Dim tx As Long, ty As Long
                  MutexLock Mutex
                  Dim nList As YFtableData Ptr = Cast(Any Ptr, IIf(fp->CtlData(7), fp->CtlData(7), fp->CtlData(0)))
                  If selY < 0 Or selY >= u Then
                     ty = 0
                     tx = 0
                  Else
                     If chCharCode = 38 Then
                        ty = selY -1
                        If ty < 0 Then ty = 0
                        tx = selX
                     ElseIf chCharCode = 40 Then
                        ty = selY + 1
                        If ty >= u Then ty = u -1
                        tx = selX
                     ElseIf chCharCode = 37 Then
                        tx = selX -1
                        If tx < 0 Then tx = 0
                        ty = selY
                     Else
                        tx = selX + 1
                        If tx >= UBound(nList[selY].zData) Then tx = UBound(nList[selY].zData)
                        ty = selY
                     End If
                  End If
                  MutexUnlock Mutex
                  
                  If tx <> selX Or ty <> selY Then
                     If SendMessage(vhWnd, WM_USER + 102, MAKELONG(selX + 1, selY + 1), MAKELONG(tx + 1, ty + 1)) = 0 Then
                        SendMessage(vhWnd, WM_USER + 101, 0, MAKELONG(tx + 1, ty + 1))
                        This.hWndForm    = fp->hWndParent 'GetParent(vhWnd)
                        This.ListIndexXY = MAKELONG(tx + 1, ty + 1)
                     End If
                  End If
                  
            End Select
         ElseIf chCharCode = 9 Then
            Dim sf As .hwnd
            If IsKeyPress(VK_SHIFT) Then
               sf = GetNextWindow(vhWnd, GW_HWNDPREV)
               If sf = 0 Then sf = GetNextWindow(vhWnd, GW_HWNDLAST)
            Else
               sf = GetNextWindow(vhWnd, GW_HWNDNEXT)
               If sf = 0 Then sf = GetNextWindow(vhWnd, GW_HWNDFIRST)
            End If
            .SetFocus sf
         End If
         
      Case WM_GETDLGCODE
         Return DLGC_WANTALLKEYS '表示要处理 所有键盘输入。
   End Select
   Function = 0
End Function
Sub Class_YFtable.TabPainting(vhWnd As .hWnd) ' 绘画
   Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(hWndControl)
   If fp = 0 Then
      Dim gg As yGDI = yGDI(vhWnd, &HFFFFFF, True) 'WM_PAINT事件里必须用这行初始化 yGDI
      Return
   End If
   MutexLock Mutex
   Dim BColor As Long = GetCodeColorGDI(fp->BackColor, BGR(255, 255, 255)) '背景色
   Dim fColor As Long = GetCodeColorGDI(fp->ForeColor, BGR(0, 0, 0))       '前景色
   Dim nList  As YFtableData Ptr = Cast(Any Ptr, IIf(fp->CtlData(7), fp->CtlData(7), fp->CtlData(0))) '  '列表数据组指针
   Dim u      As Long = IIf(fp->CtlData(7), fp->CtlData(8), fp->CtlData(1)) '列表数据组有多少个数据
   Dim maxL   As Long = fp->CtlData(12) '最大列数
   If nList = 0 Or u = 0 Then
      Dim gg As yGDI = yGDI(vhWnd, BColor, True) 'WM_PAINT事件里必须用这行初始化 yGDI
      MutexUnlock Mutex
      If mFrameColor <> -1 Then
         Dim aa As .hWnd = FindWindowEx(vhWnd, 0, "Edit", null)
         Dim bb As .hwnd = GetFocus()
         gg.Pen 1, IIf((bb = vhWnd Or bb = aa) And mFocusColor <> -1, mFocusColor, mFrameColor)
         gg.Brush
         gg.DrawFrame 0, 0
         'If (bb = vhWnd Or bb = aa) And mFocusColor <> -1 Then
         '   gg.Dpi = 1
         '   gg.DrawFrame 1, 1, gg.m_Width -2, gg.m_Height -2
         'End If
      End If
      Return
   End If
   
   Dim sel As Long = fp->CtlData(3) '当前选择的列表
   Dim As Long selX = LoWord(sel) -1, selY = HiWord(sel) -1
   Dim cw  As Single Ptr = Cast(Any Ptr, fp->CtlData(4)) '列宽度,0=数量 >0列宽。小数是宽度比例，整数是 100% DPI 的像素，<0 为自动设置
   Dim cwt As Single
   If cw = 0 Then cw = @cwt
   Dim ali  As Long Ptr = Cast(Any Ptr, fp->CtlData(5)) '各列对齐,0=数量 >0列对齐。0=左对齐(默认) 1=中对齐 2=右对齐
   Dim alit As Long
   If ali = 0 Then ali = @alit
   Dim ti  As Long '实际位置 环形数组转换成实际位置
   Dim tki As Long = fp->CtlData(9) '增加开始位置
   
   Dim i As Long, x As Long, y As Long
   This.Vscroll.hWndForm = fp->hWndParent 'GetParent(vhWnd)
   y = This.Vscroll.Value
   This.Hscroll.hWndForm = fp->hWndParent 'GetParent(vhWnd)
   x -= This.Hscroll.Value
   'EventProc  As Any Ptr '事件指针
   'EventIndex As Long    '控件数组
   'PrintA Hex(EventProc)  ,EventIndex
   If EventProc Then '自绘事件
      If EventIndex = -1 Then
         Dim ee As Function(hF As .hWnd, hC As .hWnd, SY As Long, IH As Long, sU As Long, nL As YFtableData Ptr, sI As Long, kM As Long, kP As Long) As LResult
         ee = EventProc
         If ee(fp->hWndParent, vhWnd, - y, mItemHeight, u, nList, sel, kMouse, kPress) Then MutexUnlock Mutex : Return
      Else
         Dim ee As Function(ii As Long, hF As .hWnd, hC As .hWnd, SY As Long, IH As Long, sU As Long, nL As YFtableData Ptr, sI As Long, kM As Long, kP As Long) As LResult
         ee = EventProc
         If ee(fp->Index, fp->hWndParent, vhWnd, - y, mItemHeight, u, nList, sel, kMouse, kPress) Then MutexUnlock Mutex : Return
      End If
   End If
   
   
   Dim gg  As yGDI   = yGDI(vhWnd, BColor, True) 'WM_PAINT事件里必须用这行初始化 yGDI
   Dim dpi As Single = gg.Dpi
   Dim ww  As Long   = gg.m_Width, hh As Long = gg.m_Height
   
   Dim ah As Long = DpiScaleI(mItemHeight) '行高
   Dim ai As Long '列表框中第一个可见项目
   
   If u * ah > hh Then ww -= 10 *dpi -1 '有滚动条时
   
   Dim evv() As String
   vbSplit(fp->nFont, ",", evv())
   ReDim Preserve evv(5)
   y = - y
   For ai = 0 To u -1
      If tki Then '
         ti = ai + tki
         If ti >= u Then ti -= u
      Else
         ti = ai
      End If
      If nList[ti].h = 0     Then nList[ti].h = ah
      If y + nList[ti].h > 0 Then Exit For '算出第一个显示的
      y += nList[ti].h
   Next
   If ai = u Then ai = u -1
   fp->CtlData(10) = ai
   'ai     = Int(y / ah)
   'y      = - y + ai *ah
   gg.dpi = 1
   Dim wz  As Long, wi     As Long, wu   As Long
   Dim tx  As Long, tw     As Long, tali As Long
   Dim prW As Long, prMaxW As Long '显示宽度，统计显示宽度，后面来设置滚动条
   
   gg.Font evv(0), ValInt(evv(1)) *dpi, ValInt(evv(2)), ValInt(evv(3)), ValInt(evv(4)), ValInt(evv(5))
   If mCheck Then gg.gpPen 1.5 *dpi, ColorGdiToGDIplue(fColor, 255)
   Dim toBack As Long = -1, okBack As Long = -1 '需要使用的背景色 实际使用的背景色
   Dim toFore As Long = -1, okFore As Long = -1 '需要使用的文字色 实际使用的文字色
   gg.Pen 0, 0
   Dim sTopLock  As Long '锁顶行时，最后要画一次 顶行
   Dim sLeftLock As Long, ColumnW(100) As Long
   Dim dTxW      As Long = gg.GetTextWidth(".") '单个字符宽度
   Dim maxh      As Long '最大高度，用于最后画垂直线，和内容对应
   Dim maxw      As Long '最大高度，用于最后画垂直线，和内容对应
   sColumnX(100) = 0
   For i = ai To u -1
      If sTopLock Then
         y = 0
      End If
      If tki Then '
         ti = i + tki
         If ti >= u Then ti -= u
      Else
         ti = i
      End If
      If i = 0 And mTopLock <> 0 Then '首行需要的颜色
         toBack = IIf(mTopBack <> -1, mTopBack, BColor)
         toFore = IIf(mTopFore = -1, fColor, mTopFore)
      ElseIf mFullRowSelect <> 0 And selY = i And mSelBack <> -1 Then '选择行需要的颜色
         toBack = mSelBack
         toFore = IIf(mSelFore = -1, fColor, mSelFore)
      ElseIf mFullRowSelect <> 0 And i + 1 = HiWord(kMouse) And mMoveColor <> -1 Then '鼠标移动到行上需要的颜色
         toBack = mMoveColor
         toFore = fColor
      ElseIf i = 0 And mTopBack <> -1 Then '首行需要的颜色
         toBack = mTopBack
         toFore = IIf(mTopFore = -1, fColor, mTopFore)
      ElseIf mGapBack <> -1 And (i Mod 2) = 0 Then
         toBack = mGapBack
         toFore = IIf(mGapFore = -1, fColor, mGapFore)
      Else
         toBack = BColor
         toFore = fColor
      End If
      Dim bHeightMax As Long = nList[ti].H
      If bHeightMax = 0 Then
         bHeightMax = ah '表示第一次显示
         SetTimer(hWndControl, 1801, 200, NULL)
      End If
      If okBack <> toBack Then
         okBack = toBack
         gg.Pen 0, 0
         gg.Brush okBack
         gg.DrawFrame 0, y, ww, bHeightMax
      End If
      
      tx  = x
      prW = 0
      wu  = UBound(nList[ti].zData)
      If wu < maxL -1 Then
         wu = maxL -1
         ReDim Preserve nList[ti].zData(wu)
      End If
      bHeightMax = ah
      maxw       = 0
      If wu > -1 Then
         If wu > 98 Then wu = 98
         sLeftLock = 0
         Dim clFore As Long = toFore '列文字色
         Dim wuok   As Long
         If sColumnX(100) <= wu Then sColumnX(100) = wu : wuok = 1
         For wi = 0 To wu
            clFore = toFore
            If wi + 1 > cw[0] Then
               tw = -1 '列宽度
            Else
               If cw[wi + 1] < 0 Then
                  tw = -1
               ElseIf cw[wi + 1] <= 1 Then
                  tw = ww *cw[wi + 1]
               Else
                  tw = cw[wi + 1] '列宽度
               end if
            End If
            'If wi = wu       Then tw           = ww - tx '最后一列，剩余的都属于它
            If tw = -1 Then
               If ColumnW(wi) = 0 Then
                  If wu = 0 Then
                     ColumnW(wi) = ww -1
                  Else
                     Dim qai As Long, qati As Long, qawi As Long, qaww As Long, qawwmax As Long, qah As Long
                     For qai = ai To u -1
                        If tki Then '
                           qati = qai + tki
                           If qati >= u Then qati -= u
                        Else
                           qati = qai
                        End If
                        If wi <= UBound(nList[qati].zData) Then
                           qaww = gg.GetTextWidth(nList[qati].zData(wi).sText) + 8 *dpi
                           'Print qai,qaww ,nList[qati].zData(wi).sText
                           If qaww > qawwmax Then qawwmax = qaww
                        End If
                        qah += ah
                        If qah > hh Then Exit For
                     Next
                     If mTopLock Then
                        If ai > 0 Then
                           qati = 0
                           If wi <= UBound(nList[qati].zData) Then
                              qaww = gg.GetTextWidth(nList[qati].zData(wi).sText) + 8 *dpi
                              If qaww > qawwmax Then qawwmax = qaww
                           End If
                        End If
                     End If
                     If mWordBreak <> 0 Then
                        If qawwmax > ww *0.8 Then qawwmax = ww *0.8
                     Else
                        If qawwmax > ww  * 0.95 Then qawwmax = ww*0.95
                     End If
                     ColumnW(wi) = qawwmax
                     'Print "-------",wi,qawwmax
                  End If
               End If
               tw = ColumnW(wi)
            End If
            If wuok          Then sColumnX(wi) = tx + tw
            If sLeftLock = 0 Then prW          += tw
            '预绘画，想求出高度，来画底色
            nList[ti].zData(wi).x = tx
            nList[ti].zData(wi).w = tw
            Dim th As Long, CH_E5A48DE98089E5AEBDE5BAA6_ As Long = IIf(mCheck <> 0 And wi = 0, 22 *dpi, 0)
            If tw <= dTxW Or mWordBreak = 0 Then '15 *dpi
               th = ah
            Else
               
               Dim Iconi As UInteger
               Iconi = nList[ti].zData(wi).IconIndex
               If Iconi = 0 Then
                  wz = 0
               ElseIf Iconi <= 9999 Then
                  wz = ah
               ElseIf Iconi <= &HFFFF Then
                  If Iconi <= &HFFFF Then
                     gg.Font "iconfont", 12 *dpi '字体图标
                     wz = gg.GetTextWidth(WChr(Iconi)) + 4 *dpi
                  Else '图标句柄
                     wz = ah
                  End If
               Else
                  DrawIconEx gg.m_Dc, x -2 *dpi, y + DpiScaleI(2), Cast(HICON, Iconi), ah - DpiScaleI(4), ah - DpiScaleI(4), NULL, NULL, DI_NORMAL
                  wz = ah
               End If
               gg.Font evv(0), ValInt(evv(1)) *dpi, ValInt(evv(2)), ValInt(evv(3)), ValInt(evv(4)), ValInt(evv(5))
               th = 6 *dpi + gg.DrawTextS(tx + wz + 3 *dpi + CH_E5A48DE98089E5AEBDE5BAA6_, y + 3 *dpi, tw - wz - 6 *dpi - CH_E5A48DE98089E5AEBDE5BAA6_, ah * 20, nList[ti].zData(wi).sText, tali Or DT_WORDBREAK Or DT_NOPREFIX Or DT_EDITCONTROL Or DT_CALCRECT)
               If th < ah Then th = ah
            End If
            If bHeightMax < th Then bHeightMax = th
            gg.Pen 0, 0
            If (mFullRowSelect <> 0 And selY = i) Or (i = 0 And mTopLock <> 0) Then
               '整行选中，选中优先
            ElseIf mFullRowSelect = 0 And selY = i And selX = wi And mSelBack <> -1 Then
               okBack = mSelBack
               gg.Brush okBack
               gg.DrawFrame tx, y, tw + 1, nList[ti].H
               If clFore <> mSelFore And mSelFore <> -1 Then
                  clFore = mSelFore
               End If
            ElseIf mFullRowSelect = 0 And i + 1 = HiWord(kMouse) And wi + 1 = LoWord(kMouse) And mMoveColor <> -1 Then
               okBack = mMoveColor
               gg.Brush okBack
               gg.DrawFrame tx, y, tw + 1, nList[ti].H
               If clFore <> fColor And fColor <> -1 Then
                  clFore = fColor
               End If
            ElseIf nList[ti].zData(wi).ColorBack <> -1 Then
               okBack = nList[ti].zData(wi).ColorBack
               gg.Brush okBack
               gg.DrawFrame tx, y, tw + 1, nList[ti].H
            ElseIf nList[ti].ColorBack <> -1 Then
               okBack = nList[ti].ColorBack
               gg.Brush okBack
               gg.DrawFrame tx, y, tw + 1, nList[ti].H
            ElseIf wi = 0 And (mLeftLock <> 0 Or mLeftBack <> -1) Then
               okBack = IIf(mLeftBack <> -1, mLeftBack, BColor)
               gg.Brush okBack
               gg.DrawFrame tx, y, tw + 1, nList[ti].H
               If clFore <> mLeftFore Then
                  clFore = mLeftFore
               End If
               If clFore = -1 Then clFore = fColor
            ElseIf i = 0 And mTopBack <> -1 And mLeftBack <> -1 Then '首行需要的颜色
               okBack = mTopBack
               gg.Brush okBack
               gg.DrawFrame tx, y, tw + 1, nList[ti].H
               If clFore <> mTopFore And mTopFore <> -1 Then
                  clFore = mTopFore
               End If
               
            End If
            
            If tw > dTxW Then '宽度太小 15 *dpi
               
               If wi + 1 > ali[0] Then
                  tali = 0
               Else
                  tali = ali[wi + 1]
               End If
               wz = 0
               Dim Iconi As UInteger
               Iconi = nList[ti].zData(wi).IconIndex
               If Iconi = 0 Then
                  wz = 0
               ElseIf Iconi <= 9999 Then
                  If Iconi >= LBound(vico) And Iconi <= UBound(vico) Then
                     gg.GpDrawVectorIcon(tx + 3 *dpi + CH_E5A48DE98089E5AEBDE5BAA6_, y + 2 *dpi, ah - 4 *dpi, ah - 4 *dpi, vico(Iconi), IIf((mFullRowSelect <> 0 And selY = i) Or (mFullRowSelect = 0 And selY = i And selX = wi), VicoColorSel, VicoColor))
                  End If
                  wz = ah
               ElseIf Iconi <= &HFFFF Then
                  gg.Font "iconfont", 12 *dpi '字体图标
                  wz     = gg.GetTextWidth(WChr(Iconi)) + 4 *dpi
                  okFore = clFore
                  gg.SetColor okFore
                  gg.DrawTextS(tx + 3 *dpi + CH_E5A48DE98089E5AEBDE5BAA6_, y + 3 *dpi, wz - CH_E5A48DE98089E5AEBDE5BAA6_, ah, WChr(Iconi), DT_SINGLELINE Or DT_NOPREFIX Or DT_WORD_ELLIPSIS)
               Else '图标句柄
                  DrawIconEx gg.m_Dc, tx + 3 *dpi + CH_E5A48DE98089E5AEBDE5BAA6_, y + 2 *dpi, Cast(HICON, Iconi), ah - 4 *dpi, ah - 4 *dpi, NULL, NULL, DI_NORMAL
                  wz = ah
               End If
               gg.Font evv(0), ValInt(evv(1)) *dpi, ValInt(evv(2)), ValInt(evv(3)), ValInt(evv(4)), ValInt(evv(5))
               If nList[ti].ColorText <> -1           Then clFore = nList[ti].ColorText
               If nList[ti].zData(wi).ColorText <> -1 Then clFore = nList[ti].zData(wi).ColorText
               If okFore <> clFore Then
                  okFore = clFore
                  gg.SetColor okFore
               End If
               If mCheck <> 0 And wi = 0 Then
                  If i = 0 And mTopLock <> 0 Then
                     '锁定后，当成表头，就不作用了。
                  Else
                     Dim ttx As Long = IIf(mLeftLock, 0, x) + 2 *dpi
                     gg.gpPen 1.5 *dpi, ColorGdiToGDIplue(okFore, 255)
                     gg.gpBrush
                     gg.gpDrawFrame 4 *dpi + ttx, ah / 2 -6 *dpi + y, 10 *dpi, 10 *dpi
                     If nList[ti].sel Then
                        gg.GpDrawLine 4 *dpi + ttx, ah       / 2 -4 *dpi + y, ttx + (3 + 6) *dpi, ah / 2 + 2 *dpi  + y
                        gg.GpDrawLine ttx + (3 + 6) *dpi, ah / 2 + 2 *dpi + y, ttx + (5 + 12) *dpi, ah / 2 -8 *dpi + y
                     End If
                  End If
               End If
               If mWordBreak Then
                  gg.DrawTextS(tx + wz + 3 *dpi + CH_E5A48DE98089E5AEBDE5BAA6_, y + 3 *dpi, tw - wz - 6 *dpi - CH_E5A48DE98089E5AEBDE5BAA6_, ah * 20, nList[ti].zData(wi).sText, tali Or DT_WORDBREAK Or DT_NOPREFIX Or DT_EDITCONTROL)
               Else
                  gg.DrawTextS(tx + wz + 3 *dpi + CH_E5A48DE98089E5AEBDE5BAA6_, y, tw - wz - 6 *dpi - CH_E5A48DE98089E5AEBDE5BAA6_, ah, nList[ti].zData(wi).sText, tali Or DT_VCENTER Or DT_SINGLELINE Or DT_NOPREFIX Or DT_WORD_ELLIPSIS)
               End If
               
               If mWordBreak = 0 Then
                  If i + 1 = HiWord(kMouse) And wi + 1 = LoWord(kMouse) Then
                     If kMouse <> TooltipI Then
                        TooltipI = kMouse
                        If IsWindow(TooltipWnd) Then DestroyWindow TooltipWnd
                        If wi <= wu AndAlso gg.GetTextWidth(nList[ti].zData(wi).sText) > tw - wz - 6 *dpi Then '当显示不够时，使用工具提示
                           TooltipWnd = FF_AddTooltip(vhWnd, nList[ti].zData(wi).sText, 0)
                        End If
                     End If
                  End If
               End If
            End If
            
            If sLeftLock Then Exit For
            tx += tw
            If maxw < tx Then maxw = tx
            If mLeftLock Then
               If wi = wu And nList[ti].zData(0).x < 0 Then
                  wi        = -1
                  tx        = 0
                  sLeftLock = 1
               End If
            End If
         Next
         'If mGridLines Then
         '   gg.Pen 1, mLinesColor
         '   For wi = 0 To wu
         '      gg.DrawLine sColumnX(wi), y-1, sColumnX(wi), bHeightMax
         '   Next
         'End If
      End If
      
      nList[ti].y = y
      If nList[ti].H <> bHeightMax Then
         nList[ti].H = bHeightMax '高度不对，需要重新设置
         SetTimer(hWndControl, 1801, 200, NULL) '延迟来设置滚动条，避免大量添加数据时比较卡
      End If
      If maxw < ww Then
         gg.Pen 0, 0
         gg.Brush BColor
         gg.DrawFrame maxw + 1, y, ww - maxw, bHeightMax
         
      End If
      y += bHeightMax
      If maxw > ww Then maxw = ww
      If mGridLines Then
         gg.Pen 1, mLinesColor
         gg.DrawLine 0, y -1, maxw, y -1
      End If
      
      If sTopLock     Then Exit For
      If prMaxW < prW Then prMaxW = prW
      If y > maxh     Then maxh   = y
      If y > hh Then
         maxh = hh
         If mTopLock Then
            sTopLock = 1
            i        = -1
         Else
            Exit For
         End If
         
      End If
      If mTopLock Then
         If i = u -1 Then
            i        = -1
            sTopLock = 1
         end if
      End If
   Next
   
   If mGridLines Then
      gg.Pen 1, mLinesColor
      wu = sColumnX(100)
      If wu > -1 Then
         'tx = x
         'If mCheck Then tx += 22 *dpi
         Dim cws0 As Long = sColumnX(0)
         For wi = 0 To wu
            tx = sColumnX(wi) '+= tw
            If mLeftLock <> 0 And tx < cws0 Then
               '锁定时，避免垂直线画在 首列上面
               gg.DrawLine cws0, 0, cws0, maxh
            Else
               gg.DrawLine tx, 0, tx, maxh
            End If
         Next
         
      End If
      gg.Pen 0, 0
   End If
   
   If mFrameColor <> -1 Then
      Dim aa As .hWnd = FindWindowEx(vhWnd, 0, "Edit", null)
      Dim bb As .hwnd = GetFocus()
      gg.Pen 1, IIf((bb = vhWnd Or bb = aa) And mFocusColor <> -1, mFocusColor, mFrameColor)
      gg.Brush
      gg.DrawFrame 0, 0
      'If (bb = vhWnd Or bb = aa) And mFocusColor <> -1 Then
      '   gg.dpi = 1
      '   gg.DrawFrame 1, 1, gg.m_Width -2, gg.m_Height -2
      'End If
   End If
   
   
   'gg.Pen 1, IIf(GetFocus() = vhWnd And mFocusLine <> 0, mSelBack, mLinesColor)
   'gg.Brush
   'gg.DrawFrame 0, 0
   
   This.Hscroll.hWndForm = fp->hWndParent 'GetParent(vhWnd)
   If prMaxW > ww Then
      If This.Hscroll.Visible = 0 Then
         This.Hscroll.Visible     = True
         This.Hscroll.LargeChange = ww
         This.Hscroll.nPage       = ww
         This.Hscroll.SmallChange = DpiScaleI(3)
      End If
      This.Hscroll.nMax = prMaxW - ww * 0.8
   Else
      If This.Hscroll.Visible Then This.Hscroll.Visible = 0
      This.Hscroll.nMax = 0
   End If
   MutexUnlock Mutex
End Sub

Function Class_YFtable.GetAn(fp As FormControlsPro_TYPE Ptr, xPos As Long, yPos As Long) As Long
   '获取鼠标在什么按钮
   MutexLock Mutex
   Dim u     As Long = IIf(fp->CtlData(7), fp->CtlData(8), fp->CtlData(1)) '列表数据组有多少个数据
   Dim nList As YFtableData Ptr = Cast(Any Ptr, IIf(fp->CtlData(7), fp->CtlData(7), fp->CtlData(0))) '  '列表数据组指针
   Dim xx    As Long, yy As Long
   If u > 0 And nList > 0 Then
      'This.Vscroll.hWndForm = hWndControl
      Dim ai As Long = fp->CtlData(10) '第一行显示
      'Dim y   As Long = - This.Vscroll.Value
      Dim ah  As Long = DpiScaleI(mItemHeight) '行高
      Dim tki As Long = fp->CtlData(9)         '增加开始位置
      Dim i   As Long, ti As Long
      If mTopLock <> 0 And yPos < nList[ti].H Then
         yy = 1
      Else
         For i = ai To u -1
            If tki Then '
               ti = i + tki
               If ti >= u Then ti -= u
            Else
               ti = i
            End If
            If nList[ti].h = 0 Then nList[ti].h = ah
            If yPos > nList[ti].y And yPos < (nList[ti].y + nList[ti].h) Then
               yy = i + 1
               Exit For
            End If
         Next
      End If
      If xPos <= sColumnX(0) Then '  mLeftLock <> 0 And
         xx = 1
      Else
         If sColumnX(100) >= 0 Then
            Dim xr  As Long = DpiScaleI(2)
            Dim sor As Long = 0
            For i As Long = 0 To sColumnX(100)
               If sColumnX(i) >= sColumnX(0) And xPos <= sColumnX(i) Then
                  '当固定首列后，sColumnX(i) 就可一比 sColumnX(0)小，那不允许
                  xx = i + 1
                  Exit For
               End If
            Next
         End If
      End If
      
   End If
   MutexUnlock Mutex
   Function = MAKELONG(xx, yy)
End Function
Function Class_YFtable.AddItem(sText As WString, IconIndex As UInteger = 0, DataValue As Integer = 0, ColorText As Long = -1, Sel As Long = 0, ColorBack As Long = -1) As Long
   Function = This.InsertItem( -1, sText, IconIndex, DataValue, ColorText, Sel, ColorBack)
End Function
Function Class_YFtable.InsertItem(nIndex As Long, TheText As WString, IconIndex As UInteger = 0, DataValue As Integer = 0, ColorText As Long = -1, Sel As Long = 0, ColorBack As Long = -1) As Long
   
   MutexLock Mutex
   '新增数据
   KillTimer(hWndControl, 1802)
   Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(hWndControl)
   If fp Then
      Dim nList As YFtableData Ptr = Cast(Any Ptr, fp->CtlData(0))
      Dim u     As Long = fp->CtlData(1) '多少数据
      Dim mu    As Long = fp->CtlData(2) '实体大小
      Dim i     As Long
      '需要的数据 超过实体大小
      If u + 1 > mu Then
         mu += 100
         fp->CtlData(2) = mu
         Dim snList As YFtableData Ptr = New YFtableData[mu]
         If u > 0 Then
            For i = 0 To u -1
               snList[i] = nList[i]
            Next
         End If
         If nList Then Delete[] nList
         nList          = snList
         fp->CtlData(0) = Cast(Integer, nList)
      End If
      '是否是插入
      If nIndex > -1 And nIndex < u Then
         For i = u -1 To nIndex Step -1
            Swap nList[i], nList[i + 1]
         Next
      Else
         nIndex = u
      End If
      fp->CtlData(1) += 1
      '包括当前行的颜色,文字多列用 WChr(1) 分割
      Dim tt() As StringW
      u = vbSplitW(TheText, WChr(1), tt())
      If u = 0 Then
         ReDim(nList[nIndex].zData)(0)
         If fp->CtlData(12)<1 Then fp->CtlData(12)=1
      Else
         If fp->CtlData(12)<u Then fp->CtlData(12)=u
         ReDim(nList[nIndex].zData)(u -1)
         For i = 0 To u -1
            nList[nIndex].zData(i).sText = tt(i)
         Next
      End If
      nList[nIndex].zData(0).IconIndex  = IconIndex
      nList[nIndex].DataValue          = DataValue
      nList[nIndex].ColorText          = ColorText
      nList[nIndex].Sel                = Sel
      nList[nIndex].ColorBack          = ColorBack
      'fp->CtlData(3)                   = MAKELONG(0, nIndex + 1)
      If xysx = 0 Then
         SetTimer(hWndControl, 1801, 100, NULL) '延迟来设置滚动条，避免大量添加数据时比较卡
         xysx = 1
      End If
   Else
      nIndex = -1
   End If
   MutexUnlock Mutex
   Function = nIndex
End Function
Property Class_YFtable.List(nIndex As Long) As StringW '返回/设置项目文本
   '检查窗口句柄是否有效
   Dim rr As StringW
   If IsWindow(hWndControl) Then
      '获取数据
      Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(hWndControl)
      If fp Then
         MutexLock Mutex
         Dim nList As YFtableData Ptr = Cast(Any Ptr, IIf(fp->CtlData(7), fp->CtlData(7), fp->CtlData(0)))
         If nList Then
            Dim u As Long = IIf(fp->CtlData(7), fp->CtlData(8), fp->CtlData(1)) '多少数据
            If nIndex >= 0 And nIndex < u Then
               Dim ti As Long = nindex '实际位置
               If fp->CtlData(7) Then '环形数组转换成实际位置
                  ti += fp->CtlData(9) '增加开始位置
                  If ti >= fp->CtlData(8) Then ti -= fp->CtlData(8)
               End If
               If UBound(nList[ti].zData) > -1 Then
                  For i As Long = 0 To UBound(nList[ti].zData)
                     If LenW(rr) Then rr &= WChr(1)
                     rr &= nList[ti].zData(i).sText
                  Next
               End If
            End If
         End If
         MutexUnlock Mutex
      End If
   End If
   Property = rr
End Property
Property Class_YFtable.List(nIndex As Long, sText As WString)
   If IsWindow(hWndControl) Then
      '获取数据
      Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(hWndControl)
      If fp Then
         MutexLock Mutex
         Dim nList As YFtableData Ptr = Cast(Any Ptr, IIf(fp->CtlData(7), fp->CtlData(7), fp->CtlData(0)))
         If nList Then
            Dim u As Long = IIf(fp->CtlData(7), fp->CtlData(8), fp->CtlData(1)) '多少数据
            If nIndex >= 0 And nIndex < u Then
               Dim ti As Long = nindex '实际位置
               If fp->CtlData(7) Then '环形数组转换成实际位置
                  ti += fp->CtlData(9) '增加开始位置
                  If ti >= fp->CtlData(8) Then ti -= fp->CtlData(8)
               End If
               Dim tt() As StringW
               u = vbSplitW(sText, WChr(1), tt())
               If u = 0 Then
                  ReDim(nList[ti].zData)(0)
               Else
                  ReDim(nList[ti].zData)(u -1)
                  For i As Long = 0 To u -1
                     nList[ti].zData(i).sText = tt(i)
                  Next
               End If
            End If
         End If
         MutexUnlock Mutex
         If xysx = 0 Then
            SetTimer(hWndControl, 1803, 100, NULL) '延迟刷新
            xysx = 1
         End If
      End If
   End If
End Property
Property Class_YFtable.Item(yIndex As Long) As YFtableData
   Dim rr As YFtableData
   If IsWindow(hWndControl) Then
      Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(hWndControl)
      If fp Then
         MutexLock Mutex
         Dim nList As YFtableData Ptr = Cast(Any Ptr, IIf(fp->CtlData(7), fp->CtlData(7), fp->CtlData(0)))
         If nList Then
            Dim u As Long = IIf(fp->CtlData(7), fp->CtlData(8), fp->CtlData(1)) '多少数据
            If yIndex >= 0 And yIndex < u Then
               Dim ti As Long = yIndex '实际位置
               If fp->CtlData(7) Then '环形数组转换成实际位置
                  ti += fp->CtlData(9) '增加开始位置
                  If ti >= fp->CtlData(8) Then ti -= fp->CtlData(8)
               End If
               rr = nList[ti]
            End If
         End If
         MutexUnlock Mutex
      End If
   End If
   Property = rr
End Property
Property Class_YFtable.Item(yIndex As Long, nData As YFtableData)
   If IsWindow(hWndControl) Then
      Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(hWndControl)
      If fp Then
         MutexLock Mutex
         Dim nList As YFtableData Ptr = Cast(Any Ptr, IIf(fp->CtlData(7), fp->CtlData(7), fp->CtlData(0)))
         If nList Then
            Dim u As Long = IIf(fp->CtlData(7), fp->CtlData(8), fp->CtlData(1)) '多少数据
            If yIndex >= 0 And yIndex < u Then
               Dim ti As Long = yIndex '实际位置
               If fp->CtlData(7) Then '环形数组转换成实际位置
                  ti += fp->CtlData(9) '增加开始位置
                  If ti >= fp->CtlData(8) Then ti -= fp->CtlData(8)
               End If
               nList[ti] = nData
            End If
         End If
         MutexUnlock Mutex
         If xysx = 0 Then
            SetTimer(hWndControl, 1803, 100, NULL) '延迟刷新
            xysx = 1
         End If
      End If
   End If
End Property

Function Class_YFtable.ItemGetIcon(yIndex As Long, xIndex As Long) As UInteger '返回/设置字体图标值
   Dim rr As YFtableData = This.Item(yIndex)
   If xIndex >= 0 And xIndex <= UBound(rr.zData) Then
      Function = rr.zData(xIndex).IconIndex
   End If
End Function
Sub Class_YFtable.ItemSetIcon(yIndex As Long, xIndex As Long, nIcon As UInteger)
   Dim rr As YFtableData = This.Item(yIndex)
   If xIndex >= 0 And xIndex <= UBound(rr.zData) Then
      rr.zData(xIndex).IconIndex = nIcon
      This.Item(yIndex)         = rr
   End If
End Sub
Property Class_YFtable.ItemData(nIndex As Long) As Integer '返回/设置指定项的
   Dim rr As YFtableData = This.Item(nIndex)
   Property = rr.DataValue
End Property
Property Class_YFtable.ItemData(nIndex As Long, nValue As Integer)
   Dim rr As YFtableData = This.Item(nIndex)
   rr.DataValue      = nValue
   This.Item(nIndex) = rr
End Property
Property Class_YFtable.ItemColorText(nIndex As Long) As Long
   Dim rr As YFtableData = This.Item(nIndex)
   Property = rr.ColorText
End Property
Property Class_YFtable.ItemColorText(nIndex As Long, nValue As Long )
   Dim rr As YFtableData = This.Item(nIndex)
   rr.ColorText      = nValue
   This.Item(nIndex) = rr
End Property
Property Class_YFtable.ItemColorBack(nIndex As Long) As Long
   Dim rr As YFtableData = This.Item(nIndex)
   Property = rr.ColorBack
End Property
Property Class_YFtable.ItemColorBack(nIndex As Long, nValue As Long )
   Dim rr As YFtableData = This.Item(nIndex)
   rr.ColorBack      = nValue
   This.Item(nIndex) = rr
End Property
Function Class_YFtable.ItemGetColorText(yIndex As Long, xIndex As Long) As Long '返回/设置文字颜色
   Dim rr As YFtableData = This.Item(yIndex)
   If xIndex >= 0 And xIndex <= UBound(rr.zData) Then
      Function = rr.zData(xIndex).ColorText
   End If
End Function
Sub Class_YFtable.ItemSetColorText(yIndex As Long, xIndex As Long, nValue As Long)
   Dim rr As YFtableData = This.Item(yIndex)
   If xIndex >= 0 And xIndex <= UBound(rr.zData) Then
      rr.zData(xIndex).ColorText = nValue
      This.Item(yIndex)          = rr
   End If
End Sub
Function Class_YFtable.ItemGetText(yIndex As Long, xIndex As Long) As StringW '返回/设置文字颜色
   Dim rr As YFtableData = This.Item(yIndex)
   If xIndex >= 0 And xIndex <= UBound(rr.zData) Then
      Function = rr.zData(xIndex).sText
   End If
End Function
Sub Class_YFtable.ItemSetText(yIndex As Long, xIndex As Long, nTxt As WString)
   Dim rr As YFtableData = This.Item(yIndex)
   Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(hWndControl)
   If fp = 0 Then Return 
   Dim maxl As Long = fp->CtlData(12) -1
   If UBound(rr.zData)<maxl Then ReDim Preserve rr.zData(maxl) '少于最大列数，就补齐  
   If xIndex >= 0 And xIndex <= UBound(rr.zData) Then
      rr.zData(xIndex).sText = nTxt
      This.Item(yIndex)      = rr
   End If
End Sub
Function Class_YFtable.ItemGetColorBack(yIndex As Long, xIndex As Long) As Long '返回/设置 行的单独背景色 GDI色 图标显示的颜色，-1时默认背景色
   Dim rr As YFtableData = This.Item(yIndex)
   If xIndex >= 0 And xIndex <= UBound(rr.zData) Then
      Function = rr.zData(xIndex).ColorBack
   End If
End Function
Sub Class_YFtable.ItemSetColorBack(yIndex As Long, xIndex As Long, nValue As Long)
   Dim rr As YFtableData = This.Item(yIndex)
   If xIndex >= 0 And xIndex <= UBound(rr.zData) Then
      rr.zData(xIndex).ColorBack = nValue
      This.Item(yIndex)          = rr
   End If
End Sub

Property Class_YFtable.ItemSel(nIndex As Long) As Long '返回/设置是否被选择（多选模式）
   Dim rr As YFtableData = This.Item(nIndex)
   Property = rr.Sel
End Property
Property Class_YFtable.ItemSel(nIndex As Long, nValue As Long)
   Dim rr As YFtableData = This.Item(nIndex)
   rr.Sel = nValue
   This.Item(nIndex) = rr
End Property
Property Class_YFtable.ItemHeight() As Long '返回属性
   If IsWindow(hWndControl) = 0 Then Return 0
   Return mItemHeight
End Property
Property Class_YFtable.ItemHeight(nValue As Long) '给属性赋值
   If IsWindow(hWndControl) = 0 Then Return
   mItemHeight = nValue
   Dim rc As Rect
   GetClientRect(hWndControl, @rc)
   Dim As Long ww = (rc.Right - rc.Left), hh = (rc.Bottom - rc.Top)
   Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(hWndControl)
   If fp = 0 Then Return   
   This.Vscroll.hWndForm = fp->hWndParent 'GetParent(hWndControl) 
   This.Vscroll.nMin     = 0
   'This.Vscroll.Frame =True
   This.Vscroll.SmallChange = DpiScaleI(3)
   This.Vscroll.LargeChange = hh
   This.Vscroll.nPage       = hh
   This.Vscroll.Move ww - DpiScaleI(10) -1, 1, DpiScaleI(10), hh -2
   This.Vscroll.Refresh
   
End Property
Property Class_YFtable.TopIndex() As Long '返回/设置 列表框中第一个可见项目(从零开始的索引)。
   If IsWindow(hWndControl) = 0 Then Return 0
   Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(hWndControl)
   If fp = 0 Then Return 0
   Dim rr As Long = fp->CtlData(10)
   If mTopLock Then rr += 1
   
   Property = rr
End Property
Property Class_YFtable.TopIndex(nIndex As Long)
   If IsWindow(hWndControl) = 0 Then Return
   Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(hWndControl)
   If fp = 0 Then Return
   Dim ah As Long = DpiScaleI(mItemHeight) '行高
   MutexLock Mutex
   Dim nList As YFtableData Ptr = Cast(Any Ptr, IIf(fp->CtlData(7), fp->CtlData(7), fp->CtlData(0))) '  '列表数据组指针
   If nList = 0 Then MutexUnlock Mutex : Return
   Dim u As Long = IIf(fp->CtlData(7), fp->CtlData(8), fp->CtlData(1)) '多少数据
   If u = 0      Then MutexUnlock Mutex : Return
   If nIndex > u Then nIndex = u
   Dim i As Long, y As Long, ky As Long
   If nIndex < 0 Then nIndex = 0
   If mTopLock Then
      If nIndex < 1 Then nIndex = 1
      If u = 1      Then MutexUnlock Mutex : Return
      ky = nList[0].h
      If ky = 0 Then ky = ah
   End If
   Dim v As Long
   For i = IIf(mTopLock, 1, 0) To nIndex -1
      If nList[i].h = 0 Then nList[i].h = ah
      v += nList[i].h
   Next
   MutexUnlock Mutex
   This.Vscroll.hWndForm    = fp->hWndParent 'GetParent(hWndControl)
   This.Vscroll.Value       = v
   This.Vscroll.UserData(0) = v
   This.Refresh()

   SetTimer(hWndControl, 1805, 300, NULL)
End Property
Function Class_YFtable.SelCount() As Long '
   '获取选择数量
   If IsWindow(hWndControl) = 0 Then Return 0
   Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(hWndControl)
   If fp = 0 Then Return 0
   MutexLock Mutex
   Dim nList As YFtableData Ptr = Cast(Any Ptr, IIf(fp->CtlData(7), fp->CtlData(7), fp->CtlData(0)))
   Dim u     As Long = IIf(fp->CtlData(7), fp->CtlData(8), fp->CtlData(1)) '多少数据
   Dim i     As Long, jj As Long
   If u > 0 Then
      Dim ti As Long '实际位置
      For i = 0 To u -1
         ti = i
         If fp->CtlData(7) Then '环形数组转换成实际位置
            ti += fp->CtlData(9) '增加开始位置
            If ti >= fp->CtlData(8) Then ti -= fp->CtlData(8)
         End If
         If nList[ti].Sel Then jj += 1
      Next
   End If
   MutexUnlock Mutex
   Return jj
End Function
Function Class_YFtable.RemoveItem(nIndex As Long) As Long '删除一个项目，返回剩余项目数
   If IsWindow(hWndControl) = 0 Then Return 0
   Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(hWndControl)
   If fp = 0 Then Return 0
   KillTimer(hWndControl, 1802)
   MutexLock Mutex
   Dim nList As YFtableData Ptr = Cast(Any Ptr, fp->CtlData(0))
   Dim u     As Long = fp->CtlData(1) '多少数据
   Dim i     As Long
   MutexUnlock Mutex
   If nIndex < 0 Then '全部清除， 实体数据，只增加不删除，直到销毁控件时才回收内存。
      MutexLock Mutex
      fp->CtlData(1) = 0
      fp->CtlData(3) = 0
      Dim cw As Single Ptr = Cast(Any Ptr, fp->CtlData(4)) '列宽度,0=数量 >0列宽。小数是宽度比例，整数是 100% DPI 的像素，<0 为自动设置
      If cw Then Delete[] cw
      fp->CtlData(4) = 0 '列宽度，数组指针，数组第一个，表示有多少个数组，接下来是每个列的宽度（像素）
      fp->CtlData(12) = 0
      MutexUnlock Mutex
      This.Vscroll.hWndForm = fp->hWndParent 'GetParent(hWndControl)
      This.Vscroll.Value    = 0
      This.Vscroll.Visible  = 0
      This.Vscroll.nMax     = 0
      This.Refresh
      u    = 0
      xysx = 0
   Else
      If nIndex < u Then
         MutexLock Mutex
         If nIndex < u -1 Then
            For i = nIndex To u -2
               Swap nList[i], nList[i + 1]
            Next
         End If
         u -= 1
         fp->CtlData(1) = u
         Dim rc As Rect
         GetClientRect(hWndControl, @rc)
         Dim As Long ww = (rc.Right - rc.Left), hh = (rc.Bottom - rc.Top)
         Dim As Long ah = DpiScaleI(mItemHeight)
         Dim v As Long
         For i = 0 To u -1
            If nList[i].h = 0 Then nList[i].h = ah
            v += nList[i].h
         Next
         MutexUnlock Mutex
         This.Vscroll.hWndForm = fp->hWndParent 'GetParent(hWndControl)
         This.Vscroll.nMax     = v - hh * 0.8 + DpiScaleI(10)
         MutexLock Mutex
         fp->CtlData(3) = 0
         If u < 1 Then
            Dim cw As Single Ptr = Cast(Any Ptr, fp->CtlData(4)) '列宽度,0=数量 >0列宽。小数是宽度比例，整数是 100% DPI 的像素，<0 为自动设置
            If cw Then Delete[] cw
            fp->CtlData(4) = 0 '列宽度，数组指针，数组第一个，表示有多少个数组，接下来是每个列的宽度（像素）
            fp->CtlData(12) = 0
         End If
         MutexUnlock Mutex
         If u <= hh Then '显示不够，启用滚动条
            This.Vscroll.Value   = 0
            This.Vscroll.Visible = 0
         Else
            This.Vscroll.Visible = True
         End If
         This.Vscroll.Refresh
         If xysx = 0 Then
            SetTimer(hWndControl, 1801, 100, NULL) '延迟刷新
            xysx = 1
         End If
      End If
   End If
   This.Text.hWndForm = fp->hWndParent 'GetParent(hWndControl)
   'Print "This.Text", This.Text.IDC , This.Text.hWnd , GetParent(hWndControl)  ,fp->hWndParent
   
   If This.Text.Visible Then
      This.Text.Visible = 0
      Dim As Long xx = LoWord(fp->CtlData(11)), yy = HiWord(fp->CtlData(11))
      SendMessage(hWndControl, WM_USER + 105, xx -1, yy -1)
   End If
   
   Function = u
End Function
Sub Class_YFtable.Clear() '删除组合框中所有项目。
   This.RemoveItem -1
End Sub
Property Class_YFtable.MoveColor() As Long '返回属性
   Return mMoveColor
End Property
Property Class_YFtable.MoveColor(bValue As Long) '给属性赋值
   mMoveColor = bValue
   This.Refresh() '刷新控件
   
End Property
Property Class_YFtable.BackColor() As Long '返回/设置背景色： RGB 颜色值(用 BGR(r, g, b) 获取)
   Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(hWndControl)
   If fp Then
      Dim cc As Long = GetCodeColorGDI(fp->BackColor)
      If cc = -1 Then cc = GetSysColor(COLOR_BTNFACE)
      Return cc
   End If
End Property
Property Class_YFtable.BackColor(nColor As Long)
   If IsWindow(hWndControl) Then
      Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(hWndControl)
      If fp Then
         fp->BackColor = nColor
         This.Refresh() '刷新控件
      End If
   End If
End Property
Property Class_YFtable.ForeColor() As Long '返回/设置前景色： RGB 颜色值(用 BGR(r, g, b) 获取)
   Dim fp As FormControlsPro_TYPE ptr = vfb_Get_Control_Ptr(hWndControl)
   if fp then
      Dim cc As Long = GetCodeColorGDI(fp->ForeColor)
      if cc = -1 then cc = GetSysColor(COLOR_BTNTEXT)
      Return cc
   end if
End Property
Property Class_YFtable.ForeColor(nColor As Long)
   If IsWindow(hWndControl) Then
      Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(hWndControl)
      if fp then
         fp->ForeColor = nColor
         This.Refresh() '刷新控件
      End If
   End If
End Property
Property Class_YFtable.SelFore() As Long '返回属性
   Return mSelFore
End Property
Property Class_YFtable.SelFore(nColor As Long) '给属性赋值
   mSelFore = nColor
   This.Refresh()
End Property
Property Class_YFtable.SelBack() As Long '返回属性
   Return mSelBack
End Property
Property Class_YFtable.SelBack(nColor As Long) '给属性赋值
   mSelBack = nColor
   This.Refresh()
End Property
Property Class_YFtable.GapFore() As Long '返回属性
   Return mGapFore
End Property
Property Class_YFtable.GapFore(nColor As Long) '给属性赋值
   mGapFore = nColor
   This.Refresh()
End Property
Property Class_YFtable.GapBack() As Long '返回属性
   Return mGapBack
End Property
Property Class_YFtable.GapBack(nColor As Long) '给属性赋值
   mGapBack = nColor
   This.Refresh()
End Property
Property Class_YFtable.TopFore() As Long '返回属性
   Return mTopFore
End Property
Property Class_YFtable.TopFore(nColor As Long) '给属性赋值
   mTopFore = nColor
   This.Refresh()
End Property
Property Class_YFtable.TopBack() As Long '返回属性
   Return mTopBack
End Property
Property Class_YFtable.TopBack(nColor As Long) '给属性赋值
   mTopBack = nColor
   This.Refresh()
End Property
Property Class_YFtable.LeftFore() As Long '返回属性
   Return mLeftFore
End Property
Property Class_YFtable.LeftFore(nColor As Long) '给属性赋值
   mLeftFore = nColor
   This.Refresh()
End Property
Property Class_YFtable.LeftBack() As Long '返回属性
   Return mLeftBack
End Property
Property Class_YFtable.LeftBack(nColor As Long) '给属性赋值
   mLeftBack = nColor
   This.Refresh()
End Property
Property Class_YFtable.TopLock() As Long '返回属性
   Return mTopLock
End Property
Property Class_YFtable.TopLock(nColor As Long) '给属性赋值
   mTopLock = nColor
   This.Refresh()
End Property
Property Class_YFtable.LeftLock() As Long '返回属性
   Return mLeftLock
End Property
Property Class_YFtable.LeftLock(nColor As Long) '给属性赋值
   mLeftLock = nColor
   This.Refresh()
End Property
Property Class_YFtable.ScrollFore() As Long '返回属性
   Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(hWndControl)
   If fp = 0 Then Return 0  
   This.Vscroll.hWndForm = fp->hWndParent 'GetParent(hWndControl) 
   Return This.Vscroll.ForeColor
End Property
Property Class_YFtable.ScrollFore(nColor As Long) '给属性赋值
   Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(hWndControl)
   If fp = 0 Then Return   
   This.Vscroll.hWndForm = fp->hWndParent 'GetParent(hWndControl)       
   This.Hscroll.hWndForm = fp->hWndParent 'GetParent(hWndControl)       
   This.Vscroll.ForeColor = nColor
   This.Hscroll.ForeColor = nColor
End Property
Property Class_YFtable.ScrollBack() As Long '返回属性
   Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(hWndControl)
   If fp = 0 Then Return 0  
   This.Vscroll.hWndForm = fp->hWndParent 'GetParent(hWndControl) 
   Return This.Vscroll.BackColor
End Property
Property Class_YFtable.ScrollBack(nColor As Long) '给属性赋值
   Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(hWndControl)
   If fp = 0 Then Return   
   This.Vscroll.hWndForm = fp->hWndParent 'GetParent(hWndControl)       
   This.Hscroll.hWndForm = fp->hWndParent 'GetParent(hWndControl)       
   This.Vscroll.BackColor = nColor
   This.Hscroll.BackColor = nColor
End Property
Property Class_YFtable.ScrollMove() As Long '返回属性
   Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(hWndControl)
   If fp = 0 Then Return 0  
   This.Vscroll.hWndForm = fp->hWndParent 'GetParent(hWndControl) 
   Return This.Vscroll.MoveColor
End Property
Property Class_YFtable.ScrollMove(nColor As Long) '给属性赋值
   Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(hWndControl)
   If fp = 0 Then Return   
   This.Vscroll.hWndForm = fp->hWndParent 'GetParent(hWndControl)       
   This.Hscroll.hWndForm = fp->hWndParent 'GetParent(hWndControl)       
   This.Vscroll.MoveColor = nColor
   This.Hscroll.MoveColor = nColor
End Property
Property Class_YFtable.FrameColor() As Long '返回属性
   Return mFrameColor
End Property
Property Class_YFtable.FrameColor(nColor As Long) '给属性赋值
   mFrameColor = nColor
   This.Refresh()
End Property
Property Class_YFtable.FocusColor() As Long '返回属性
   Return mFocusColor
End Property
Property Class_YFtable.FocusColor(nColor As Long) '给属性赋值
   mFocusColor = nColor
   This.Refresh()
End Property


Property Class_YFtable.Check() As Long '返回/设置 是否显示复选框
   Return mCheck
End Property
Property Class_YFtable.Check(bValue As Long) '
   mCheck = bValue
   This.Refresh()
End Property
Property Class_YFtable.WordBreak() As Long '返回/设置 是否自动换行，当表格宽度不够显示文字后，自动回到下一行显示。 {=.True.False}
   Return mWordBreak
End Property
Property Class_YFtable.WordBreak(bValue As Long) '
   mWordBreak = bValue
   This.Refresh()
End Property

Property Class_YFtable.GridLines() As Long '返回属性
   Return mGridLines
End Property
Property Class_YFtable.GridLines(bValue As Long) '给属性赋值
   mGridLines = bValue
   This.Refresh()
End Property
Property Class_YFtable.LinesColor() As Long '返回属性
   Return mLinesColor
End Property
Property Class_YFtable.LinesColor(bValue As Long) '给属性赋值
   mLinesColor = bValue
   This.Refresh()
End Property
Sub Class_YFtable.SetEventProc(Index As Long, pProc As Any Ptr) '
   EventIndex = Index '用来表示控件数组，没数组就是-1
   EventProc  = pProc
End Sub
Function Class_YFtable.ListCount() As Long '检索组合框列表框中的项目数。
   If IsWindow(hWndControl) Then
      '获取数据
      Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(hWndControl)
      If fp Then
         MutexLock Mutex
         Dim nList As YFtableData Ptr = Cast(Any Ptr, IIf(fp->CtlData(7), fp->CtlData(7), fp->CtlData(0)))
         If nList Then
            Function = IIf(fp->CtlData(7), fp->CtlData(8), fp->CtlData(1)) '多少数据
         End If
         MutexUnlock Mutex
      End If
   End If
End Function
Property Class_YFtable.ListIndex() As Long '返回/设置项目
   Dim As Long selY = HiWord(This.ListIndexXy) -1 '
   Property = selY
End Property
Property Class_YFtable.ListIndex(nIndex As Long)
   This.ListIndexXy = MAKELONG(1, nIndex + 1)
End Property
Property Class_YFtable.ListIndexXY() As Long '返回/设置项目
   
   If IsWindow(hWndControl) Then
      '获取数据
      Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(hWndControl)
      If fp Then
         MutexLock Mutex
         
         Dim sel As Long = fp->CtlData(3) '当前选择的列表
         Property = sel
          
         MutexUnlock Mutex
      End If
   End If

End Property
Property Class_YFtable.ListIndexXY(xyIndex As Long)
   If IsWindow(hWndControl) Then
      '获取数据
      Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(hWndControl)
      If fp Then
         MutexLock Mutex
         Dim nList As YFtableData Ptr = Cast(Any Ptr, IIf(fp->CtlData(7), fp->CtlData(7), fp->CtlData(0)))
         Dim u     As Long = IIf(fp->CtlData(7), fp->CtlData(8), fp->CtlData(1)) '多少数据
         Dim As Long selX = LoWord(xyIndex) -1, selY = HiWord(xyIndex) -1
         If selY < 0 Or selY >= u Then
            selY = -1
         Else
            If selX < 0 Or selX > UBound(nList[selY].zData) Then selX = -1
         End If
         Dim sel As Long = fp->CtlData(3) '当前选择的列表
         fp->CtlData(3) = MAKELONG(selX + 1, selY + 1) '当前选择的列表
         Dim v As Long, vv As Long, nv As Long
         Dim ah As Long = DpiScaleI(mItemHeight) '行高
         Dim vh As Long = ah
         MutexUnlock Mutex
         selX = LoWord(xyIndex) -1
         selY = HiWord(xyIndex) -1
         'Print selX , selY ,v
         This.TopIndex =  selY - Int(Int(This.Height /ah) /2) +1
         This.Hscroll.hWndForm = fp->hWndParent 'GetParent(hWndControl)
         If selX < 1 And mLeftLock <> 0 Then
         ElseIf selX >= 0 And selX <= sColumnX(100) Then
            v = This.Hscroll.Value
            'Print selX,sColumnX(0 ) ,sColumnX(1),sColumnX(2)
            If (selX = 0 And v > 0) Then
               This.Hscroll.Value = 0
               'ElseIf sColumnX(selX -1) < 0 Then
               'This.Hscroll.Value = v + sColumnX(selX -1)
               'ElseIf sColumnX(selX) > This.Hscroll.nPage Then
               'This.Hscroll.Value = v + (sColumnX(selX) - This.Hscroll.nPage)
            End If
         End If
         kMouse = 0 '鼠标在那个按钮上，0表示不在按钮上，xy
         kPress = 0 '鼠标是不是按下
         xysx   = 0
         'SetTimer(hWndControl, 1801, 100, NULL)
         'This.Vscroll.UserData(0) = vv
         This.Refresh()
         SetTimer(hWndControl, 1805, 300, NULL)
         'Print "selY",selY
      End If
   End If
   
End Property
Function Class_YFtable.GetTopY() As Long
   Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(hWndControl)
   If fp Then
      MutexLock Mutex
      Dim nList As YFtableData Ptr = Cast(Any Ptr, IIf(fp->CtlData(7), fp->CtlData(7), fp->CtlData(0))) '  '列表数据组指针
      If nList Then
         Dim u As Long = IIf(fp->CtlData(7), fp->CtlData(8), fp->CtlData(1)) '多少数据
         If u > 0 Then
            Dim nIndex As Long = fp->CtlData(10)
            If nIndex + 1 > u Then nIndex = u -1
            Dim i As Long, y As Long, ky As Long
            If nIndex < 0 Then nIndex = 0
            If mTopLock Then
               If nIndex < 1 Then nIndex = 1
               If u = 1      Then nIndex = 0
            End If
            Function = nList[nIndex].y
         End If
      End If
      MutexunLock Mutex
   End If
End Function

Function Class_YFtable.GetPosIndex(xPos As Long, yPos As Long) As Long '
   Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(hWndControl)
   If fp Then
      Function = GetAn(fp, xPos, yPos)
   End If
End Function

Property Class_YFtable.ColumnWidth() As String '返回属性
   Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(hWndControl)
   If fp Then
      MutexLock Mutex
      Dim cw As Single Ptr = Cast(Any Ptr, fp->CtlData(4)) '列宽度,0=数量 >0列宽。小数是宽度比例，整数是 100% DPI 的像素，<0 为自动设置
      If cw Then
         Dim u As Long = cw[0]
         Dim i As Long, s As String
         For i = 1 To u
            If Len(s) Then s &= ","
            If cw[i] < 0 Then
               s &= ""
            ElseIf cw[i] <= 1 Then
               s &= Int(cw[i] * 100) & "%"
            Else
               s &= Str(DpiUnScaleI(Int(cw[i])))
            End If
         Next
         MutexUnlock Mutex
         Return s
      End If
      MutexUnlock Mutex
   end if
End Property
Property Class_YFtable.ColumnWidth(bValue As String) 'String
   Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(hWndControl)
   If fp Then
      MutexLock Mutex
      Dim cw As Single Ptr = Cast(Any Ptr, fp->CtlData(4)) '列宽度,0=数量 >0列宽。小数是宽度比例，整数是 100% DPI 的像素 ，<0 为自动设置
      If cw Then Delete[] cw
      Dim cc() As String
      Dim u    As Long = vbSplit(bValue, ",", cc())
      If u Then
         cw    = New Single[u + 1]
         cw[0] = u
         Dim i As Long
         For i = 0 To u -1
            cc(i) = Trim(cc(i))
            If cc(i) = "" Then 
               cw[i + 1] =-1
            ElseIf Right(cc(i), 1) = "%" Then
               cc(i) = .Left(cc(i), Len(cc(i)) -1)
               cw[i + 1] = Val(cc(i)) / 100
            Else
               cw[i + 1] = DpiScaleI(Val(cc(i)))
            End If
         Next
      Else
         cw = 0
      End If
      fp->CtlData(4) = Cast(Integer, cw)
      MutexUnlock Mutex
      If xysx = 0 Then
         SetTimer(hWndControl, 1801, 100, NULL) '延迟来设置滚动条，避免大量添加数据时比较卡
         xysx = 1
      End If
   End If
End Property
Property Class_YFtable.ColumnAlignment() As String '返回属性
   Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(hWndControl)
   If fp Then
      MutexLock Mutex
      Dim ali As Long Ptr = Cast(Any Ptr, fp->CtlData(5)) '各列对齐,0=数量 >0列对齐。0=左对齐(默认) 1=中对齐 2=右对齐
      If ali Then
         Dim u As Long = ali[0]
         Dim i As Long, s As String
         For i = 1 To u
            If Len(s) Then s &= ","
            s &= Str(ali[i])
         Next
         MutexUnlock Mutex
         Return s
      End If
      MutexUnlock Mutex
   end if
End Property
Property Class_YFtable.ColumnAlignment(bValue As String) 'String
   Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(hWndControl)
   If fp Then
      MutexLock Mutex
      Dim ali As Long Ptr = Cast(Any Ptr, fp->CtlData(5)) '各列对齐,0=数量 >0列对齐。0=左对齐(默认) 1=中对齐 2=右对齐
      If ali Then Delete[] ali
      Dim cc() As String
      Dim u    As Long = vbSplit(bValue, ",", cc())
      If u Then
         ali    = New Long[u + 1]
         ali[0] = u
         Dim i As Long
         For i = 0 To u -1
            ali[i + 1] = Val(cc(i))
         Next
      Else
         ali = 0
      End If
      fp->CtlData(5) = Cast(Integer, ali)
      MutexUnlock Mutex
      If xysx = 0 Then
         SetTimer(hWndControl, 1801, 100, NULL) '延迟来设置滚动条，避免大量添加数据时比较卡
         xysx = 1
      End If
   End If
End Property

Sub Class_YFtable.BindArray(Array() As YFtableData, ArrayU As Long, Arrayi As Long) '绑定一个二维字符数组(数组下标必须是0)，ArrayU=0 解除绑定，ArrayU>0 绑定多少数组
   Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(hWndControl)
   If fp Then
      MutexLock Mutex
      If ArrayU = 0 Then
         fp->CtlData(7) = 0 '绑定数组指针
         fp->CtlData(8) = 0 '绑定数组个数
         fp->CtlData(9) = 0 '数组开始位置
      Else
         fp->CtlData(7) = Cast(Integer, @Array(0)) '绑定数组指针
         fp->CtlData(8) = ArrayU '绑定数组个数
         fp->CtlData(9) = Arrayi '数组开始位置
         Dim i As Long = ArrayU -1 + Arrayi '最后一个位置
         If i >= ArrayU Then i -= ArrayU '环形数组，超过了，从头开始
         'Dim sel As Long = fp->CtlData(3) '当前选择的列表
         'Dim As Long selX = LoWord(sel) -1, selY = HiWord(sel) -1
         fp->CtlData(3) = MAKELONG(1, ArrayU)
      End If
      MutexUnlock Mutex
      This.Vscroll.hWndForm = fp->hWndParent 'GetParent(hWndControl)
      This.Vscroll.Value    = This.Vscroll.nMax
      'Print fp->CtlData(3),This.Vscroll.nMax
      If xysx = 0 Then
         SetTimer(hWndControl, 1801, 100, NULL) '延迟来设置滚动条，避免大量添加数据时比较卡
         xysx = 1
      End If
   End If
   
End Sub
Property Class_YFtable.FullRowSelect() As Long '返回属性
   Return mFullRowSelect
End Property
Property Class_YFtable.FullRowSelect(bValue As Long) '给属性赋值
   mFullRowSelect = bValue
   This.Refresh
End Property
Property Class_YFtable.Editable() As Long '返回属性
   Return mEditable
End Property
Property Class_YFtable.Editable(bValue As Long) '给属性赋值
   mEditable = bValue
End Property






