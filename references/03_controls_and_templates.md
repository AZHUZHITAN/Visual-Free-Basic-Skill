# 控件包体系与模板机制（提炼自 Control/ 与 template/）

> 本文所有内容忠实摘录自 `C:/Users/AZHUZHITAN/Desktop/vfbskill/` 下的实际文件：
> `Control/控件文件夹说明.txt`、各控件包的 `Settings.ini / Attribute.ini / Event.ini / Cls*.inc`、
> `template/new/*.frm`、`template/project/*/config.txt`。
> 注意：`Settings.ini / Attribute.ini / Event.ini` 多为 UTF-16LE 编码（需先转码），
> `Cls*.inc` 是 ANSI/GBK 编码的 FreeBasic 源码，`config.txt`、`.frm` 为 UTF-8。

---

## 第一节：控件包全景清单与分类

`Control/` 下共 **75 个控件文件夹** + 7 个共用文件。官方原则："1个控件，1个文件夹，增加或删除文件夹，就是增加和删除控件"。

### 1.1 全部控件文件夹清单与分类（75 个，按实际文件夹名罗列，分类依据各包 Settings.ini 的 Group 字段及命名规律）

| 分类 | 成员（全部为 Control/ 下实际文件夹名） | 说明 |
|------|------|------|
| **基础/常用控件**（Group=常用控件） | Button、CheckBox、ComboBox、ComboBoxImage、Container、Custom、DateTimePicker、ExplorerList、Form、Frame、Group、HotKey、Hscroll/Vscroll、Image、ImageList、IpControl、Label、Line、ListBox、ListView、MonthCalendar、MyDrawWin、Option、Picture、Pointer、PopupMenu、ProgressBar、Rebar、RichEdit、Shape、Slider、StatusBar、TabControl、TextBox、TextGadget、Timer、ToolBar、TopMenu、TrayIco、TreeView、UpDown | 封装 Win32 标准控件，有独立窗口句柄，继承 `Class_Control` |
| **YF 勇芳美化系列**（Group=勇芳系列） | YFbutton、YFbunGroup、YFflow、YFList、YFproTab、YFscroll、YFsplitBar、YFswitcher、YFtable、YFtext、YFTreeView | 大多是**虚拟控件**（无句柄，直接画在窗口上），继承 `Class_Virtual`，用 GDI+ 自绘，支持圆角/阴影/矢量图标 |
| **mCtrl 系列** | mCtrlButton、mCtrlChart、mCtrlExpand、mCtrlGrid、mCtrlHtml、mCtrlImgView、mCtrlMDItab、mCtrlPublic、mCtrlTreeList | 基于 mCtrl 扩展控件库的高级控件（网格、图表、HTML、树列表等），mCtrlPublic 为公共包 |
| **数据库功能类**（Group=数据库） | SQLite3、MySql | 组件型，无窗口显示，只提供数据操作方法 |
| **网络功能类** | Network、WinInet、WebView、Miniblink、WebBrowser、WebBrowserCW | 浏览器引擎/HTTP 访问 |
| **编辑器/图形** | Scintilla（代码编辑器引擎）、OpenGL（3D 绘图） | |
| **系统/杂项** | SpVoice（语音朗读）、Timer（定时器）、VEH、WinHook、Pointer、Custom | |

### 1.2 共用文件（Control/ 根目录下）

| 文件 | 作用（摘自控件文件夹说明.txt） |
|------|------|
| `public.bi` | 控件源码共用源码（utf8 格式） |
| `ClsControl.inc` | 普通控件类共用源码（ansi 格式），即 `Class_Control` 基类 |
| `ClsControl_e.inc` | 同上的"翻译版"（VFB 自动生成的中文代码翻译） |
| `ClsVirtualCl.inc` | 虚拟控件类共用源码（ansi 格式），即 `Class_Virtual` 基类 |
| `ClsMenu.inc / ClsMenu_e.inc` | 菜单控件类共用源码（ansi 格式） |

---

## 第二节：控件包文件结构与配置格式

### 2.1 控件包由哪些文件组成（摘录《控件文件夹说明.txt》全文要点）

> 每个控件文件夹包含必要文件：
> 1. `Settings.ini` — 必须是这个文件名，控件基础配置信息
> 2. `Attribute.ini` — 必须是这个文件名，控件属性配置
> 3. `Event.ini` — 必须是这个文件名，控件事件配置
> 4. `Cls***.inc` — 文件名由 Settings.ini 里指定（每个控件都不同名），控件类，给编译软件用
> 5. `Cls***e.inc` — VFB 自动生成，把 Cls***.inc 里的中文代码翻译成英文……我们编辑是 Cls***.inc，然后 VFB 自动生成 Cls***e.inc 去参加编译
> 6. `Pro***.dll` — 文件名由 Settings.ini 里指定，处理 DLL，由 VFB 主程序调用，负责 IDE 设计控件和编译时处理用
> 7. `***.ico` — 文件名和父文件夹同名（可选），用于 IDE 里控件列表中显示。无此文件显示 Settings.ini 里指定的字体图标
> 8. `[Code]` — Pro***.dll 的源代码文件夹（任意名称，可选），主要是官方提供的控件包含源码，第三方控件可能不包含源码
> 9. `[Lib] -> [32] -> [64]` — 控件用到的库文件，如果有 DLL 文件，编译时会自动复制到编译文件夹；如果有静态库，会自动指定其文件夹为静态库搜索文件夹

**编码注意事项（原文）**：
> 关于配置文件编码问题：控件类参与用户代码编译，必须是 ansi 格式，不可以用中文代码（指变量/标识符），其它都是 Unicode 格式，是为了多国语言正常显示中文。

**VFB 控件的三部分职责（原文）**：
> 1. 编辑时，创建处理、显示处理，属性修改处理
> 2. 编译时处理
> 3. 控件类源码，编译用户代码时被加入用户编译代码中

以 Button 包为例的实际文件清单：

```
Button/
├── Attribute.ini      属性配置（UTF-16）        ├── Event.ini      事件配置（UTF-16）
├── Settings.ini       基础配置（UTF-16）        ├── clsButton.inc  控件类源码（ANSI，53 行）
├── ClsButton_e.inc    VFB 自动生成的翻译版      ├── ProButton.dll  IDE/编译处理 DLL
├── Languages.txt      本地化                    └── Code/          ProButton.dll 的源码工程
```

### 2.2 Settings.ini 格式（Button 实例，真实摘录）

```ini
[setup]
Enabled=True
Sort=7                    ; 在控件面板中的排序
Tips=按钮，用来点击，实现其它功能
ProLib=ProButton.dll      ; 处理 DLL 的文件名
Group=常用控件            ; IDE 控件面板中的分组
Name=Button               ; 控件名（决定 Cls*.inc 文件名）
Ico=h.41TZ22.5WJ\G0VW\F2Ui\IUQ[^UPZj0UQVe2UQUoUjULVrUN0aXUN2bqUIcPUocKVw0...
                          ; 字体图标（自定义编码字符串），无同名 .ico 时显示
```

对比：YFbutton 的 `Group=勇芳系列,虚拟控件`（多分组、标注虚拟控件）；SQLite3 的 `Group=数据库`、`Name=sqlite3`；Scintilla 的 `Group=文本,扩展控件`。

### 2.3 Attribute.ini 格式（Button 实例，真实摘录）

文件头自带格式说明：

```ini
'这里是控件属性的配置文件
'[Name]   属性名称
'LocalName  本地化的属性名称
'Type       类型，0：数字 1：文本 2：选择 3：颜色 4：字体 5：图像 6：图标
'           7：选择图像控件 8: 帮助（打开网页）9-99 保留以后用  100-???，由DLL负责处理
'Help       注解或帮助文档
'Default    新建控件时的默认值
'AllList    选择类型时所有的选择
```

属性节示例（截取）：

```ini
[Caption]
LocalName=文本
Type=1
Help=显示的文本
Default=Command

[TextAlign]
LocalName=对齐
Type=2
Help=将在控件上显示的文本的对齐方式。
Default=1 - 居中
AllList = 0 - 左对齐, 1 - 居中, 2 - 右对齐

[Help]
LocalName=帮助
Type=8
Help=打开此控件的帮助文档，编程文档
Default=
AllList=http://vfbdev.yfvb.com/#30801

[Font]
LocalName=字体
Type=4
Help=用于此对象的文本字体。
Default=微软雅黑,9,0

[Left]
LocalName=位置X
Type=0
Help=左边缘和父窗口的左边缘之间的距离。自动感知DPI缩放，数值为100%DPI。
Default=0

[Layout]
LocalName=布局
Type=2
Help=将控件锚定到窗口。……
Default=0 - 不锚定
AllList=0 - 不锚定,1 - 调整宽度,2 - 跟随右边,3 - 跟随水平中,4 - 调整高度,...,14 - 主窗等比例
```

美化控件 YFbutton 的属性更能体现"设计器风格"：

```ini
[Presets]
LocalName=预设
Type=2
Help=预设多种样式、颜色搭配等等
Default=0 - 控件预设选择
AllList=0 - 控件预设选择,1 - 主要,2 - 次要,3 - 成功,4 - 警告,5 - 危险,6 - 重要,...,
        9 - 线框主要,...,17 - 浅色主要,...

[Rounded]
LocalName=圆角
Type=0
Help=圆角大小。自动感知DPI缩放，数值为100%DPI。
Default=15
```

功能组件 SQLite3 的属性极简（无外观属性，只有 Name/Help/Left/Top/Tag）：

```ini
[Name]
LocalName=名称
Type=1
Help=用来代码中识别对象的名称，名称不能单独用"SQLite3"，因为这是内置名称。
Default=SQLiteBox
```

### 2.4 Event.ini 格式（Button 实例，真实摘录）

文件头说明：

```ini
'这里是控件事件的配置文件
'[Name]   事件名称
'Param   参数表，带前后 () 和返回类型，无返回类型为 Sub
'Help    注解或帮助文档
'Msg     消息值（在控件DLL中识辨处理用）
'Call    调用事件代码（在控件DLL中识辨处理用）
'New     新建事件时插入的代码，从下一行开始到下个事件之间的所有行内容，不包括"New="这一行
```

事件节示例（截取）：

```ini
[BN_Clicked]
Param=(hWndForm As hWnd, hWndControl As hWnd)
Help=单击
Msg=BN_CLICKED
Call=hWndForm, Cast(HWND, lParam))
New=
   'hWndForm    当前窗口的句柄(WIN系统用来识别窗口的一个编号，如果多开本窗口，
   '            必须 Me.hWndForm = hWndForm 后才可以执行后续操作本窗口的代码)
   'hWndControl 当前控件的句柄(也是窗口句柄，……)
```

要点：
- `Msg` 是 Windows 消息/通知常量，Pro*.dll 据此拦截消息并分发；
- `Call` 是转发给用户事件函数的实参表达式（从 wParam/lParam 拆包）；
- `New=` 之后到下一事件之前的内容，是用户在 IDE 里"新建事件"时自动插入的代码模板（含注释说明与示例）。

带结构体参数与返回值的事件（Button 的自绘事件，`New=` 里是完整 NM_CUSTOMDRAW 绘图阶段/返回值说明，此处截取）：

```ini
[NM_CustomDraw]
Param=(hWndForm As hWnd, hWndControl As hWnd,NM As NMCUSTOMDRAW) As LResult
Msg=NM_CUSTOMDRAW
Call=hWndForm, Cast(HWND, lParam),*CPtr(NMCUSTOMDRAW Ptr, lParam))
New=
   'NM.dwDrawStage 当前绘图阶段。CDDS_POSTERASE / CDDS_POSTPAINT / CDDS_PREERASE / CDDS_PREPAINT ...
   Function = FALSE ' 您的应用程序可以返回的值取决于当前的绘图阶段。
```

虚拟控件 YFbutton 的事件使用 `WM_USER + 101` 自定义消息，且没有控件句柄参数：

```ini
[Clicked]
Param=(hWndForm As hWnd )
Help=用户点击了按钮
Msg=WM_USER + 101
Call=hWndForm)
New=
   'hWndForm    当前窗口的句柄(……)
```

功能组件 SQLite3 的事件用自定义编号 11/12 分发：

```ini
[SqlString]
Param=(hWndForm As hWnd, Sql_Utf8 as String)As Long
Help=所有SQL命令
Msg=11
Call=hWndForm, *CPtr(String Ptr, wParam))
New=
   '数据库所以操作都要用SQL命令来完成，在数据库执行命令前，这里先产生事件。
   Function = FALSE ' 如果想阻止执行SQL，则应返回 TRUE 。可以直接修改 SQL 内容，执行你的新命令。

[ErrorOut]
Param=(hWndForm As hWnd, ErrorTxt as String)
Help=发生任何错误时
Msg=12
Call=hWndForm, *CPtr(String Ptr, wParam))
```

### 2.5 DLL 的作用

- `Pro***.dll` 由 VFB 主程序（IDE）加载，承担两件事：
  1. **编辑时**：在窗体设计器里创建控件、显示控件外观、响应属性修改；
  2. **编译时**：生成控件实例化/事件绑定代码、复制 Lib 目录中的 DLL/静态库、把 Cls*.inc 加入用户编译。
- 事件分发也依赖 DLL：`Event.ini` 的 `Msg`（如 `BN_CLICKED`、`WM_USER + 101`、`11`）在 DLL 里被识辨，命中后按 `Call` 表达式调用用户事件函数。
- 官方控件包的 `[Code]` 文件夹里有该 DLL 的完整 VFB 工程（如 `SQLite3/Code/SQLite3_dll.ffp`），可以"用 VFB 打开编译"，即官方控件的 IDE 侧逻辑本身就是 VFB 工程写的。

---

## 第三节：控件类源码组织方式（以 Button 等为例）

### 3.1 普通控件：继承 Class_Control（Button/clsButton.inc，全文 53 行，真实摘录）

```freebasic
Type Class_Button Extends Class_Control
    Declare Property Caption() As StringW                '返回/设置控件中的文本
    Declare Property Caption(sText As Wstring)
    Declare Sub Click() '模拟用户点击了这个按钮
    Declare Sub IcoRes(nResImg As String) '设置 图像资源名，…… 空名称，将去掉图标
End Type

Property Class_Button.Caption() As StringW
  Return AfxGetWindowText(hWndControl)
End Property
Property Class_Button.Caption(sText As WString )
  AfxSetWindowText  hWndControl, sText
End Property
Sub Class_Button.Click() '模拟用户点击了这个按钮
  SendMessage(hWndControl, BM_CLICK, 0, 0)
End Sub
Sub Class_Button.IcoRes(nResImg As String)
   If Len(nResImg) = 0 Then
      AfxRemoveWindowStyle hWndControl, BS_ICON
      SendMessage(hWndControl, BM_SETIMAGE, IMAGE_ICON, Cast(lParam, 0))
      Return
   End If
   ...
End Sub
```

组织特点：
- `Extends Class_Control` 获得公共能力：`hWndControl`、`GetFP()`（取控件数据指针 `FormControlsPro_TYPE`）、事件发送等；
- 属性大多是对 Win32 API 的薄封装（`AfxGetWindowText/AfxSetWindowText/SendMessage`，AFX 前缀函数来自 CWindow/WinFBX 框架）；
- 用户在代码里写 `Command1.Caption = "xxx"` 即命中这些 Property。

### 3.2 虚拟控件：继承 Class_Virtual（YFbutton/ClsYFbutton.inc，527 行，真实摘录）

```freebasic
Type Class_YFbutton Extends Class_Virtual '属于虚拟控件，是直接画在窗口上的，
                                          '所有私有属性记录，保存在主窗口中
   Private : '私有区
   mRounded        As Long   '
   mIco            As String '矢量图标字符串
   mFrameColor     As Long   '边框颜色,保存的是 GDIplue（GDI+）颜色，带透明度 A
   mFrameWidth     As Long   '线框粗细
   mMouseMoveColor As Long   '鼠标移动时显示底色
   mMouseDownColor As Long   '鼠标按下时显示底色
   mMouse          As Long   '鼠标状态，0=什么都没发生 1=鼠标移动到控件上面 2=鼠标在控件上按下
   Public : '公共区
   vIcoColor As String '矢量图标颜色列表，GDI+颜色16进制，如："FF000000,FFFF1A1A"
   IcoSize   As Long = 16
   ...
   '{代码不提示}
   Declare Function MsgProcedure(vhWnd As .hWnd, wMsg As UInteger, nwParam As wParam, nlParam As lParam) As LResult
   Declare Sub Drawing(gg As yGDI, hWndForm As .hWnd, nBackColor As Long) '描绘控件（** VFB系统自用）
End Type

Function Class_YFbutton.MsgProcedure(vhWnd As .hWnd, wMsg As UInteger, nwParam As wParam, nlParam As lParam) As LResult
   Dim fp As FormControlsPro_TYPE Ptr = GetFP()
   If fp Then
      '鼠标的坐标转换为相对控件
      Dim As Long xPos = GET_X_LPARAM(nlParam) - DpiScaleI(fp->nLeft), yPos = GET_Y_LPARAM(nlParam) - DpiScaleI(fp->nTop)
      ...
      Select Case wMsg
         Case WM_TIMER '用于鼠标移出控件侦察
         Case WM_LBUTTONDOWN, WM_LBUTTONDBLCLK ...
```

与普通控件的关键差异：
- **没有自己的窗口句柄**，鼠标消息从父窗口转发进来，`MsgProcedure` 里用 `fp->nLeft/nTop/nWidth/nHeight` 判断鼠标是否落在控件矩形内；
- 必须实现 `Drawing(gg As yGDI, ...)` 由系统回调自绘（GDI+）；
- 颜色属性成对提供：`ForeColor`（BGR 长整型）与 `ForeColorGDIplue`（ARGB 带透明度）；
- 注释里大量使用 `{=...}` 标记给 IDE 代码提示用，`'{代码不提示}` 控制提示范围。

### 3.3 功能组件：无外观，纯逻辑类（SQLite3/ClsSqlite3.inc，1163 行，真实摘录）

```freebasic
#include Once "sqlite3.bi"

Type Class_SQLite3
   Private :
   m_hWndForm  As hWnd   '控件句柄
   m_IDC       As Long   '控件IDC
   ErrStr      As String '输出错误信息
   Transaction As Long   '是否开启事务
   EventsEn    As Long   '<>0 时 为内部查询，不产生查询事件
   Declare Function GetFP() As FormControlsPro_TYPE Ptr '返回控件保存数据的指针
   Declare Function Event_Send(code As Long, Event_Data As String) As Long ' 发送事件
   Public :
   Declare Property hWndForm() As .hWnd / IDC() As Long / Tag() As StringW
   Declare Function Open(sFileName As Wstring, Password As Wstring = "") As BOOLEAN '打开数据库
   Declare Function MemOpen(...) As Boolean      '打开内存数据库
   Declare Function MemSave() As Boolean          '把内存数据库保存回文件中
   Declare Function Find(Table As Wstring, Cond As Wstring, rs_Utf8() As String, ...) As Long
   Declare Function FindOne(...) / FindOnly(...) / Insert(...) / Update(...) / DeleteItem(...) / Count(...) / Exec(...)
   Declare Function INIgetKey(...) / INIsetKey(...) '用数据库保存软件配置，类似INI
   ...
End Type
```

实现要点（真实摘录 `Open` 实现）：

```freebasic
Function Class_SQLite3.Open(sFileName As WString ,Password As WString = "") As BOOLEAN
   Dim fp As FormControlsPro_TYPE Ptr = GetFP()
   If fp = 0 Then ErrStr = "无初始化" : This.Event_Send(12 ,ErrStr) : Return False
   ...
   r = sqlite3_open(StrPtr(sFileName_Utf8) ,Cast(Any Ptr ,@fp->CtlData(0)))
   If r Then '出错
      ErrStr = *sqlite3_errmsg(Cast(Any Ptr ,fp->CtlData(0)))
      ErrStr = Utf8toStr(ErrStr) : This.Event_Send(12 ,ErrStr)
      sqlite3_close(Cast(Any Ptr ,fp->CtlData(0)))
      Return False
   End If
   ...
```

- 数据句柄存在 `fp->CtlData(n)`（控件 DLL 为每个控件实例分配的数据区），不依赖窗口；
- 错误通过 `Event_Send(12, ErrStr)` 转成 `ErrorOut` 事件（对应 Event.ini 里 Msg=12）；
- 附带 `sqlite3.bi` 头文件与 `lib/32`、`lib/64`（含"静态库"子目录），编译时自动链接。

### 3.4 控件类源码模板（template/project/Control 下的官方骨架）

template/project/Control 按三种控件类型给出空模板文件夹（目录名即说明）：

```
1.普通控件（有单独窗口句柄的常规控件）/  → Attribute.ini、Event.ini、ClsTemplate.inc、Code/
2.虚拟控件（直接画窗口，无句柄）/
3.组件（只有功能，无任何显示）/
```

`ClsTemplate.inc` 骨架（真实摘录）：

```freebasic
'控件类
'注意： hWnd 成员存在 Class_Control 类里，因此使用 API的类型 hWnd 需要前面加个点 .hWnd

Type Class_Template Extends Class_Control
   Private : '私有区
   Declare Function GetAn(xPos As Long ,yPos As Long) As Long
   Declare Sub TabPainting(vhWnd As .hWnd) ' 绘画（控件自用）
   Public : '公共区
   '{代码不提示}
   Declare Function MsgProcedure(vhWnd As .hWnd ,wMsg As UInteger ,nwParam As wParam ,nlParam As lParam) As LResult
   Declare Constructor '创建时
   Declare Sub UnLoadControl() ' 当窗口被销毁时，最后需要清理的工作，由控件内部调用。
End Type

Constructor Class_Template
   '注意：由于窗口类是永久的，全局变量，因此这里从开软件到关软件只执行1次。
End Constructor

Sub Class_Template.UnLoadControl()
   Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(hWndControl)
   If fp Then
      '1，每次窗口销毁  就执行1次
   End If
End Sub

Function Class_Template.MsgProcedure(vhWnd As .hWnd ,wMsg As UInteger ,nwParam As wParam ,nlParam As lParam) As LResult
   Select Case wMsg
      Case WM_PAINT
         This.TabPainting(vhWnd)
         Return True
      Case WM_USER + 200 '预防多线程操作控件，需要发消息处理
      Case WM_MOUSEMOVE
         Dim entTrack As tagTRACKMOUSEEVENT   'TrackMouseEvent 实现鼠标移出侦察
         ...
```

---

## 第四节：.frm 窗体文件格式剖析

### 4.1 新格式：#VisualFreeBasic_Form#（template/new 模板）

`1.标准空窗口【模板】.frm` 的结构（真实摘录）：

```
#VisualFreeBasic_Form#  Version=5.0.0
Locked=0

[Form]
Name=Form1
ClassStyle=CS_VREDRAW,CS_HREDRAW,CS_DBLCLKS
WinStyle=WS_POPUP,WS_THICKFRAME,WS_CAPTION,WS_SYSMENU,...,WS_EX_RIGHTSCROLLBAR
Styles=3 - 常规窗口
Icon=
Caption=Form1
Enabled=True
StartPosition=1 - 屏幕中心
Left=0 / Top=0 / Width=420 / Height=300
Child=False
MdiChild=False
TitleBar=True / SizeBox=True / SysMenu=True / MaximizeBox=True
...
TransColor=SYS,25          ← 颜色格式"SYS,索引"（系统色）或 R,G,B
BackColor=SYS,15
AcceptFiles=False

[AllCode]
'这是标准的工程模版，你也可做自己的模版。
'写好工程，复制全部文件到VFB软件文件夹里【template】里即可，
'子文件夹名为 VFB新建工程里显示的名称
'快去打造属于你自己的工程模版吧。
```

`2.子窗口【模板】.frm` 的差异（真实摘录关键字段）：`Version=5.5.6`、`Child=True`、`TitleBar=False`、`Style=0 - 无边框`、`WinStyle` 末尾带 `WS_CHILD`，另有 `ClassName=`、`TopMost=False`、`NoActivate=False`、`Shadow=0 - 无阴影` 等子窗口专属字段。

### 4.2 带控件的真实 .frm（Control/ImageList/Code/forms/ImgEdit.frm，Version=6.0.0）

结构规律：**每个控件一个 `[控件类名]` 节**，依次排列；最后是 `[AllCode]`。

```
#VisualFreeBasic_Form#  Version=6.0.0
Locked=0

[Form]
Name=ImgEdit
ClassStyle=CS_VREDRAW,CS_HREDRAW,CS_DBLCLKS
ClassName=
WinStyle=WS_CAPTION,WS_SYSMENU,...,WS_POPUP
Style=3 - 常规窗口
Icon=confg_32.ico|ICON_CONFG_32          ← 图标"文件名|资源名"
Caption=图像列表编辑
...
```

控件节按类名命名（`[ListBox]`、`[Frame]`、`[Image]`、`[Button]`...），节内是该控件在 Attribute.ini 中定义的全部属性当前值：

```
[ListBox]
Name=List1
Index=-1                    ← 控件数组索引
Style=0 - 单选
BStyle=3 - 凹边框
OwnDraw=1 - 固定行高自绘
ItemHeight=18
Font=微软雅黑,9
Left=7
Top=6
Width=251
Height=426
Layout=0 - 不锚定

[Frame]
Name=Frame1
Caption=1:1 图像预览
Fillet=5                    ← 圆角（YF 美化属性）
BorderWidth=1
BorderColor=SYS,16
```

`[AllCode]` 节存放窗体与控件事件代码，命名规则 `窗体名_控件名_事件名`（真实摘录）：

```freebasic
[AllCode]
Dim Shared ImgEditList() As String , ImgEditX As Long ' Z 正在设置  X 被修改

Sub ImgEdit_Command3_BN_Clicked(hWndForm As hWnd, hWndControl As hWnd)  '单击
    Me.Close
End Sub

Sub ImgEdit_Shown(hWndForm As hWnd, UserData As Integer) '窗口完全显示后。
   ...
   Image1.Move DpiScaleI(331-ww/2),DpiScaleI(67-hh/2),DpiScaleI(ww),DpiScaleI(hh)
```

### 4.3 旧格式对照：#FireFly_Form#

旧工程（如 `Projects/ExProject/综合例题/ListView自绘例题/forms/Form2.frm`，Version=3.91）是 FireFly 时代格式，节名为 `[ControlType] 控件类型 | PropertyCount=n | zorder=n | tabindex=n`，属性名小写下划线风格（`windowstyles`、`startupposition`），控件类型名也不同（`CommandButton`）。VFB 新格式已改为"每个控件一个独立 [类型] 节 + Pascal 命名属性"。

### 4.4 其他 new 模板

`空模块【模板】.inc`、`空资源【模板】.rc` 均为空文件（占位模板）。模板注释明示了自制模板方法：**写好工程，复制全部文件到 VFB 软件文件夹里的 template/，子文件夹名即新建工程里显示的名称**。

---

## 第五节：template/project 各框架用途

每个框架文件夹含 `config.txt`，格式为 4 行：**名称 / 类型编号 / 图标字符串 / 描述**。类型编号：1=VFB 内置框架，2=第三方 UI 框架，3=纯代码，4=控件，5=插件，6=代码库。

| 框架 | 类型编号 | 用途（摘录 config.txt） |
|------|------|------|
| **VisualFreeBasic** | 1 | "VisualFreeBasic内置的框架，隐藏在VFB软件操作之中，VFB负责维护和自动处理，用户不需要了解框架……底层使用W9框架，底层代码采用模板形式和源码方式保存在软件中，可以更新和增强。" 子目录：`1.Windows`、`2.DLL`、`3.console`、`EXE勇芳`、`消息注入DLL`、`鼠标精灵模板`，每个子目录是一个含 `.ffp` 工程文件的完整项目骨架（forms/images/modules/release/release64） |
| **Window9** | 2 | "俄国人做的UI框架，包含大多数控件。"（网站 users.freebasic-portal.de/freebasicru）。例题：`Win9.bas`、`2D_Draw.bas`、`3D_OpenGl.bas` |
| **CWindow** | 2 | "JoséRoca创建的FreeBASIC很棒的Windows框架。数百个与Windows编程相关的函数和类……对应库文件为 AFX，函数名称一般开头都带 AFX。同时还制作了众多Win系统中使用的类对象，这些统称为：WinFBX"。例题：`CW_COMMCTRL_Button.bas`、`CW_COMDLG_OpenFileDialog.bas`、`CW_COM_ExplorerBrowser.bas`、`CW_CWebCtx_WebGUI.bas`、`GLCTX_3DShapes.bas` |
| **SDK** | 2 | "windows操作系统下的标准窗口UI框架，所有在Win系统中使用的框架，最底层都是使用这个框架……全程使用系统API，不需要任何支持库，生产的EXE文件非常小"。例题：`SDK_HelloWorld.bas` |
| **LCUI** | 2 | "LCUI 是一个用 C 语言编写的用于构建图形用户界面的库……类似网页创建的窗口页面。"（lcui.org）。例题：`LCUI例题.bas` |
| **MyFbFramework** | 2 | "模仿 vb.net 编程方式做的跨平台 UI 框架，目前共有83个公用类，控件。"（gitee.com/avata/MyFbFramework）。例题：`Hello.bas`、`HelloForm.bas`、`ListView.bas` |
| **BAS** | 3 | "无框架纯BAS代码 / 不使用任何框架，纯FreeBasic代码"，模板文件 `标准空白BAS工程模板.bas` |
| **Control** | 4 | "VisualFreeBasic控件"——**自制控件工程模板**，按三种类型各一个模板文件夹：`1.普通控件（有单独窗口句柄的常规控件）`、`2.虚拟控件（直接画窗口，无句柄）`、`3.组件（只有功能，无任何显示）`，内含 Attribute.ini/Event.ini/ClsTemplate.inc/Code(Template.ffp) |
| **Plugins** | 5 | "VisualFreeBasic插件"，含子目录 `默认空插件` |
| **MyCode** | 6 | "代码库……这里写的函数将出现在'代码库'里面。提供平时写代码直接调用。……无需引用，VFB将用到的函数代码自动引用到你的工程中，不需要你写任何代码和任何操作。" |

注意：控件类源码中大量 `Afx*` 函数即来自 CWindow(WinFBX) 框架；VFB 内置框架底层是 Window9——三个框架与控件体系是配套关系。

---

## 第六节：自制控件步骤指南

综合《控件文件夹说明.txt》（原文明确"参考这里的源码和配置，自己随时创造出控件来"）、template/project/Control 的三种模板、以及 Button/YFbutton/SQLite3 的实例，自制一个 VFB 控件的步骤为：

### 步骤 1：确定控件类型（三选一）
- **普通控件**：有单独窗口句柄的常规控件（封装 Win32 控件或自建窗口类），类继承 `Class_Control`；
- **虚拟控件**：直接画在窗口上、无句柄（自绘美化类），类继承 `Class_Virtual`，需实现 `Drawing()`，私有状态存主窗口；
- **组件**：只有功能、无任何显示（如 SQLite3），类不依赖窗口，数据存 `fp->CtlData(n)`。

### 步骤 2：创建控件文件夹
在 `Control/` 下新建文件夹（文件夹名即控件名），放入：
1. `Settings.ini`（UTF-16）——`Name/Group/Sort/Tips/ProLib/Ico`；
2. `Attribute.ini`（UTF-16）——逐个属性定义 `[Name]/LocalName/Type/Help/Default/AllList`；
3. `Event.ini`（UTF-16）——逐个事件定义 `[Name]/Param/Help/Msg/Call/New`；
4. `Cls***.inc`（**ANSI/GBK**，标识符不能用中文）——控件类源码；
5. `Pro***.dll`——IDE 编辑/编译处理 DLL（官方做法：在 `[Code]` 里放该 DLL 的 VFB 工程源码）；
6. 可选：与文件夹同名的 `.ico`、`Lib/32/64` 库目录、`Languages.txt`。

### 步骤 3：编写三个配置文件
- 属性表照抄 Button/Attribute.ini 的字段模式；Type 取值 0-8（数字/文本/选择/颜色/字体/图像/图标/选图像控件/帮助）；
- 事件表关键是三件事：`Msg`（要拦截的消息，可用 `WM_USER+n` 自定义或组件自定义编号）、`Call`（wParam/lParam 拆包表达式）、`New=`（用户新建事件时自动插入的代码与注释模板）。

### 步骤 4：编写控件类 Cls***.inc
- 以模板 `template/project/Control/1.普通控件（...）/ClsTemplate.inc` 为骨架；
- `Extends Class_Control / Class_Virtual`；私有字段放 `Private:` 区，对外 API 用 `Declare Property/Sub/Function`；
- 用注释 `{=...}` 标注枚举值供 IDE 代码提示；`'{代码不提示}` / `'{代码可提示}` 控制提示范围；
- 需要消息级处理时实现 `MsgProcedure(vhWnd, wMsg, wParam, lParam)`；窗口销毁清理写进 `UnLoadControl()`；
- 保存编辑后，VFB 自动生成 `Cls***e.inc`（中文代码翻译版）参加编译。

### 步骤 5：实现 Pro***.dll（IDE 侧）
- 参考官方 `[Code]` 文件夹里的 `*_dll.ffp` 工程（如 SQLite3_dll.ffp）；
- 负责设计时创建/显示控件、响应属性修改、编译时生成实例化与事件绑定代码；
- Event.ini 的 `Msg/Call` 字段要与此 DLL 的消息分发逻辑一一对应。

### 步骤 6：调试与分发
- 放好库文件：DLL 会自动复制到编译输出目录，静态库目录自动加入搜索路径（`Lib/32`、`Lib/64`）；
- 在 IDE 控件面板确认分组/排序/图标（无 .ico 时用 Settings.ini 的 Ico 字体图标串）；
- 验证"新建事件"插入的模板代码、多开窗口场景（`Me.hWndForm = hWndForm`）；
- 若要做成工程/窗体模板，则把写好的工程复制到 `template/`（窗体模板放 `template/new/`，工程框架放 `template/project/` 并写 4 行 `config.txt`）。

### 编码/格式红线（易错点汇总）
1. `Settings.ini / Attribute.ini / Event.ini` 用 Unicode（实测 UTF-16LE 带 BOM），`Cls*.inc` 必须 ANSI/GBK；
2. `.frm` 首行必须是 `#VisualFreeBasic_Form#  Version=x.x.x`，控件节名=控件类名，事件代码节为 `[AllCode]`；
3. 控件名不能与内置名冲突（如不能单独叫 `SQLite3`）；
4. 虚拟控件的事件回调没有 `hWndControl`，坐标需用 `DpiScaleI(fp->nLeft)` 自行换算；
5. 颜色值注意两套体系：BGR 长整型（`BGR(r,g,b)`）与 GDI+ ARGB（`RGBA(r,g,b,a)`）。
