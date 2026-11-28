'这里是控件主模块 ==================
'  VisualFreeBasic 控件工作流程
'VFB启动时扫描控件文件夹里的每个文件夹，每个文件夹其中一个为 控件DLL，也就是本工程生产的DLL
'第1步：动态加载DLL
'第2步：检查DLL输出函数，都存在继续下一步，否则认为不是 控件DLL 就卸载DLL
'第3步：调用  initialization  来确定协议版本，不符合的就VFB会提示需要多少版本的。并且卸载DLL
'第4步：调用  SetControlProperty 由 DLL来加载控件属性
'当打开一个工程用到本控件时，调用 Edit_AddControls 加载控件到 窗口编辑器
'用户修改或加载控件后，调用 Edit_SetControlProperty 来设置 窗口编辑器中控件 属性
'若控件有特殊属性需要在线处理，调用 Edit_ControlPropertyAlter 来设置，此时由本DLL负责处理，比如 菜单编辑
'当虚拟控件需要绘画时，调用 Edit_OnPaint 来画控件，实体控件是系统负责画，就不需要了。
'编译软件时，调用 Compile_ExplainControl 解析控件，把控件属性翻译成具体代码。
'而控件类是提供给代码调用的。


Function initialization() As Long Export '初始化
                        '当 VFB5 主软件加载本DLL后，主动调用一下此函数，可以在此做初始化代码
   SetFunctionAddress() '设置函数地址
   Function = 11 '返回协议版本号，不同协议（发生接口变化）不能通用，会发生崩溃等问题，因此VFB主软件会判断此版本号，不匹配就不使用本控件。
End Function
Function SetControlProperty(ByRef ColTool As ColToolType) As Long Export '设置控件工具属性。
   '处理多国语言 -----  如果本控件不支持多国语言，可以删除
   Dim op     As pezi Ptr     = GetOpAPP()
   Dim ExeApp As APP_TYPE Ptr = GetExeAPP()
   vfb_LoadLanguage(ExeApp->Path & "Languages\" & op->Languages & "\Languages.txt" ,App.EXEName)
   'vfb_LangString 为支持多国语言，工程属性里选上 多国语言，编译后把 Languages.txt 内容复制到VFB的语言文件里即可。
   '设置控件基本属性 --------------
   ColTool.sName     = "YFbutton" 'Name      控件名称，必须英文
   ColTool.sTips     = vfb_LangString("平面按钮") 'Tips      鼠标停留在控件图标上提示的内容
   ColTool.uName     = UCase(ColTool.sName)
   ColTool.vIco      = "h.41TZ22.5WJ\G0VW\F2Ui\IUQ[^UPZj0UQVe2UQUoUjULVrUN0aXUN2bqUIcPUocKVw0cLZj2cL[abm\Gal\G0^P\J+h00121TZ.7Yhc_0Vn`d2U__HWY]hXe_C0Y__r0Yb[d2YXYt\AYh[v[b0[v^p0_s^o2`l^kah^wai`A0aibH2ajbwaEc^_sc_+e200TPTP0:0\TVAX^X]"                          'Ico       字体图标的字符值，字体文件在：VisualFreeBasic5\Settings\iconfont.ttf  如果有 *.ico 文件则优先显示图标文件，而不是字体图标。
   ColTool.Feature   = 3                               'Feature   特征 =0 不使用 =1 主窗口(只能有1个，且永远在第一个) =2 普通控件（有窗口句柄） =3 虚拟控件有界面（无句柄） =4 虚拟控件无界面（组件）
   ColTool.ClassFile = "ClsYFbutton.inc"                 'ClassFile 控件类文件名
   ColTool.Only      = 0                               'Only      是否是唯一的，就是一个窗口只能有1个此控件
   ColTool.GROUP     = vfb_LangString("勇芳系列,虚拟控件") 'Group     分组名称，2个中文到4个最佳，属于多个分组，用英文豆号分割
   
   '设置控件的属性（窗口编辑器里的属性和选项，写代码的属性是控件类负责，代码提示则在帮助里修改。）和事件（代码编辑时可选的事件）
   '从配置文件中读取属性和事件，必须保证和DLL同文件下的 Attribute.ini Event.ini 配置文件正常
   '若不想用配置文件，也可以直接用代码赋值配置。
   'language <>0支持多国语言，会去VFB主语言文件里读取语言，修改配置里的文字。
   If AttributeOREvent(ColTool ,True) Then Return -1 '返回 -1 表示发生问题，VFB将会直接退出。
   
   Function = 60  '返回 排序号，控件在 IDE 中控件列表的先后位置，必须从2开始，主窗口 Form=0  Pointer=1 ，其它 2--n  从小到大排列
   
End Function
Function Edit_AddControls(cw As CWindow Ptr,hParent As HWND,IDC As ULong ,Caption As WString, x As Long, y As Long, w As Long, h As Long,WndProc As Any Ptr) As HWND Export '增加1个控件 
   '编辑：窗口刚被打开，需要新建，返回新建后的控件窗口句柄
   'cw      基于CWindow创建，这是当前窗口的 CWindow 指针
   'hParent 父窗口句柄
   'IDC     控件IDC号
   'Caption 控件标题
   'xywh    位置
   'WndProc 主窗口处理消息的函数地址(窗口消息回调函数)

   Function = cw->AddControl("LABEL", hParent, IDC, Caption, x, y, w, h, WS_CHILD, , , WndProc)

End Function

Function Edit_SetControlProperty(ByRef Control As clsControl, ByRef ColTool As ColToolType, ki As Long) As Long Export '设置控件属性
   '编辑：新创建控件、修改控件属性后，都调用1次
   'Control  窗口中的控件
   'ColTool  当前控件配置和属性
   'ki       被修改的属性索引，=0为全部
   Dim hWndControl As hWnd = Control.nHwnd
   Dim vv          As String, cvv As StringW, i As Long
   Dim As Long 预设i, 预设v
   For i = 1 To ColTool.plU
      vv  = Control.PVALUE(i) '值是 Utf8 格式
      cvv = Utf8toStringW(YF_Replace(vv, Chr(3, 1), vbCrLf))
      '先设置通用部分
      Select Case ColTool.ProList(i).uName
         Case "CAPTION"
            if ColTool.uName <> "STATUSBAR" Then
               SetWindowTextW hWndControl, cvv.WstrPtr
            End if
            Control.Caption = YF_Replace(vv, Chr(3, 1), vbCrLf)
         Case "ICON"
            'Dim pa  As WString * 266 = GetProRunFile(0, 4)
            'Dim svv As String, fvv As Long = InStr(vv, "|")
            'If fvv = 0 Then svv = vv Else svv = Left(vv, fvv -1)
            'pa &= "images\" & Utf8toStringW(svv)
            'Dim hIcon As HICON = LoadImageW(Null, pa, IMAGE_ICON, 0, 0, LR_DEFAULTSIZE Or LR_LOADFROMFILE)
            'If hIcon Then
            '   hIcon = W9SetWindowIcon(hWndControl, ICON_SMALL, hIcon)
            '   If hIcon Then DestroyIcon(hIcon)
            'End If
         Case "LEFT"
            If ki = i Then '只有控件才设置，主窗口不设置
               Control.nLeft = ValInt(vv)
               ResizeWindow hWndControl, DpiScaleI(Control.nLeft), DpiScaleI(Control.nTop)
            End If
         Case "TOP" '只有控件才设置，主窗口不设置
            If ki = i Then
               Control.nTop = ValInt(vv)
               ResizeWindow hWndControl, DpiScaleI(Control.nLeft), DpiScaleI(Control.nTop)
            End If
         Case "WIDTH"
            If ki = i And ColTool.Feature <> 4 Then
               Control.nWidth = ValInt(vv)
               ResizeWindow hWndControl,,, DpiScaleI(Control.nWidth), DpiScaleI(Control.nHeight)
            End If
         Case "HEIGHT"
            If ki = i And ColTool.Feature <> 4 Then
               Control.nHeight = ValInt(vv)
               ResizeWindow hWndControl,,, DpiScaleI(Control.nWidth), DpiScaleI(Control.nHeight)
            End If
         Case "CHILD"
         Case "MOUSEPOINTER"
         Case "FORECOLOR"
            Control.ForeColor = GetColorText(vv)
         Case "BACKCOLOR"
            Control.BackColor = GetColorText(vv)
         Case "TAG"
         Case "TAB"
         Case "ACCEPTFILES"
         Case "INDEX"
         Case "FONT"
            Dim tFont As HFONT = GetWinFontLog(vv)
            SendMessage hWndControl, WM_SETFONT, Cast(wParam, tFont), True
            Control.Font = vv
         Case "TOOLTIPBALLOON"
         Case "TOOLTIP"
            '==============     以上是公共设置，下面是每个控件私有设置    =================
         Case "FORECOLORHOT"
         Case "BACKCOLORHOT"
         Case "TEXTALIGN"
            Dim sy As UInteger = ValUInt(vv)
            Control.Style = (Control.Style And &HFF00FFFF) Or (sy Shl 16)
         Case "STYLE"
            Dim sy As UInteger = ValUInt(vv)
            Control.Style = (Control.Style And &H00FFFFFF) Or (sy Shl 24)
         Case "PREFIX"
            If UCase(vv) = "TRUE" Then Control.Style Or= &H4 Else Control.Style And= Not &H4
         Case "ELLIPSIS"
            If UCase(vv) = "TRUE" Then Control.Style Or= &H8 Else Control.Style And= Not &H8
         Case "ENABLED"
            If UCase(vv) = "TRUE" Then Control.Style Or= &H1 Else Control.Style And= Not &H1
         Case "VISIBLE"
            If UCase(vv) = "TRUE" Then Control.Style Or= &H2 Else Control.Style And= Not &H2
         Case "PRESETS" '
            预设i = i : 预设v = Val(vv)
      End Select
   Next
   
   If ki>0 And 预设v>0 Then
      Dim ii As Long, mi As Long, fi As Long, di As Long, bi As Long, ci As Long, ti As Long
      For ii = 1 To ColTool.plU
         Select Case ColTool.ProList(ii).uName
            Case "VICO"
               'mIco = ValInt(Control.PVALUE(ii))
            Case "FRAMECOLOR"
               fi = ii
               'mFrameColor = GetCodeColorGDIplue(GetColorText(Control.PVALUE(ii)))
            Case "MOUSEMOVE"
               mi = ii
            Case "MOUSEDOWN"
               di = ii
            Case "BACKCOLOR"
               bi = ii
            Case "FORECOLOR"
               ti = ii
            Case "ICOCOLOR"
               ci = ii
               'mIcoColor = GetCodeColorGDI(GetColorText(Control.PVALUE(ii)))
         End Select
      Next
      Select Case 预设v
         Case 0
         Case 1 ' 主要
            Control.ForeColor  = BGR(246, 250, 255) '文字色
            Control.PVALUE(ti) = "RGB(246,250,255)"
            Control.PVALUE(ci) = "SYS,25"          '图标色
            Control.PVALUE(fi) = "RGB(59,130,246)" '线框颜色
            Control.BackColor  = BGR(59, 130, 246)
            Control.PVALUE(bi) = "RGB(59,130,246)" '背景色
            Control.PVALUE(mi) = "RGB(79,143,247)" '移动颜色
            Control.PVALUE(di) = "RGB(55,122,231)" '按下颜色
         Case 2 ' 次要
            Control.ForeColor  = BGR(246, 250, 255) '文字色
            Control.PVALUE(ti) = "RGB(246,250,255)"
            Control.PVALUE(ci) = "SYS,25"          '图标色
            Control.PVALUE(fi) = "RGB(14,165,233)" '线框颜色
            Control.BackColor  = BGR(14, 165, 233)
            Control.PVALUE(bi) = "RGB(14,165,233)" '背景色
            Control.PVALUE(mi) = "RGB(39,174,235)" '移动颜色
            Control.PVALUE(di) = "RGB(13,155,218)" '按下颜色
         Case 3 ' 成功
            Control.ForeColor  = BGR(246, 250, 255) '文字色
            Control.PVALUE(ti) = "RGB(246,250,255)"
            Control.PVALUE(ci) = "SYS,25"         '图标色
            Control.PVALUE(fi) = "RGB(34,197,94)" '线框颜色
            Control.BackColor  = BGR(34, 197, 94)
            Control.PVALUE(bi) = "RGB(34,197,94)"  '背景色
            Control.PVALUE(mi) = "RGB(57,203,110)" '移动颜色
            Control.PVALUE(di) = "RGB(32,185,88)"  '按下颜色
         Case 4 ' 警告
            Control.ForeColor  = BGR(246, 250, 255) '文字色
            Control.PVALUE(ti) = "RGB(246,250,255)"
            Control.PVALUE(ci) = "SYS,25"          '图标色
            Control.PVALUE(fi) = "RGB(245,158,11)" '线框颜色
            Control.BackColor  = BGR(245, 158, 11)
            Control.PVALUE(bi) = "RGB(245,158,11)" '背景色
            Control.PVALUE(mi) = "RGB(246,168,36)" '移动颜色
            Control.PVALUE(di) = "RGB(230,148,10)" '按下颜色
         Case 5 ' 危险
            Control.ForeColor  = BGR(246, 250, 255) '文字色
            Control.PVALUE(ti) = "RGB(246,250,255)"
            Control.PVALUE(ci) = "SYS,25"         '图标色
            Control.PVALUE(fi) = "RGB(239,68,68)" '线框颜色
            Control.BackColor  = BGR(239, 68, 68)
            Control.PVALUE(bi) = "RGB(239,68,68)" '背景色
            Control.PVALUE(mi) = "RGB(241,87,87)" '移动颜色
            Control.PVALUE(di) = "RGB(224,64,64)" '按下颜色
         Case 6 ' 重要
            Control.ForeColor  = BGR(246, 250, 255) '文字色
            Control.PVALUE(ti) = "RGB(246,250,255)"
            Control.PVALUE(ci) = "SYS,25"          '图标色
            Control.PVALUE(fi) = "RGB(236,72,153)" '线框颜色
            Control.BackColor  = BGR(236, 72, 153)
            Control.PVALUE(bi) = "RGB(236,72,153)" '背景色
            Control.PVALUE(mi) = "RGB(238,91,163)" '移动颜色
            Control.PVALUE(di) = "RGB(221,67,143)" '按下颜色
         Case 7 ' 特别
            Control.ForeColor  = BGR(246, 250, 255) '文字色
            Control.PVALUE(ti) = "RGB(246,250,255)"
            Control.PVALUE(ci) = "SYS,25"          '图标色
            Control.PVALUE(fi) = "RGB(168,85,247)" '线框颜色
            Control.BackColor  = BGR(168, 85, 247)
            Control.PVALUE(bi) = "RGB(168,85,247)"  '背景色
            Control.PVALUE(mi) = "RGB(177,102,248)" '移动颜色
            Control.PVALUE(di) = "RGB(157,80,232)"  '按下颜色
         Case 8 ' 灰色
            Control.ForeColor  = BGR(246, 250, 255) '文字色
            Control.PVALUE(ti) = "RGB(246,250,255)"
            Control.PVALUE(ci) = "SYS,25"           '图标色
            Control.PVALUE(fi) = "RGB(100,116,139)" '线框颜色
            Control.BackColor  = BGR(100, 116, 139)
            Control.PVALUE(bi) = "RGB(100,116,139)" '背景色
            Control.PVALUE(mi) = "RGB(116,130,151)" '移动颜色
            Control.PVALUE(di) = "RGB(94,109,130)"  '按下颜色
         Case 9 ' 线框主要
            Control.ForeColor  = BGR(59, 130, 246) '文字色
            Control.PVALUE(ti) = "RGB(59,130,246)"
            Control.PVALUE(ci) = "SYS,25"          '图标色
            Control.PVALUE(fi) = "RGB(59,130,246)" '线框颜色
            Control.BackColor  = GetColorText("SYS,25")
            Control.PVALUE(bi) = "SYS,25"           '背景色
            Control.PVALUE(mi) = "RGB(231,238,250)" '移动颜色
            Control.PVALUE(di) = "RGB(204,218,244)" '按下颜色
         Case 10 ' 线框次要
            Control.ForeColor  = BGR(14, 165, 233) '文字色
            Control.PVALUE(ti) = "RGB(14,165,233)"
            Control.PVALUE(ci) = "SYS,25"          '图标色
            Control.PVALUE(fi) = "RGB(14,165,233)" '线框颜色
            Control.BackColor  = GetColorText("SYS,25")
            Control.PVALUE(bi) = "SYS,25"           '背景色
            Control.PVALUE(mi) = "RGB(223,239,246)" '移动颜色
            Control.PVALUE(di) = "RGB(188,220,235)" '按下颜色
         Case 11 ' 线框成功
            Control.ForeColor  = BGR(42, 199, 100) '文字色
            Control.PVALUE(ti) = "RGB(42,199,100)"
            Control.PVALUE(ci) = "SYS,25"          '图标色
            Control.PVALUE(fi) = "RGB(42,199,100)" '线框颜色
            Control.BackColor  = GetColorText("SYS,25")
            Control.PVALUE(bi) = "SYS,25"           '背景色
            Control.PVALUE(mi) = "RGB(223,240,230)" '移动颜色
            Control.PVALUE(di) = "RGB(184,218,198)" '按下颜色
         Case 12 ' 线框警告
            Control.ForeColor  = BGR(245, 182, 76) '文字色
            Control.PVALUE(ti) = "RGB(245,182,76)"
            Control.PVALUE(ci) = "SYS,25"          '图标色
            Control.PVALUE(fi) = "RGB(245,182,76)" '线框颜色
            Control.BackColor  = GetColorText("SYS,25")
            Control.PVALUE(bi) = "SYS,25"           '背景色
            Control.PVALUE(mi) = "RGB(250,241,226)" '移动颜色
            Control.PVALUE(di) = "RGB(244,224,194)" '按下颜色
         Case 13 ' 线框危险
            Control.ForeColor  = BGR(240, 88, 88) '文字色
            Control.PVALUE(ti) = "RGB(240,88,88)"
            Control.PVALUE(ci) = "SYS,25"         '图标色
            Control.PVALUE(fi) = "RGB(240,88,88)" '线框颜色
            Control.BackColor  = GetColorText("SYS,25")
            Control.PVALUE(bi) = "SYS,25"           '背景色
            Control.PVALUE(mi) = "RGB(249,232,232)" '移动颜色
            Control.PVALUE(di) = "RGB(242,206,206)" '按下颜色
         Case 14 ' 线框重要
            Control.ForeColor  = BGR(236, 72, 153) '文字色
            Control.PVALUE(ti) = "RGB(236,72,153)"
            Control.PVALUE(ci) = "SYS,25"          '图标色
            Control.PVALUE(fi) = "RGB(236,72,153)" '线框颜色
            Control.BackColor  = GetColorText("SYS,25")
            Control.PVALUE(bi) = "SYS,25"           '背景色
            Control.PVALUE(mi) = "RGB(248,231,240)" '移动颜色
            Control.PVALUE(di) = "RGB(235,200,218)" '按下颜色
         Case 15 ' 线框特别
            Control.ForeColor  = BGR(168, 85, 247) '文字色
            Control.PVALUE(ti) = "RGB(168,85,247)"
            Control.PVALUE(ci) = "SYS,25"          '图标色
            Control.PVALUE(fi) = "RGB(168,85,247)" '线框颜色
            Control.BackColor  = GetColorText("SYS,25")
            Control.PVALUE(bi) = "SYS,25"           '背景色
            Control.PVALUE(mi) = "RGB(240,232,248)" '移动颜色
            Control.PVALUE(di) = "RGB(222,206,239)" '按下颜色
         Case 16 ' 线框灰色
            Control.ForeColor  = BGR(30, 41, 59) '文字色
            Control.PVALUE(ti) = "RGB(30,41,59)"
            Control.PVALUE(ci) = "SYS,25"        '图标色
            Control.PVALUE(fi) = "RGB(30,41,59)" '线框颜色
            Control.BackColor  = GetColorText("SYS,22")
            Control.PVALUE(bi) = "SYS,22"           '背景色
            Control.PVALUE(mi) = "RGB(229,230,232)" '移动颜色
            Control.PVALUE(di) = "RGB(198,200,204)" '按下颜色
         Case 17 ' 浅色主要
            Control.ForeColor  = BGR(59, 130, 246) '文字色
            Control.PVALUE(ti) = "RGB(59,130,246)"
            Control.PVALUE(ci) = "SYS,25" '图标色
            Control.PVALUE(fi) = "SYS,25" '线框颜色
            Control.BackColor  = BGR(231, 238, 250)
            Control.PVALUE(bi) = "RGB(231,238,250)" '背景色
            Control.PVALUE(mi) = "RGB(204,218,244)" '移动颜色
            Control.PVALUE(di) = "RGB(231,238,250)" '按下颜色
         Case 18 ' 浅色次要
            Control.ForeColor  = BGR(14, 165, 233) '文字色
            Control.PVALUE(ti) = "RGB(14,165,233)"
            Control.PVALUE(ci) = "SYS,25" '图标色
            Control.PVALUE(fi) = "SYS,25" '线框颜色
            Control.BackColor  = BGR(223, 239, 246)
            Control.PVALUE(bi) = "RGB(223,239,246)" '背景色
            Control.PVALUE(mi) = "RGB(188,220,235)" '移动颜色
            Control.PVALUE(di) = "RGB(223,239,246)" '按下颜色
         Case 19 ' 浅色成功
            Control.ForeColor  = BGR(42, 199, 100) '文字色
            Control.PVALUE(ti) = "RGB(42,199,100)"
            Control.PVALUE(ci) = "SYS,25" '图标色
            Control.PVALUE(fi) = "SYS,25" '线框颜色
            Control.BackColor  = BGR(223, 240, 230)
            Control.PVALUE(bi) = "RGB(223,240,230)" '背景色
            Control.PVALUE(mi) = "RGB(184,218,198)" '移动颜色
            Control.PVALUE(di) = "RGB(223,240,230)" '按下颜色
         Case 20 ' 浅色警告
            Control.ForeColor  = BGR(245, 182, 76) '文字色
            Control.PVALUE(ti) = "RGB(245,182,76)"
            Control.PVALUE(ci) = "SYS,25" '图标色
            Control.PVALUE(fi) = "SYS,25" '线框颜色
            Control.BackColor  = BGR(250, 241, 226)
            Control.PVALUE(bi) = "RGB(250,241,226)" '背景色
            Control.PVALUE(mi) = "RGB(244,224,194)" '移动颜色
            Control.PVALUE(di) = "RGB(250,241,226)" '按下颜色
         Case 21 ' 浅色危险
            Control.ForeColor  = BGR(240, 88, 88) '文字色
            Control.PVALUE(ti) = "RGB(240,88,88)"
            Control.PVALUE(ci) = "SYS,25" '图标色
            Control.PVALUE(fi) = "SYS,25" '线框颜色
            Control.BackColor  = BGR(249, 232, 232)
            Control.PVALUE(bi) = "RGB(249,232,232)" '背景色
            Control.PVALUE(mi) = "RGB(242,206,206)" '移动颜色
            Control.PVALUE(di) = "RGB(249,232,232)" '按下颜色
         Case 22 ' 浅色重要
            Control.ForeColor  = BGR(236, 72, 153) '文字色
            Control.PVALUE(ti) = "RGB(236,72,153)"
            Control.PVALUE(ci) = "SYS,25" '图标色
            Control.PVALUE(fi) = "SYS,25" '线框颜色
            Control.BackColor  = BGR(248, 231, 240)
            Control.PVALUE(bi) = "RGB(248,231,240)" '背景色
            Control.PVALUE(mi) = "RGB(235,200,218)" '移动颜色
            Control.PVALUE(di) = "RGB(248,231,240)" '按下颜色
         Case 23 ' 浅色特别
            Control.ForeColor  = BGR(168, 85, 247) '文字色
            Control.PVALUE(ti) = "RGB(168,85,247)"
            Control.PVALUE(ci) = "SYS,25" '图标色
            Control.PVALUE(fi) = "SYS,25" '线框颜色
            Control.BackColor  = BGR(240, 232, 248)
            Control.PVALUE(bi) = "RGB(240,232,248)" '背景色
            Control.PVALUE(mi) = "RGB(222,206,239)" '移动颜色
            Control.PVALUE(di) = "RGB(240,232,248)" '按下颜色
         Case 24 ' 浅色灰色
            Control.ForeColor  = BGR(30, 41, 59) '文字色
            Control.PVALUE(ti) = "RGB(30,41,59)"
            Control.PVALUE(ci) = "SYS,25" '图标色
            Control.PVALUE(fi) = "SYS,25" '线框颜色
            Control.BackColor  = BGR(229, 230, 232)
            Control.PVALUE(bi) = "RGB(229,230,232)" '背景色
            Control.PVALUE(mi) = "RGB(198,200,204)" '移动颜色
            Control.PVALUE(di) = "RGB(229,230,232)" '按下颜色
            
      End Select
      Control.PVALUE(预设i) = wStrToUtf8("0 - 控件预设选择")
   End If
   Function = 0
End Function

Function Edit_ControlPropertyAlter(hWndForm As hWnd, hWndList As hWnd, nType As Long, value As String, default As String, AllList As String, nName As String, FomName As String) As Long Export ' 控件属性修改
   '字符全部是UTF8 编辑：用户点击窗口属性，修改属性时，1--6由EXE处理，7 或其它由本DLL处理
   'hWndForm   EXE 主窗口句柄
   'hWndList   控件属性显示窗口句柄（是List控件）
   'nType      类型，由 Attribute.ini 里设置，7 或其它由本DLL处理
   'value      当前的值
   'default    默认值，由 Attribute.ini 里设置
   'AllList    所有值，由 Attribute.ini 里设置
   Select Case nType '这里根据需要编写
      Case 100
         Dim aa As StyleFormType
         'aa.hWndForm = hWndForm
         'aa.hWndList = hWndList
         'aa.nType = nType
         'aa.value = @value
         'aa.default = @default
         'aa.AllList = @AllList
         'aa.Rvalue = value
         'aa.nName = nName : aa.FomName = FomName '当前被编辑的控件名和窗口名
         'StyleForm.Show hWndForm, True, Cast(Integer, @aa)
         value    = aa.Rvalue
         Function = len(value)
         
   End Select
End Function
Function Edit_OnPaint(nDc As HDC, Control As clsControl, ColTool As ColToolType, WinCc As Long, nFile As Const WString) As Long Export '描绘控件
   '编辑：当被刷新窗口，需要重绘控件时，窗口和实控件由系统绘画，不需要我们在这里处理，虚拟控件必须由此画出来。
   'nDc      目标DC，是内存DC，画在这个DC里。所有控件画完后才输出到窗口显示。一般画虚拟控件，真实控件不需要画。
   'Control  窗口中的控件
   'ColTool  当前控件配置和属性
   'WinCc    主窗口底色，不是本控件底色
   'nFile    当前工程主文件名，带文件夹，用来提取路径用。
   '返回非0  将会立即结束描绘操作，就是在此之后的控件就不会画了。按照最底层的控件先画。
   
   '样式结构：&H01020304  01主样式 02对齐 03 04 选项 &H1=允许 &H2=显示 &H4=前缀 &H8=省略号
   Dim gg As yGDI = yGDI(nDc, 0, DpiScaleI(Control.nLeft -10), DpiScaleI(Control.nTop -10), DpiScaleI(Control.nWidth + 20) + 1, DpiScaleI(Control.nHeight + 20) + 1)
   Dim As Long x,y,w,h
    x = 10 : y = 10 : w = Control.nWidth : h = Control.nHeight '  Control.nLeft   Control.nTop
   Dim BColor      As Long = GetCodeColorGDIplue(Control.BackColor) '背景色
   Dim fColor      As Long = GetCodeColorGDI(Control.ForeColor)     '前景色
   Dim mFrameColor As Long, mRounded As Long, mIco As String, IcoSize As Long, IcoPos As Long, mshadowColor As Long, mshadowV As Long
   
   Dim ii As Long, mIcoColor As Long, FrameWidth As Long
   For ii = 1 To ColTool.plU
      Select Case ColTool.ProList(ii).uName
         Case "ROUNDED"
            mRounded = ValInt(Control.PVALUE(ii))
         Case "ICOSIZE"
            IcoSize = ValInt(Control.PVALUE(ii))
         Case "ICOPOS"
            IcoPos = ValInt(Control.PVALUE(ii))
         Case "FRAMEWIDTH"
            FrameWidth = ValInt(Control.PVALUE(ii))
         Case "VICO"
            mIco = Control.PVALUE(ii)
         Case "是否属性"
            Dim a As Long = IIf(UCase(Control.PVALUE(ii)) = "TRUE", -1, 0)
         Case "FRAMECOLOR"
            mFrameColor = GetCodeColorGDIplue(GetColorText(Control.PVALUE(ii)))
         Case "ICOCOLOR"
            mIcoColor = GetCodeColorGDIplue(GetColorText(Control.PVALUE(ii)))
         Case "SHCOLOR"
            mshadowColor = GetCodeColorGDIplue(GetColorText(Control.PVALUE(ii)))
         Case "SHADOW"
            mshadowV = ValInt(Control.PVALUE(ii))
      End Select
   Next
   gg.Dpi = 1
   Dim dpi As Single = DpiScaleF(1)
   x *= dpi
   y *= dpi
   w *= dpi
   h *= dpi
   
   Dim cc  As Long, p As Long
   If (Control.Style And &H1) = 0 Then BColor = &HFFD2D2D2
   If ((Control.Style And &HFF000000) Shr 24) = 1 And FrameWidth > 0 Then
      If  mshadowColor<>0 And mshadowV>0  Then
         gg.GpBrush 0
         For i As Long = 9 To 1 Step -1
            gg.GpPen i*mshadowV, (mshadowColor And &H00FFFFFF) Or (((10 - i) * 2) Shl 24)
            gg.GpDrawCircleFrame x+FrameWidth *dpi / 2, y+FrameWidth *dpi / 2, Control.nWidth *dpi - FrameWidth *dpi, Control.nHeight *dpi - FrameWidth *dpi, mRounded, mRounded
         Next
      End If
      gg.gpBrush BColor
      If (Control.Style And &H1) = 0 Then gg.GpPen 1, &HFFA5A5A5 Else gg.gpPen FrameWidth *dpi, mFrameColor
      gg.gpDrawCircleFrame x+FrameWidth *dpi / 2, y+FrameWidth *dpi / 2, Control.nWidth *dpi - FrameWidth *dpi, Control.nHeight *dpi - FrameWidth *dpi, mRounded, mRounded
   Else
      If mshadowColor<>0 And mshadowV>0  Then
         gg.GpBrush 0
         For i As Long = 9 To 1 Step -1
            gg.GpPen i*mshadowV, (mshadowColor And &H00FFFFFF) Or (((10 - i) * 2) Shl 24)
            gg.GpDrawCircleFrame x, y, Control.nWidth *dpi, Control.nHeight *dpi, mRounded, mRounded
         Next
      End If
      gg.gpBrush BColor
   If (Control.Style And &H1) = 0 Then gg.GpPen 1, &HFFA5A5A5 Else gg.gpPen 0, 0
      gg.gpDrawCircleFrame x, y, Control.nWidth *dpi, Control.nHeight *dpi, mRounded, mRounded '   Control.nLeft*dpi  Control.nTop*dpi,
   End If
   
   
   If (Control.Style And &H1) = 0 Then fColor = &H969696
   If fColor <> -1 Then gg.SetColor fColor
   Dim wszText As StringW
   wszText = Utf8toStringW(Control.Caption)
   'Windows使用带有dt_wordbreak和dt_expandtabs参数的drawtext绘制带有ss_left、cc_center和ss_right样式的标签。其他样式必须使用dt_单线，而不是换行。
   
   Dim As Long lWrapMode = DT_SINGLELINE
   Dim As Long lFormat, tx, ty, tw, th, ww = Control.nWidth *dpi, hh = Control.nHeight *dpi
   Dim pvv(5) As String, ff As Long, zz As String = Control.Font
   For i As Long = 0 To 5
      ff = InStr(zz, ",")
      if ff = 0 then
         pvv(i) = Trim(zz)
         exit for
      End If
      pvv(i) = Trim(.left(zz, ff -1))
      zz     = Mid(zz, ff + 1)
   next
   If ValInt(pvv(1)) = 0 Then pvv(1) = "9"
   If Len(pvv(0)) = 0    Then pvv(0) = "SimSun" '宋体
   gg.Font(Utf8toStringW(pvv(0)), ValInt(pvv(1)) *dpi, ValInt(pvv(2)), ValInt(pvv(3)), ValInt(pvv(4)), ValInt(pvv(5)))
   Dim twh As SIZE, iwh As Long = IcoSize *dpi
   If LenW(wszText) Then GetTextExtentPoint32W gg.m_Dc, wszText.WStr, LenW(wszText), @twh
   gg.dpi = 1
   If Len(mIco) Then '有图标
      If LenW(wszText) Then
         If IcoPos = 1 Then
            tw = IIf(twh.cx > iwh, twh.cx, iwh)
            th = twh.CY + iwh + 3 *dpi
         Else
            tw = twh.Cx + iwh + 1 *dpi
            th = IIf(twh.CY > iwh, twh.CY, iwh)
         End If
      Else
         tw = iwh
         th = iwh
      End If
   Else
      iwh = 0
      tw  = twh.cx
      th  = twh.CY
   End If
   
   
   
   lFormat = DT_CENTER Or DT_VCENTER
   Select Case (Control.Style And &H00FF0000) Shr 16
      Case 7 '下居中
         tx = (ww - tw) / 2 : ty = hh - th + 3 *dpi
      Case 6 '下左对齐
         tx = 2 *dpi : ty = hh - th + 3 *dpi
      Case 8 ' 下右对齐
         tx = ww - tw -3 *dpi : ty = hh - th + 3 *dpi
      Case 4 '置中
         tx = (ww - tw) / 2 : ty = (hh - th) / 2
      Case 3 '中左对齐
         tx = 2 *dpi : ty = (hh - th) / 2
      Case 5 '中右对齐
         tx = ww - tw -3 *dpi : ty = (hh - th) / 2
      Case 1 '居中
         tx = (ww - tw) / 2 : ty = 2 *dpi
      Case 0 ' 左对齐
         tx = 2 *dpi : ty = 2 *dpi
      Case 2 '右对齐
         tx = ww - tw -3 *dpi : ty = 2 *dpi
   End Select
   lFormat Or= DT_NOPREFIX
   lFormat Or= DT_WORD_ELLIPSIS
   lFormat = lFormat Or lWrapMode Or DT_EXPANDTABS
   'tx      += Control.nLeft *dpi
   'ty      += Control.nTop *dpi
   Dim As Long itx, ity, wtx, wty
   Select Case IcoPos '图标和文字的位置关系 0 - 左图右字,1 - 上图下字,2 - 左图右字下
      Case 0
         itx = tx : ity = (th - iwh) / 2      + ty
         wtx = tx + iwh : wty = (th - twh.CY) / 2 + ty
         If iwh Then wtx += 3 *dpi
      Case 1
         itx = (tw - iwh)    / 2 + tx : ity = ty
         wtx = (tw - twh.Cx) / 2 + tx : wty = ty + iwh + 1 *dpi
      Case Else
         itx = tx + twh.cx : ity = (th - iwh) / 2 + ty
         If twh.cx Then itx += 3 *dpi
         wtx = tx : wty = (th - twh.CY) / 2 + ty
   End Select
   If Len(mIco) Then '有图标
      gg.GpDrawVectorIcon(x+itx, y+ity, iwh, iwh, mIco, IIf(mIcoColor <> 0, Hex(mIcoColor), Hex(ColorGdiToGDIplue(fColor)))) ' Control.nLeft *dpi +   Control.nTop *dpi +
   End If
   gg.SetColor fColor
   gg.DrawTexts x+wtx, y+wty, twh.cx, twh.CY, wszText, lFormat '     Control.nLeft *dpi +   Control.nTop *dpi +
   
   gg.dpi = dpi '必须还原，不然后会影响到后面虚拟控件
   'Select Case (Control.Style And &H00FF0000) Shr 16
   '   Case 7 '下居中
   '      lFormat = DT_CENTER Or DT_BOTTOM
   '   Case 6 '下左对齐
   '      lFormat = DT_LEFT Or DT_BOTTOM
   '   Case 8 ' 下右对齐
   '      lFormat = DT_RIGHT Or DT_BOTTOM
   '   Case 4 '置中
   '      lFormat = DT_CENTER Or DT_VCENTER
   '   Case 3 '中左对齐
   '      lFormat = DT_LEFT Or DT_VCENTER
   '   Case 5 '中右对齐
   '      lFormat = DT_RIGHT Or DT_VCENTER
   '   Case 1 '居中
   '      lFormat   = DT_CENTER Or DT_TOP
   '      lWrapMode = DT_WORDBREAK
   '   Case 0 ' 左对齐
   '      lFormat   = DT_LEFT Or DT_TOP
   '      lWrapMode = DT_WORDBREAK
   '   Case 2 '右对齐
   '      lFormat   = DT_RIGHT Or DT_TOP
   '      lWrapMode = DT_WORDBREAK
   'End Select
   'lFormat Or= DT_NOPREFIX
   'lFormat Or= DT_WORD_ELLIPSIS
   'lFormat = lFormat Or lWrapMode Or DT_EXPANDTABS
   'Dim evv() As String
   'vbSplit(Control.Font, ",", evv())
   'ReDim Preserve evv(5)
   'evv(0) = YF_Replace(evv(0), StringWtoUtf8(WStr("微软雅黑")), "Microsoft YaHei") '为了在英文系统中可以正常显示，必须把中文字体名换英文
   'evv(0) = YF_Replace(evv(0), StringWtoUtf8(WStr("宋体")), "SimSun")
   'evv(0) = YF_Replace(evv(0), StringWtoUtf8(WStr("黑体")), "SimHei")
   'evv(0) = YF_Replace(evv(0), StringWtoUtf8(WStr("新宋体")), "NSimSun")
   'evv(0) = YF_Replace(evv(0), StringWtoUtf8(WStr("仿宋")), "FangSong")
   'evv(0) = YF_Replace(evv(0), StringWtoUtf8(WStr("楷体")), "KaiTi")
   'evv(0) = YF_Replace(evv(0), StringWtoUtf8(WStr("微软正黑")), "Microsoft JhengHei")
   'evv(0) = YF_Replace(evv(0), StringWtoUtf8(WStr("隶书")), "LiSu")
   'evv(0) = YF_Replace(evv(0), StringWtoUtf8(WStr("幼圆")), "YouYuan")
   'evv(0) = YF_Replace(evv(0), StringWtoUtf8(WStr("华文细黑")), "STXihei")
   'evv(0) = YF_Replace(evv(0), StringWtoUtf8(WStr("华文行楷")), "STXingkai")
   'evv(0) = YF_Replace(evv(0), StringWtoUtf8(WStr("华文新魏")), "STXinwei") '已经尽力了，其它字体就无法预料了。
   'gg.Font Utf8toStringW(evv(0)), ValInt(evv(1)), ValInt(evv(2)), ValInt(evv(3)), ValInt(evv(4)), ValInt(evv(5))
   'gg.DrawTextS Control.nLeft + 2, Control.nTop + 2, Control.nWidth -4, Control.nHeight -4, wszText, lFormat
   
   Function = 0
End Function
Function Compile_ExplainControl(Control As clsControl, ColTool As ColToolType, ProWinCode As String, ussl() As String, ByRef IDC As Long, DECLARESdim As String, Form_clName as String, nFile As String) as Long Export '解释控件，制造创建控件和事件的代码
   '编译：解释控件 ，注意：编译处理字符全部为 UTF8 编码。Control和ColTool里的是 A字符。
   'Control      窗口中的控件
   'ColTool      当前控件配置和属性
   'ProWinCode   处理后的窗口代码，最初由窗口加载窗口模板处理，然后分发给其它控件。填充处理
   'ussl()       已特殊处理过的用户写的窗口代码，主要用来识辨事件
   'IDC          控件IDC，每个控件唯一，VFB自动累计1，我们代码也可以累计
   'DECLARESdim  全局变量定义，整个工程的定义都在此处
   'Form_clName  主窗口类名，最初由窗口设置，方便后面控件使用。
   'nFile        窗口文件名，用在事件调用注释，出错时可以提示源文件地方，避免提示临时文件。
   
   
   '创建控件 ------------------------------
   Dim ii As Long
   Dim As String clClName, clName, clStyle, clExStyle, clPro
   Dim As Long   否允许, 否显示
   
   Dim As Long clType '为了解释代码里用，>=100 为虚拟控件  100=LABEL 1=TEXT
   clName = Control.nName
   If Control.Index > -1 Then clName &= "(" & Control.Index & ")"
   clClName = "LABEL"
   clType   = 100
   
   For ii = 1 To ColTool.plU
      ExplainControlPublic(Form_clName, Control, clName, ii, ColTool.ProList(ii).uName, clType, clStyle, clExStyle, clPro, ProWinCode) '处理公共部分，已处理返回0，未处理返回非0
      Select Case ColTool.ProList(ii).uName
            'Case "NAME"  '名称\1\用来代码中识别对象的名称
            'Case "INDEX"  '数组索引\0\控件数组中的控件位置的索引数字。值小于零表示不是控件数组
            'Case "CAPTION"  '文本\1\显示的文本\Label\
            'Case "TEXT"  '文本\1\显示的文本\Label\
         Case "ENABLED" '允许\2\创建控件时最初是否允许操作。\True\True,False
            If UCase(Control.PVALUE(ii)) <> "TRUE" Then 否允许 = True
         Case "VISIBLE" '显示\2\创建控件时最初是显示或隐藏。\True\True,False
            If UCase(Control.PVALUE(ii)) <> "TRUE" Then 否显示 = True
            'Case "FORECOLOR"  '文字色\3\用于在对象中显示文本和图形的前景色。\SYS,8\
            'Case "BACKCOLOR"  '背景色\3\用于在对象中显示文本和图形的背景色。\SYS,15\
            'Case "FONT"  '字体\4\用于此对象的文本字体。\微软雅黑,9,0\
            'Case "LEFT"  '位置X\0\左边缘和父窗口的左边缘之间的距离。自动响应DPI缩放\0\
            'Case "TOP"  '位置Y\0\内部上边缘和父窗口的顶部边缘之间的距离。自动响应DPI缩放\0\
            'Case "WIDTH"  '宽度\0\窗口宽度，100%DPI时的像素单位，自动响应DPI缩放。\100\
            'Case "HEIGHT"  '高度\0\窗口高度，100%DPI时的像素单位，自动响应DPI缩放。\20\
            'Case "LAYOUT"
            'Case "MOUSEPOINTER"  '鼠标指针\2\鼠标在窗口上的形状\0 - 默认\0 - 默认,1 - 后台运行,2 - 标准箭头,3 - 十字光标,4 - 箭头和问号,5 - 文本工字光标,6 - 不可用禁止圈,7 - 移动,8 - 双箭头↙↗,9 - 双箭头↑↓,10 - 双箭头向↖↘,11 - 双箭头←→,12 - 垂直箭头,13 - 沙漏,14 - 手型
            'Case "TAG"  '附加\1\私有自定义文本与控件关联。\\
            'Case "TAB"  '导航\2\当用户按下TAB键时可以接收键盘焦点。\False\True,False
            'Case "TOOLTIP"  '提示\1\一个提示，当鼠标光标悬停在控件时显示它。\\
            'Case "TOOLTIPBALLOON"  '气球样式\2\一个气球样式显示工具提示。\False\True,False
            'Case "ACCEPTFILES"  '拖放\2\窗口是否接受拖放文件。\False\True,False
            '==============     以上是公共设置，下面是每个控件私有设置    =================
         Case "STYLE" '样式\2\指示控件边界的外观和行为。\0 - 无边框\0 - 无边框,1 - 细边框,2 - 半边框,3 - 凹边框,4 - 凸边框
            Dim sy As UInteger = ValUInt(Control.pValue(ii))
            clPro &= "      fp->Style = (fp->Style And &H00FFFFFF) Or (Cast(UInteger," & sy & ") Shl 24)" & vbCrLf
         Case "TEXTALIGN" '对齐\2\将在控件上显示的文本的对齐方式。\0 - 左对齐\0 - 左对齐,1 - 居中,2 - 右对齐,3 - 中左对齐,4 - 置中,5 - 中右对齐,6 - 下左对齐,7 - 下居中,8 - 下右对齐
            Dim sy As UInteger = ValUInt(Control.pValue(ii))
            If sy > 8 Then sy = 8
            clPro &= "      fp->Style = (fp->Style And &HFF00FFFF) Or (Cast(UInteger," & sy & ") Shl 16)" & vbCrLf
         Case "ROUNDED"
            clPro &= "      This." & clName & ".Rounded = " & ValInt(Control.PVALUE(ii)) & vbCrLf
         Case "ICOPOS"
            clPro &= "      This." & clName & ".IcoPos = " & ValInt(Control.PVALUE(ii)) & vbCrLf
         Case "ICOSIZE"
            clPro &= "      This." & clName & ".IcoSize = " & ValInt(Control.PVALUE(ii)) & vbCrLf
         Case "FRAMEWIDTH"
            clPro &= "      This." & clName & ".FrameWidth = " & ValInt(Control.PVALUE(ii)) & vbCrLf
         Case "FRAMECOLOR"
            clPro &= "      This." & clName & ".FrameColorGDIplue = GetCodeColorGDIplue(&H" & Hex(GetColorText(Control.PVALUE(ii)), 8) & ",GetSysColor(COLOR_BTNTEXT))" & vbCrLf
         Case "MOUSEMOVE"
            clPro &= "      This." & clName & ".MouseMoveColorGDIplue = GetCodeColorGDIplue(&H" & Hex(GetColorText(Control.PVALUE(ii)), 8) & ",GetSysColor(COLOR_BTNTEXT))" & vbCrLf
         Case "MOUSEDOWN"
            clPro &= "      This." & clName & ".MouseDownColorGDIplue = GetCodeColorGDIplue(&H" & Hex(GetColorText(Control.PVALUE(ii)), 8) & ",GetSysColor(COLOR_BTNTEXT))" & vbCrLf
         Case "VICO"
            clPro &= "      This." & clName & ".VIco = """ & Control.PVALUE(ii) & """" & vbCrLf
         Case "ICOCOLOR"
            Dim cc As Long = GetCodeColorGDIplue(GetColorText(Control.PVALUE(ii)))
            If cc <> 0 Then clPro &= "      This." & clName & ".vIcoColor = """ & Hex(cc) & """" & vbCrLf
         Case "SHCOLOR"
            clPro &= "      This." & clName & ".shadowColorGDIplue = GetCodeColorGDIplue(&H" & Hex(GetColorText(Control.PVALUE(ii)), 8) & ",GetSysColor(COLOR_BTNTEXT))" & vbCrLf
         Case "SHADOW"
            clPro &= "      This." & clName & ".Shadow = " & ValInt(Control.PVALUE(ii)) & vbCrLf
            
      End Select
   Next
   
   Dim CaptionTxt As String = GetTextToOutText(Control.Caption) '为编译输出文本转换输出文本，可能是多国语言，转换为多国语言字符
   Dim CONTROL_CODExx As String
   CONTROL_CODExx &= "   fp->VrControls = new FormControlsPro_TYPE '" & StringWtoUtf8(WStr("创建虚拟控件链表")) & vbCrLf
   CONTROL_CODExx &= "   fp = fp->VrControls" & vbCrLf
   CONTROL_CODExx &= "   If fp Then "         & vbCrLf
   CONTROL_CODExx &= "      This."            & clName & ".hWndForm = hWnd " & vbCrLf
   CONTROL_CODExx &= "      fp->hWndParent = hWnd" & vbCrLf
   CONTROL_CODExx &= "      fp->Index = "       & Control.Index & vbCrLf
   CONTROL_CODExx &= "      fp->IDC = "         & IDC           & vbCrLf
   CONTROL_CODExx &= "      fp->nText = "     & CaptionTxt & vbCrLf
   CONTROL_CODExx &= "      fp->ControlType = " & clType & vbCrLf
   CONTROL_CODExx &= "      This." & clName & ".IDC =" & IDC & vbCrLf
   If 否允许 Then CONTROL_CODExx &= "      This." & clName & ".Enabled = False" & vbCrLf
   If 否显示 Then CONTROL_CODExx &= "      This." & clName & ".Visible = False" & vbCrLf
   CONTROL_CODExx &= clPro
   CONTROL_CODExx &= "   End IF" & vbCrLf
   Insert_code(ProWinCode, "'[Create control]", CONTROL_CODExx)
   
   
   '事件处理 ------------------------------
   Dim VIRTUAL_CONTROL_EVENTS As String
   VIRTUAL_CONTROL_EVENTS &= "      " & Form_clName & "." & clName & ".hWndForm = hWndForm " & vbCrLf
   VIRTUAL_CONTROL_EVENTS &= "       If wMsg = WM_TIMER Then " & vbCrLf
   VIRTUAL_CONTROL_EVENTS &= "          If wParam = "          & IDC & " Then " & vbCrLf
   VIRTUAL_CONTROL_EVENTS &= "          "         & Form_clName      & "."      & clName & ".MsgProcedure(hWndForm,wMsg,wParam,lParam)" & vbCrLf
   VIRTUAL_CONTROL_EVENTS &= "           End If " & vbCrLf
   VIRTUAL_CONTROL_EVENTS &= "       Else "       & vbCrLf
   VIRTUAL_CONTROL_EVENTS &= "          If "      & Form_clName & "." & clName & ".HitTest(xPos,yPos) Then" & vbCrLf
   VIRTUAL_CONTROL_EVENTS &= "               "    & Form_clName & "." & clName & ".MsgProcedure(hWndForm,wMsg,wParam,lParam)" & vbCrLf
   
   For ii = 1 To ColTool.elU
      Dim sim As String '事件函数名组合
      sim = " " & UCase(Form_clName & "_" & Control.nName & "_" & ColTool.EveList(ii).sName) & "("
      Dim ff As Long
      for fi As Long = 0 To UBound(ussl)
         If Left(ussl(fi), 1) <> "'" AndAlso InStr(ussl(fi), sim) > 0 Then
            ff = fi + 1
            Exit For
         End If
      Next
      If ff > 0 Then
         If IsEventComparison(Control, ColTool, ii, ff, nFile, ussl(ff -1), Form_clName) Then Return 3 '检查事件是不是正确
         If ColTool.EveList(ii).tMsg = "WM_USER + 101" Then
            VIRTUAL_CONTROL_EVENTS &= "      If wParam = " & ColTool.EveList(ii).tMsg & " Then " & vbCrLf
         Else
            VIRTUAL_CONTROL_EVENTS &= "      If wMsg = " & ColTool.EveList(ii).tMsg & " Then " & vbCrLf
         End If
         VIRTUAL_CONTROL_EVENTS &= "         " & sim
         If Control.Index > -1 Then VIRTUAL_CONTROL_EVENTS &= Control.Index & ","
         VIRTUAL_CONTROL_EVENTS &= ColTool.EveList(ii).gCall & "  " & nFile & ff -1 & "]" & vbCrLf
         VIRTUAL_CONTROL_EVENTS &= "      End if "           & vbCrLf
      End If
   Next
   VIRTUAL_CONTROL_EVENTS &= "              Return 0 " & vbCrLf
   VIRTUAL_CONTROL_EVENTS &= "          End If "       & vbCrLf
   VIRTUAL_CONTROL_EVENTS &= "       End If "          & vbCrLf
   Insert_code(ProWinCode, "'[VIRTUAL_CONTROL_EVENTS]", VIRTUAL_CONTROL_EVENTS)
   '描绘虚拟控件，最底层的控件先画
   Insert_code(ProWinCode, "'[DRAWINGVIRTUALCONTROLS]", _
      "            " & Form_clName & "." & clName & ".hWndForm = hWndForm " & vbCrLf & "            " & Form_clName & "." & clName & ".Drawing(gg,hWndForm,WinCc)  ", 1)
   '成功返回0，失败非0
   Function = 0
End Function


Function GetCodeColorGDI(coColor As Long) As Long '把控件特殊颜色值，转换为 GDI 色  ,返回-1 为不使用或默认
   If (&H00FFFFFF And coColor) = &H7F7F7F Then
      Dim f As Long = Cast(UInteger, (&HFF000000 And coColor)) Shr 24
      If f = 25 Then Return -1 '不使用或默认值
      If f < 31 Then
         Return GetSysColor(f)
      End If
   End If
   Function = (&H00FFFFFF And coColor) '去掉 A 通道
End Function
Function GetCodeColorGDIplue(coColor As Long) As Long '把控件特殊颜色值，转换为 GDI+ 色  ,返回0 为不使用或默认
   Dim tColor As Long = coColor
   If (&H00FFFFFF And coColor) = &H7F7F7F Then
      Dim f As Long = Cast(UInteger, (&HFF000000 And coColor)) Shr 24
      If f = 25 Then Return 0 ' 不使用或默认值
      If f < 31 Then
         tColor = GetSysColor(f) Or &HFF000000 '增加 A通道，不透明，不然是全透明
      End If
   End If
   '因为保存的是GDI 的颜色，GDI+ 需要调换
   Dim As UInteger c1 = (&H00FF0000 And tColor), c2 = (&H000000FF And tColor), c3 = (&HFF00FF00 And tColor)
   c1       Shr= 16
   c2       Shl= 16
   Function = c1 Or c2 Or c3
End Function
























