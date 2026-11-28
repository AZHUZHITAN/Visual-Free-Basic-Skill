# 典型示例与 Window9 库（提炼自 Projects/ 与 window9 库）

> 资料来源：
> - `Projects/ExProject/综合例题/`（33 个 VFB GUI 示例工程，每个含 `.ffp` 工程文件与 `forms/*.frm`、`modules/*.inc`）
> - `Projects/ExProject/纯代码例题/`（10 个分类的纯 FreeBasic 代码示例）
> - `Projects/ExProject/window9库源码/`（Window9 库：`window9.bi` 声明 + `inc/` 309 个实现文件 + `Window9.bas` VFB 工程）
> - `.workbuddy/chm_extract/window9/`（window9.chm 提取的 668 个 HTML 参考页 + `window9.hhc` 目录，共 613 个函数条目）
>
> 本文所有代码片段均为真实摘录，注明出处文件。

---

## 第一节 综合例题项目总览

综合例题共 33 个项目（实际目录清单）：

| # | 项目 | 一句话功能 |
|---|------|-----------|
| 1 | 基础方法例题 | VFB 入门总纲：控件类/函数双用法、多窗口、模态、弹出菜单、OwnerDraw 自绘、内存 DC 绘图 |
| 2 | sqlite数据库 | 用 SQLiteBox 控件打开 .db 文件并执行 SQL 查询，结果二维数组遍历输出 |
| 3 | miniblink写HTM界面例题 | 用 miniblink 内核加载本地 HTML 作为软件界面，JS 与本地函数互相调用（`wkeJsBindFunction`） |
| 4 | 用户控件制作例题 | 纯 GDI/GDI+ 自绘"工程标签 Tab"控件（YFproTab 类），演示 VFB 用户控件完整模式 |
| 5 | 开发DLL例题 | 用 VFB 编译 DLL：`Export` 导出函数、DLL 加载/卸载入口、FB DLL 符号说明 |
| 6 | ListView自绘例题 | `NM_CUSTOMDRAW` 消息逐格自绘 ListView，单元格内画进度条（游戏血条/蓝条风格） |
| 7 | 调试输出窗口 | 自制屏幕底部调试输出窗（自绘 ListBox 环形缓冲 1000 条 + 右键复制菜单） |
| 8 | 进程通信之内存共享例题 | `CreateFileMapping`/`MapViewOfFile` 共享内存，跨进程读写数据 |
| 9 | 调用DLL例题 | EXE 中声明并调用外部 DLL 函数 |
| 10 | FB写DLL给VB调用 | 生成供 VB 调用的 DLL（导出名与符号处理） |
| 11 | VFB免注册调用大漠例子 | 免 COM 注册调用大漠插件（内存加载 DLL + 直接取函数地址） |
| 12 | hookAPI | API 钩子演示 |
| 13 | mCtrl控件例题 | mCtrl 第三方控件库的使用 |
| 14 | ComDemo2.2修改版 | COM 组件调用演示 |
| 15 | ADO例题 | ADO 数据库连接访问 |
| 16 | 测试Sqlite3类 | 以类方式封装 sqlite3 C API 的测试 |
| 17 | RichTextBox鼠标取词 | RichEdit 控件中取鼠标所在位置的词 |
| 18 | ListView自绘例题 | （见第 6 项） |
| 19 | TreeView控件基本用法 | 树视图添加/遍历节点 |
| 20 | VFB5启动画面例题 | 软件启动画面（Splash）制作 |
| 21 | VFB_Combo控件按键事件 | ComboBox 按键事件处理 |
| 22 | PNG窗口例题 | GDI+ 半透明/异形 PNG 贴图窗口 |
| 23 | GDI动画-局部绘画-等待加载例题演示 | 局部重绘 + 定时器驱动的加载动画 |
| 24 | GDI类测试 | yGDI 自绘类用法测试 |
| 25 | 电子琴 | Beep/音频 API 模拟电子琴按键发声 |
| 26 | 网络测试 | 网络 API 基本测试 |
| 27 | 自动校时 | 联网获取标准时间并校正系统时间 |
| 28 | 获取网卡信息 | 枚举本机网卡信息 |
| 29 | 从EXE里提取图标 | 提取 EXE 内嵌图标资源 |
| 30 | 从系统DLL里获取图标 | 从 shell32 等系统 DLL 提取图标 |
| 31 | 正则表达式 | VFB 内置正则表达式库用法 |
| 32 | 通用数字签名软件 | 文件 MD5/签名计算工具软件 |
| 33 | 鼠标精灵 | 模拟鼠标操作（SendInput/mouse_event） |

> 注：目录名以实际为准；个别项目（如 ListView自绘）含多个备份目录 `bak/`，分析时以 `forms/` 最新代码为准。

---

## 第二节 六个代表项目深度解析

### 2.1 基础方法例题（VFB 入门总纲）

**功能**：一个窗口内集中演示 VFB 最常用的操作——列表框增删项、显示第二个窗口（普通/模态）、改窗口标题、全局变量、弹出菜单、OwnerDraw 自绘 ListBox、Picture 控件内存 DC 绘图、窗口尺寸事件中控件随动。

**技术要点**
1. **类方式 vs 函数方式**：同一操作有两种写法，类方式 `List1.AddItem(bb)`，函数方式 `FF_ListBox_AddString(HWND_FORM1_LIST1, bb)`。示例把两种都写出来并注释其中一种。
2. **事件函数命名规则**：`Form1_Command1_BN_Clicked`、`Form1_WM_Create`、`Form1_WM_Size`、`Form1_Custom` 等，VFB 按名字自动挂接事件。
3. **全局变量**：`Dim Shared`（forms/Form1.frm:375）。
4. **弹出菜单**：WM_Create 里 `CreatePopupMenu` + `AddMenu`/`AppendMenu`，点击时 `GetCursorPos` + `TrackPopupMenu`，WM_Command 里按 ID 分发。
5. **OwnerDraw 自绘 ListBox**：窗口级 `Form1_Custom` 拦截 `WM_DRAWITEM`，用 `DRAWITEMSTRUCT Ptr` 处理选中/未选中两种背景，`DrawIconEx` 画资源图标。
6. **内存 DC 防闪烁绘图**：`CMemBmp` 类先画内存 DC 再 `BitBlt` 输出。
7. **高 DPI**：所有坐标用 `AfxScaleX/AfxScaleY` 缩放。

**核心代码摘录**（forms/Form1.frm）

```freebasic
Sub Form1_Command1_BN_Clicked(hWndForm As hWnd, hWndControl As hWnd)  '单击
  Dim As Long i, a
  Dim bb As String
  List1.Clear      '   删除列表框中所有项目
  For i = 1 To 10
      bb = Str(Rnd)
      Print bb    '调试输出，只是看看 在DOS窗口显示，如果不要DOS，在工程属性里设置
      a = List1.AddItem(bb)    '将字符串添加到列表框控件
      List1.ItemData(a) = i  '设置与列表框中指定项目相关联的 32 位值。
  Next
End Sub

'内存DC绘图（WM_Paint 事件）
Function Form1_Picture1_WM_Paint(hWndForm As hWnd, hWndControl As hWnd) As LResult
  Dim nDC As hDC
  Dim ps As PAINTSTRUCT
  Dim As Long w, h
  nDC = BeginPaint(hWndControl, @ps) '获取需要绘画DC，推荐此方法，绘图效率高
  FF_Control_GetSize(hWndControl, w, h)
  Dim pMemBmp As CMemBmp = CMemBmp(w, h)  '创建内存DC，先画内存DC，加速画画速度，避免产生闪耀
  DrawFrame(pMemBmp.GetMemDC, 0, 0, w + 1, h + 1, &HFF80FF)
  TextOut1(pMemBmp.GetMemDC, 10, 10, "漂亮的，个性的要自绘")
  BitBlt ndc, 0, 0, w, h, pMemBmp.GetMemDC, 0, 0, SrcCopy '将内存DC，输出到控件
  EndPaint(hWndForm, @ps)
  Function = True
End Function
```

**能学到什么**：VFB 事件模型全貌、控件双用法、菜单创建、GDI 自绘流程、CMemBmp 双缓冲、DPI 缩放习惯。

---

### 2.2 sqlite数据库

**功能**：窗体上放一个 VFB 内置 `SQLiteBox` 控件，点击按钮打开 `test.db`，执行 `select * from features where id>0 LIMIT 20`，把列名和全部内容按二维数组输出到调试窗口。

**技术要点**
1. **VFB 内置数据库控件**：`.frm` 中 `[sqlite3] Name=SQLiteBox1`，无需手写 sqlite3 C API 初始化。
2. **打开/查询/关闭三步**：`Open` 返回 0 表示失败；`SqlFind(sql, rs())` 把结果装入二维字符串数组 `rs(行, 列)`，`rs(0,x)` 是列名，数据从 `rs(1,x)` 开始。
3. **编码函数引用技巧**：`Print StrToWStr("")` 强制引用编码函数避免链接报错（示例注释原文说明了这一点）。

**核心代码摘录**（sqlite数据库/forms/Form1.frm）

```freebasic
Sub Form1_Command2_BN_Clicked(hWndForm As hWnd, hWndControl As hWnd)  '单击
  Dim As Long i, x, y
  Print StrToWStr("")    '如果你代码中没用到此函数，就需要引用下函数，不然会报错
  Print wStrToUtf8("", 0)

  If SQLiteBox1.Open ( App.Path & "test.db")=0  Then
      Print "失败"
      Exit Sub
  End If

  Dim sql As String, rs() As String
  Sql = "select * from features where id>0  LIMIT 20"
  Print  SQLiteBox1.SqlFind ( sql, rs())

  For x = 0 To UBound(rs, 2)
      Print rs(0, x) & " , " ;      '第一行是列名
  Next
  Print

  For y = 1 To UBound(rs, 1)
      For x = 0 To UBound(rs, 2)
          Print rs(y, x) & " , " ;
      Next
      Print
  Next
  SQLiteBox1.Close
End Sub
```

**能学到什么**：VFB 里最快接入 SQLite 的路径；`App.Path` 拼接相对路径；二维数组遍历结果集的约定。

---

### 2.3 miniblink写HTM界面例题（JS 与本地函数互调）

**功能**：无边框窗口 + miniblink 浏览器控件铺满客户区，加载本地 `view/index.html` 作为软件 UI；HTML 里的 JS 通过绑定函数 `eMsg('close')`、`eMsg('max')`、`eShellExec(...)` 直接控制本地窗口（关闭/最大化/最小化/菜单）。

**技术要点**
1. **JS 绑定本地函数**：`wkeJsBindFunction("eMsg", @OnMsg, null, 5)`，在 WM_Create 中绑定；回调必须 `Cdecl` 调用约定（miniblink 要求）。
2. **jsExecState 取参**：`jsArgCount(es)`、`jsArgType(es,0)`、`jsArg(es,0)`、`jsToTempString(es,arg0)` 返回值用 `jsUndefined()`。
3. **本地文件加载**：`Miniblink1.LoadFile(App.Path & "view\index.html")`，HTML/JS/CSS/图片全部放 release 目录，可引入 vue.js 等前端库（工程内有 vue.js、animate.css）。
4. **控件随窗口**：WM_Size 里 `Miniblink1.Move 0, 0, nWidth, nHeight`。
5. HTML 侧实际调用（真实摘自 view/index.html）：`eMsg('move')`、`eMsg('close')`、`eMsg('max')`、`eMsg('min')`、`eMsg('menu')`。

**核心代码摘录**（miniblink写HTM界面例题/forms/Form1.frm）

```freebasic
Sub Form1_WM_Create(hWndForm As hWnd ,UserData As Integer)
   wkeJsBindFunction("eMsg" ,@OnMsg ,null ,5)
   wkeJsBindFunction("eShellExec" ,@OnShellExec ,NULL ,3)
   Miniblink1.LoadFile(App.Path & "view\index.html")
End Sub

Function onMsg cdecl(es As jsExecState ,param As Any Ptr) as jsValue
   '注意，必须加 cdecl ，这是 Miniblink调用约定
   dim argCount As Integer = jsArgCount(es)
   if argCount < 1 Then return jsUndefined()
   Dim ntype As jsType = jsArgType(es ,0)
   if ntype <> JSTYPE_STRING Then return jsUndefined()
   Dim arg0      As jsValue = jsArg(es ,0)
   Dim nmsg      As String  = *jsToTempString(es ,arg0)
   Select Case nmsg
      Case "close"
         Me.Close
      Case "max"
         Me.WindowState = 2 '最大化
      Case "min"
         Me.WindowState = 1 '最小化
   End Select
   return jsUndefined()
End Function
```

**能学到什么**：用网页做现代感 UI（HTML/CSS/JS 全家桶）+ FreeBasic 做本地逻辑的混合开发模式；miniblink 的 JS 绑定 API 全流程。

---

### 2.4 用户控件制作例题（YFproTab 标签控件）

**功能**：完全自绘的"工程标签"控件（模拟 VS 风格 Tab）：支持添加/删除/切换标签、拖出成独立窗口、关闭按钮、下拉列表、字体图标、工具提示；主窗口通过 Custom 消息与控件通信。

**技术要点**
1. **控件 = 类 + 消息处理**：`modules/Module1.Inc` 中 `Type YFproTab` 定义私有状态（鼠标位置/按下状态）与公共方法；`MsgProcedure(hWndForm, wMsg, ...)` 处理 `WM_PAINT`/`WM_MOUSEMOVE`/`WM_LBUTTONDOWN` 等。
2. **绑定到窗体上的 Picture 控件**：设计时放一个 Picture（YFproTab1），运行时 `YFproTabL.hWndControl = YFproTab1.hWnd` 绑定句柄，然后接管其消息。
3. **yGDI 自绘类**：`Dim gg As yGDI = yGDI(hWndControl, cBack, True)`，提供 `SetColor/Pen/Brush/DrawFrame/DrawTextS/gpDrawEllipse/gpDrawLine/GpDrawPolygon` 等 GDI+ 封装。
4. **跨线程安全**：修改控件状态一律走 `SendMessage(hWndControl, WM_USER + 202, ...)`（注释原文："为了避免多线程操作控件发生崩溃，需要走消息，简单又方便解决这问题"）。
5. **事件回传宿主窗口**：控件用 `WM_USER+100~105` 向宿主发消息，宿主在 `Form1_YFproTab1_Custom` 里决定是否允许（返回非零阻止）。
6. **TrackMouseEvent 实现 hover/leave**；`GET_X_LPARAM/GET_Y_LPARAM` 解析坐标；`AfxCreateFont("ICONFONT",12,-1)` 字体图标。
7. **内存字体加载**：`AddFontMemResourceEx(StrPtr(ss), Len(ss), 0, @uu)` 从资源加载 iconfont.ttf。

**核心代码摘录**（modules/Module1.Inc + forms/Form1.frm）

```freebasic
Function YFproTab.MsgProcedure(hWndForm As hWnd ,wMsg As UInteger ,nwParam As wParam ,nlParam As lParam) As LResult
   Select Case wMsg
      Case WM_PAINT
         This.TabPainting(hWndForm)
         Return True
      Case WM_USER + 200 '删除操作
         Dim vIndex As Long = nlParam
         If vIndex > -1 AndAlso vIndex <= UBound(TabData) Then
            If SendMessage(hWndControl ,WM_USER + 100 ,0 ,vIndex) <> 0 Then Return 0 '发送删除事件
            ...
            This.Selected = vIndex
            Return -1
         End If
      Case WM_MOUSEMOVE
         Dim entTrack As tagTRACKMOUSEEVENT
         entTrack.cbSize      = SizeOf(tagTRACKMOUSEEVENT)
         entTrack.dwFlags     = TME_LEAVE
         entTrack.hwndTrack   = hWndControl
         TrackMouseEvent @entTrack
         ...
   End Select
   Function = 0
End Function

Sub YFproTab.TabPainting(hWndForm As hWnd) ' 绘画
   Dim gg As yGDI = yGDI(hWndControl ,cBack ,True) 'WM_PAINT事件里必须用这行初始化 yGDI
   ...
   For i = 0 To u
      aw = gg.GetTextWidth(TabData(i).vName)
      If TabData(i).vIco Then aw += 20
      aw += 15 '这里是标签2个空边
      If i = Index Then
         gg.SetColor cSelWord
         gg.Pen 0 ,0
         gg.Brush cSelBack
         gg.DrawFrame x ,y ,aw ,28
      End If
      gg.DrawTextS x + 25 ,y ,aw - IIf(i = Index And index > 0 ,40 ,25) ,28 ,TabData(i).vName ,DT_CENTER Or DT_VCENTER Or DT_SINGLELINE
      ...
   Next
End Sub
```

宿主侧事件：

```freebasic
Function Form1_YFproTab1_Custom(hWndForm As hWnd ,hWndControl As hWnd ,wMsg As UInteger ,wParam As wParam ,lParam As lParam) As LResult
   Select Case wMsg
      Case WM_USER + 100 '事件：删除一个TAB，lParam 是TAB的索引 ，返回 True 将阻止删除
         Form2.hWndForm = YFproTabL.TabData(lParam).vWnd
         Form2.Close
         Return 0
      Case WM_USER + 103 '点击了新增按钮事件
         YFproTabL.AddTab(Form2.Show(hWndForm),"新增测试标签","新增测试标签",&He600)
         Return 0
   End Select
   Function = YFproTabL.MsgProcedure(hWndControl ,wMsg ,wParam ,lParam)
End Function
```

**能学到什么**：VFB 用户控件的完整范式（类封装 + 句柄绑定 + WM_USER 事件协议 + yGDI 全自绘）；如何让控件与宿主双向通信。

---

### 2.5 开发DLL例题

**功能**：用 VFB 把工程编译为 DLL（`.ffp` 中 `CompilationMode=1`），导出 `Add2`、`testdll` 两个函数供其它语言调用；同时演示 DLL 加载/卸载时机（FF_WINMAIN/FF_WINEND）。工程只保留一个 `NullForm` 空窗口——因为 VFB 必须有一个窗口才能编译，编译 DLL 时其代码自动剔除。

**技术要点**
1. **导出函数**：函数名后加 `Export` 关键字即可导出。
2. **DLL 入口/出口**：`FF_WINMAIN` 在 DLL 被加载时执行（注释：不要执行太耗时的代码，需要耗时用多线程）；`FF_WINEND` 在 DLL 被卸载时执行（需快速完成，不能用进程锁）。
3. **符号问题**：注释原文——"FB 生成的DLL，函数名后面带符号，其它语言调用，需要用 DLL查看器看函数输出名；要是给 FB 调用，把 libxxx.dll.a 文件复制过去就不管符号了"。
4. **命名限制**：DLL 文件名和导出函数名都不可以用中文（工程里连写三遍提醒）。
5. 旧版→新版迁移要点（NullForm.frm 头部长注释）：句柄常量 `HWND_FORM1` → `Form1.hWnd`；IDC 常量 → `控件.IDC`；`Form2_Show` → `Form2.Show`；ANSI API 加 `A` 后缀；CWSTR 不能直接用于 Len/Left 等，需 `**b` 解引用或用变量过渡。

**核心代码摘录**（开发DLL例题.ffp 的 FF_WINMAIN 段）

```freebasic
Function FF_WINMAIN(ByVal hInstance As HINSTANCE) As Long '程序入口函数
    '  DLL 例题 ********  函数无需返回值
    '  DLL被加载到内存时，不要执行太耗时间的代码，若需要耗时就用多线程。
           AfxMsg "DLL被加载到内存时"
    Function = False
End Function
Sub FF_WINEND(ByVal hInstance As HINSTANCE) '程序出口，程序终止后的最后代码。
    '  卸载DLL，DLL被卸载，需要快速完成，不能用进程锁。
       AfxMsg "DLL被卸载时"
End Sub

Function Add2( ByVal x As Integer, ByVal y As Integer ) As Integer Export
'函数后面加 Export 就表示导出此函数，其它软件才可以调用
'然后 编译为DLL
  Return( x + y )
End Function

Function testdll( aa As String  ) As  String Export
  Function=aa
End Function
```

**能学到什么**：VFB 一套工程同时支持 EXE/DLL/LIB（CompilationMode 切换）；导出符号与 .dll.a 导入库的作用；DLL 中不宜做重活的实践准则。

---

### 2.6 ListView自绘例题（NM_CUSTOMDRAW 逐格自绘）

**功能**：报表式 ListView，每个单元格完全自绘：选中行高亮背景；"进度"和"MP"两列绘制带边框的进度条（HP 红色/MP 蓝色），数据来自共享数组 `g_RoleList`（游戏角色风格演示）。

**技术要点**
1. **NM_CUSTOMDRAW 状态机**：在窗口级 `Form1_Custom` 拦截 `WM_NOTIFY`，按 `dwDrawStage` 四步返回：`CDDS_PREPAINT → CDRF_NOTIFYITEMDRAW`；`CDDS_ITEMPREPAINT → CDRF_NOTIFYSUBITEMDRAW`；`CDDS_ITEMPREPAINT Or CDDS_SUBITEM → 自己画 → CDRF_SKIPDEFAULT`。
2. **自算单元格矩形**：库函数不好拿子项矩形时，`GetRc()` 用 `LVM_GETSUBITEMRECT` + 各列宽累加 + 减去横向滚动位置修正。
3. **GDI 画进度条**：`InflateRect` 缩边、`FrameRect` 画框、`FillRect` 填充，宽度按 `dwHP/dwMaxHP` 比例计算。
4. **性能细节**：预创建 5 个 `CreateSolidBrush` 刷子复用；`AddItemCount(9)` 预分配内存"加速加载"；WM_Close 里统一 `DeleteObject` 防 GDI 泄漏。
5. **取选中状态**：`SendMessage(hwnd, LVM_GETITEMSTATE, iRow, LVIS_CUT Or LVIS_SELECTED Or LVIS_FOCUSED)`。

**核心代码摘录**（ListView自绘例题/forms/Form1.frm）

```freebasic
Function Form1_Custom(hWndForm As hWnd, wMsg As UInteger, wParam As wParam, lParam As lParam) As LResult
  Dim lplvcd As NMLVCUSTOMDRAW Ptr
  Select Case wMsg
      Case WM_NOTIFY
          lplvcd = Cast(NMLVCUSTOMDRAW Ptr, lParam)
          If lplvcd->nmcd.hdr.code = NM_CUSTOMDRAW And lplvcd->nmcd.hdr.hwndFrom = LISTVIEW1.hwnd Then
              Select Case lplvcd->nmcd.dwDrawStage
                  Case CDDS_PREPAINT
                      Return CDRF_NOTIFYITEMDRAW
                  Case CDDS_ITEMPREPAINT
                      Return CDRF_NOTIFYSUBITEMDRAW
                  Case CDDS_ITEMPREPAINT Or CDDS_SUBITEM '绘制单元格
                      Dim As Integer iRow = lplvcd->nmcd.dwItemSpec
                      Dim As Integer iCol = lplvcd->iSubItem
                      Dim As RECT REC
                      GetRc(iRow, iCol, @REC, LISTVIEW1.hwnd)
                      nState = SendMessage(lplvcd->nmcd.hdr.hwndFrom, LVM_GETITEMSTATE, iRow, LVIS_CUT Or LVIS_SELECTED Or LVIS_FOCUSED)
                      If (nState And LVIS_SELECTED) <> 0 Then
                          FillRect(lplvcd->nmcd.hDC, @REC, hBrush_LV_Hig)   '选中高亮
                      Else
                          FillRect(lplvcd->nmcd.hDC, @REC, hBrush_LV_Back)
                      EndIf
                      Select Case lplvcd->iSubItem
                          Case 2    'HP 进度条
                              Dim As RECT tmpREC = REC
                              InflateRect(@tmpREC, -1, -1)
                              FrameRect(lplvcd->nmcd.hDC, @tmpREC, hBrush_HP)
                              InflateRect(@tmpREC, -1, -1)
                              FillRect(lplvcd->nmcd.hDC, @tmpREC, hBrush_Back)
                              tmpREC.Right = tmpREC.Left + (g_RoleList(iRow).dwHP / g_RoleList(iRow).dwMaxHP) * (tmpREC.Right - tmpREC.Left)
                              FillRect(lplvcd->nmcd.hDC, @tmpREC, hBrush_HP)
                          Case 3    'MP 进度条（同上，蓝色）
                          Case 0
                              sText = g_RoleList(iRow).zsIndex
                          Case 1
                              sText = g_RoleList(iRow).zsName
                      End Select
                      DrawText(lplvcd->nmcd.hDC, sText, -1, @REC, DT_VCENTER Or DT_CENTER Or DT_SINGLELINE)
                      Return CDRF_SKIPDEFAULT
              End Select
          EndIf
  End Select
End Function

Sub GetRc(iRow As Integer, iCol As Integer, pRc As RECT Ptr, nhwnd As hWnd)
  Dim As Integer iColBegin
  For i As Integer = 0 To iCol - 1
      iColBegin += ListView_GetColumnWidth(nhwnd, i)
  Next
  SendMessage(nhwnd, LVM_GETSUBITEMRECT, iRow, Cast(lParam, pRc))
  pRc->Left = iColBegin - GetScrollPos(nhwnd, SB_HORZ)
  pRc->Right = ListView_GetColumnWidth(nhwnd, iCol) + pRc->Left
End Sub
```

**能学到什么**：CUSTOMDRAW 机制的标准写法（这是 Win32 自绘 List/Tree 的通用套路）；GDI 刷子的创建/复用/销毁纪律；进度条、高亮等游戏风 UI 的纯 API 实现。

---

## 第三节 纯代码例题分类概览

纯代码例题共 10 个分类，多数以 `.ffp` 工程文件形式存放（代码内嵌于 ffp 的 `[FF_APPSTART_START]` 段，VFB "纯代码"模式可整个目录作为工程打开）：

### 3.1 代码基础（26 例）
FreeBasic 语言本身的系统教程：主程序、基础变量、变量类型、常数、枚举、数组、指针、动态内存分配、循环、选择语句、位域、宏、命名空间、类型别名、类型和联合、构造和析构、具有构造和析构的用户定义类型、类、类属性、类方法指针、类的虚拟、迭代器、重载、返回结果为ByRef、命令行参数等。
典型摘录（代码基础/类/类.ffp）：

```freebasic
type MyType
    bar As Integer
    Declare Sub printMe( )
    Declare Static Sub printThis( ByRef x As MyType )
End Type

Sub MyType.printMe( )
    Print bar
End Sub

Sub MyType.printThis( ByRef x As MyType )
    Print x.bar
End Sub

Dim As MyType x
x.printMe( )
MyType.printThis( x )
```

### 3.2 GUI原理与基础（9 个子目录）
不依赖 VFB 封装、直接用 Win32 API 讲 GUI 原理：位图、区域（异形窗口）、基础（注册窗口类+消息循环标准流程）、工具栏、文件夹、文件打开对话框演示、日历演示、树视图、菜单。是理解 VFB 封装底下"Win32 裸写"的对照教材。

### 3.3 OpenGL(3D)（20 例）
OpenGL 入门到进阶：三角与矩形（系列）、原始类型、双层、叠方块、坚实的锥形、房间、文字/文字2/文字贴图、标准模板、滚动的矩形、爆炸、简单模型、箱子贴图、绕行、色彩渐变。配合 Window9 的 `OpenGLGadget` 使用。

### 3.4 WebGL（2 例）
三角和矩形、滚动方块——网页 3D 对照示例。

### 3.5 WMI（9 例）
通过 WMI 查询系统信息：BIOS信息/BIOS更多信息、打印机信息×2、打开记事本软件、查询/查询2、标准枚举对象、获取系统名称。

### 3.6 WinHTTP（7 例）
WinHTTP API 网络编程：代理、发送、打开HTTP连接、检查WinHTTP、获取网页代码、返回Date标题、返回文本。典型摘录（WinHTTP/获取网页代码，使用 WinFBX 的 CWinHttpRequest 类）：

```freebasic
#include Once "Afx/CWinHttpRequest.inc"
Using Afx

Dim pWHttp As CWinHttpRequest
pWHttp.Open "GET", "http://www.yfvb.com"
pWHttp.Send
Dim iSucceeded As Long = pWHttp.WaitForResponse(5)
Dim cbsResponseHeaders As CBSTR = pWHttp.GetAllResponseHeaders
Print cbsResponseHeaders
```

### 3.7 控制台（5 例）
控制台程序技巧：屏幕拷贝、按键、文本用户界面、颜色、鼠标。

### 3.8 文件（7 例）
文件 IO 七种模式：二进制、排列、文本读写、用户自定义、管道、输入、随机。

### 3.9 线程（4 例）
互斥锁、常规用法、标准线程用法、标准线程用法2。典型摘录（线程/标准线程用法.ffp）：

```freebasic
Sub threadProcedure( ByVal userdata As Any Ptr )
   For i As Integer = 0 To 4
      Print i
      Sleep 500, 1
   Next
End Sub

Print "starting thread..."
Dim As Any Ptr threadid = ThreadCreate( @threadProcedure, 0 )
Print "waiting for thread to finish..."
ThreadWait( threadid )
```

### 3.10 无工程代码（4 项）
不以工程形式存在、可直接翻阅的源码资料：CADODB数据库、CGdiPlus、CODBC数据库、帮助里的例题（WinFBX 风格类库用法示例集）。

---

## 第四节 Window9 库使用指南

### 4.1 简介

Window9 是一套 **类 Basic 风格的 Win32 GUI 封装库**（API 风格接近 PureBasic），原始项目为跨平台 UI 库（info.txt 注明 "VFB 修改：只修改 Win 版"），VFB 作者勇芳在原版基础上做了多项修复：

- `OpenWindow` 增加自定义窗口类名参数、支持双击事件（类样式加 `CS_DBLCLKS`）、防重复注册窗口类；
- `Windowcolor` 修复背景刷 GDI 句柄泄漏（先 `DeleteObject` 旧刷子）；
- `CenterWindow` 增加相对父窗口居中；
- `ResizeWindow` 修复对子窗口/控件调用时的坐标换算错误（加 `MapWindowPoints`）。

库由三部分组成：
- `window9.bi`：统一声明头（约 1100 行），按功能分区块注释（events / window / gadget / combobox / listbox / listview / menu / image / 2D drawing / OpenGL / file / internet / 数据容器等）；
- `inc/` 目录：309 个实现文件，一个函数一个 `.bas`；
- `Window9.bas`：VFB 工程主文件（CompilationMode=2 静态库模式，产物 `libWindow9.a`），bak/ 目录含 32/64 位目标文件。

### 4.2 引入方式与编译选项

```freebasic
#include Once "window9.bi"   '声明；内部自动 #inclib "window9" 链接静态库
```

`window9.bi` 内部要点（真实摘录）：

- 自动 `#Define UNICODE`，字符串类型 `USTRING` 映射为 `extWstring`（UNICODE 模式）或 `String`；
- 集中包含 `windows.bi / commctrl.bi / commdlg.bi / shellapi.bi / gdiplus.bi / richedit.bi / dshow.bi / wininet.bi / zlib.bi` 等；
- 定义事件常量：`Eventclose=&H10`、`Eventkeydown=&H100`、`Eventlbdown=&H201`、`Eventtimer=&H113`、`Eventgadget=&h401`、`Eventmenu=&h402` 等；
- EXE/DLL 构建时（`__fb_out_exe__ Or __fb_out_dll__`）自动 `#inclib "window9"` 并调用 `InitCommonControlsEx` 初始化公共控件；
- 内置 `#macro Includebinary(strFile,lpAny)`——用内联汇编 `.incbin` 把任意文件嵌入 exe（配合 `Uboundincbin` 取长度）；
- 打印功能放在独立 `Namespace window9` 中（`Startprinter/Printtext/Pagestart` 等）。

事件驱动骨架（Window9 程序的典型主循环）：

```freebasic
#include Once "window9.bi"

OpenWindow("测试", 0, 0, 400, 300)
Dim As Integer ev
Do
  ev = Waitevent()          '阻塞等待事件
  Select Case ev
    Case Eventclose : Exit Do
    Case Eventgadget
      Select Case Eventnumber()
      End Select
  End Select
Loop
```

### 4.3 函数分类速查表

chm 目录共 613 个条目。以下按 `window9.bi` 的区块划分给出代表性函数（每类函数名 + 一句话用途，约 90 个）：

**事件与消息（约 15 个）**

| 函数 | 用途 |
|------|------|
| `Waitevent` | 阻塞等待并返回下一个事件（主循环核心） |
| `Windowevent` | 非阻塞获取事件，无事件返回 0 |
| `Eventnumber` | 取当前事件的控件编号（配合 Eventgadget） |
| `Eventhwnd` | 取事件发生的窗口句柄 |
| `Eventkey` / `Eventkeydown` / `Eventkeyup` | 取键值 / 键按下 / 键抬起 |
| `Eventlbdown/up`、`Eventrbdown/up`、`Eventmbdown/up` | 左/右/中键按下、抬起事件 |
| `Eventdblclick`、`Eventmousemove`、`Eventmousewheel` | 双击、鼠标移动、滚轮 |
| `Eventgadget` / `Eventmenu` | 控件事件 / 菜单事件 |
| `Eventwparam` / `EventLParam` | 取原始消息参数 |
| `Mousex` / `Mousey` | 事件发生时的鼠标坐标 |
| `SetTimer` / `KillTimer` / `Eventtimer` | 定时器事件 |

**窗口管理（约 18 个）**

| 函数 | 用途 |
|------|------|
| `OpenWindow` | 创建窗口（可指定类名、父窗口、用户回调） |
| `Close_window` | 关闭窗口 |
| `Hidewindow` / `Disablewindow` | 显示隐藏 / 禁用窗口 |
| `Centerwindow` | 居中（可相对父窗口） |
| `Windowcolor` | 设窗口背景色 |
| `Resizewindow` | 移动/缩放（FB_IGNORE 表示不改该项） |
| `Windowx/y/width/height` | 取窗口位置尺寸 |
| `Windowclientwidth/height` | 取客户区尺寸 |
| `Windowbounds` | 限定窗口最小/最大尺寸 |
| `Setwindowstyle` | 动态改窗口样式 |
| `Getwindowtext` / `Setwindowtop` | 取窗口标题 / 置顶 |
| `Settransparentwindow` | 窗口整体透明度 |
| `Windowbackgroundimage` | 窗口背景贴图 |
| `Setwindowproperty` / `Getwindowproperty` | 窗口上挂自定义属性 |
| `Addkeyboardshortcut` | 加键盘快捷键 |
| `Setwindowcallback` | 给窗口挂回调函数 |
| `Ismouseover` | 鼠标是否悬停在该窗口 |

**控件通用（约 12 个）**

| 函数 | 用途 |
|------|------|
| `Gadgetid` | 控件编号→窗口句柄 |
| `Id_in_number` | 句柄→控件编号 |
| `Freegadget` | 销毁控件 |
| `Gadgetx/y/width/height` / `Resizegadget` | 位置尺寸读取/调整 |
| `Disablegadget` / `Hidegadget` | 禁用/隐藏 |
| `Getgadgettext` / `Setgadgettext` | 取/设控件文本 |
| `Getgadgetstate` / `Setgadgetstate` | 取/设控件状态（选中、进度等） |
| `Getgadgetattribute` / `Setgadgetattribute` | 控件属性（范围等） |
| `Setgadgetcolor` / `Getgadgetcolor` | 控件前景背景色 |
| `Setgadgetfont` / `Loadfont` | 设字体 / 从文件加载字体 |
| `Gadgettooltip` | 给控件加气泡提示 |

**基础控件创建（约 14 个）**

| 函数 | 用途 |
|------|------|
| `Buttongadget` / `Buttonimagegadget` | 按钮 / 图片按钮 |
| `Checkboxgadget` / `Optiongadget` | 复选框 / 单选框 |
| `Stringgadget` | 单行文本输入框 |
| `Textgadget` / `Hyperlinkgadget` | 静态文本 / 超链接 |
| `Spingadget` / `Groupgadget` | 数值微调 / 分组框 |
| `Progressbargadget` / `Setrangeprogressbar` | 进度条及范围 |
| `Imagegadget` / `Setimagegadget` | 图像控件 / 换图 |
| `Containergadget` / `GroupContainerGadget` | 容器 / 带标题容器 |
| `Scrollbargadget` | 滚动条 |
| `Trackbargadget` / `Gettrackbarpos` | 滑块条及取值 |
| `Calendargadget` / `Getstatecalendar` | 日历控件及取日期 |
| `Ipaddressgadget` / `Getipaddress` | IP 地址输入框 |

**列表类控件（约 20 个）**

| 函数 | 用途 |
|------|------|
| `Comboboxgadget` / `Addcomboboxitem` / `Getcomboboxtext` | 下拉框及增项取文本 |
| `Countitemcombobox` / `Finditemcombobox` / `Getitemcombobox` | 计数/查找/取当前项 |
| `Comboboximagegadget` / `Addcomboboximageitem` | 带图下拉框 |
| `Listboxgadget` / `Addlistboxitem` / `Getlistboxtext` | 列表框 |
| `Getselcountlistbox` / `Setselectmanyitem` | 多选取中集合 |
| `Filelistboxitem` | 列表框填充文件列表 |
| `Listviewgadget` / `Addlistviewcolumn` / `Addlistviewitem` | 报表列表及列/行操作 |
| `Gettextitemlistview` / `Settextitemlistview` | 读写单元格文本 |
| `Getselectedcountlistview` / `Getselectedlistviewitem` | 取选中项 |
| `Explorerlistgadget` / `Setexplorerlistgadgetpath` | 资源管理器式文件列表 |
| `Treeviewgadget` / `Addtreeviewitem` / `Gettexttreeview` | 树控件及节点操作 |
| `Getchilditemtreeview` / `Getparentitemtreeview` / `Expandtreeviewitem` | 遍历/展开树节点 |
| `Editorgadget` / `Getlinetexteditor` / `Undoeditor` | RichEdit 编辑器及行/撤销操作 |
| `Getselecttexteditorgadget` | 取编辑器选中文本 |

**高级容器（约 10 个）**

| 函数 | 用途 |
|------|------|
| `Panelgadget` / `Addpanelgadgetitem` / `Panelgadgetgetcursel` | 选项卡面板 |
| `Rebargadget` / `Addrebartab` | Rebar 捆绑条 |
| `SplitterGadget` / `SplitterGadgetAddGadget` / `GetSplitterPos` | 可拖动分割容器 |
| `Clientmdigadget` / `Mdigadget` | MDI 多文档界面 |
| `Statusbargadget` / `Setstatusbarfield` | 状态栏及分格 |

**菜单与工具栏（约 14 个）**

| 函数 | 用途 |
|------|------|
| `Create_menu` / `Createpopmenu` | 建菜单栏 / 弹出菜单 |
| `Menutitle` / `Menuitem` / `Opensubmenu` | 菜单标题 / 菜单项 / 子菜单 |
| `Menubar` | 把菜单挂到窗口 |
| `Displaypopupmenu` | 在坐标处弹出菜单 |
| `Setstatemenu` / `Getstatemenu` | 菜单项状态（勾选/灰化） |
| `Createiconitemmenu` | 带图标的菜单项 |
| `Createtoolbar` / `Toolbarstandardbutton` / `Toolbarimagebutton` | 工具栏及按钮 |
| `Toolbarseparator` / `Toolbartooltip` | 分隔线 / 按钮提示 |
| `Setbuttontoolbarstate` / `Countbuttontoolbar` | 按钮状态 / 计数 |

**对话框（约 8 个）**

| 函数 | 用途 |
|------|------|
| `Openfilerequester` / `Nextselectedfilename` | 打开文件（支持多选） |
| `Savefilerequester` | 保存文件对话框 |
| `Colorrequester` | 颜色选择对话框 |
| `Fontrequester` + `Selectedfontname/size/style` | 字体选择对话框及结果 |
| `Shellfolder` | 浏览文件夹对话框 |
| `MsgBox` / `Inputbox` | 消息框 / 输入框 |

**图像与图标（约 18 个）**

| 函数 | 用途 |
|------|------|
| `Load_image` / `Load_imagea` | 加载图片（GDI/GDI+ 双轨） |
| `Catch_image` / `Catch_ImageA` | 从内存数组解码图片 |
| `Loadimagefromresource` | 从资源加载图片 |
| `Create_image` / `Grab_image` | 建空白图 / 截取区域 |
| `Save_image` / `Resize_image` / `Copy_image` | 保存 / 缩放 / 复制 |
| `Rotate4_image` / `Rotateandscaleimage` | 旋转 / 旋转+缩放合成 |
| `Createcopyimagewindow` / `Createcopyimagedesktop` | 截取窗口 / 全屏位图 |
| `Image_width` / `Image_height` | 取图尺寸 |
| `Load_icon` / `Extract_icon` | 加载图标 / 从 PE 文件提取图标 |
| `Createiconorcursorfrombitmap` / `Saveiconorcursor` | 位图转图标 / 保存图标 |

**2D 绘图 GDI 版（约 15 个）**

| 函数 | 用途 |
|------|------|
| `Windowstartdraw` / `Imagestartdraw` / `Stopdraw` | 开始/结束绘图（DC 模式） |
| `Linedraw` / `Pixdraw` / `Getpix` | 画线 / 画点 / 取点 |
| `Boxdraw` / `Roundboxdraw` / `Rounddraw` / `Circledraw` | 矩形 / 圆角矩形 / 椭圆 / 圆 |
| `Polylinedraw` / `Polygondraw` / `Piedraw` | 折线 / 多边形 / 扇形 |
| `Textdraw` / `Fontdraw` | 画文字 / 设画图字体 |
| `Imagedraw` / `Icondraw` | 画位图 / 画图标 |
| `Gradientfilldraw` / `Fillrectdraw` / `Focusdraw` | 渐变 / 填充 / 焦点框 |

**2D 绘图 GDI+ 版（后缀 A，约 14 个）**

| 函数 | 用途 |
|------|------|
| `Windowstartdrawa` / `Imagestartdrawa` / `Stopdrawa` | GDI+ 绘图起止 |
| `Linedrawa` / `Bezierdrawa` / `Curvedrawa` | 直线 / 贝塞尔 / 曲线 |
| `Boxdrawa` / `Rounddrawa` / `Circledrawa` / `Arcdrawa` / `Piedrawa` / `Polygondrawa` | 各类形状 |
| `Textdrawa` / `Createfontdrawa` | 文字 / 建 GDI+ 字体 |
| `Createbrusha` / `Freebrusha` | 渐变/贴图刷子 |
| `Imagedrawa` / `Setpixa` / `Getpixa` / `Modedrawa` | 画图 / 像素 / 绘图模式 |

**OpenGL（3 个）**

| 函数 | 用途 |
|------|------|
| `Openglgadget` | 创建 OpenGL 渲染控件（可设颜色/深度/模板/累积位深） |
| `Openglgadgetmakecurrent` | 绑定为当前渲染上下文 |
| `Openglgadgetswapbuffers` | 交换前后缓冲 |
| `Perspective` / `LookAt` | 透视投影 / 视点相机 |

**文件与目录（约 22 个）**

| 函数 | 用途 |
|------|------|
| `Create_file` / `Open_file` / `Read_file` / `Close_file` | 打开文件四式 |
| `Size_file` / `E_o_f` / `Get_file_pointer` / `Set_file_pointer` | 大小/末尾/文件指针 |
| `Read_byte/word/long/single/double/longint` | 按类型读 |
| `Write_byte/word/long/single/double/longint` | 按类型写 |
| `Read_string` / `Write_string` / `Write_stringn` | 字符串读写 |
| `Read_data` / `Write_data` | 内存块读写 |
| `Createdir` / `Removedir` / `Deletedir` / `Copydir` / `Movedir` | 目录操作 |
| `Getfilepart` / `Getpathpart` / `Getextensionpart` | 路径解析 |
| `Examinedirectory` / `Nextdirectoryentry` / `Directoryentryname` | 目录枚举 |

**网络（约 16 个）**

| 函数 | 用途 |
|------|------|
| `Inetopen` / `Openurl` / `Inetreadfile` | 初始化 WinINET / 打开 URL / 读数据 |
| `Receivehttpfile` / `Gethttpheader` / `Getcontentsize` | 下载文件 / 响应头 / 内容长度 |
| `Urlencoder` / `Urldecoder` | URL 编解码 |
| `Ftpconnect` / `Ftpfileget` / `Ftpfileput` | FTP 连接 / 下载 / 上传 |
| `Ftpsetdirectory` / `Ftpgetdirectory` / `Ftpgetsizefile` | FTP 目录与大小 |
| `Ftpexaminedirectory`（FTPINFO 方法） | FTP 目录枚举 |

**媒体（DirectShow）与其它（约 15 个）**

| 函数 | 用途 |
|------|------|
| `Loadmovie` / `Playmovie` / `Stopmovie` / `Pausemovie` | 视频播放控制 |
| `Moviesetpositions` / `Moviegetcurrentposition` | 播放进度 |
| `Movieaudiosetvolume` / `Moviescreenshot` / `Moviefullscreen` | 音量 / 截帧 / 全屏 |
| `Addsystrayicon` / `Deletesystrayicon` / `Messagesystrayicon` | 托盘图标与气泡通知 |
| `Compressfile` / `Decompressfile` / `Compressmem` | zlib 压缩解压 |
| `Createfbini` / `Writevaluefbini` / `Readstringvaluefbini` | INI 配置文件读写 |
| `Create_process` / `Killprocess` / `Waitexitprocess` | 进程创建与控制 |
| `Runprogram` | ShellExecute 启动程序/文档 |
| `Aesencoder` / `Aesdecoder` | AES 加解密 |
| `Encode64` / `Decode64` | Base64 |
| `Md5createhash` / `Sha1create` / `Sha512create` | 哈希摘要（含文件版） |
| `CreateHashTable` / `CreateList` / `CreateMap` / `CreateQueue` / `CreateStack` | 内置五种数据容器 |
| `ConfigCreate` / `SetConfigValue` / `GetConfigValue` | 配置对象 |
| `Setcurrentsettingsdisplay` / `Getcurrentsettingsdisplay` | 分辨率切换与读取 |
| `Startprinter` / `Printtext` / `Printimage`（window9 命名空间） | 打印输出 |

---

## 第五节 VFB 常用技巧清单

从 33 个综合例题中归纳出的高频技巧：

1. **双缓冲防闪烁**：WM_Paint 中用 `CMemBmp` 内存 DC 先画后拷贝（基础方法例题）：
   `Dim pMemBmp As CMemBmp = CMemBmp(w,h) : ... : BitBlt nDC,0,0,w,h,pMemBmp.GetMemDC,0,0,SrcCopy`
2. **OwnerDraw 自绘控件**：设计时设 OwnDraw 属性，窗口 Custom 事件拦 `WM_DRAWITEM`，从 `DRAWITEMSTRUCT` 取 hDC/rcItem/itemState，画完 `Return True`（基础方法例题、调试输出窗口）。
3. **NM_CUSTOMDRAW 逐格自绘 ListView**：`CDDS_PREPAINT→CDRF_NOTIFYITEMDRAW` → `CDDS_ITEMPREPAINT→CDRF_NOTIFYSUBITEMDRAW` → 单元格阶段画进度条/高亮 → `CDRF_SKIPDEFAULT`（ListView自绘例题）。
4. **yGDI 自绘类**：`Dim gg As yGDI = yGDI(hWndControl, cBack, True)` 一行初始化，替代手写 BeginPaint/内存DC/字体刷子管理（用户控件制作例题）。
5. **WM_USER 自定义消息协议**：控件与宿主、跨线程访问控件统一走 `SendMessage(hWnd, WM_USER+n, ...)`，返回值决定是否放行（用户控件制作例题："为了避免多线程操作控件发生崩溃，需要走消息"）。
6. **TrackMouseEvent 感知鼠标进入/离开**：WM_MOUSEMOVE 里反复注册 `TME_LEAVE`，配 `WM_MOUSELEAVE` 还原状态。
7. **弹出菜单三步**：`CreatePopupMenu` → `AppendMenu/AddMenu` → `GetCursorPos` + `TrackPopupMenu`（TPM_RETURNCMD 可直接返回所选 ID）。
8. **高 DPI 适配**：所有像素坐标/尺寸乘 `AfxScaleX/AfxScaleY`；控件随窗口用 `Form1_WM_Size` 里 `Move`。
9. **调试输出**：`Print` 语句在 DOS 窗口显示（工程属性可关）；进阶做法是自建调试输出窗（环形缓冲 1000 条 + 自绘 ListBox + 右键复制，调试输出窗口例题）。
10. **数据库**：SQLiteBox 控件三步 `Open / SqlFind(sql, rs()) / Close`，结果 `rs(0,x)` 为列名；复杂需求用 sqlite3 类封装（测试Sqlite3类）或 ADO（ADO例题）。
11. **HTML 混合界面**：miniblink 控件 + `wkeJsBindFunction` 绑定本地函数，JS 里 `eMsg('close')` 直接关窗；回调必须 `Cdecl`。
12. **DLL 开发与调用**：导出函数加 `Export`；编译模式切换 CompilationMode；FB 间调用带 `.dll.a` 导入库免符号问题；DLL 名和导出名禁用中文。
13. **进程通信**：`CreateFileMapping(INVALID_HANDLE_VALUE,...)` + `MapViewOfFile` 共享内存，另一进程 `OpenFileMapping` 接入（进程通信之内存共享例题）。
14. **GDI 资源纪律**：刷子/字体/图标在 WM_Create 预创建复用，WM_Close 统一 `DeleteObject`；临时图标用完 `DestroyIcon`（ListView自绘、基础方法例题）。
15. **预分配加速**：ListView 大量加行前 `AddItemCount(n)`（ListView自绘例题）。
16. **资源内嵌**：VFB 资源编辑器嵌入图标/字体后，`GetResourceStr("FONT_ICONFONT")` + `AddFontMemResourceEx` 内存加载字体；Window9 另有 `Includebinary` 宏（.incbin 汇编嵌入任意文件）。
17. **强制引用链接函数**：`Print StrToWStr("")` 等空调用把编码函数拉进链接（sqlite数据库例题注释）。
18. **事件名自动挂接**：按 `Form1_控件名_事件名` 命名 Sub/Function，VFB 自动接线；窗口级 `Form1_Custom` / 控件级 `Form1_控件_Custom` 兜底处理全部消息。
19. **窗口多开防护**：多开窗口时先 `Me.hWndForm = hWndForm` 再操作（多个例题注释反复强调）。
20. **旧代码迁移**：`HWND_FORM1` → `Form1.hWnd`、ANSI API 加 `A` 后缀、CWSTR 需 `**b` 或变量过渡后才能用 Len/Left 等（开发DLL例题 NullForm.frm 迁移注释）。

---

*文档生成：基于实际文件内容摘录分析；代码片段出处均在正文标注。*
