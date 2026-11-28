# 关键词路由索引（catalog）

> 用于快速定位：先按关键词找到文件与章节，再用 Grep/Read 深入。
> 各文件章节标题均与实际内容一一对应。

## 按问题类型路由

| 问题类型 | 文件 | 章节 |
|---|---|---|
| VFB 是什么 / IDE 界面 / 代码提示操作 | 01 | 1.1–1.2 |
| 新建工程、创建/显示窗体、复用窗口 | 01 | 1.3 |
| 工程属性、编译模式（EXE/DLL/Unicode） | 01 | 1.4；04 §2.5 |
| 字符类型 String/zString/wString/CWStr、`**` 前缀 | 01 | 1.5 |
| 资源/图像管理（图标、位图加入 EXE） | 01 | 1.6 |
| 菜单编辑器 | 01 | 1.7 |
| DLL 声明与生成、Export、导出库 | 01 | 1.8；04 §2.5 |
| 32/64 位通用软件 | 01 | 1.9 |
| 多国语言/国际化 | 01 | 1.10 |
| 高分屏 DPI、AfxScaleX/AfxScaleY | 01 | 1.11；04 §5 |
| 中文变量/中文函数名、标准 FB 模式 | 01 | 1.12 |
| 自定义控件（IDE 视角） | 01 | 1.13；03 第六节 |
| 插件机制 | 01 | 1.14 |
| 调试输出窗口、编译报错定位、崩溃定位 | 01 | 1.15 |
| 事件命名规则、事件机制、控件三大类 | 01 | 第二节 |
| Form_Shown / FormPaint / Custom 事件 / WM_ 消息 | 01 | 2.4 |
| 控件自绘（OwnerDraw/NM_CUSTOMDRAW/yGDI）、防闪 | 01 | 2.5–2.6；04 §2.6 |
| 某控件怎么用（Button/TextBox/ListView/TreeView/ComboBox/RichEdit/Timer/TabControl/StatusBar/ToolBar/WebBrowser/SQLite3/WinHook 等） | 01 | 第三节速查表 + 全文 Grep 控件名 |
| 窗口样式 / 布局锚定 | 01 | 第三节末（WindowStyles、Layout） |
| 扩展库函数 Afx*、常用 API、API 宏 | 01 | 第四节 |
| VB6 过渡（仿真 VB6 类 Class_*） | 01 | 第五节 |
| 数据类型、Integer 宽度、Boolean=-1 | 02 | 1 |
| Dim/Const/Enum/作用域 | 02 | 2 |
| 运算符与优先级、`\` 整除陷阱 | 02 | 3 |
| If/Select/For/While/Do | 02 | 4 |
| Sub/Function/Byval/Byref/重载/递归 | 02 | 5 |
| Type/Union/继承/构造析构/运算符重载/Property/类 | 02 | 6 |
| 指针/Allocate/New/Peek/Poke | 02 | 7 |
| 数组/ReDim Preserve | 02 | 8 |
| 字符串函数 | 02 | 9 + 附录速查表 |
| 文件操作 Open/Put/Get/二进制 | 02 | 10 |
| #include/#define/#macro/条件编译 | 02 | 11 |
| Namespace/多文件/Extern | 02 | 12 |
| On Error/Err/错误码 | 02 | 13 |
| fbc 编译开关（-s gui/-x/-i/-l/-mt 等） | 02 | 14 |
| 数学/日期/控制台/Gfx/线程函数 | 02 | 15 + 附录速查表 |
| 标准库函数速查（字符串/数学/文件/内存/日期/线程） | 02 | 附录 |
| 控件包全景（75 个控件清单分类） | 03 | 1.1 |
| Settings.ini/Attribute.ini/Event.ini 格式 | 03 | 第二节 |
| 控件类 Cls*.inc 组织（Class_Control/Class_Virtual/组件） | 03 | 第三节 |
| .frm 窗体文件格式 / #VisualFreeBasic_Form# | 03 | 第四节 |
| template/project 框架（Window9/CWindow/SDK/LCUI/MyFbFramework/BAS/Control/Plugins/MyCode） | 03 | 第五节 |
| 自制控件步骤 | 03 | 第六节 |
| 例题清单（33 个综合例题） | 04 | 第一节 |
| SQLite 数据库用法（VFB 控件） | 04 | 2.2；01 第五节 |
| miniblink/HTML 界面/JS 互调 eMsg | 04 | 2.3 |
| 用户控件制作实例（YFproTab、WM_USER 协议） | 04 | 2.4；03 第六节 |
| 开发 DLL 完整流程 | 04 | 2.5；01 1.8 |
| ListView 自绘实例 | 04 | 2.6 |
| 纯代码例题（线程/WinHTTP/WMI/OpenGL/文件/控制台） | 04 | 第三节 |
| Window9 库（引入方式、613 函数分类速查） | 04 | 第四节 |
| VFB 常用技巧 20 条（GDI/钩子/进程通信/网卡/签名等） | 04 | 第五节 |

## 高频关键词 → 直达位置

- `Utf8toStr` / `UTF8toCWSTR` → 01 第五节、04 §2.2
- `WM_ERASEBKGND`（自绘防闪）→ 01 §2.6
- `hWndForm`（复用窗口绑定）→ 01 §1.3、05 技巧
- `AfxScaleX` / `AfxScaleY` → 01 §1.11、04 §5
- `SendDlgItemText` / `FF_*` 全局函数 → 01 §2.4、04 §5
- `Class_Control` / `Class_Virtual` → 03 §3.1–3.3
- `#VisualFreeBasic_Form#` → 03 §4.1
- `#include Once "window9.bi"` → 04 §4.2
- `Waitevent` / `Eventnumber` → 04 §4.3
- `Cdecl`（JS 回调）→ 04 §2.3
- `-ex` / `-exx`（错误处理编译）→ 02 §13
- `-s gui` / `-s console` → 02 §14
- `wkeJsBindFunction` → 04 §2.3
- `sql_open` / `sql_find`（SQLite3 控件）→ 04 §2.2
