---
name: visualfreebasic-skill-doc
description: Offline Visual FreeBasic (VFB) knowledge skill distilled from VisualFreeBasic.chm, the FreeBasic 1.10.1 manual, VFB control packages, templates and sample projects. Use for any VisualFreeBasic / VFB / FreeBasic question: IDE usage, form/window design, controls and their properties/methods/events, event model, FB language syntax, pointers, UDT/class, file IO, compiler switches, control package internals, making custom controls, .frm file format, Window9 library functions, DLL development, SQLite/miniblink/networking in VFB, or typical VFB code examples.
agent_created: true
---

# VisualFreeBasic 技能文档（离线知识包）

## Purpose

提供一套**完全离线可用**的 VisualFreeBasic（VFB）+ FreeBasic 知识库，由以下原始资料系统提炼而成，无需原始 CHM/手册/源码即可回答 VFB 相关问题：

- `VisualFreeBasic.chm`（VFB 帮助，7000+ 条目）→ 第一篇
- `FB-manual-1.10.1-html`（FreeBasic 1.10.1 官方手册，1057 页）→ 第二篇
- `Control/` 75 个控件包 + `template/` 模板 → 第三篇
- `Projects/` 33 个综合例题 + 纯代码例题 + Window9 库（613 函数）→ 第四篇

## When to use

- VFB IDE 使用：新建工程、窗体设计、控件摆放、编译 32/64 位、生成 DLL、资源/图像管理、菜单编辑器
- 控件问题：某控件的属性/方法/事件怎么用（Button/TextBox/ListView/TreeView/RichEdit/ComboBox/Timer/SQLite3/Miniblink/WinHook 等）
- 事件模型：`窗体名_控件名_事件名` 命名规则、WM_ 消息事件、Custom 事件、OwnerDraw 自绘
- FreeBasic 语言：语法、数据类型、指针、数组、字符串、UDT/类/继承、文件操作、预处理器、错误处理、编译器开关
- 控件包机制：Settings.ini/Attribute.ini/Event.ini 配置、Cls*.inc 控件类、自制控件、.frm 窗体文件格式
- Window9 库：函数速查、`#include Once "window9.bi"` 用法、事件循环模型
- 典型示例：GDI 自绘、DLL 调用与开发、SQLite 数据库、miniblink JS 互调、进程通信、调试输出等

## References map

| 文件 | 内容 | 适用问题 |
|---|---|---|
| `references/00_overview.md` | 资料来源、总目录、推荐学习路线、五条新手红线 | 了解本 skill 结构；初学者路线 |
| `references/01_vfb_ide_and_controls.md` | VFB IDE 使用指南、事件模型与代码结构、控件速查表、扩展函数要点 | IDE 操作、控件用法、事件写法 |
| `references/02_fb_syntax.md` | FB 语言 15 章语法要点 + 9 张标准库函数速查表 | 语言语法、标准库函数、编译器选项 |
| `references/03_controls_and_templates.md` | 控件包全景清单、配置格式、控件类源码组织、.frm 格式、模板框架、自制控件指南 | 控件包机制、自制控件、模板 |
| `references/04_samples_and_window9.md` | 综合例题总览、6 个代表项目深度解析、纯代码例题分类、Window9 库函数速查、20 条常用技巧 | 示例代码、Window9 库、实战技巧 |
| `VFB技能文档.md` / `VFB技能文档.html` | 以上全部内容的合并版（HTML 版可双击阅读，带侧边目录） | 供人类离线阅读，不必整体加载 |

## Bundled resources（原始资料，供实操使用）

本 skill 同时打包了原始资料，使 Agent 能执行"动手"任务（复制控件进 VFB、打开示例工程、复用模板等），而不仅停留在问答：

| 资源 | 用途 |
|---|---|
| `VisualFreeBasic.chm` / `window9.chm` | 原始编译帮助（CHM 二进制，需 CHM 阅读器；细节查询兜底） |
| `FB-manual-1.10.1-html/` | FreeBasic 1.10.1 官方语法手册（1057 页 HTML） |
| `Control/` | 75 个 VFB 控件包，可直接复制进 VFB 控件目录使用；含源码与 32/64 位库 |
| `Projects/` | `ExProject/综合例题`（33 个）、`ExProject/纯代码例题`（分类示例）、`ExProject/window9库源码` |
| `template/` | VFB 窗体/模块/资源模板 + 项目框架模板 |

注意：不要改动 `Control/`、`Projects/`、`template/` 的相对目录结构（配置文件依赖相对路径）；复制资源单元时整包整目录复制，保持 `lib/32/`、`lib/64/` 原位。`Control/` 内含第三方二进制（DLL/静态库），再分发前注意授权（见 NOTICE.md）。

## Workflow

1. 按上表把用户问题路由到对应 reference 文件；不确定时先读 `references/catalog.md`（按关键词索引定位章节）。
2. 用 Grep 在 references/ 内搜关键词（控件名、函数名、事件名、`WM_`、`#include` 等）定位精确小节，再 Read 上下文。
3. 回答时引用文档中的代码示例与出处标注（括号内为原始资料页面名），保持忠实，不要凭空编造 VFB API。
4. 文档未覆盖的主题（如 Scintilla/VEH 在原 CHM 中缺失）应明确告知用户，不要臆测。

## Pitfalls quick list（高频易错点，详见各篇）

1. **字符编码**：String/zString（A 字符）与 wString/CWStr（W 字符）两套体系；CWStr 在 FB 内部语句中当 String 用需加 `**` 前缀；SQLite3 控件结果必须 `Utf8toStr()` 转换。
2. **Integer 宽度随平台**：32 位平台 32 位、64 位平台 64 位；二进制布局用 Long/LongInt。
3. **复用窗口**：操作控件前必须先 `xx.hWndForm = hWndForm`；代码定位控件用 `AfxScaleX/AfxScaleY` 适配 DPI。
4. **控件包编码**：配置 ini 用 Unicode，Cls*.inc 必须 ANSI。
5. **DLL**：导出名禁用中文，函数加 `Export`；DLL 间 FB 调用靠 `.dll.a` 导入库解决名字修饰。
6. **自绘防闪**：Custom 事件中对 `WM_ERASEBKGND` 返回 True。
