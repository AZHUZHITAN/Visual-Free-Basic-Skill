# VFB IDE 与控件知识（提炼自 VisualFreeBasic.chm）

> 来源：`VisualFreeBasic.chm` 反编译 HTML（提取目录 `.workbuddy/chm_extract/vfb/`）。
> 本文档所有内容均忠实转述自实际读取的页面（页面文件名在括号中标注）。
> 注：CHM 目录中部分条目（TextBox/CheckBox/Option/Timer/TabControl/RichEdit/StatusBar/ToolBar/UpDown/Slider/ProgressBar/DateTimePicker/MonthCalendar/IpControl/TrayIco/SQLite Custom 等）链接到 `$$unsavedpage*.htm`，这些文件在提取结果中缺失，故以"仿VB6的窗口和控件类（Class_*.htm）"页面及其他相关页面补充说明。
> CHM 中未找到 Scintilla 与 VEH（Vectored Exception Handler）独立章节；OpenGL/MySQL 仅为 FreeBASIC 外部库索引页（ExtLibOpenGL.html、ExtLibmysql.html）。

---

## 第一节：VFB IDE 使用指南

### 1.1 VFB 是什么（vfbindex.htm、VFB5Guideforuse.htm）

- VisualFreeBasic5（VFB）是"类似 VisualBasic6 的 FreeBasic 语言集成开发环境"，语法规则与 VB6 高度相似，同时具有 C 语言的功能，支持面向对象，可开发 32/64 位软件、DLL、LIB 库。
- 主要功能：
  - 可视化编辑窗口和控件，提供各种控件使用；
  - 组织窗口和控件生成代码，包括事件处理；
  - 让 FreeBasic 支持中文函数名称、中文变量名和中文控件名称；
  - 提供一整套代码提示、自动补全及代码说明提示；
  - 自动组织资源文件，图标、图像、任意文件可加入资源；
  - 内嵌帮助、函数库等。
- VFB5 工作流程：
  1. 将工程文件的代码预处理，生成临时代码文件；
  2. 调用 FreeBasic 编译器编译临时代码文件；
  3. 发生编译错误时自动分析出工程中代码出错位置并跳转。
- 输出文件夹里的临时代码文件包含全套 WIN SDK 编程流程，全部源码呈现，可随时检查核心代码。
- 绿色软件：解压即用，无需运行库，生成的 EXE 独立运行。

### 1.2 基本流程与基本操作（Basicprocess.htm、basicOperation.htm）

- 基本流程四步：**新建工程 → 拖放控件 → 编写事件代码 → 生产软件（编译）**。
- 常用操作：
  - 双击标签切换窗口和代码编辑；右键点击出操作菜单；
  - 事件选择面板；随时切换 32 位 / 64 位编译；
  - 双击属性名可切换中英文显示。
- 代码提示操作：按 F1~F12 键直接选择前 12 名候选上屏；按 TAB 键上第 1 个；有选择提示时可按回车、空格、`().-` 等键上屏。
- 对象化操作约定：

```freebasic
Form1.Show            '创建且显示出这个窗口
Me.xxx                '用 Me 来代替当前窗口名称
Command1.xxx          '当前窗口里的控件，可省略窗口名，直接打名称
Form1.Command1.xxx    '其它地方需要打完整窗口名加控件名
```

- 复用窗口（同一窗口开多个实例）时，在事件里必须先指定句柄再操作控件：

```freebasic
Command1.hWndForm = hWndForm   '先设置句柄
Me.hWndForm = hWndForm
```

- 编译出错时双击错误信息可跳到出错行；资源错误、EXE 无法写入等非代码错误需自行甄别。

### 1.3 创建和显示窗体（cuanjixianscuanko.htm）

- 创建：【工程】菜单 →【新增窗口】→ 选择模板。
- 显示：`Form1.Show`。参数：`Form1.Show 父窗口, 模态, 用户数据`（xxForm.htm）。
- 主从关系：`Form2.Show Form1.hWnd` 使 F2 永远在 F1 之前。
- 例题：`Dim aa As HWND = Form2.Show(Form1.hWnd)`，aa 返回新创建窗口的句柄。
- 模态窗口：`Form2.Show Form1.hWnd,True`，代码暂停等待 F2 关闭后才执行下一行。
- 传值给窗口事件：`Form2.Show Form1.hWnd,False,999`，值出现在 `Shown` / `WM_Create` 事件的 `UserData` 参数中：

```freebasic
Sub Form2_Shown(hWndForm As hWnd, UserData As Integer)
Sub Form2_WM_Create(hWndForm As hWnd, UserData As Integer)
```

- 关闭窗口：`Form1.Close`（自己窗口模块内用 `Me.Close`）。
- 复用窗口需在编辑时把窗口"多开"属性设为允许；每个事件都有 `hWndForm` 变量，操作前必须先设置：

```freebasic
Me.hWndForm = hWndForm
Label1.hWndForm = hWndForm
Form2.Text1.hWndForm = hWndForm
```

### 1.4 工程属性（gongchenshuxi.htm）

关键选项：

- **启动窗口**：打开软件后默认加载显示的窗口；可选不启动、DLL 或静态库。
- **删除编译生成的临时文件**：编译成功后自动删除中间文件（失败时不删，便于查错）。
- **启用 XP 主题支持**：控件外观随系统主题显示，不选则显示 WIN98 样式。
- **获取管理员权限**：Win7+ 高权限运行（可读写注册表），图标带盾牌。
- **启用支持 GDI+**：窗口控件绘画必需，无窗口软件可去掉以减小体积。
- **显示控制台窗口**：附带控制台用于 `Print` 调试输出。
- **调试模式（嵌入调试信息）**：EXE 变大，可用源码调试软件调试；显示的源码是 IDE 生成的临时编译文件而非工程源码。
- **嵌入用户函数和过程的编号**：每个用户函数开头插入编号并生成对应表；软件崩溃时用 OD、CE 等查汇编头部编号即可定位函数。
- **Unicode 模式（文字为 WString 类型）**：决定代码中引号内字符是 ANSI（A字符）还是 UNICODE（W字符）。系统 API 字符相关函数分 A/W 后缀，不加后缀默认按 W 处理（如 `GetWindowText` → `GetWindowTextW`）。VFB 自带源码库始终为 ANSI 类型。
- **多国语言**：窗口和控件文字属性自动生成多国语言文档。
- **字符集和代码页**：简体中文默认字符集 `ANSI_CHARSET`、代码页 936。代码中可修改：
  - `String_CharSet`：设置字体时的字符集（默认 `DEFAULT_CHARSET`）；
  - `ansiStr_CodePage`：A/W 字符转换时的 A 字符代码页（默认 0）；设置语句：`Setup_ansiStr_CodePage(代码值)`。

### 1.5 字符类型（zifuleixin.htm）——重点

- VFB 字符类型：`String`（A字符变长）、`zString * n`（A字符定长）、`wString * n`（W字符定长）、`CWStr`（扩展库类，W字符变长——FB 无内置变长 W 字符）。
- 内存结构：A字符 1 个英文 1 字节、1 个中文 2 字节；W字符一律 2 字节。`String` 内部是 zString 指针+长度，`StrPtr` 返回真正的字符数据地址。
- `zString * n` 定长：赋值超 n-1 长度只赋 n-1 个字符（最后 1 位必须是 `chr(0)`）；处理速度比变长快。
- `wString * n`：预分配 n*2 字节；需字符数 +1（结尾 `wchr(0)`）。
- `CWStr` 是"万能字符变量"：任何类型赋值进来自动转 W 字符保存；输出时按接收方是 A/W 字符自动转换；接收方是任意指针时永远给 W 字符内容的指针。FB 内部语句（Left/Mid/InStr/Val 等）会把它当 String（A字符）处理，需在变量名前加 `**` 或用 `.wstr` 保持 W 字符：`print Mid(**w,1,2)`。
- A/W 互相赋值时系统按工程属性里的代码页自动转换编码。
- 代码中引号内的字符类型取决于工程属性的 Unicode 模式（默认 A字符，勾选后 W字符）。
- A 模式下使用 W 字符的三种方法：转义 `!"\u0065中文"`（含 `\u` 则整体按 W 字符编译）；API 参数是宽字符时直接写 `"中文"`；`Wchr(xx)`。
- 转义字符串：格式 `!"abcd"`（感叹号前缀），如 `!"\r\n"` 换行、`!"\nnn"` ASCII 十进制字符（3 位）。
- API 默认 W：`PostMessage` 编译器自动处理为 `PostMessageW`（依据【特殊函数】→【起始模块】中的 `#define UNICODE`）。
- VFB 函数库中控件相关及 `AFX***` 开头函数的字符参数和返回都是 CWStr。
- **String 也是字节数组**：可当 `byte()` 用，`a[0]` 直接读写 byte（用中括号 `[ ]`）；FB 函数没有数组返回功能，可用 String 变相返回任何数据。

### 1.6 图像管理（资源管理）（ziyuanguanli.htm）

- 图像管理器本质是资源管理器，可放任意文件，打包进 EXE。
- 资源"名称"由 IDE 自动产生，不允许用户修改；每种格式由不同 Windows API 直接读取。
- 代码读取：

```freebasic
'从资源里加载图标
LoadIcon(app.hInstance,"IMAGE_xxxx")
'从资源里加载图像
LoadImage(app.hInstance,"IMAGE_xxxx", IMAGE_ICON, 0, 0, LR_SHARED)
'从资源里加载原始数据到 String 变量（原始数据加载，不是字符串加载）
a = GetResourceStr(资源名称)
```

- 控件属性中包含图标/图片的，双击选择文件即可绑定，控件自动使用，无需写代码。

### 1.7 菜单编辑器（MenuEdit.htm）

- 名称（菜单项目名）是全工程通用的标识，不可与系统命令、语句及工程中变量、函数同名，否则编译报错（编辑器不检查，编译时才报）。
- 图标：从图像管理库选择，显示在菜单最左边（XP 支持不佳，之后系统完美支持）。
- 自绘：需自己写代码画菜单项目，双击菜单选择自绘事件。
- 上下调整改变同级顺序；左右调整层级（左调升到父目录，右调成为上一项的子菜单）。
- "Select" 按钮复制用于菜单事件的 Select 代码。
- 代码控制菜单示例：`TopMenu1.Check(菜单项目名) = True`。

### 1.8 DLL 声明和生成（DLL_ShenMing.htm）

调用其它 DLL：

- 静态调用（强烈要求在【特殊函数】的【程序起始模块】里声明）：

```freebasic
Declare Function 函数名 Lib "dll文件" Alias "DLL中的函数名"(ByVal eID As Integer) As Integer
```

  - "dll文件"不含扩展名 .dll。
  - VFB 默认 DLL 带符号（`DLL中的函数名@4`，全部大写；@4 与参数个数有关）。**VFB 调用 VFB 写的 DLL 不需要加符号（@4）**；标准 C 的 DLL 需套 `Extern "C"`（函数名区分大小写、不带 @4）：

```freebasic
Extern "C"
Declare Function 函数名 Lib "dll文件" Alias "DLL中的函数名"(ByVal eID As Integer) As Integer
End Extern
```

- 动态调用（核心代码）：

```freebasic
Dim As Any Ptr library = DyLibLoad("DLL文件名")   '不能带 .DLL
Dim AddNumbers As Function(ByVal As Integer, ByVal As Integer) As Integer
AddNumbers = DyLibSymbol(library, "ADD2")          '必须全部大写
a = AddNumbers(b,c)
DyLibFree(library)   'DLL 还在工作时卸载会让软件崩溃
```

生成 DLL：

- 输出函数在函数名后加 `Export`：`Function aaa(ByVal b As Long) As long Export`；其它软件声明时加符号 `Alias "AAA@4"`，函数名全部变大写。
- 生成标准 C 的 DLL：`Extern "C"` 块必须放在【特殊函数】的【程序起始模块】中。
- 减小 DLL 体积：不用 GDI+ 就在工程属性取消；在起始模块注销不用的引用（如 `#include Once "afx/CWindow.inc"`），编译报错就恢复。

### 1.9 编写 64/32 位通用软件（64bit32bitsoftware.htm）

- 运行时判断：`if len(UInteger)=4 then 32 else 64`。
- 编译期判断：

```freebasic
#IfDef __FB_64BIT__
  '...64 位要运行的代码，32 位时会被丢弃
#Else
  '...32 位要运行的代码，64 位时会被丢弃
#endif
```

- 通用变量类型：`Integer` 32 位时等同于 Long、64 位时等同于 LongInt；`UInteger` 同理；其它数值类型不变。

### 1.10 软件国际化（GuoJiHua.htm、Languages.htm）

国际化操作要点：

1. 工程属性选择 Unicode 模式（推荐）；
2. 代码页设为 936（默认，随系统自动则为 0）；
3. 内置 FB 语句必须更换为支持 A/W 的扩展函数（摘录）：

| FB 语句 | 更换为 | 说明 |
|---|---|---|
| Open | GetFileStr / SaveFileStr | 等读写 |
| Dir | DirW / GetDIR | 返回单文件 / 读取所有文件 |
| Command | AfxCommand | 获取命令行 |
| CurDir | AfxCurDir | 返回当前目录 |
| ChDir | AfxChDir | 更改当前驱动器和目录 |
| FileExists | AfxFileExists | 文件是否存在 |
| Kill | AfxKill | 删除文件 |
| MkDir / RmDir | AfxMkDir / AfxRmDir | 创建/删除文件夹 |
| FileCopy | AfxFileCopy | 复制文件 |
| Name | AfxName | 文件更名 |
| FileDateTime / FileLen | AfxFileDateTime / AfxFileLen | 文件时间/长度 |
| Run | OpenFileExe | 打开文件 |

  另有 AfxGetClipboardText / AfxSetClipboardText、FF_OpenFileDialog / FF_SaveFileDialog、AfxMoveFile、AfxFolderExists、AfxGetFileVersion 等。

多国语言机制（Languages.htm）：

- `vfb_LoadLanguage(app.path & "Languages.txt")`：加载语言文件，需最先执行（放在 `FF_WINMAIN` 入口函数中）。
- `vfb_LangString("文字")`：平时写代码直接套此函数，VFB 编译时把"文字"处理为 64 位无符号整数 nKey（文字的 MD5 值，重编译不变）并生成语言文档；参数只能是字符，不可表达式；`{CRLF}` 表示回行。
- 工程属性勾选"多国语言"后，控件文本设置自动加 `vfb_LangString()`（Caption、ComboBox 列表、菜单、工具栏按钮文字和提示、状态栏、TabControl 文字、ListView 标头等；TextBox 文本未自动处理）。

### 1.11 支持高分屏 DPI（highscorescreen.htm）

- VFB5 已自动支持高 DPI；但**用代码调整控件位置大小时必须用转换函数**：

```freebasic
me.move afxScaleX(100), afxScaleY(100)
```

- 所有位置大小数值按 100% DPI（96 像素）写，套 `AfxScaleX / AfxScaleY`；逆向转换（其它 DPI 值转回 100% DPI 值）用 `AfxUnscaleX / AfxUnscaleY`。
- 虚拟控件自动感知 DPI，无需处理（VFB5kongjie.htm）。

### 1.12 标准FreeBasic模式（biaoFreeBasicmosi.htm）

- 新建工程时有 [标准FreeBasic] 模式：VFB 不对代码加工处理，直接编译，兼容纯代码时期的代码和 FreeBasic 网站下载的代码（.BAS 扩展名可直接打开编译）。
- 该模式下函数库不可用、不处理函数定义，适合资深用户；写很纯的 DLL（几个函数）时生成的 DLL 文件非常小。

### 1.13 自定义控件（zdinyikongj.htm）

- 所有控件都可任意定制和增减。软件【Control】文件夹里每个控件需要个 DLL 处理，DLL 源码在其文件夹内，用 VFB 打开编辑。
- 文件组成：DLL 处理文件、事件配置、属性配置、控件类源码。
- DLL 负责：编辑时创建控件、修改控件属性，编译时处理成编译临时文件。
- 已有 30 多个例题可参考。

### 1.14 插件机制（Plugins.htm）

- 将插件 DLL 复制到 VFB 的 `Plugins` 文件夹，重开 VFB 即可。官方插件含源码在 `Plugins\Code`。
- 插件 DLL 不要求 VFB 编写，任何语言写的标准 DLL 带标准输出函数即可。输出接口（VFB 默认接口函数名全大写带 @ 符号；VFB 编写无需考虑）：
  - `Sub initialization()`：VFB 启动加载插件时调用（初始化）。
  - `Function MenuCommand(wID As Long) As Long`：点击 VFB 菜单后调用，返回非零则优先度低的插件和 VFB 不再执行。
  - `Function CompileStart(ProFile As String, nFile As String) As Long`：编译前调用，返回非零停止编译。
  - `Function CompileEnd(ProFile As String, nFile As String) As Long`：编译后调用，返回非零停止后续执行。
- VFB 还输出一批内部函数指针给插件/控件 DLL 使用（GetColorText、IsMultiLanguage、OpenHelp、GetMainWinHandle、GetProRunFileEx 等，详见 Plugins.htm）。

### 1.15 调试与编译（tiaosi.htm、suxits.htm、ymtians.htm、bianyifansi.htm）

- VFB 无 VB6 式"边修改边调试"；最常用方式为输出内容调试（注重结果）：
  - `Print [expressionlist]`：输出到控制台窗口（需在工程属性选上控制台窗口）；
  - `PrintA(nText As String)`：输出到 VFB 底部的调试日志显示区（推荐）；
  - `PrintB(nIndex_As_Long, nText_As_String)`、`PrintJ(nPtr, nSize, nType)`。
- 源码方式调试：菜单【工程】【调试模式EXE且调试】，EXE 附带调试信息并启动源码调试器；此时显示的源码是 VFB 输出文件夹里的编译源码，不是工程源码；带调试模式编译的 EXE 大很多。
- 编译方式（工具栏最后选择，分 32/64 位）：
  1. 正常工程【窗口】；
  2. 【Windows DLL】工程；
  3. 【静态库】工程；
  4. 带控制台 EXE；
  5. 调试模式 EXE；
  6. 插入行号 EXE（崩溃时用汇编调试方便定位源码）；
  7. 纯净模式 EXE（抛弃 VFB 一切代码，只编译【FF_AppStart】模块，VFB 不处理代码）；
  8. 纯净+调试模式 EXE；
  9. 纯净模式 DLL；
  10. 纯净模式 LIB。

### 1.16 函数的参数选择（hansucanxuan.htm）

- 自定义函数可在注解里定义参数可选值提示：在函数注解里用 `{1.数据1 说明 2.数据2 说明 ...}` 格式，`{}` 包裹全部，英文小数点分割，第一个数字表示第几个参数；输入函数后打"，"即出选择提示。

---

## 第二节：事件模型与代码结构

### 2.1 控件三大类（xxForm.htm）

- **真实控件**：具有单独窗口句柄的，WIN 系统内置控件或 VFB 提供控件（如 Button、TextBox、ListBox 等）。
- **虚拟控件**：没有单独窗口，直接画在窗口上；主要特征是事件只有几个鼠标事件（如 Label、Line、Shape 等）。虚拟控件自动感知 DPI，位置大小直接用 100%DPI 数值。
- **功能控件**：不在窗口上显示，包装特定功能、后台工作（如 Timer、SQLite、WinInet 等）。

### 2.2 事件机制总述（VFB5kongjie.htm、xxForm.htm）

- 属性可在 VFB 属性窗口里直接修改；事件是"主动或被动发生了某件事情，需要我们写代码解决"。
- 双击控件或窗口就来到事件函数里，在导航区选择各种事件。
- Form 窗口基于 WinFBX 核心扩展库的 **CWindow** 类创建，因此 `Form1.CWindowPtr->xxx` 可直接用 CWindow 类所有操作；所有控件也由 CWindow 创建。
- **以 `WM_***` 开头的事件都是 WIN 系统消息名**，凡是 WIN 操作系统、任何语言通用；事件后面有注释说明。
- 其它名称的事件是 VisualFreeBasic 加的特殊事件（如 Shown、FormPaint）。

### 2.3 事件函数命名规则（从多处页面实例归纳）

- 窗口自身事件：`窗口名_事件名`，例如 `Sub Form2_Shown(...)`、`Sub Form2_WM_Create(...)`。
- 控件事件：`窗口名_控件名_事件名`，例如 `Function Form1_ListView1_OwnerDraw(...)`、`Function FORM1_PICTURE1_WM_PAINT(...)`。
- `WM_` 消息事件直接用 Windows 消息名作为事件名（WM_Create、WM_PAINT、WM_Command 等）。
- Custom 事件接收**全部消息**，参数为 `(hWndForm, wMsg, wParam, lParam)`。

### 2.4 关键事件详解

- **Shown 事件**（Form_Shown.htm）：

```freebasic
Shown(hWndForm As hWnd, UserData As Integer)  '窗口完全显示后
```
  UserData 来自显示窗口最后一个参数（`Form1.Show 0,0,UserData`）。时间顺序：`WM_Create`（窗口刚创建、未显示）早于 Shown；更早的是"自定义消息事件里的 WM_Create 消息"（此时还未创建控件和初始赋值）。

- **FormPaint 事件**（Form_FormPaint.htm）：

```freebasic
FormPaintStart(hWndForm As hWnd, gg As yGDI, nBackColor As Long) As LResult
'重绘开始：刚画好背景色、还没画虚拟控件，用 gg 来画。返回非0将直接结束画画
FormPaintEnd(hWndForm As hWnd, gg As yGDI, nBackColor As Long)
'重绘最后：已经画好虚拟控件，用 gg 来画
```
  想在窗口中画点什么就用这 2 个事件；所有虚拟控件也在这个流程中按底层到顶层顺序绘制；虚拟控件有绘画接口（如 `Label1.Drawing`），库文件里可修改控件类的绘画代码实现定制。

- **Custom 事件**（Form_Custom.htm）：

```freebasic
Custom(hWndForm As hWnd, wMsg As UInteger, wParam As wParam, lParam As lParam) As LResult
'自定义消息（全部消息），在其它事件后处理，返回非0，终止系统处理此消息
```
  它是 VFB 内置事件的一切源头：内置事件先发生，再到自定义事件。可以返回 True"吃掉消息"。需要特殊事件就在这里处理。

- **OwnerDraw 自绘事件**（OwnerDraw_Button.htm，Button/ComboBox/ListBox 通用模式）：
  控件的自绘属性需设为允许，然后在事件里写代码：

```freebasic
_OwnerDraw(hWndForm As hWnd, hWndControl As hWnd, lpdis As DRAWITEMSTRUCT) As LResult
'lpdis.hDC 画画DC；lpdis.rcItem 画画范围；lpdis.itemAction 绘图操作；
'lpdis.itemState 视觉状态
Dim gg As yGDI = yGDI(lpdis->hDC, 0, lpdis.rcItem.Left, lpdis.rcItem.top, _
    lpdis.rcItem.Right - lpdis.rcItem.Left, lpdis.rcItem.bottom - lpdis.rcItem.top)
'画时按坐标左上角为 0,0 算
Dim As Long ww = AfxUnscaleX(rc.Right - rc.Left), hh = AfxUnscaleX(rc.bottom - rc.top)
'用 AfxUnscaleX 获取 DPI 100% 时宽高，画图按 DPI 100% 画即可
'判断绘制类型：if lpdis.itemAction And ODA_DRAWENTIRE Then   '需要绘制整个控件
```

- **WM_MeasureItem 事件**（WM_MeasureItem.htm）：

```freebasic
WM_MeasureItem(hWndForm As hWnd, lPmis As MEASUREITEMSTRUCT Ptr) As LResult
```
  创建组合框/列表框/列表视图/菜单后，系统询问每项大小（像素）；控件设置【可变行高度】时每项询问 1 次，否则只问 1 次。修改 `lPmis->itemWidth`、`lPmis->itemHeight` 并返回 TRUE 才生效。

- **TreeView TVN_SelChangeD 事件**（TVN_SelChangeD.htm）：

```freebasic
**_TVN_SelChangeD(hWndForm As hWnd, hWndControl As hWnd, pNMTV As NM_TREEVIEW)
'pNMTV.action: =0 代码操作选择  =1 鼠标点击后选择  =2 按键盘后选择
'pNMTV.itemNew.hItem 当前选中项目句柄；pNMTV.itemOld 上次选择；pNMTV.ptDrag 鼠标客户坐标
```

### 2.5 完整自绘示例（ListViewOwnerDraw.htm 原文核心）

```freebasic
Function Form1_ListView1_OwnerDraw(hWndForm As hWnd, hWndControl As hWnd, lpdis As DRAWITEMSTRUCT) As LResult
'自绘控件（需要设计时选择自绘属性）
    Select Case lpdis.itemAction
    Case ODA_DRAWENTIRE, ODA_SELECT   '要绘画消息
        Dim ki As Long = lpdis.itemID
        Dim rc As Rect = lpdis.rcItem
        If ki = -1 Then Return 0      '如果列表为空 =-1
        Dim gg As yGDI = yGDI(lpdis.hDC, 0, rc.Left, rc.top, rc.Right - rc.Left + 1, rc.bottom - rc.top + 1)
        Dim As Long w = AfxUnscaleX(rc.Right - rc.Left + 1), h = AfxUnscaleX(rc.bottom - rc.top + 1)
        gg.Pen 0, 0
        gg.Brush GetSysColor(COLOR_WINDOW)
        gg.DrawFrame 0, 0, w, h
        If (lpdis->itemState And ODS_SELECTED) = 0 Then
            gg.SetColor GetSysColor(COLOR_WINDOWTEXT)      '未选中
        Else
            gg.Pen 1, GetSysColor(COLOR_HIGHLIGHT)         '选中状态
            gg.Brush GetSysColor(COLOR_HIGHLIGHT)
            gg.DrawFrame 0, 0, w, h - 1
            gg.SetColor GetSysColor(COLOR_HIGHLIGHTTEXT)
        End If
        Dim duiqi As ULong, Lvi As Long, x As Long, sText As CWSTR
        For Lvi = 0 To ListView1.ColumnCount - 1
            sText = ListView1.GetItemText(ki, Lvi)
            Select Case ListView1.ColumnAlignment(Lvi)
            Case LVCFMT_CENTER : duiqi = DT_CENTER
            Case LVCFMT_LEFT   : duiqi = DT_LEFT
            Case LVCFMT_RIGHT  : duiqi = DT_RIGHT
            End Select
            Dim cw As Long = ListView1.ColumnWidth(Lvi)
            gg.DrawTextS x + 2, 0, cw - 4, h, sText, duiqi Or DT_SINGLELINE Or DT_VCENTER Or DT_NOPREFIX
            x += cw
        Next
        Function = True   '告诉系统，表示自己画了，不需要系统处理
    End Select
End Function
```

### 2.6 yGDI 绘图类与自绘防闪（gdi.htm）

- FreeBasic 自带画图语句不支持特定窗口画图，须用 Windows GDI/GDI+；VFB 引入 yGDI 类简化操作，库文件里可查看全部源码并修改。
- GDI 四元素：笔（线条）、刷（填充）、字、图；颜色为 32 位数值：GDI 用 3 字节 `BGR(r,g,b)`（16进制 0BGR），GDI+ 用 4 字节含透明度 `RGBA(r,g,b,a)`（16进制 ARGB，A=0 全透明、255 不透明）。
- 3 种使用方法：

```freebasic
'1，自绘事件里
Function FORM1_PICTURE1_WM_PAINT(...)
    Dim gg As yGDI = yGDI(窗口或控件句柄, 底色, True)
    Function = True   '最后一行，必须的
'2，直接画画：Dim gg As yGDI = 窗口或控件句柄
'3，接管DC： Dim gg As yGDI = 某DC
```

- 特点：自带绘图缓冲（画完自动输出，不闪屏）；同时初始化 GDI 和 GDI+ 可混合使用；自动感知系统 DPI（按 100%DPI 数值写代码）；其它 API 直接用 `gg.m_Dc`（内存DC）。
- **自绘防闪技巧**：在 `_CUSTOM` 事件里加：

```freebasic
Select Case wMsg
Case WM_ERASEBKGND
    Return True   '防止擦除背景，不加这个会闪的
End Select
```

---

## 第三节：控件速查表

> 缺失页面的控件（原 CHM 链接损坏）标注"（页面缺失，以下据 Class_*.htm/相关页面）"。Class_* 页面原文为："暂时无附加说明，打控件名后打小数点就可以看成员和成员说明了。"——即成员说明内置于 IDE 代码提示中。

| 控件名 | 用途 | 关键属性 | 关键方法 | 关键事件 |
|---|---|---|---|---|
| Form 窗口（xxForm.htm） | 主窗口/子窗口，基于 CWindow 创建 | Name、ClassStyle、ClassName、WinStyle、Style、Icon、Layout | `Show [父窗口,模态,用户数据]`、`Close`、`CWindowPtr->xxx`（CWindow 类操作）、`hWnd` | Shown、WM_Create、WM_消息系列、FormPaintStart/End、Custom、WM_ERASEBKGND 处理 |
| Button（xxButton.htm） | 按钮供用户单击输入 | 自绘属性（允许自绘） | 控件名.成员（代码提示可见） | Click、OwnerDraw(`_OwnerDraw`) |
| Label 标签（xxLabel.htm） | 显示文本，虚拟控件（直接画在窗口上） | 位置大小按 100%DPI 数值（自动感知DPI） | Drawing（绘画接口，可改控件类绘画代码） | 少量鼠标事件（虚拟控件特征） |
| Shape 形状（xxShape.htm） | 显示形状图形，虚拟控件 | 同上 | — | 少量鼠标事件 |
| Line 线条（Line_.htm） | 画线条，虚拟控件 | 同上 | — | 少量鼠标事件 |
| Image 图像（Image_.htm） | 显示图像，虚拟控件；先在图像管理新增图像再引用 | 图像来源（图像管理库） | — | 少量鼠标事件 |
| Frame 框架（Frame_.htm） | 画框分组控件、美化界面，虚拟控件 | — | — | — |
| Picture 画板（Picture_.htm） | "万能控件，可以创造出任意控件，是所有控件的底板" | — | 配合 yGDI 绘画 | WM_PAINT（自绘事件里 `Function = True` 结尾） |
| TextBox 文本（页面缺失，Class_TextBox.htm） | 文本输入 | — | 控件名打小数点看成员（IDE 代码提示） | — |
| CheckBox 多选（页面缺失） | 多选框 | — | 同上 | — |
| Option 单选（页面缺失，Class_OptionButton.htm） | 单选框 | — | 同上 | — |
| ComboBox 下拉列表框（ComboBox_.htm） | 下拉列表（页面正文空，仅存 OwnerDraw/WM_MeasureItem 子页） | 自绘、可变行高度 | OwnerDraw、WM_MeasureItem 事件 | 自绘事件 |
| ListBox 列表框（ListBox_.htm） | 显示列表，"用途非常广泛"，可自绘制造丰富控件 | 自绘、可变行高度 | — | WM_MeasureItem、OwnerDraw |
| ImageList 图像列表（ImageList_.htm） | 供 ListView/TreeView/TabControl 使用的图像集合 | 图像属性（VFB 里直接加图像） | `GethImageList`、`GetIcon(索引)`、`Draw(Dc,索引,X,Y)`；绑定示例：`ListView1.ImageList(LVSIL_SMALL)=ImageList1.GethImageList`、`TreeView1.ImageNormal=ImageList1.GethImageList`；`ImageList1.AddItem 文字,附加,图像索引` | — |
| ListView 列表视图（ListView_xx.htm） | 列表视图 | 自绘、虚拟表（数据存数组自己画，加速） | AddItem、GetItemText、ColumnCount、ColumnAlignment、ColumnWidth | OwnerDraw 自绘（见第二节示例） |
| TreeView 目录树视图（TreeView.htm） | "二叉树列表控件" | — | GetRoot、GetChild、GetNextSiblin；遍历/保存恢复项目见 Traverseallitems.htm、Saverestoreallitems.htm | TVN_SelChangeD |
| Timer 定时器（页面缺失，Class_Timer.htm） | 功能控件，后台定时 | — | 同上（代码提示） | — |
| RichEdit 富文本（页面缺失，Class_RichEdit.htm） | 富文本编辑 | — | 同上；PopMenu 弹出菜单见 RichEdit_youjiecaid.htm | — |
| TabControl 多标签（页面缺失，Class_TabControl.htm） | 多标签页 | — | 同上 | — |
| UpDown/Slider/ProgressBar/DateTimePicker/MonthCalendar/IpControl（页面缺失，各 Class_*.htm） | 上下调节/滑块/进度条/日期时间/月日历/IP输入 | — | 同上 | — |
| HScroll / VScroll（页面缺失，Class_HScroll/Class_VScroll.htm） | 左右/上下滚动条 | — | 同上 | — |
| Menu 菜单（Menu.htm） | 窗口菜单（顶层）与弹出菜单两种，操作方法和事件相同 | 菜单项目名（常量，对应菜单命令ID） | `Check(菜单项目名)=True`、`Enabled(菜单项目名)=True`、`Text(菜单项目名)="文本"`、`GetItemhMenu`；弹出菜单 `PopupMenu1.PopupMenu`（仅弹出菜单控件可用代码弹出）；`AddMenu` | 菜单点击（WM_Command）、自绘（menuzihui.htm） |
| StatusBar 状态栏（页面缺失，Class_StatusBar.htm） | 状态栏 | — | 同上 | — |
| ToolBar 工具栏（页面缺失） | 工具栏 | — | — | — |
| WebBrowser IE浏览器（WebBrowser_IE.htm） | 嵌入 IE 内核浏览器，"配合服务器，做全平台通用的软件"；无需带运行库（系统自带） | — | `Navigate "网址"`、`WriteHtml(cws)`（直接赋值源码）、`WaitForPageLoad(超时秒)`、GoBack/GoHome/GoForward、GetBodyInnerHtml/GetElementValueById 等 Afx 系列 | WebBrowser 事件（DocumentComplete、BeforeNavigate2、NavigateComplete2、NewWindow2 等，见 WebBrowserEvents.htm）；帮助里事件参数是指针，实际已转换为普通变量 |
| Miniblink 谷歌浏览器（Miniblink.htm） | 谷歌内核浏览器控件，"基本功能已经控件化，特殊操作需要看API操作"（页面主体为 wke/js API 类型定义） | wkeWindowType（POPUP/TRANSPARENT/CONTROL）、wkeProxyType 代理 | wke API（jsValue、jsData、wkePostBodyElements 等） | — |
| WinInet 网络（WinInet_.htm） | 网络通信：打开网页、获取 HTML 源码、下载文件；目前只支持 Get 和 Post | — | `HttpGet(URL,...)`（同步，返回原始数据，适合小文件，界面线程调用会假死）、`HttpPost`、`HttpGetThread`、`HttpPostThread`（线程方式） | Headers、DownloadBegin/Complete、FileDownload、InternetStatus（dwContext 非 0 才有事件） |
| SQLite3 数据库（SQLite_s.htm） | "世界上部署最广的 SQL 数据库引擎"，比 ADO 快；**内部全部 UTF8 编码，查询字符串需转换**（CWSTRtoUTF8/StrToUtf8 与 UTF8toCWSTR/Utf8toStr）；命令与字段名不区分大小写，字符串值区分 | Mode（Sqlite_Mode.htm） | `Open(文件名[,密码])`（AES256 加密；密码错读取为空）、`Find(表,条件,rs()[,排序,页,每页行,字段])` 返回二维数组（rs(0,x) 为字段名）、`FindOne`（一行，一维数组）、`Insert/AddItem(表,"字段='值'")` 返回新ID、`Update`、`DeleteItem`、`Count`、`Exec`（执行SQL）、`CreateTable/AddField/CreateIndex`、`Transaction`、`SetKey`、`Vacuum`、`INIgetKey/INIsetKey`、`ErrMsg` | FindRs 回调（ExecCallBack_.htm）：每行每字段触发一次，pi 记录号、ci 字段号、nData 数据指针（UTF8 需 `Utf8toStr(*nData)` 转换）、返回 0 继续并复制到 rs()、返回 1 继续但自行处理、返回 2 退出 |
| WinHook 钩子（WinHook_.htm） | Windows 系统钩子控件：拖控件、选择事件即启用；关闭包含钩子控件的窗口后钩子自动卸载 | — | `WinHook1.sHook(钩子类型)`（WH_KEYBOARD/WH_MOUSE/WH_CBT/WH_SHELL 等14种）；重启：`WinHook1.sHook(类型)=SetWindowsHookEx(类型,@事件函数名,null,全局或本软件)`——本软件用 `GetCurrentThreadId`，全系统用 0 | 选择的事件即钩子回调 |
| Custom 自定义（页面缺失 $$unsavedpage24） | 自定义功能控件 | — | — | — |
| TrayIco 托盘图标（页面缺失 $$unsavedpage25） | 托盘图标 | — | — | — |
| yGDI 绘图类（gdi.htm，严格说是类库） | 封装 GDI/GDI+ 绘画 | m_Dc（内存DC，供其它API） | Pen/Brush/DrawLine/DrawFrame/DrawEllipse/DrawString/DrawText/DrawCopyImg/LoadImg 等系列；GDI+ 系列为 Gp* 前缀函数 | — |

### 窗口样式要点（WindowStyles.htm、ExtendedWindowStyles.htm）

- 窗口样式是内核设置的一部分，新手可无需理会；窗口创建完成后除非另有说明不能修改。
- 常用 WS_* 常量（WS_BORDER、WS_CAPTION、WS_CHILD、WS_POPUP、WS_SIZEBOX/THICKFRAME、WS_SYSMENU、WS_MINIMIZEBOX/MAXIMIZEBOX、WS_HSCROLL、WS_TABSTOP、WS_OVERLAPPEDWINDOW 组合等）与扩展样式 EX_* 在两个页面中为标准 Windows 值表，此处不展开。

### Layout 控件布局锚定（Layout.htm）

- 值含义：0 不锚定、1 调整宽度、2 跟随右边、3 跟随水平中、4 调整高度、5 宽度和高度、6 右边和高度、7 跟随底部、8 底部和宽度、9 右边和底部、10 水平中底部、11 垂直中间、12 垂直中右部、13 跟随中心。常量形如 `AFX_ANCHOR_WIDTH=1`、`AFX_ANCHOR_BOTTOM_RIGHT=9`、`AFX_ANCHOR_CENTER=13`。

---

## 第四节：常用扩展函数与 API 要点

### 4.1 扩展库函数（winafx.htm，"窗口与进程"分类摘录）

VFB 的 Afx 扩展函数库按类别组织（该页面为"窗口与进程"类），常用函数（原文注释摘录）：

- 窗口样式/句柄类：`AfxAddWindowExStyle`（添加新扩展样式）、`AfxAddWindowStyle`、`AfxGetWindowStyle`、`AfxGetWindowExStyle`、`AfxGetFormHandle`（由任意控件句柄找顶级/MDI子窗口句柄）、`AfxGetControlHandle`（控件ID取句柄）、`AfxGetWindowClassName`、`AfxGetTopLevelParent`、`AfxGetTopLevelWindow`。
- 尺寸位置类：`AfxGetWindowRect`、`AfxGetWindowClientHeight/Width`、`AfxGetWindowWidth/Height`、`AfxGetWindowLocation`、`AfxGetWorkAreaWidth/Height/Rect`、`AfxCenterWindow`（窗口居中/设定父）、`AfxHiMetricToPixelsX/Y`。
- DPI 类：`AfxIsDPIResolutionAtLeast`、`AfxIsProcessDPIAware`、`AfxLogPixelsX/Y`（每逻辑英寸像素数）。
- 消息/前台类：`AfxMsg`（应用程序模式消息框，显示反馈和错误）、`AfxDoEvents`（进程等待 Windows 消息）、`AfxForceSetForegroundWindow`、`AfxForceVisibleDisplay`。
- 字体类：`AfxModifyFontFaceName`、`AfxModifyFontHeight`、`AfxModifyFontSettings`。
- 进程类：`AfxGetPathFromProcessId`、`AfxGetPathFromWindowHandle`、`AfxGethWndFromPID`。
- 对话框类：`AfxChooseColorDialog`（颜色选择对话框）。

（另见 GuoJiHua.htm 的文件/目录/剪贴板/对话框类：AfxFileExists、AfxKill、AfxMkDir、AfxFileCopy、AfxMoveFile、AfxName、AfxFolderExists、AfxFileDateTime、AfxFileLen、AfxCommand、AfxCurDir、AfxChDir、AfxGetClipboardText、AfxSetClipboardText、FF_OpenFileDialog、FF_SaveFileDialog、OpenFileExe、GetFileStr、SaveFileStr、DirW、GetDIR 等。）

### 4.2 常用 API（canyongAPI.htm，Form 窗口 → 常用API）

页面开头给出最常用 API：

```freebasic
GetParent          '获取父窗口
SetParent          '指定窗口新父窗口
FindWindowEx(t,0,"类名","窗口名")   '查找窗口
GetCurrentProcessId '获取自己进程ID
GetCurrentThreadId  '获取当前线程ID
GetCurrentThread    '获取当前线程句柄
SetProp             '为窗口增加一个数据
GetProp             '读取窗口增加的一个数据
RemoveProp          '用完后，消除窗口数据
UpdateWindow        '更新窗口
InvalidateRect(sHWnd, Null, 1)  '刷新显示
```

随后为 MSDN 窗口 API 清单（AdjustWindowRect、AnimateWindow、BringWindowToTop、CreateWindowEx、DestroyWindow、EnumChildWindows/EnumWindows、GetClientRect、GetForegroundWindow、GetWindowRect、GetWindowText、IsWindow、IsWindowVisible、IsZoomed、MoveWindow、SetForegroundWindow、SetLayeredWindowAttributes、SetWindowPos、SetWindowText、ShowWindow 等）。

### 4.3 窗口 API 宏（winAPIhong.htm）

- `GET_X_LPARAM / GET_Y_LPARAM`：从 LPARAM 检索带符号 x/y 坐标。
- `HIWORD / LOWORD / HIBYTE / LOBYTE`：取高低字/字节。
- `MAKELONG / MAKEWPARAM / MAKELPARAM / MAKELRESULT / MAKEWORD`：拼接消息参数值。

### 4.4 外部库（FreeBASIC 索引页）

- **OpenGL**（ExtLibOpenGL.html）：跨平台 3D 图形库；Windows 上客户端 API 在 opengl32.dll 中；FreeBASIC 内置图形库也有 OpenGL 模式（`Fb.Gfx_Opengl`）；标题 `GL/gl.bi`。
- **MySQL**（ExtLibmysql.html）：数据库引擎，头文件 `mysql/mysql.bi`。

---

## 第五节：其他值得注意的知识点

1. **调试输出**（suxits.htm、tiaosi.htm）：`Print` 输出到控制台（需工程属性勾选控制台窗口）；`PrintA()` 输出到 VFB 底部调试日志显示区（推荐）；`PrintB`/`PrintJ` 处理索引/指针数据。
2. **崩溃定位技巧**（gongchenshuxi.htm、bianyifansi.htm）：勾选"嵌入用户函数和过程的编号"或用"插入行号 EXE"编译，软件崩溃后用 OD、CE 打开汇编查看函数头部编号对照对应表即可定位函数。
3. **WinHook 钩子注意事项**（WinHook_.htm）：未选的事件不启动钩子；关闭包含钩子控件的窗口后钩子自动卸载；中途卸载用 `UnhookWindowsHookEx WinHook1.sHook(钩子类型)`；本软件钩子须传 `GetCurrentThreadId`，全系统钩子传 0。
4. **GDI 自绘防闪烁**（gdi.htm）：在 `_CUSTOM` 事件中对 `WM_ERASEBKGND` 返回 True 阻止擦除背景。
5. **TreeView 遍历**（Traverseallitems.htm）：提供递归法（`GetAllTreeView(TreeView1.GetRoot)`，经 GetChild/GetNextSiblin 递归）和单过程法（用目录层次表 Ltv() 数组回溯）两种完整代码。
6. **SQLite 编码陷阱**（SQLite_s.htm、SQLite3Find.htm、ExecCallBack_.htm）：SQLite3 内部全部 UTF8，查询结果必须 `Utf8toStr`/`UTF8toCWSTR` 转换；数字字段已转为 10 进制文本（`val(*nData)` 取值）；Find 与 FindOne 不要共用同一个 rs() 变量（二维/一维维数不同，出错不报错，很难发现）。
7. **WebBrowser 显示网页的三种方法**（WebBrowser_IE.htm）：直接网址 Navigate；网页源码存临时文件再导航（配合 `WaitForPageLoad`）；`WriteHtml` 直接赋值源码。注意事件参数在帮助中是指针而实际已转换为普通变量。
8. **复用窗口操作必读**（cuanjixianscuanko.htm、basicOperation.htm）：多开窗口后操作任何控件前必须先 `xx.hWndForm = hWndForm`，否则操作的是哪个实例不确定。
9. **CHM 中未找到的内容**：Scintilla 控件、VEH（向量化异常处理）在此 CHM 中没有独立章节/页面（hhc 全文检索无结果）；如需这些主题应参考 WinFBX/FreeBASIC 其他资料。SQLite3 控件的"Custom 自定义"页与 TrayIco 托盘图标页链接的 `$$unsavedpage*.htm` 文件在提取结果中缺失。
10. **仿真 VB6 类**（fanVBkongjhtm.htm 系列，VFB4教程章节）：提供 Class_Form、Class_Picture、Class_Menu、Class_Label、Class_CommandButton、Class_TextBox、Class_ComboBox、Class_ListBox、Class_Timer、Class_TabControl、Class_RichEdit、Class_ListView、Class_TreeView、Class_StatusBar、sqlite3 类等仿 VB6 对象，便于 VB6 用户过渡；页面说明"打 ME. 就是表示当前窗口"，成员详情靠 IDE 代码提示。
