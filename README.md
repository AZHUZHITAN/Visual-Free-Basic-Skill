# VisualFreeBasic Skill Doc

[中文](#中文说明) · [下载 Download](#下载-download) · [License / 授权](#license--授权)

> An offline, self-contained Visual FreeBasic (VFB) knowledge skill for WorkBuddy — distilled from the official VFB help manual, the FreeBasic 1.10.1 language reference, 75 VFB control packages, project templates, and 33+ sample projects. Ask VFB questions without opening a single original file.


## 下载 Download

从 [Releases v1.0](https://github.com/AZHUZHITAN/Visual-Free-Basic-Skill/releases/tag/v1.0) 下载：

- [visualfreebasic-skill-doc-full.zip（78 MB，完整离线包，推荐）](https://github.com/AZHUZHITAN/Visual-Free-Basic-Skill/releases/download/v1.0/visualfreebasic-skill-doc-full.zip)
- [visualfreebasic-skill-doc.zip（208 KB，纯知识文档版）](https://github.com/AZHUZHITAN/Visual-Free-Basic-Skill/releases/download/v1.0/visualfreebasic-skill-doc.zip)

## What's inside

- **VFB IDE & controls** — IDE workflow, event model (`Form_Control_Event` naming, `WM_*` messages, `Custom` interception, OwnerDraw), and a quick-reference table for ~40 controls.
- **FreeBasic 1.10.1 syntax** — 15 topic chapters + 9 standard-library function cheat sheets, with hard-won gotchas (`Integer` width varies by platform, `True = -1`, `\` rounds before dividing, `ReDim Preserve` limits).
- **Control packages & templates** — full inventory of 75 controls, real `Settings.ini` / `Attribute.ini` / `Event.ini` excerpts, the three control base classes (normal / virtual / component), `.frm` file format, project frameworks, and a 6-step custom-control guide.
- **Samples & Window9** — 6 deep-dive projects (SQLite, miniblink + JS interop, custom controls, DLL development, ListView owner-draw, basics), categorized code samples, ~90 Window9 functions, and 20 practical tips.

| Artifact | Size | Contents |
|---|---|---|
| `visualfreebasic-skill-doc.zip` | 208 KB | Knowledge skill only: `SKILL.md`, `references/` (5 files + keyword catalog), full Markdown and HTML docs |
| `visualfreebasic-skill-doc-full.zip` | 78 MB | Everything above + `Control/`, `Projects/`, `template/`, both CHM manuals, FB 1.10.1 manual — hands-on capable |

## Install & use

1. Download and extract either zip.
2. Copy the `visualfreebasic-skill-doc/` folder into your WorkBuddy skills directory (`~/.workbuddy/skills/`).
3. Ask anything about VFB / FreeBasic — the skill routes questions to the right reference file. No VFB IDE, no network, no original files required for Q&A.
4. Humans can double-click `VFB技能文档.html` for a fully offline, sidebar-navigable reading experience.

The full package additionally lets an agent copy real control packages into a VFB installation, open/modify sample projects, and reuse templates. The VFB IDE itself is green software (extract-and-run); installing it is only necessary to actually build/run VFB projects.

## 中文说明

**VisualFreeBasic 离线技能包**：把 VFB 帮助 CHM（7000+ 条目）、FreeBasic 1.10.1 官方手册（1057 页）、75 个控件包、模板和 33 个示例项目系统提炼成一份可独立阅读的参考资料，并封装为 WorkBuddy skill。脱离原始文件也能回答 VFB 问题；完整版还附带全部原始资料，支持复制控件、打开例题等实操。包含自包含 HTML（带侧边目录，双击即读）、关键词路由索引、五条新手红线与大量真实代码摘录。

## License / 授权

Distilled notes are provided for learning and reference. Bundled originals remain the property of their respective authors: Visual FreeBasic (勇芳软件), the Window9 library community, and the FreeBASIC project. Third-party DLLs/static libraries in `Control/` are separately licensed — see `NOTICE.md` before redistribution. No commercial repackaging.
