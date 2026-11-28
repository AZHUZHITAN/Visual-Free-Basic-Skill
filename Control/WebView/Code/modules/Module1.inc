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
   vfb_LoadLanguage(ExeApp->Path & "Languages\" & op->Languages & "\Languages.txt", App.EXEName)
   'vfb_LangString 为支持多国语言，工程属性里选上 多国语言，编译后把 Languages.txt 内容复制到VFB的语言文件里即可。
   '设置控件基本属性 --------------
   ColTool.sName     = "WebView" 'Name      控件名称，必须英文
   ColTool.sTips     = vfb_LangString("微软edge浏览器内核的浏览器控件(只支持WIN10及以后的系统)") 'Tips      鼠标停留在控件图标上提示的内容
   ColTool.uName     = UCase(ColTool.sName)
   ColTool.vIco      = "f101.:U]Xj\OUw_f[R]a]f\n^adW`hcqZGboS`XdR_UfXU+f*4[iZSWv\SWjaOZocmXpc\T]aGTg\PTsYkX`Xb[QZF+f201.:Z_]Z\_`m__aSbk_sbf`u`QdI\`cJZFamYv_rZW]q" 'Ico       字体图标的字符值，字体文件在：VisualFreeBasic5\Settings\iconfont.ttf  如果有 *.ico 文件则优先显示图标文件，而不是字体图标。
   ColTool.Feature   = 2 'Feature   特征 =0 不使用 =1 主窗口(只能有1个，且永远在第一个) =2 普通控件（有窗口句柄） =3 虚拟控件有界面（无句柄） =4 虚拟控件无界面（组件）
   ColTool.ClassFile = "ClsWebView.inc" 'ClassFile 控件类文件名
   ColTool.Only      = 0 'Only      是否是唯一的，就是一个窗口只能有1个此控件
   ColTool.GROUP     = vfb_LangString("网络") 'Group     分组名称，2个中文到4个最佳，属于多个分组，用英文豆号分割
   
   '设置控件的属性（窗口编辑器里的属性和选项，写代码的属性是控件类负责，代码提示则在帮助里修改。）和事件（代码编辑时可选的事件）
   '从配置文件中读取属性和事件，必须保证和DLL同文件下的 Attribute.ini Event.ini 配置文件正常
   '若不想用配置文件，也可以直接用代码赋值配置。
   'language <>0支持多国语言，会去VFB主语言文件里读取语言，修改配置里的文字。
   If AttributeOREvent(ColTool, True) Then Return -1 '返回 -1 表示发生问题，VFB将会直接退出。
   
   Function = 33 '返回 排序号，控件在 IDE 中控件列表的先后位置，必须从2开始，主窗口 Form=0  Pointer=1 ，其它 2--n  从小到大排列
   
End Function
Function Edit_AddControls(cw As CWindow Ptr, hParent As hWnd, IDC As ULong, Caption As WString, x As Long, y As Long, w As Long, h As Long, WNDPROC As Any Ptr) As hWnd Export '增加1个控件
   '编辑：窗口刚被打开，需要新建，返回新建后的控件窗口句柄
   'cw      基于CWindow创建，这是当前窗口的 CWindow 指针
   'hParent 父窗口句柄
   'IDC     控件IDC号
   'Caption 控件标题
   'xywh    位置
   'WndProc 主窗口处理消息的函数地址(窗口消息回调函数)
   
   Function = cw->AddControl("LABEL", hParent, IDC, Caption, x, y, w, h, WS_CHILD Or WS_VISIBLE oR WS_CLIPSIBLINGS OR SS_LEFT OR WS_GROUP OR SS_OWNERDRAW,,, WndProc)
   
End Function

Function Edit_SetControlProperty(ByRef Control As clsControl, ByRef ColTool As ColToolType, ki As Long) As Long Export '设置控件属性
   '编辑：新创建控件、修改控件属性后，都调用1次
   'Control  窗口中的控件
   'ColTool  当前控件配置和属性
   'ki       被修改的属性索引，=0为全部
   Dim hWndControl As hWnd = Control.nHwnd
   Dim vv          As String, cvv As StringW, i As Long
   
   For i = 1 To ColTool.plU
      vv  = Control.pValue(i) '值是 Utf8 格式
      cvv = Utf8toStringW(YF_Replace(vv, Chr(3, 1), vbCrLf))
      '先设置通用部分
      Select Case ColTool.ProList(i).uName
         Case "CAPTION"
            if ColTool.uName <> "STATUSBAR" Then
               SetWindowTextW hWndControl, cvv.WstrPtr
            End if
            Control.Caption = YF_Replace(vv, Chr(3, 1), vbCrLf)
         Case "ICON"
            Dim pa  As WString * 266 = GetProRunFile(0, 4)
            Dim svv As String, fvv As Long = InStr(vv, "|")
            if fvv = 0 Then svv = vv Else svv = Left(vv, fvv -1)
            Dim HICON As HICON = LoadImage(NULL, pa & "images\" & svv, IMAGE_ICON, 0, 0, LR_DEFAULTSIZE Or LR_LOADFROMFILE)
            If hIcon Then
               hIcon = W9SetWindowIcon(hWndControl, ICON_SMALL, hIcon)
               If hIcon Then DestroyIcon(hIcon)
            End If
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
         Case "NAME" '\样式\2\指示控件边界的外观和行为。
            SetWindowTextW hWndControl, cvv.WstrPtr
         Case "STYLE"
            Select Case ValUInt(vv)
               Case 0 '无边框
                  W9RemoveWindowStyle hWndControl, WS_BORDER
                  W9RemoveWindowExStyle hWndControl, WS_EX_CLIENTEDGE
                  W9RemoveWindowExStyle hWndControl, WS_EX_STATICEDGE
                  W9RemoveWindowExStyle hWndControl, WS_EX_DLGMODALFRAME
               Case 1 '细边框
                  W9AddWindowStyle hWndControl, WS_BORDER
                  W9RemoveWindowExStyle hWndControl, WS_EX_CLIENTEDGE
                  W9RemoveWindowExStyle hWndControl, WS_EX_STATICEDGE
                  W9RemoveWindowExStyle hWndControl, WS_EX_DLGMODALFRAME
               Case 2 '半边框
                  W9RemoveWindowStyle hWndControl, WS_BORDER
                  W9RemoveWindowExStyle hWndControl, WS_EX_CLIENTEDGE
                  W9AddWindowExStyle hWndControl, WS_EX_STATICEDGE
                  W9RemoveWindowExStyle hWndControl, WS_EX_DLGMODALFRAME
               Case 3 '凹边框
                  W9RemoveWindowStyle hWndControl, WS_BORDER
                  W9AddWindowExStyle hWndControl, WS_EX_CLIENTEDGE
                  W9RemoveWindowExStyle hWndControl, WS_EX_STATICEDGE
                  W9RemoveWindowExStyle hWndControl, WS_EX_DLGMODALFRAME
               Case 4 ' 凸边框
                  W9RemoveWindowStyle hWndControl, WS_BORDER
                  W9RemoveWindowExStyle hWndControl, WS_EX_CLIENTEDGE
                  W9RemoveWindowExStyle hWndControl, WS_EX_STATICEDGE
                  W9AddWindowExStyle hWndControl, WS_EX_DLGMODALFRAME
            End Select
      End Select
   Next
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
   'Dim BColor As Long           = BGR(255,255,255) 'GDI的颜色值。GetCodeColorGDI(Control.BackColor) '背景色
   'Dim fColor As Long           = BGR(0,0,0) 'GDI的颜色值。GetCodeColorGDI(Control.ForeColor) '前景色
   'Dim ii          As Long
   'For ii = 1 To ColTool.plU
   '   Select Case ColTool.ProList(ii).uName
   '      Case "数字属性"
   '         Dim a As Long = ValInt(Control.PVALUE(ii))
   '      Case "是否属性"
   '         Dim a As Long = IIf(UCase(Control.PVALUE(ii)) = "TRUE" , -1 ,0)
   '      Case "颜色属性"
   '         Dim a As Long = GetCodeColorGDI(GetColorText(Control.PVALUE(ii)) ,0)
   '      Case "字符属性"
   '         Dim a As String  = Control.PVALUE(ii)
   '   End Select
   'Next
   'gg.Cls BColor
   
   
   Function = 0
End Function
Function Compile_ExplainControl(Control As clsControl, ColTool As ColToolType, ProWinCode As String, ussl() As String, ByRef IDC As Long, DECLARESdim As String, Form_clName As String, nFile As String) As Long Export '解释控件，制造创建控件和事件的代码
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
   Dim ii As Long, IsDebug As Long, url As String
   Dim As String clClName, clName, clStyle, clExStyle, clPro, CustPath
   Dim As Long   否允许, 否显示
   
   Dim As Long clType '为了解释代码里用，>=100 为虚拟控件  100=LABEL 1=TEXT
   clName = Control.nName
   If Control.Index > -1 Then clName &= "(" & Control.Index & ")"
   clClName  = "Static"
   clType    = 0
   clStyle   = "WS_CHILD,WS_VISIBLE,SS_NOTIFY,WS_CLIPCHILDREN,WS_CLIPSIBLINGS"
   clExStyle = ""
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
         Case "STYLE" '\样式\2\指示控件边界的外观和行为。\3 - 凹边框\0 - 无边框,1 - 细边框,2 - 半边框,3 - 凹边框,4 - 凸边框
            Select Case ValInt(Control.pValue(ii))
               Case 0 '无边框
                  clStyle   = TextRemoveWindowStyle(clStyle, "WS_BORDER")
                  clExStyle = TextRemoveWindowStyle(clExStyle, "WS_EX_CLIENTEDGE")
                  clExStyle = TextRemoveWindowStyle(clExStyle, "WS_EX_STATICEDGE")
                  clExStyle = TextRemoveWindowStyle(clExStyle, "WS_EX_DLGMODALFRAME")
               Case 1 '细边框
                  clExStyle = TextRemoveWindowStyle(clExStyle, "WS_EX_CLIENTEDGE")
                  clExStyle = TextRemoveWindowStyle(clExStyle, "WS_EX_STATICEDGE")
                  clExStyle = TextRemoveWindowStyle(clExStyle, "WS_EX_DLGMODALFRAME")
                  clStyle   = TextAddWindowStyle(clStyle, "WS_BORDER")
               Case 2 '半边框
                  clStyle   = TextRemoveWindowStyle(clStyle, "WS_BORDER")
                  clExStyle = TextRemoveWindowStyle(clExStyle, "WS_EX_CLIENTEDGE")
                  clExStyle = TextRemoveWindowStyle(clExStyle, "WS_EX_DLGMODALFRAME")
                  clExStyle = TextAddWindowStyle(clExStyle, "WS_EX_STATICEDGE")
               Case 3 '凹边框
                  clStyle   = TextRemoveWindowStyle(clStyle, "WS_BORDER")
                  clExStyle = TextRemoveWindowStyle(clExStyle, "WS_EX_STATICEDGE")
                  clExStyle = TextRemoveWindowStyle(clExStyle, "WS_EX_DLGMODALFRAME")
                  clExStyle = TextAddWindowStyle(clExStyle, "WS_EX_CLIENTEDGE")
               Case 4 ' 凸边框
                  clStyle   = TextRemoveWindowStyle(clStyle, "WS_BORDER")
                  clExStyle = TextRemoveWindowStyle(clExStyle, "WS_EX_CLIENTEDGE")
                  clExStyle = TextRemoveWindowStyle(clExStyle, "WS_EX_STATICEDGE")
                  clExStyle = TextAddWindowStyle(clExStyle, "WS_EX_DLGMODALFRAME")
            End Select
         Case "数字属性"
            clPro &= "      This." & clName & ".数字属性 = " & ValInt(Control.PVALUE(ii)) & vbCrLf
         Case "URL"
            url = Control.PVALUE(ii)
         Case "颜色属性"
            clPro &= "      This." & clName & ".颜色属性 = GetCodeColorGDI(&H" & Hex(GetColorText(Control.PVALUE(ii)), 8) & ",GetSysColor(COLOR_BTNTEXT))" & vbCrLf
         Case "ISDEBUG"
            IsDebug = IIf(UCase(Control.PVALUE(ii)) = "TRUE", 1, 0)
         Case "CUSTPATH"
            CustPath = Trim(Control.PVALUE(ii))
            If Len(CustPath) Then
               If InStr(CustPath, ":") = 0 Then
                  If Left(CustPath, 1) = "\" Then CustPath = Mid(CustPath, 2)
               End If
               CustPath = "   webview_set_user_data_folder( wStrToUtf8(App.Path & """ & CustPath & """))"
            End If
      End Select
   Next
   'Dim pa     As StringW = GetProRunFile(0 ,1)
   'Dim 原文件 As String
   'If RightW( pa, 3) = "64\" Then
   '   原文件 = "libwebview64.a"
   'Else
   '   原文件 = "libwebview32.a"
   'end if
   'If w9isFileExists(App.Path & 原文件) = 0 Then
   '   MessageBox(GetMainWinHandle() ,vfb_LangString("丢失 ") & 原文件 & vfb_LangString(" 文件，请重新安装VFB") ,"VisualFreeBasic" ,MB_OK Or MB_ICONERROR Or MB_DEFBUTTON1 Or MB_APPLMODAL Or MB_TOPMOST)
   '   Return 8
   'End If
   'pa &=原文件
   'CopyFile App.Path & 原文件 ,pa.WStr,True
   '当有需要处理销毁控件后的清理工作，不需要清理的可以删除这些代码
   Insert_code(ProWinCode, "'[CALL_CONTROL_DESTROY]", _ '控件窗口销毁事件，用于真实控件，处理清理工作
      "               Case fIDC+" & IDC         & vbCrLf & _
      "                  "        & Form_clName & "."    & clName & ".HWnd= hWndControl" & vbCrLf & _
      "                  "        & Form_clName & "."    & clName & ".UnLoadControl() "  & vbCrLf)
   
   Dim CONTROL_CODExx As String
   If Len(clExStyle) = 0 Then clExStyle = "0"
   If Len(clStyle) = 0   Then clStyle   = "0"
   '真实控件========
   CONTROL_CODExx &= "   hWndControl = W9CustomGadget(""" & clClName & """, fIDC+" & IDC & ", " & _
      " DpiScaleI(" & Control.nLeft           & "), DpiScaleI(" & Control.nTop           & "), DpiScaleI(" & Control.nWidth & "),DpiScaleI(" & Control.nHeight & "),""""," & _
      YF_Replace(clStyle, ",", " Or ") & " ," & YF_Replace(clExStyle, ",", " Or ") & ")" & vbCrLf
   'CONTROL_CODExx &= "   hWndControl = pWindow->AddControl(""" & clClName & """, hWnd, " & IDC & ", """ & YF_Replace(Control.Caption ,Chr(34) ,Chr(34 ,34)) & """, " & _
   '   Control.nLeft          & ", "        & Control.nTop       & ", " & Control.nWidth & ", " & Control.nHeight & "," & YF_Replace(clStyle ,"," ," Or ") & " ," & YF_Replace(clExStyle ,"," ," Or ") & _
   '   " , , Cast(Any Ptr, @" & Form_clName & "_CODEPROCEDURE))" & vbCrLf
   CONTROL_CODExx &= "   If hWndControl Then " & vbCrLf
   CONTROL_CODExx &= "      SetPropW(hWndControl, ""OLDWNDPROC"", Cast(HANDLE, .SetWindowLongPtrW(hWndControl, GWLP_WNDPROC, Cast(LONG_PTR, @" & Form_clName & "_CODEPROCEDURE))))" & vbCrLf
   CONTROL_CODExx &= "      Dim fp As FormControlsPro_TYPE ptr = new FormControlsPro_TYPE" & vbCrLf
   CONTROL_CODExx &= "      vfb_Set_Control_Ptr(hWndControl,fp)" & vbCrLf
   CONTROL_CODExx &= "      fp->hWndParent = hWnd" & vbCrLf
   CONTROL_CODExx &= "      fp->Index = "          & Control.Index & vbCrLf
   CONTROL_CODExx &= "      fp->IDC = "            & IDC           & vbCrLf
   CONTROL_CODExx &= "      fp->nText = """""      & vbCrLf
   '   CONTROL_CODExx &= "      fp->ControlType = " & clType & vbCrLf
   CONTROL_CODExx &= "      This." & clName & ".hWnd = hWndControl " & vbCrLf '真实控件========
   CONTROL_CODExx &= "      This." & clName & ".IDC =" & IDC & vbCrLf
   If 否允许 Then CONTROL_CODExx &= "      This." & clName & ".Enabled = False" & vbCrLf
   If 否显示 Then CONTROL_CODExx &= "      This." & clName & ".Visible = False" & vbCrLf
   If Len(CustPath) Then CONTROL_CODExx &= CustPath & vbCrLf   
   
   '以下是延迟创建 ---------
   'CONTROL_CODExx &= "      Dim z As String Ptr" & vbCrLf
   'If Len(url) Then
   '   CONTROL_CODExx &= "      z = New String"     & vbCrLf
   '   CONTROL_CODExx &= "      *z = wStrToUtf8(""" & YF_Replace(url, Chr(34), Chr(34, 34)) & """)" & vbCrLf
   'End If
   'CONTROL_CODExx &= "      PostMessage(hWndControl, &H9901, " & IsDebug & ", Cast(lParam,z))" & vbCrLf
   
   '以下是立即创建控件， ------------
   CONTROL_CODExx &= "         If Not This."                 & clName & ".IsInstall() Then " & wStrToUtf8("'没安装运行时就弹出IE控件并引导用户下载运行时") & vbCrLf
   CONTROL_CODExx &= "            Dim cw As CWindow "        & vbCrLf
   CONTROL_CODExx &= "            cw.hWindow = hWndControl " & vbCrLf
   CONTROL_CODExx &= "            Dim cwb As CWebCtx Ptr = New CWebCtx(@cw, 10086, 0, 0, cw.Width, cw.Height)" & vbCrLf
   CONTROL_CODExx &= "            cwb->WriteHtml(""<!DOCTYPE html><html><head><meta charset='UTF-8'><meta http-equiv='X-UA-Compatible' content='IE=edge'></head>"" _ " & vbCrLf
   CONTROL_CODExx &= "               & ""<body style='margin:0;padding:24px;font-family:Microsoft YaHei;background:#f5f7fa;color:#333;'>"" _  " & vbCrLf
   CONTROL_CODExx &= "               & ""<h2 style='margin:0 0 10px;'>" & wStrToUtf8("未检测到 WebView2 运行时组件") & "</h2>"" _ " & vbCrLf
   CONTROL_CODExx &= "               & ""<p style='margin:0 0 20px;color:#666;'>" & wStrToUtf8("点击下方按钮下载安装包（约 2MB），双击运行并按提示完成安装，然后重启本软件。") & "</p>"" _ " & vbCrLf
   CONTROL_CODExx &= "               & ""<a href='https://go.microsoft.com/fwlink/p/?LinkId=2124703' style='display:inline-block;background:#0078d7;color:#fff;padding:10px 32px;font-size:15px;text-decoration:none;border-radius:4px;'>" & wStrToUtf8("下载 WebView2 运行时") & "</a>"" _ " & vbCrLf
   CONTROL_CODExx &= "               & ""<p style='margin:16px 0 0;color:#666;font-size:12px;'>" & wStrToUtf8("下载文件为 MicrosoftEdgeWebview2Setup.exe，自动匹配系统位数（x64 / x86），无需选择。") & "</p>"" _ " & vbCrLf
   CONTROL_CODExx &= "               & ""</body></html>"") " & vbCrLf
   CONTROL_CODExx &= "            fp->CtlData(2) = Cast(Integer, cwb) " & wStrToUtf8("'保存指针用于销毁") & vbCrLf
   CONTROL_CODExx &= "         Else  " & vbCrLf
   CONTROL_CODExx &= "           Dim wbt As webview_t = webview_create(" & IsDebug & ", @hWndControl) " & wStrToUtf8("'保存指针") & vbCrLf
   CONTROL_CODExx &= "           fp->CtlData(0) = Cast(Integer, wbt) " & vbCrLf
   CONTROL_CODExx &= "           If wbt Then webview_set_event_callback(wbt, @WebView_Ctl_EventThunk, fp) " & wStrToUtf8("'挂事件总回调，按事件号分发到用户事件过程") & vbCrLf
   CONTROL_CODExx &= "           fp->CtlData(3)=Cast(Integer ,webview_get_window(wbt))" & vbCrLf
   If Len(url) Then
      CONTROL_CODExx &= "      If wbt Then webview_navigate(wbt,wStrToUtf8(""" & YF_Replace(url, Chr(34), Chr(34, 34)) & """))" & vbCrLf
   End If
   CONTROL_CODExx &= "         End If" & vbCrLf
   
   
   
   '注：clPro 里还会追加事件注册代码(SetEventProc)，因此创建代码块延后到事件循环之后拼接
   
   '事件处理 ------------------------------
   Dim CALL_CONTROL_CUSTOM As String = "    If IDC = fIDC+" & IDC & " Then  ' " & clName & vbCrLf
   CALL_CONTROL_CUSTOM &= "       "            & Form_clName & "." & clName
   CALL_CONTROL_CUSTOM &= ".hWnd=hWndControl"  & vbCrLf
   CALL_CONTROL_CUSTOM &= "       tLResult = " & Form_clName & "." & clName
   CALL_CONTROL_CUSTOM &= ".MsgProcedure(hWndControl,wMsg, wParam, lParam)" & vbCrLf
   CALL_CONTROL_CUSTOM &= "       If tLResult Then Return tLResult" & vbCrLf
   CALL_CONTROL_CUSTOM &= "    End If" & vbCrLf
   Insert_code(ProWinCode, "'[CALL_CONTROL_CUSTOM]", CALL_CONTROL_CUSTOM)
   
   Dim LeaveHoverI As Long
   
   '控件事件
   For ii = 1 To ColTool.elU
      Dim sim As String '事件函数名组合
      sim = " " & UCase(Form_clName & "_" & Control.nName & "_" & ColTool.EveList(ii).sName) & "("
      Dim ff As Long
      for fi As Long = 0 To UBound(ussl)
         If left(ussl(fi), 1) <> "'" AndAlso InStr(ussl(fi), sim) > 0 Then
            ff = fi + 1
            Exit for
         End If
      Next
      If ff > 0 Then
         if IsEventComparison(Control, ColTool, ii, ff, nFile, ussl(ff -1), Form_clName) Then Return 3 '检查事件是不是正确
         Select Case ColTool.EveList(ii).tMsg
            Case "STN_CLICKED", "STN_DBLCLK", "STN_DISABLE", "STN_ENABLE"
               ProWinCode = YF_Replace(ProWinCode, "'{CONTROL_WM_COMMAND}", "         Dim As Long IDC =LoWord(wParam) ,CODE = HiWord(wParam)")
               Dim CONTROL_WM_COMMAND As String = "          If IDC = fIDC+" & IDC & " And CODE = " & ColTool.EveList(ii).tMsg & " Then  ' " & clName & vbCrLf
               If Right(ColTool.EveList(ii).Param, 1) = ")" Then '是SUB
                  CONTROL_WM_COMMAND &= "             " & sim
               Else
                  CONTROL_WM_COMMAND &= "              tLResult = " & sim
               end if
               If Control.Index > -1 Then CONTROL_WM_COMMAND &= Control.Index & ","
               CONTROL_WM_COMMAND &= ColTool.EveList(ii).gCall & "  " & nFile & ff -1 & "]" & vbCrLf
               If Right(ColTool.EveList(ii).Param, 1) <> ")" Then CONTROL_WM_COMMAND &= "            If tLResult Then Return tLResult" & vbCrLf
               CONTROL_WM_COMMAND &= "           End If"
               Insert_code(ProWinCode, "'[CONTROL_WM_COMMAND]", CONTROL_WM_COMMAND)
               
            Case "CUSTOM"
               dim CALL_CONTROL_CUSTOM As String = "    If IDC = fIDC+" & IDC & " Then  ' " & clName & vbCrLf
               CALL_CONTROL_CUSTOM &= "       tLResult = " & sim
               If Control.Index > -1 Then CALL_CONTROL_CUSTOM &= Control.Index & ","
               CALL_CONTROL_CUSTOM &= ColTool.EveList(ii).gCall & "  " & nFile & ff -1 & "]" & vbCrLf
               CALL_CONTROL_CUSTOM &= "       If tLResult Then Return tLResult" & vbCrLf
               CALL_CONTROL_CUSTOM &= "    End If" & vbCrLf
               Insert_code(ProWinCode, "'[CALL_CONTROL_CUSTOM]", CALL_CONTROL_CUSTOM)
               
            Case Else
               If UCase(ColTool.EveList(ii).gCall) = "SETEVENTPROC" Then 'WebView库事件：编译期生成注册代码，运行期由 WebView_Ctl_EventThunk 直接调用用户函数
                  clPro &= "      This." & clName & ".SetEventProc(" & ColTool.EveList(ii).tMsg & ", @" & _
                     UCase(Form_clName & "_" & Control.nName & "_" & ColTool.EveList(ii).sName) & ")" & vbCrLf
               Else
                  If ColTool.EveList(ii).tMsg = "WM_MOUSEHOVER" Then LeaveHoverI Or= 1
                  If ColTool.EveList(ii).tMsg = "WM_MOUSELEAVE" Then LeaveHoverI Or= 10
                  Dim ca    As String = "      Case " & ColTool.EveList(ii).tMsg & " ''' "
                  Dim other As String = "          If IDC = fIDC+" & IDC         & " Then  ' " & clName & vbCrLf
                  If Right(ColTool.EveList(ii).Param, 1) <> ")" Then '这是函数
                     other &= "          tLResult = " & sim
                     If Control.Index > -1 Then other &= Control.Index & ","
                     other &= ColTool.EveList(ii).gCall & "  " & nFile & ff -1 & "]" & vbCrLf
                     other &= "          If tLResult Then Return tLResult" & vbCrLf
                  Else '这是过程
                     other &= "             " & sim
                     If Control.Index > -1 Then other &= Control.Index & ","
                     other &= ColTool.EveList(ii).gCall & "  " & nFile & ff -1 & "]" & vbCrLf
                  End If
                  other &= "          End If" & vbCrLf
                  ff    = InStr(ProWinCode, ca)
                  If ff = 0 Then '不存在
                     Insert_code(ProWinCode, "'[CONTROL_CASE_OTHER]", ca & vbCrLf & other)
                  Else '已经有了
                     ProWinCode = Left(ProWinCode, ff + Len(ca) -1) & vbCrLf & other & Mid(ProWinCode, ff + Len(ca))
                  End If
               End If
         End Select
      End If
   Next
   
   '拼接控件创建代码(必须在上面事件循环之后：clPro 里含 SetEventProc 事件注册代码，
   '注册发生在 Show 同步路径，先于队列里的 &H9901 消息被处理，挂回调时函数指针已就位)
   CONTROL_CODExx &= clPro
   CONTROL_CODExx &= "   End IF" & vbCrLf
   Insert_code(ProWinCode, "'[Create control]", CONTROL_CODExx)
   
   If LeaveHoverI > 0 Then
      Dim CONTROL_LEAVEHOVER As String = "          If wMsg = WM_MouseMove AndAlso IDC = fIDC+" & IDC & " Then  ' " & clName & vbCrLf
      CONTROL_LEAVEHOVER &= "             Dim entTrack As tagTRACKMOUSEEVENT"           & vbCrLf
      CONTROL_LEAVEHOVER &= "             entTrack.cbSize = SizeOf(tagTRACKMOUSEEVENT)" & vbCrLf
      If LeaveHoverI = 11 Then
         CONTROL_LEAVEHOVER &= "             entTrack.dwFlags = TME_LEAVE Or TME_HOVER" & vbCrLf
      ElseIf LeaveHoverI = 10 Then
         CONTROL_LEAVEHOVER &= "             entTrack.dwFlags = TME_LEAVE " & vbCrLf
      Else
         CONTROL_LEAVEHOVER &= "             entTrack.dwFlags =  TME_HOVER" & vbCrLf
      End If
      CONTROL_LEAVEHOVER &= "             entTrack.hwndTrack = hWndControl"     & vbCrLf
      CONTROL_LEAVEHOVER &= "             entTrack.dwHoverTime = HOVER_DEFAULT" & vbCrLf
      CONTROL_LEAVEHOVER &= "             TrackMouseEvent @entTrack" & vbCrLf
      CONTROL_LEAVEHOVER &= "          End IF" & vbCrLf
      Insert_code(ProWinCode, "'[CONTROL_LEAVEHOVER]", CONTROL_LEAVEHOVER)
   End If
   
   '成功返回0，失败非0
   Function = 0
End Function


Function GetCodeColorGDI(coColor As Long, defaultColor As Long = -1) As Long '把控件特殊颜色值，转换为 GDI 色  ,返回-1 为不使用或默认
   '格式：&H01020304  02.03.04为7F时，01值0到30是系统色（25为不使用）其它时候是A通道，GDI+需要 02 04 里值对调
   If (&H00FFFFFF And coColor) = &H7F7F7F Then
      Dim f As Long = Cast(UInteger, (&HFF000000 And coColor)) Shr 24
      If f = 25 Then Return defaultColor '不使用或默认值
      If f < 31 Then
         Return GetSysColor(f)
      End If
   End If
   Function = (&H00FFFFFF And coColor) '去掉 A 通道
End Function
Function GetCodeColorGDIplue(coColor As Long, defaultColor As Long = 0) As Long '把控件特殊颜色值，转换为 GDI+ 色  ,返回0 为不使用或默认
   '格式：&H01020304  02.03.04为7F时，01值0到30是系统色（25为不使用）其它时候是A通道，GDI+需要 02 04 里值对调
   Dim tColor As Long = coColor
   If (&H00FFFFFF And coColor) = &H7F7F7F Then
      Dim f As Long = Cast(UInteger, (&HFF000000 And coColor)) Shr 24
      If f = 25 Then Return defaultColor ' 不使用或默认值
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
