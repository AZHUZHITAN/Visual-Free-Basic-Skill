# Visual FreeBasic（VFB）技能文档

> **离线参考手册** · 生成日期：2026-11-28
> 本文档由对以下原始资料的系统分析提炼而成，**脱离原始文件后仍可独立阅读与参考**：
>
> | 原始资料 | 内容 | 提炼位置 |
> |---|---|---|
> | `VisualFreeBasic.chm`（VFB 帮助，7000+ 条目） | IDE 使用、控件参考、事件机制、扩展函数 | 第一篇 |
> | `FB-manual-1.10.1-html`（FreeBasic 1.10.1 官方手册，1057 页） | 语言语法、标准库、编译器选项 | 第二篇 |
> | `Control/`（75 个控件包）+ `template/`（模板） | 控件包体系、配置格式、自制控件方法 | 第三篇 |
> | `Projects/`（33 个综合例题 + 纯代码例题）与 `window9.chm`（613 个函数） | 典型示例、常用技巧、Window9 库 | 第四篇 |
>
> 文中所有代码示例与配置片段均忠实摘录或转写自原始资料，关键出处以括号标注。

---

## 总目录

- **第一篇 VFB IDE 与控件知识** —— IDE 工作流程、事件模型、控件速查表、扩展函数要点
- **第二篇 FreeBasic 语言语法要点** —— 数据类型、流程控制、过程、UDT/类、指针、数组、字符串、文件、预处理、错误处理、编译器选项、标准库函数速查
- **第三篇 控件包体系与模板机制** —— 控件包全景、配置文件格式、控件类源码组织、.frm 窗体文件格式、自制控件指南
- **第四篇 典型示例与 Window9 库** —— 综合例题深度解析、纯代码例题概览、Window9 库函数速查、VFB 常用技巧清单

## 推荐学习路线

1. **零基础入门**：第一篇 1.1–1.2（VFB 是什么、基本流程四步：新建工程 → 拖放控件 → 编写事件代码 → 编译生产软件）→ 第二篇 1–4 章（数据类型、变量、运算符、流程控制）→ 第四篇 2.1"基础方法例题"。
2. **开发第一个 GUI 程序**：第一篇 1.3 窗体设计与 2.x 事件模型 → 第一篇 3.x 控件速查表（先掌握 Form/Button/TextBox/ComboBox/ListBox）→ 第四篇 2.6"ListView 自绘例题"。
3. **进阶**：第二篇 6 章（UDT/类/继承）与 7 章（指针/内存）→ 第三篇（理解控件包机制，学习自制控件）→ 第四篇 2.2–2.5（SQLite、miniblink 混合界面、DLL 开发）。
4. **专项查阅**：随时使用各篇的"速查表"（控件速查、标准库函数速查、Window9 函数速查）。

## 使用前必读的五条红线（新手最易踩坑）

1. **字符编码体系**：VFB 中 String/zString（A 字符）与 wString/CWStr（W 字符）是两套体系；CWStr 是"万能字符变量"，但 FB 内部语句会把它当 String 处理，需加 `**` 前缀；SQLite3 控件内部全 UTF8，查询结果必须 `Utf8toStr()` 转换（第一篇 1.6、第四篇 2.2）。
2. **Integer 宽度随平台变化**：32 位平台 32 位、64 位平台 64 位；涉及二进制文件布局或跨平台时必须用固定宽度的 Long/LongInt（第二篇 1 章）。
3. **复用窗口必须重新绑定句柄**：复用窗口后必须先 `xx.hWndForm = hWndForm` 再操作控件；代码调整控件位置必须套 `AfxScaleX/AfxScaleY` 适配 DPI（第一篇 1.1）。
4. **控件包编码规则**：配置文件（Settings.ini/Attribute.ini/Event.ini）用 Unicode，控件类源码（Cls*.inc）必须是 ANSI——编码错了控件直接失效（第三篇 2 章）。
5. **DLL 导出名禁用中文**：DLL 文件名和导出名一律用英文，函数加 `Export` 才导出（第四篇 2.4）。

---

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

---

# FreeBasic 语言语法要点（提炼自 FB-manual-1.10.1）

> 依据 FreeBASIC 1.10.1 官方语法手册（HTML 版）提炼。除特别说明外，语法以默认方言 `-lang fb` 为准；
> 涉及 `-lang qb` / `-lang fblite` 的差异以"注"标出。代码示例为仿手册风格自写，均按 `-lang fb` 语法编写。

---

## 1. 数据类型

### 1.1 整数类型

| 类型 | 宽度 | 范围 | 字面量后缀 |
|---|---|---|---|
| Byte / UByte | 8 位 | -128~127 / 0~255 | — |
| Short / UShort | 16 位 | -32768~32767 / 0~65535 | — |
| Long / ULong | 32 位 | -2147483648~2147483647 / 0~4294967295 | `&` `l` / `ul` |
| **Integer / UInteger** | **32 或 64 位**（随平台，等于 SizeOf(Any Ptr)） | 32 位同 Long；64 位同 LongInt | `%` / `u` |
| LongInt / ULongInt | 64 位 | -9223372036854775808~9223372036854775807 / 0~18446744073709551615 | `ll` / `ull` |

- **Integer 在 32 位平台为 32 位，在 64 位平台为 64 位**；`-lang qb` 方言下 Integer 恒为 16 位。
- 可显式指定位宽：`Integer<8|16|32|64>`，分别映射为 Byte/Short/Long/LongInt（UInteger 同理）。
- 整数字面量默认类型为 Integer；十六进制 `&H`、八进制 `&O`、二进制 `&B`。

### 1.2 浮点类型
- `Single`：32 位，约 6~7 位有效数字，范围约 ±1.401298E-45 ~ ±3.402823E+38。
- `Double`：64 位，约 15 位有效数字，范围约 ±4.940656458412465E-324 ~ ±1.797693134862316E+308。
- 带小数点的字面量默认为 Double；后缀 `!`/`f` 为 Single，`#`/`d` 为 Double。

### 1.3 Boolean
- 存放 True/False；内部是"1 bit 整数（存于一个 Byte）"，默认值 False。
- 整数隐式转 Boolean：0 为 False，非 0 均为 True（非 ±1 时有警告）；Boolean 转整数：False→0，True→**-1**。
- `Not` 是按位取反：`Not 0 = -1`（与 C 的 `!` 不同）。

### 1.4 字符串类型
- `String`：变长字符串（0~2GB），带隐藏描述符（指针+长度+分配量）；`VarPtr` 返回描述符地址，`StrPtr` 返回数据地址。
- `String * N`：定长字符串；**实际占 N+1 字节**（末尾多一个兼容 C 的 NULL），未用部分填 0；写文件/UDT 布局时注意与 QB 不兼容。
- `ZString`：C 风格以 NUL 结尾的字符串，无描述符；`Len` 返回内容长度，`SizeOf` 返回分配大小（定长时）。
- `WString`：宽字符 NUL 结尾字符串；Windows 下 UCS-2（每字符 2 字节），Linux 下 UCS-4（4 字节），DOS 不支持 Unicode。
- 源文件可为带 BOM 的 UTF-8/UTF-16/UTF-32，推荐无 BOM 的 ASCII/UTF-8。

### 1.5 指针与修饰符
- `T Ptr`（或 `T Pointer`）声明指针；`Const` 限定只读；`Unsigned` 指定无符号别名。
- `Object`：内建基类，提供 RTTI（vtable 指针），支持 `Is` 运算符与 Virtual/Abstract 方法。
- `SizeOf(x)` 返回类型/变量字节数（对定长串返回分配大小，对变长串返回描述符大小；对数组返回单元素大小）；`Len(x)` 返回字符串内容长度或数值类型宽度。

```basic
Dim i As Integer          '' 32 或 64 位
Dim d As Double
Dim b As Boolean = True
Dim s As String = "hi"
Dim z As ZString * 16     '' 定长 NUL 结尾
Dim p As Integer Ptr = @i
Print SizeOf(i), Len(s), *p
```

---

## 2. 变量、常量、作用域

### 2.1 Dim 声明
```basic
Dim [Shared] name As DataType [= expr | = Any]
Dim As DataType name1, name2          '' 同类型批量声明
Dim arr(0 To 9) As Integer            '' 定长数组（常量界）
Dim arr(1 To 2, 1 To 5) As Integer => {{1,2,3,4,5},{1,2,3,4,5}}  '' 带初始化
Dim dyn() As Integer                  '' 变长（动态）数组
Dim u As MyType = (1, 2)              '' UDT 初始化（括号列表）
```
- 变量声明后才能使用（`-lang fb`）；`qb/fblite` 方言允许隐式声明，默认类型可由 `DefInt`/`DefSng` 等按首字母指定。
- 初始化器 `= Any` 表示不初始化（内容为随机值），可省去默认清零开销。
- 所有变量（含数组、UDT）默认自动初始化为 0/False/空串。
- 模块级/定长/全局变量的初始化值必须是常量表达式。
- `qb/fblite` 方言支持类型后缀 `$ % # ! &`；`-lang fb` 禁止后缀。

### 2.2 Var / Const / Enum
- `Var name = expr`：类型由初始化表达式推断（仅 `-lang fb`）；`Var ByRef r = v` 声明引用。
- `Const name [As DataType] = value`：常量，类型可推断；常量字符串实为 `ZString`；不可指定 `String * n`。
- `Enum ... End Enum`：枚举，首个成员默认 0，后续 +1；用 `typename.member` 访问；`Explicit` 强制限定名访问；枚举实例大小为 Integer。

```basic
Var n = 123            '' Integer
Var s = "abc"          '' String
Var p = @n             '' Integer Ptr
Const PI As Double = 3.14159265358979
Enum Color : Red = 1 : Green : Blue : End Enum
Dim c As Color = Color.Green
```

### 2.3 作用域
- 四类作用域：**Local**（默认，块/过程内）、**Shared**（`Dim Shared`，模块级变量对过程可见）、**Common**（跨模块共享，需各模块同名声明）、**Common Shared**。
- `Static x As Integer`：静态变量，程序启动即分配、只初始化一次（仅限常量初值），在多次/递归调用间保留值；用于过程定义级则全部局部变量静态。
- `Scope ... End Scope`：显式作用域块（`-lang fb`），块内可重新 Dim 遮蔽外层同名变量。
- 在块内访问被遮蔽的全局符号：加一或两个点前缀 `.Sym` / `..Sym`（With 块内只能用 `..Sym`）。
- `Dim ByRef r As T = v`：命名引用（别名），创建时必须绑定变量；`@r = @v2` 可重绑；不支持引用数组和 UDT 非静态引用字段。

```basic
Dim Shared g As Integer = 10      '' 过程内可见
Sub f()
    Static cnt As Integer = 0     '' 跨调用保留
    cnt += 1 : Print g, cnt
End Sub
```

---

## 3. 运算符

### 3.1 算术
| 运算 | 符号 | 说明 |
|---|---|---|
| 加/减/乘 | `+` `-` `*` | 数值相加；字符串 `+` 亦可拼接（建议用 `&`） |
| 除 | `/` | 浮点除；除 0 得 Inf（不崩溃） |
| 整除 | `\` | **先把操作数四舍五入为整数**再整除；除 0 运行时错误 |
| 取模 | `Mod` | 余数；浮点操作数先四舍五入为整数 |
| 乘方 | `^` | 仅 Double 运算（其他类型先转 Double），结果有微小误差 |
| 取负 | `-` | 一元 |

### 3.2 位运算与逻辑
- 按位：`And` `Or` `Xor` `Eqv`(同或) `Imp`(蕴含) `Not`(取反) `Shl` `Shr`；操作数先转 Integer，无短路。
- 短路逻辑：`AndAlso`（左为假则不评估右）、`OrElse`（左为真则不评估右）；结果为 0/-1（双方均为 Boolean 时返回 Boolean）；**不能重载**。
- 比较：`= <> < <= >= >`；`Is` 用于 RTTI 类型检查（对象是否兼容某类型）。
- 字符串拼接：`&`（推荐，自动转换数值）、`&=`；字符串按字典序比较。
- 复合赋值：`+= -= *= /= \= ^= Mod= &=` `Shl= Shr= And= Or= Xor= Eqv= Imp=`。

### 3.3 优先级（高→低，摘自手册 OpPrecedence）
```
Cast/ProcPtr/StrPtr/VarPtr > []索引 > ()调用 > . 成员 > -> 指针成员
> @ / * / New / Delete（右结合） > ^ > -(负) > * / \ Mod > Shl Shr > + -
> & 拼接 > Is > = <> < <= >= > > Not > And > Or > Eqv > Imp > Xor
> AndAlso > OrElse > 赋值类（最后）
```
易错示例（手册原文）：`-2 ^ 2 = -4`（先乘方后取负）；`n And 1 <> 0` 等价 `n And (1<>0)`。

```basic
If y <> 0 AndAlso x \ y = 1 Then Print "ok"   '' 短路保护除零
Print 47 Mod 7        '' 5
Print 7 \ 2.6         '' 2（2.6→3，7\3）
Print Not 0           '' -1
```

---

## 4. 流程控制

### 4.1 If / Select Case
```basic
If cond Then stmt [Else stmt]           '' 单行
If cond Then
    ...
ElseIf cond2 Then
    ...
Else
    ...
End If                                  '' EndIf 亦可

Select Case expr
Case 1, 3, 5 To 9        '' 值列表 / 范围
    ...
Case Is > 100            '' Is 关系
    ...
Case Else
    ...
End Select
```
- `Select Case As Const int_expr`：仅整数常量/枚举，生成跳转表更快（范围跨度 ≤ 8191）；不支持 `Is`。
- Select Case 无 fall-through（等价每个 case 自带 break）；`Exit Select` 可提前跳出；Select 与首个 Case 之间不能有语句。

### 4.2 循环
```basic
While cond : ... : Wend                 '' While...Wend

Do While|Until cond : ... : Loop        '' 先判断
Do : ... : Loop While|Until cond        '' 后判断（至少执行一次）
Do : ... : Loop                         '' 无限循环，需 Exit Do

For i As Integer = 1 To 10 Step 2 : ... : Next
For i = 10 To 1 Step -1 : ... : Next i
```
- `For` 的 endvalue 与 stepvalue 在进入循环时**一次性求值并保存**，循环内修改原变量无效。
- 循环变量只能是标量（不能是数组元素/UDT 成员/ByRef 参数）；`For i As T = ...` 使 i 作用域限于循环。
- **对无符号类型计数到其最大值会死循环**（如 UByte 到 255 时 255+1 溢出回绕，永远无法超过终止值）。
- `Exit For|Do|While|Select` / `Continue For|Do|While`；嵌套时可用 `Exit For, For` / `Continue For, For` 跳出/继续外层同类型块。

### 4.3 Goto / Gosub / End
- `Goto label`：标签 `name:`；跨作用域跳转销毁局部变量（调用析构）；跳过变量定义会被编译器报错/警告。
- `Gosub label` + `Return`：仅 `-lang qb`/`fblite`（后者需 Option Gosub）；在 `-lang fb` 中 `Return` 一律是"过程返回"。
- `End [code]` 结束程序并返回码（不展开栈，仅全局对象析构）；`Stop` 暂停（当前实现等同 System）。
- `With obj ... End With`：块内用 `.field` 直接访问成员；可作用于对象、解引用指针、临时实例；可嵌套（内层优先）。

---

## 5. 过程

### 5.1 Sub / Function
```basic
[Public|Private] Sub name [cdecl|stdcall|pascal] [Overload] [Alias "ext"] _
        ( [ByRef|ByVal] p As T [= default] [, ...] ) [Static] [Export]
    ...                    '' 无返回值
End Sub

[Public|Private] Function name (...) [ByRef] As T [Static] [Export]
    Return value           '' 立即返回
    Function = value       '' 赋值式返回（不退出）
    name = value           '' 同上（QB 风格）
End Function
```
- 参数默认传递方式（`-lang fb`）：数值/指针等内建类型 **ByVal**；String、UDT、ZString/WString **ByRef**；**数组恒为 ByRef**且禁止写 ByRef/ByVal。
- `-lang qb/fblite`：默认 ByRef。
- 数组参数写法 `Sub f(a() As Integer)`，调用时也要带括号 `f(arr())`。
- 可选参数：给参数赋默认值即成为可选（`= default`）；默认值必须是常量表达式。
- 前向声明用 `Declare Sub|Function name(...)`（参数名可省略），通常放 .bi 头文件；Type 内成员必须先 Declare 再在类型外定义 `Sub T.name(...)`。
- 过程指针类型：`Sub(params)`、`Function(params) As T`；取址用 `@proc` 或 `ProcPtr(proc)`；调用必须带括号（无参也写 `()`）。

### 5.2 返回值
- `Return expr` 与 `Function = expr` / `name = expr` 三种方式；混合使用在返回带构造函数对象时受限。
- 返回值必须始终被定义，否则行为未定义。
- `Function f() ByRef As T`：按引用返回（不拷贝）；不得返回局部变量；赋值号左侧单参函数需加括号 `(f(x)) = v` 或改用 `=>`。

### 5.3 重载与变参
- `Declare Function f Overload(...)`：启用重载；后续同名声明可省 Overload；仅返回类型不同不能重载；变参过程不可重载；成员过程天然可重载。调用按参数类型匹配评分，歧义则报错。
- 变参：`Function f cdecl (ByVal n As Integer, ...) As T`——最后参数为 `...`，至少一个固定参数，**必须 cdecl**；只能传数值和指针（Byte/Short 提升为 Integer，Single 提升为 Double，字符串传为 ZString Ptr）。函数体内用 `Cva_List`/`Cva_Start`/`Cva_Arg`/`Cva_End`（推荐）或旧 `va_first/va_arg/va_next` 取参。

```basic
Function Sum Overload (a As Integer, b As Integer) As Integer
    Return a + b
End Function
Function Sum Overload (a As Double, b As Double) As Double
    Return a + b
End Function
Print Sum(1, 2), Sum(1.5, 2.5)

Sub show(ByVal n As Integer, Optional ByVal tag As String = "-") 
    Print n, tag
End Sub
show(5)        '' tag 默认 "-"
```

### 5.4 递归与调用约定
- 过程可直接/间接调用自身（递归）；注意栈深度（栈溢出）与按引用传参时在体内使用局部副本。
- 调用约定：`cdecl`（C 风格，调用方清栈，支持变参；Linux/DOS 默认）、`stdcall`（被调方清栈，Windows 默认，名称会被加 `@N` 装饰）、`pascal`。`Extern "C" / "Windows" / "C++" / "Windows-MS"` 块提供默认约定与名字修饰。
- `Public`/`Private` 修饰过程定义决定模块外链接性（默认 Public）；`Static` 修饰过程定义使所有局部变量静态。

---

## 6. 用户自定义类型（UDT）

### 6.1 Type / Union
```basic
Type Point
    x As Integer
    y As Integer = 0        '' 字段可带初始化（-lang fb）
    Declare Sub show()
End Type
Sub Point.show()
    Print x, y              '' 直接访问成员，或 This.x
End Sub

Union U
    i As UInteger           '' 所有成员共享同一内存
    b(0 To 3) As UByte
End Union
```
- `Type` 字段按声明顺序连续布局，遵循平台对齐规则（Windows 默认 8 字节对齐，Linux/DOS 4 字节）；`Type name Field = 1` 可压缩为 1 字节对齐（只能减小对齐），常用于文件/二进制格式。
- **位域**：`field : bits As IntegerType`，仅限整数类型，无地址，相邻位域打包；例 `d0 : 3 As UByte`。
- `Union` 成员共享内存，大小为最大成员；不能含变长字符串/数组、不能含有构造/析构的字段；成员全为 Public。
- Type/Union 可嵌套命名或匿名 Type/Union、Enum、Type 别名（fbc 1.10 起）。
- Type 内可含变长数组/字符串字段（存描述符而非数据），声明时必须用 `Dim a(Any)` 形式。
- 定长串字段 `String * N` 多占 1 字节 NULL，做文件 I/O 时建议改用 `UByte` 数组。

### 6.2 继承与多态
```basic
Type Animal Extends Object          '' Extends Object 启用 RTTI/虚函数
    Declare Virtual Sub speak()     '' 虚方法（须有实现）
    Declare Abstract Function name() As String  '' 抽象：无函数体，必须被覆盖
    Declare Virtual Destructor ()   '' 虚析构（通过基类指针 Delete 时必需）
End Type
Type Dog Extends Animal
    Declare Sub speak() Override    '' Override 供编译器校验
    Declare Function name() As String Override
End Type
```
- `Extends base`：单继承；基类位于派生类布局开头；同名成员遮蔽基类成员，用 `Base.member` 显式访问基类成员，构造器顶部 `Base(args)` 调用基类构造。
- **Virtual 仅能在 Extends Object 的类型中声明**（需要隐藏 vptr 字段）；虚方法属性不被派生类继承（继续可覆盖需再声明 Virtual）。
- 构造器不能是 Virtual/Abstract；Abstract 是"纯虚"（无函数体）；只有实现了全部抽象方法的类型才能创建实例。
- `Operator Is`：`If *p Is Dog Then ...` 运行时类型检查；向下转型用 `Cast(Dog Ptr, p)`。
- 访问控制：`Public:`（默认）`Private:`（仅本类型成员可见）`Protected:`（本类型+派生类可见）。
- `This`：非静态成员函数的隐藏 ByRef 参数，指代当前实例；`@This` 取地址。

### 6.3 构造 / 析构
```basic
Type Buf
    p As Integer Ptr
    Declare Constructor (ByVal n As Integer = 0)
    Declare Constructor (ByRef rhs As Buf)      '' 拷贝构造
    Declare Destructor ()
End Type
Constructor Buf (ByVal n As Integer)
    This.p = New Integer[n]
End Constructor
Constructor Buf (ByRef rhs As Buf)              '' 深拷贝
    This.p = New Integer[UBound(rhs.p)]
End Constructor
Destructor Buf ()
    Delete[] This.p
End Destructor
```
- 构造器可多个（按签名匹配）；对象离开作用域或 `Delete` 时调用析构器；`End` 不调用局部对象析构。
- 隐式拷贝构造/赋值为浅拷贝；管理动态资源时必须自定义拷贝构造与 `Operator Let`。
- 析构器仅一个；先执行对象析构器再依次析构各字段/基类。

### 6.4 运算符重载
```basic
Type Vec2
    x As Single : y As Single
    Declare Operator Cast() As String          '' 类型转换
    Declare Operator += (ByRef r As Vec2)
End Type
Operator Vec2.cast() As String
    Return "(" & Str(x) & "," & Str(y) & ")"
End Operator
Operator Vec2.+= (ByRef r As Vec2)
    This.x += r.x : This.y += r.y
End Operator
Declare Operator + (ByRef l As Vec2, ByRef r As Vec2) As Vec2   '' 全局二元运算符
Operator + (ByRef l As Vec2, ByRef r As Vec2) As Vec2
    Return Type<Vec2>(l.x + r.x, l.y + r.y)
End Operator
```
- 可重载：赋值类（Let、+= 等，必须是成员）、一元（Not、-、*、Abs、Sgn、Int 等）、二元（+、-、*、/、\、Mod、&、比较、And/Or/Xor 等，全局或成员）、`Cast`（只能成员，可多个不同目标类型）、`[]`（索引）、`->`、`New/Delete`（成员，自动静态）、`For/Next/Step`（使对象可用于 For 循环迭代）。
- `Type<T>(args)` 临时构造 UDT 值；`Operator Let` 定义赋值语义。

### 6.5 Property 与静态成员
```basic
Type Circle
    Private:
        r As Double
    Public:
        Declare Property radius() As Double            '' getter
        Declare Property radius(ByVal v As Double)     '' setter
        Declare Property radius(ByVal idx As Integer) As Double  '' 带索引
End Type
Property Circle.radius() As Double
    Return This.r
End Property
Property Circle.radius(ByVal v As Double)
    If v >= 0 Then This.r = v
End Property
```
- Property 读写像字段一样使用 `obj.radius = 5`；普通 get/set Property 不支持 `+=` 组合（ByRef get-Property 可以）；带索引 get-Property 只能用 `property=` 语法返回值。
- `Static member As T`：静态成员变量，全类共享；必须在类型外用 `Dim T.member As T [= init]` 定义一次。
- `Declare Static Sub|Function ...`：静态成员过程，无 This；可当普通函数指针用。
- `Declare Const Sub|Function ...`：const 成员，承诺不修改对象（不能与 Static 同用）。
- `Type aliasname As existingtype`：类型别名（类似 C typedef），用于前向声明/函数指针别名。

---

## 7. 指针与内存

### 7.1 指针基础
```basic
Dim i As Integer = 42
Dim p As Integer Ptr = @i          '' 取地址
Print *p, p[0]                     '' 解引用 / 指针索引（等价 *(p+0)）
Type T : f As Integer : End Type
Dim t As T : Dim pt As T Ptr = @t
Print pt->f                        '' 等价 (*pt).f
Dim ap As Any Ptr                  '' 无类型指针，可指向任何类型，按 1 字节做指针算术
```
- 指针算术按元素大小缩放（`p + 1` 前进 SizeOf(T) 字节）；`Any Ptr` 不可解引用，两指针相减得元素数。
- `VarPtr(x)` 变量地址；`StrPtr(s)` 字符串数据地址；`ProcPtr(proc)` 过程地址；`OffsetOf(T, field)` 字段偏移。
- `Peek([type,] addr)` / `Poke [type,] addr, value`：按类型读写内存，等价 `*CPtr(type Ptr, addr)`；Peek 返回引用可赋值。
- `Cast(T Ptr, p)` / `CPtr(T Ptr, p)`：指针类型转换。

### 7.2 动态内存
```basic
Dim p As Integer Ptr = Allocate(10 * SizeOf(Integer))   '' 不清零
Dim q As Integer Ptr = CAllocate(10, SizeOf(Integer))   '' 清零（元素数, 元素大小）
p = Reallocate(p, 20 * SizeOf(Integer))                 '' 调整大小，须接收返回值
Deallocate p                                            '' 只能配 Allocate/CAllocate
```
- `Allocate(count)`：原始内存（含随机数据），**不得直接用于 String/含 String 的 UDT**（描述符未清零会崩溃）；此时用 CAllocate 或 New。
- `CAllocate(n [, size])`：清零分配；`Reallocate(ptr, count)` 保留原数据（可能搬家，务必保存返回指针）；`Deallocate` 释放（对 NULL 无操作）。

### 7.3 New / Delete
```basic
Dim p As T Ptr = New T(3, 4)        '' 分配并构造（可带初始化/构造器）
Dim a As Integer Ptr = New Integer[100]  '' 数组版（调用默认构造）
Delete p                            '' 析构并释放（配 New）
Delete[] a                          '' 数组版（配 New[]）
```
- New 失败返回 NULL（不调用构造器）；`New T(Any)` 仅分配不初始化（仅无构造器类型）；New[] 若类型有析构器会额外存元素个数。
- New/Delete 与 Allocate/Deallocate **不可混用**。
- 过程指针：`Dim f As Function(x As String) As String = @ ConcatSelf`；回调（callback）是主要用途；静态成员过程也可作回调。

---

## 8. 数组

### 8.1 定长与变长
```basic
Dim fixed(9) As Integer            '' 定长：常量界，编译期分配（栈/.BSS/.DATA）
Dim v(Any) As Integer              '' 变长：无界，使用前必须 ReDim
Dim w(1 To n) As Integer           '' 变量上界 → 变长（堆分配）
ReDim v(0 To 99)                   '' 定义/调整大小（维数不可变）
ReDim Preserve v(0 To 199)         '' 调整并尽量保留数据
```
- 维数 1~8 维；下界默认 0（可用 `Option Base` 改，`-lang fb` 禁用 Option 语句）。
- 多维数组按**行主序**存储（最后一维下标连续变化），与 QB 的列主序相反。
- 定长数组可用初始化器 `=> {...}`（可嵌套）；上界可用省略号 `...` 由初始化器元素个数自动确定：`Dim a(0 To ...) As Integer => {1,2,3}`。
- 变长数组不能用初始化器；UBDT 内变长数组字段必须用 `(Any)` 声明维数。
- `ReDim Preserve` 注意：多维时只安全地支持**改第一维上界**；改下界相当于把数据平移到新下界处。
- ReDim 不能用于定长数组（含 UDT 内定长数组和传参的定长数组——运行时报错）。

### 8.2 数组函数
- `LBound(a [, dim])` / `UBound(a [, dim])`：下/上界；`UBound(a, 0)` 返回维数；空动态数组 `LBound=0, UBound=-1`。
- `Erase a [, b...]`：定长数组清零元素（对象析构再重建）；变长数组释放内存（数组仍声明，界变为 -1/0）。
- `ArrayLen(a())` / `ArraySize(a())`（fbc 1.09+，需 `#include once "fbc-int/array.bi"` + `Using FB`）：总元素数/总字节数。
- `Data 常量列表` + `Read 变量` + `Restore [label]`：编译期数据表，所有 Data 串成一条链，读越界未定义（会崩溃）。
- 数组参数：`Sub f(a() As T)`（恒 ByRef，维数需一致）；调用 `f(arr())`。

---

## 9. 字符串

### 9.1 常用操作
```basic
Dim s As String = "Hello, FreeBASIC"
Print Len(s)                       '' 17
Print Left(s, 5), Right(s, 9)      '' Hello / FreeBASIC
Print Mid(s, 8, 4)                 '' Free
Mid(s, 8, 4) = "FREE"              '' Mid 语句：就地覆盖子串
Print InStr(s, "Free")             '' 8（找不到返回 0）
Print InStrRev(s, "e")             '' 从右找
Print InStr(s, Any "io")           '' 找任一字符
Print UCase(s), LCase(s)           '' 大小写
Print Trim("  x  "), LTrim, RTrim  '' 去空白（可带 trimset / Any trimset）
Print Str(3.14), Val("2.5")        '' 数值↔字符串
Print Hex(255), Bin(5), Oct(8)     '' 255→FF / 101 / 10
Print String(3, "ab")              '' "ababab"；Space(5) 5 个空格
Print Asc("A"), Chr(65)            '' 65 / A；WChr 宽字符版
Print Format(Now, "yyyy/mm/dd")    '' 需 #include "vbcompat.bi"
s[i] = 65                          '' 索引读写第 i 个字符（0 基，UByte 语义）
Print s[0]                         '' 字符码
```

### 9.2 转义与字面量
- `!"text"`：转义字符串字面量：`\n` 换行、`\t` 制表、`\\`、`\"`、`\&hNN` 十六进制字符、`\nnn` 十进制字符、`\uNNNN` Unicode 等。
- 普通字符串 `"text"` 不做转义；`$"text"` 显式声明非转义。
- 数值→字符串：`Str`（含 Boolean→"true"/"false"）、`WStr`；字符串→数值：`Val`（Double）、`ValInt`/`ValLng`/`ValUInt`/`ValULng`。
- 序列化：`MKI/MKL/MKShort/MKLongInt/MKS/MKD` 把整数/浮点编为定长字符串，`CVI/CVL/CVShort/CVLongInt/CVS/CVD` 反向解码（用于二进制文件）。
- 变长串尾部隐含一个 NULL（内部函数忽略它）；拼接 `&`/`+`/`&=`；`Swap a, b` 可交换（含字符串）。
- `Print` 输出：`;` 紧跟、`,` 下一 14 列制表位；`Print Using "格式串"; 参数`——`#` 数字占位、`.` 小数点、`,` 千分位、`&` 整串、`!` 首字符、`\ \` 定宽字符串、`$$` 美元、`**` 星号填充、`^^^^` 科学计数；`_` 转义格式符。

---

## 10. 文件操作

### 10.1 打开与关闭
```basic
Dim f As Integer = FreeFile            '' 最小可用文件号（1~255）
If Open("data.txt" For Input As #f) <> 0 Then Print "打开失败"
'' 文本模式：
Open "out.txt" For Output Encoding "utf8" As #f   '' Output 清空；Append 追加
Open "in.txt"  For Input  As #f                   '' 只读
'' 二进制/随机：
Open "bin.dat" For Binary Access Read Write As #f '' 随机字节读写
Open "rec.dat" For Random As #f Len = 64          '' 定长记录
Close #f                                          '' Close 关全部
```
- 函数形式 `Open(...) As #n` 返回错误码（0 成功）而不触发错误处理，推荐用函数形式判断。
- 编码可指定 `Encoding "ascii"|"utf8"|"utf16"|"utf32"`（仅小端）。
- 特殊设备：`Open Cons`（控制台）、`Open Err`、`Open Pipe`、`Open Com "COM1:9600,N,8,1"`、`Open Scrn`、`Open Lpt`。

### 10.2 文本读写
```basic
Print #f, "hello"; tab; 42        '' 写行
Write #f, 1, "a,b", 3.5           '' 带引号逗号分隔（可被 Input # 读回）
Line Input #f, s                  '' 读一整行到字符串
Input #f, n, s, x                 '' 按分隔符读多值
Do Until Eof(f) : Line Input #f, s : Print s : Loop
```

### 10.3 二进制读写与定位
```basic
Put #f, position, buffer [, amount]   '' 写：数值变量/字符串/数组()/UDT(含 This)
Get  #f, position, buffer [, amount[, bytesread]]
Print LOF(f)                          '' 文件长度（字节）
Print Seek(f)                         '' 当前读写位置（1 基）；Seek f, 100 设置
Print Loc(f)                          '' 最近读写位置/记录号
```
- position 为 1 基（Random 按记录、Binary 按字节）；省略或 0 表示从当前位置继续。
- 传缓冲区要传**变量本身**（指针须解引用 `*p`），否则覆盖的是指针变量；数组传 `buffer()` 读/写全部元素。
- Get 到文件尾返回成功但可经 bytesread 检查实际字节数。

### 10.4 文件系统函数（多数需 `#include "file.bi"` 或 `"vbcompat.bi"`）
- `FreeFile`、`Kill "file"`（删除）、`Name "old" As "new"`（改名/移动）、`FileCopy src, dst`、`FileExists(f)`、`FileLen(f)`、`FileDateTime(f)`、`FileAttr(f)`、`FileFlush(f)`、`FileSetEOF(f)`、`Dir(path[, attrib])` 目录枚举、`CurDir`、`ChDir`、`MkDir`、`RmDir`、`SetEnviron`。

---

## 11. 预处理器

### 11.1 文件包含与库
```basic
#include once "mylib.bi"      '' once 防重复包含；.bi 为头文件
#inclib "mylib"               '' 链接 libmylib（等同 -l mylib）
#libpath "lib"                '' 增加库搜索路径（等同 -p）
```
- `$Include`、`$Dynamic`、`$Static`、`$lang: "qb"` 为 QB 兼容元命令（注释形式），仅 qb/fblite 方言；`-lang fb` 用 `#lang "fb"` 等。

### 11.2 宏定义
```basic
#define PI 3.14159
#define SQR(x) ((x) * (x))              '' 类函数宏：参数务必加括号
#undef PI

#macro SWAP2(a, b)                      '' 多行宏
    Dim tmp = a : a = b : b = tmp
#endmacro

#define LOG(fmt, args...) printf(fmt, args)   '' 变参宏（variadic_parameter...）
```
- `#define` 为文本替换（递归展开）；define 有作用域（在其定义所在块内可见），Namespace 不影响其可见性。
- `#`（Stringize 把参数转字符串字面量）、`##`（拼接记号）为预处理器运算符。
- 宏体内含表达式时，参数与整体都必须加括号防止优先级错误：`#define MUL(x,y) ((x)*(y))`。
- `-pp` 选项输出预处理结果便于调试宏。

### 11.3 条件编译
```basic
#define DEBUG
#ifdef DEBUG        '' 亦 #ifndef / #if 表达式 / #elseif / #else / #endif
    Print "debug"
#endif
#if defined(A) And (__FB_64BIT__ <> 0)
    ...
#endif
```
- `defined(sym)` 预处理函数；`#assert cond` 编译期断言；`#error text` 强制报错；`#print text` 编译期输出信息；`#line n "file"` 重设行号/文件名。

### 11.4 #pragma 与内建宏
- `#pragma once`、`#pragma msbitfields = true`（MSVC 兼容位域）、`#pragma push(opt)/pop(opt)`；`#Cmdline "..."` 在源码内注入编译选项（`-z nocmdline` 可禁用）。
- 常用内建 define：`__FB_64BIT__`、`__FB_WIN32__`、`__FB_LINUX__`、`__FB_DOS__`、`__FB_LANG__`、`__FB_DEBUG__`、`__FB_MT__`、`__FB_GUI__`、`__FB_VERSION__`、`__FB_MAIN__`、`__FILE__`、`__FUNCTION__`、`__LINE__`、`__DATE__`、`__TIME__`。

---

## 12. 模块化

### 12.1 多文件程序
- `fbc main.bas mod1.bas mod2.bas`：第一个 .bas 为入口（隐式 main），可用 `-m name` 指定主模块、`-x name` 指定输出名。
- 主模块外的模块只放过程与数据，各模块通过 `Declare`（放 .bi 头文件，`#include` 引入）互相调用。
- 模块级可执行语句构成隐式 main()，仅主模块可有。
- 静态库：`fbc -lib a.bas b.bas -x libfoo.a`；动态库：`fbc -dll mydll.bas`，导出过程加 `Export`；载入：`DyLibLoad("mydll")` + `DyLibSymbol`。

### 12.2 Namespace
```basic
Namespace Forms
    Type Point : x As Integer : y As Integer : End Type
    Declare Sub adjust(ByRef p As Point)
End Namespace
'' 使用：
Dim p As Forms.Point
Forms.adjust(p)
Using Forms          '' 之后可不写前缀（到当前作用域结束）
Dim q As Point
```
- Namespace 内变量隐式 static+shared（只能常量初始化）；不能直接含可执行代码；可分段扩展定义；可嵌套；`Namespace name Alias "ext"` 指定外部名（对接 C++ namespace）。

### 12.3 Extern 与链接
```basic
Extern "C"
    Declare Function strcpy Alias "strcpy" (ByVal d As ZString Ptr, ByVal s As ZString Ptr) As ZString Ptr
End Extern
Extern foo Alias "foo" As Integer   '' 声明外部变量（另一模块 Dim 定义）
Declare Function f Lib "mylib" Alias "realname" (...) As Integer
```
- `Extern "C"/"C++"/"Windows"/"Windows-MS"/"rtlib" ... End Extern` 块设定默认调用约定与名字修饰（"Windows" 在 Win 上加 @N）。
- `Extern var ... As T` 仅声明不定义（定义处用 Dim，只在一处）；`Common [Shared]` 声明跨模块共享变量（各模块同名声明、不可初始化、数组必须 `()`）。
- `Lib "name"` 指明声明所在库并自动链接；`Alias "ext"` 指定链接名（保留大小写）；`#inclib` 等价 `-l`。

---

## 13. 错误处理

### 13.1 默认行为
- 默认不开启错误检查：内建语句失败只是设置 `Err` 并继续；可立即检查 `Err`，或用函数形式直接取错误码：
```basic
If Open("nofile" For Input As #1) <> 0 Then Print "failed"
```

### 13.2 QB 风格处理（需 -e / -ex / -exx 编译）
```basic
#lang "fblite"
On Error Goto handler
Error 150                       '' 手动触发
Print "not reached"
handler:
Print "Err:"; Err; " line:"; Erl
Resume Next                     '' -ex 以上且非 -lang fb 方言才支持 Resume/Resume Next
```
- `On Error Goto label` 设置处理器，`On Error Goto 0` 关闭；`On Local Error` 过程内局部处理器（Local 子句目前被忽略）。
- `Err()` 读/`Err = n` 写错误号；`Error n` 触发；`Erl` 出错行号；`Erfn`/`Ermn` 出错函数名/模块名（需 -exx）。
- 使用函数形式返回码（如 `Open`、`Put #`、`Kill` 等）会**绕过** On Error 检查。
- `-lang fb` 不支持 Resume/Resume Next（编译错误）；推荐统一写法：函数形式错误码 + 必要时 On Error（配 `#if __FB_ERR__` 条件编译）。

### 13.3 运行时错误码（TblRuntimeErrors）
```
0 无错误  1 非法函数调用  2 文件未找到  3 文件 I/O 错误  4 内存不足
5 非法 Resume  6 数组越界  7 空指针访问  8 无权限  9 中断信号
10 非法指令  11 浮点错误  12 段违例  13 终止请求  14 异常终止
15 退出请求  16 无 Gosub 匹配的 Return  17 文件尾
```
- 自定义错误号建议取大值避免冲突。`Assert(expr)` 宏：表达式为假时中止（需 -g 或 -eassert）；`#assert` 为编译期断言。

---

## 14. 编译器选项（fbc）

### 14.1 基本用法
```
fbc [options] file1.bas [file2.bas ... | *.o *.a *.rc ...]
```
- 默认产出与首个 .bas 同名的可执行文件（Windows 为 .exe）。

### 14.2 常用开关
| 开关 | 说明 |
|---|---|
| `-s gui` / `-s console` | 子系统：GUI 无控制台窗口 / 控制台（默认），仅 Windows/Cygwin |
| `-x name` | 输出可执行/库文件名 |
| `-o name` | 目标文件名（配合 -c） |
| `-c` | 只编译+汇编不链接（生成 .o） |
| `-m name` | 指定主模块（入口） |
| `-lib` | 生成静态库 |
| `-dll` / `-dylib` | 生成动态库（Windows DLL / Linux .so / DOS DXE） |
| `-i path` | 头文件搜索路径 |
| `-p path` | 库搜索路径 |
| `-l name` | 链接库（libname.a / name.dll） |
| `-d NAME[=val]` | 预定义宏（等同 #define） |
| `-lang fb` | 方言：fb（默认）/ fblite / qb / deprecated；`-forcelang` 强制覆盖源内声明 |
| `-g` | 加调试信息（Assert 生效） |
| `-e` / `-ex` / `-exx` | QB 风格错误检查 / 加 Resume / 再加数组越界+空指针+位置报告检查 |
| `-mt` | 链接线程安全运行库（用了 ThreadCreate 会自动） |
| `-gen gas` | 后端：gas（x86）/ gcc / gas64（x86_64）/ llvm |
| `-target plat` | 交叉编译目标：dos、win32、win64、linux-x86_64 等 |
| `-arch type` | 目标体系结构（x86、x86_64、arm、aarch64…） |
| `-t n` | 栈大小 KB（默认 32 位 1024 / 64 位 2048） |
| `-w level` | 警告级别：none/all/param/escape/pedantic/…（默认 -w 1） |
| `-O n` | gcc 后端优化级别；`-vec n` 向量化 |
| `-v` | 详细输出；`-pp` 仅输出预处理结果；`-version` |
| `-nodeflibs` | 不链接默认库；`-static` 优先静态库 |
| `-include f` | 每个源文件自动包含头文件 |
| `@file` | 从文件读取额外命令行选项 |

示例：
```
fbc -s gui -x app.exe main.bas ui.bas
fbc -mt -exx -g thread_demo.bas
fbc -lib -x libfoo.a a.bas b.bas
fbc -c main.bas && fbc -x out.exe main.o util.o
```
- 加图标（Windows）：写 `appicon.rc`（内容 `FB_PROGRAM_ICON ICON "appicon.ico"`），把 .rc 加入命令行。

---

## 15. 其他：数学 / 日期 / 控制台 / 图形 / 线程

### 15.1 数学函数
- 三角：`Sin Cos Tan Asin Acos Atn Atan2(y,x)`（参数/返回弧度；`Atn(1)*4 = π`）。
- `Sqr` 平方根、`Exp` e^x、`Log` 自然对数、`Log10`?（用 Log(x)/Log(10)）、`Abs`、`Sgn`、`Int`（向下取整）、`Fix`（向零取整）、`Frac` 小数部分、`Sgn` 符号。
- 随机：`Rnd [(n)]` 返回 [0,1) 单精度；`Randomize [seed]` 播种；`Int(Rnd * n)` 生成 0..n-1。
- 位函数：`Bit(v,n)`、`BitSet/BitReset(v,n)`、`HiByte/LoByte/HiWord/LoWord`。

### 15.2 日期时间
- `Date`（"mm-dd-yyyy"）、`Time`（"hh:mm:ss"）、`SetDate/SetTime`、`Timer`（Double 秒，Windows 自开机起算）。
- `#include "vbcompat.bi"` 后：`Now`（日期序列 Double）、`DateSerial/TimeSerial/DateValue/TimeValue`、`Year/Month/Day/Hour/Minute/Second`、`Weekday/MonthName/WeekdayName`、`DateAdd/DateDiff/DatePart`、`Format(serial, "yyyy/mm/dd hh:mm:ss")`、`IsDate`。

### 15.3 控制台
- 输入：`Input "提示"; vars`（可多值，逗号分隔）、`Line Input "提示"; s`（整行）、`Inkey`（非阻塞取键，扩展键返回 2 字符串，首字符 Chr(255)）、`Getkey`（阻塞取码）。
- 输出：`Print`、`Print Using`、`?` 为 Print 别名、`Write`（带引号格式）、`LPrint` 打印机、`Spc(n)/Tab(n)`。
- 屏幕控制：`Cls`、`Locate row, col, cursor`、`Color fg[, bg]`、`Width cols, rows`、`Pos/Csrlin` 光标位置、`View Print` 文本视口。
- 进程/系统：`Sleep [ms[, flag]]`、`Beep`、`Shell "cmd"`、`Run`（替换执行）、`Exec (prog, args)`、`System [code]`、`End [code]`、`Chain`、`Command (n)` 命令行参数、`Environ("VAR")`、`ExePath`、`CurDir/ChDir/MkDir/RmDir`、`IsRedirected`。

### 15.4 图形（概要）
- `ScreenRes w, h [, depth[, pages[, flags]]]` 或 `Screen mode`（QB 兼容模式号）；`ScreenInfo/ScreenList` 查询。
- 绘图：`PSet/Preset (x,y), color`、`Line (x1,y1)-(x2,y2), color[, B|BF]`、`Circle (x,y), r, color[, start, end[, aspect]][, F]`、`Paint`、`Draw`、`Draw String (x,y), text`；`RGB/Rgba` 颜色、`Point(x,y)` 取色。
- 块操作：`Get (x1,y1)-(x2,y2), buffer` / `Put (x,y), buffer[, PSET|PRESET|AND|OR|XOR|TRANS|ADD|ALPHA...]`；`ImageCreate/ImageDestroy`；`Flip/Pcopy`、`ScreenLock/ScreenUnlock/ScreenSync` 防闪烁。
- 事件与输入：`Screenevent ev` 事件轮询、`Multikey(scancode)`、`Getmouse`、`Setmouse`、`Window` 坐标变换、`View` 视口、`Palette`。

### 15.5 线程（概要）
- `Dim h As Any Ptr = ThreadCreate(@proc [, param [, stacksize]])`；`ThreadWait h`、`ThreadDetach`、`ThreadSelf`；过程签名 `Sub proc(ByVal p As Any Ptr)`；`ThreadCall name(args)` 便利包装。
- 互斥：`MutexCreate/MutexLock/MutexUnlock/MutexDestroy`；条件变量：`CondCreate/CondSignal/CondBroadcast/CondWait/CondDestroy`。
- 使用线程会自动链接线程安全运行库（否则需 `-mt`）；共享数据必须自行加锁。

---

## 附：常用标准库函数速查表

### 字符串
| 函数 | 用途 |
|---|---|
| Len | 字符串长度（数值类型则为字节数） |
| Left / Right | 取左/右 n 个字符 |
| Mid (函数) | 取子串 |
| Mid (语句) | 覆盖子串 `Mid(s,p,n)=v` |
| InStr / InStrRev | 正/反向查找子串位置（支持 Any 字符集） |
| LTrim / RTrim / Trim | 去左/右/两端空白或指定集 |
| LCase / UCase | 转小写/大写 |
| Space / String | n 个空格 / n 个重复字符串 |
| Asc / Chr | 字符→码 / 码→字符串（WChr 宽字符版） |
| Str / WStr | 数值/Boolean→字符串 |
| Val / ValInt / ValLng / ValUInt / ValULng | 字符串→数值 |
| Hex / Oct / Bin | 整数→十六/八/二进制字符串（WHex/WOct/WBin 宽字符版） |
| Format | 按格式串格式化日期序列/数值（vbcompat.bi） |
| Instr 之 Any、Trim 之 Any | 按字符集合匹配 |
| MKI / MKL / MKShort / MKLongInt / MKS / MKD | 数值→定长串（序列化） |
| CVI / CVL / CVShort / CVLongInt / CVS / CVD | 定长串→数值（反序列化） |
| StrPtr / VarPtr / Sadd | 字符串数据地址 / 描述符地址 |
| WSpace / WString / WInput | 宽字符版 |

### 数学
| 函数 | 用途 |
|---|---|
| Abs / Sgn | 绝对值 / 符号 |
| Int / Fix / Frac | 向下取整 / 向零取整 / 小数部分 |
| Sqr / Exp / Log | 平方根 / e^x / 自然对数 |
| Sin / Cos / Tan / Asin / Acos / Atn / Atan2 | 三角函数（弧度） |
| Rnd / Randomize | 随机数 / 播种 |
| Bit / BitSet / BitReset | 读/置/清第 n 位 |
| HiByte / LoByte / HiWord / LoWord | 取高/低字节/字 |
| Iif(cond, t, f) | 三元取值 |

### 转换
| 函数 | 用途 |
|---|---|
| CBool CByte CUByte CShort CUShort CInt CUInt CLng CULng CLngInt CULngInt | 转各类整数/布尔（CInt 四舍五入到偶） |
| CSng / CDbl | 转 Single / Double |
| CPtr / Cast | 指针/类型强转 |
| Cvd / Cvi / Cvl / Cvs / Cvshort / Cvlongint | 字符串解为数值（二进制序列） |
| SizeOf / Len / OffsetOf / TypeOf | 大小 / 长度 / 字段偏移 / 类型 |

### 文件
| 函数 | 用途 |
|---|---|
| Open / Close | 打开（Input/Output/Append/Binary/Random）/ 关闭 |
| FreeFile | 取空闲文件号 |
| Print # / Write # / Input # / Line Input # | 文本读写 |
| Get # / Put # | 二进制/随机读写 |
| Eof / LOF / Loc / Seek | 文件尾 / 长度 / 位置 / 定位 |
| Kill / Name / FileCopy | 删除 / 改名 / 复制 |
| FileExists / FileLen / FileDateTime / FileAttr / FileFlush / FileSetEOF | 查询与维护（file.bi） |
| Dir | 目录枚举 |
| BLoad / BSave | 二进制快速存取文件 |
| Open Cons / Open Err / Open Pipe / Open Com / Open Scrn / Open Lpt | 特殊设备打开 |
| Lock / Unlock | 文件区间加解锁 |

### 内存
| 函数 | 用途 |
|---|---|
| Allocate / CAllocate | 原始分配 / 清零分配 |
| Reallocate | 调整已分配块 |
| Deallocate | 释放 |
| New / New[] / Delete / Delete[] | 对象分配释放（走构造/析构） |
| Peek / Poke | 按类型读/写内存 |
| Clear | 清零内存块 |
| FBMemCopy / FBMemCopyClear / FBMemmove | 内存拷贝（fbc-int/mem.bi） |
| VarPtr / StrPtr / ProcPtr / OffsetOf | 取各类地址 |

### 日期时间
| 函数 | 用途 |
|---|---|
| Date / Time / SetDate / SetTime | 系统日期/时间字符串读写 |
| Timer | 高精度秒数（Double） |
| Now / DateSerial / TimeSerial | 日期序列（vbcompat.bi） |
| Year / Month / Day / Hour / Minute / Second | 分解日期时间 |
| DateAdd / DateDiff / DatePart | 日期加减/差/提取部分 |
| Weekday / WeekdayName / MonthName | 星期 |
| DateValue / TimeValue / IsDate | 解析日期/时间字符串 |
| Format | 日期序列格式化输出 |

### 控制台 / 系统
| 函数 | 用途 |
|---|---|
| Print / Print Using / Write / LPrint | 输出 |
| Input / Line Input / Inkey / Getkey | 键盘输入 |
| Cls / Locate / Color / Width / View Print | 屏幕控制 |
| Sleep / Beep | 延时 / 蜂鸣 |
| Shell / Run / Exec / Chain / System / End | 进程控制 |
| Command / Environ / SetEnviron / ExePath / CurDir | 环境与路径 |
| ChDir / MkDir / RmDir | 目录操作 |

### 线程（ThreadCreate 等自动链 -mt）
| 函数 | 用途 |
|---|---|
| ThreadCreate / ThreadWait / ThreadDetach / ThreadSelf / ThreadCall | 线程生命周期 |
| MutexCreate / MutexLock / MutexUnlock / MutexDestroy | 互斥锁 |
| CondCreate / CondSignal / CondBroadcast / CondWait / CondDestroy | 条件变量 |

### 错误与调试
| 函数 | 用途 |
|---|---|
| Err / Error / Erl / Erfn / Ermn | 错误号 / 触发 / 行号 / 函数名 / 模块名 |
| On Error / Resume / Resume Next | QB 风格处理（-e/-ex/-exx） |
| Assert / AssertWarn / #assert | 运行时/编译期断言 |

---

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

---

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
