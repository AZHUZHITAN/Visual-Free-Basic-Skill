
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
   
   '设置控件基本属性 --------------
   ColTool.sName     = "RichEdit"               'Name      控件名称，必须英文
   ColTool.sTips     = vfb_LangString("富文本") 'Tips      鼠标停留在控件图标上提示的内容
   ColTool.uName     = UCase(ColTool.sName)
   ColTool.vIco      = "c100TOTTVTVV+c*2aITTVTVV+c*2TOaFVTVU+c*2aG`vVTVU+a.41TZ.7XdUr_sUr+a*8bg_sbg+a*6UpXdUs_s+a*6bcXgbf_v+f201.:[m^P[Q_E[X_BXp_rWv`HWa`eXk`lZB`p\[`K][^W]v]f^T[r^lZs^rZa]cZD]PYo]OZZ\g\M\D]r+f*4Zr]qZM]OYp]GYR\`YM\OYc[cZ\[r[n\m\S^D^Y^r_[_MaJ_`aI_paC`e_HaC^E`U\k_i\W_Y[u_B+f*5[[UYV[lX[ZlYAZdZpZR\^Yd_EXt_]XkaFY\`ZYm_sZC\tZ`[F[I+f*4[aXqZ]XGZIWW\RXB]MXI]EYt[lYC"                          'Ico       字体图标的字符值，字体文件在：VisualFreeBasic5\Settings\iconfont.ttf  如果有 *.ico 文件则优先显示图标文件，而不是字体图标。
   ColTool.Feature   = 2                               'Feature   特征 =0 不使用 =1 主窗口(只能有1个，且永远在第一个) =2 普通控件（有窗口句柄） =3 虚拟控件有界面（无句柄） =4 虚拟控件无界面（组件）
   ColTool.ClassFile = "ClsRichEdit.inc"               'ClassFile 控件类文件名
   ColTool.Only      = 0                               'Only      是否是唯一的，就是一个窗口只能有1个此控件
   ColTool.GROUP     = vfb_LangString("扩展控件,文本") 'Group     分组名称，2个中文到4个最佳，属于多个分组，用英文豆号分割
   
   '设置控件的属性（窗口编辑器里的属性和选项，写代码的属性是控件类负责，代码提示则在帮助里修改。）和事件（代码编辑时可选的事件）
   '从配置文件中读取属性和事件，必须保证和DLL同文件下的 Attribute.ini Event.ini 配置文件正常
   '若不想用配置文件，也可以直接用代码赋值配置。
   'language <>0支持多国语言，会去VFB主语言文件里读取语言，修改配置里的文字。
   If AttributeOREvent(ColTool ,True) Then Return -1 '返回 -1 表示发生问题，VFB将会直接退出。
   
   Function = 24 '返回 排序号，控件在 IDE 中控件列表的先后位置，必须从2开始，主窗口 Form=0  Pointer=1 ，其它 2--n  从小到大排列
End Function


Function Edit_AddControls(cw As CWindow Ptr,hParent As HWND,IDC As ULong ,Caption As WString, x As Long, y As Long, w As Long, h As Long,WndProc As Any Ptr) As HWND Export '增加1个控件 
   '编辑：窗口刚被打开，需要新建，返回新建后的控件窗口句柄
   'cw      基于CWindow创建，这是当前窗口的 CWindow 指针
   'hParent 父窗口句柄
   'IDC     控件IDC号
   'Caption 控件标题
   'xywh    位置
   'WndProc 主窗口处理消息的函数地址(窗口消息回调函数)

   Function = cw->AddControl("RICHEDIT", hParent, IDC, Caption, x, y, w, h,WS_CHILD OR WS_VISIBLE OR WS_TABSTOP OR ES_LEFT OR WS_HSCROLL oR WS_CLIPSIBLINGS OR WS_VSCROLL OR ES_AUTOHSCROLL OR ES_AUTOVSCROLL OR ES_MULTILINE OR ES_WANTRETURN OR ES_NOHIDESEL OR ES_SAVESEL , , , WndProc)

End Function

Function Edit_SetControlProperty(ByRef Control As clsControl, ByRef ColTool As ColToolType, ki As Long) As Long Export '设置控件属性
   '编辑：新创建控件、修改控件属性后，都调用1次
   'Control  窗口中的控件
   'ColTool  当前控件配置和属性
   'ki       被修改的属性索引，=0为全部
   Dim hWndControl As hWnd = Control.nHwnd
   Dim vv As String, cvv As StringW, i As Long
   
   For i = 1 To ColTool.plU
      vv = Control.pValue(i) '值是 Utf8 格式
      cvv = Utf8toStringW(YF_Replace(vv, Chr(3, 1), vbCrLf))
      '先设置通用部分
      Select Case ColTool.ProList(i).uName
         Case "CAPTION"
            if ColTool.uName <> "STATUSBAR" Then
               SetWindowTextW hWndControl, cvv.WstrPtr
            End if
            Control.Caption = YF_Replace(vv, Chr(3, 1), vbCrLf)
         Case "ICON"
            Dim pa  As WString *266 = GetProRunFile(0,4)
            Dim svv As String, fvv As Long = InStr(vv, "|")
            If fvv = 0 Then svv = vv Else svv = Left(vv, fvv -1)
            pa &= "images\" & Utf8toStringW(svv)
            Dim hIcon As HICON = LoadImageW(Null, pa, IMAGE_ICON, 0, 0, LR_DEFAULTSIZE Or LR_LOADFROMFILE)
            If hIcon Then
               hIcon = W9SetWindowIcon(hWndControl, ICON_SMALL, hIcon)
               If hIcon Then DestroyIcon(hIcon)
            End If
         Case "LEFT"
            If ki = i Then  '只有控件才设置，主窗口不设置
               Control.nLeft = ValInt(vv)
               ResizeWindow hWndControl, DpiScaleI(Control.nLeft), DpiScaleI(Control.nTop)
            End If
         Case "TOP"   '只有控件才设置，主窗口不设置
            If ki = i Then
               Control.nTop = ValInt(vv)
               ResizeWindow hWndControl, DpiScaleI(Control.nLeft), DpiScaleI(Control.nTop)
            End If
         Case "WIDTH"
            If ki = i And ColTool.Feature <> 4 Then
               Control.nWidth = ValInt(vv)
               ResizeWindow hWndControl ,,, DpiScaleI(Control.nWidth), DpiScaleI(Control.nHeight)
            End If
         Case "HEIGHT"
            If ki = i And ColTool.Feature <> 4 Then
               Control.nHeight = ValInt(vv)
               ResizeWindow hWndControl ,,, DpiScaleI(Control.nWidth), DpiScaleI(Control.nHeight)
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
         Case "NAME"
         Case "STYLE"
            Select Case ValUInt(vv)
               Case 0  '无边框
                  W9RemoveWindowStyle hWndControl, WS_BORDER
                  W9RemoveWindowExStyle hWndControl, WS_EX_CLIENTEDGE
                  W9RemoveWindowExStyle hWndControl, WS_EX_STATICEDGE
                  W9RemoveWindowExStyle hWndControl, WS_EX_DLGMODALFRAME
               Case 1  '细边框
                  W9RemoveWindowExStyle hWndControl, WS_EX_CLIENTEDGE
                  W9RemoveWindowExStyle hWndControl, WS_EX_STATICEDGE
                  W9AddWindowExStyle hWndControl, WS_EX_DLGMODALFRAME
                  W9AddWindowStyle hWndControl, WS_BORDER
               Case 2  '半边框
                  W9RemoveWindowStyle hWndControl, WS_BORDER
                  W9RemoveWindowExStyle hWndControl, WS_EX_CLIENTEDGE
                  W9AddWindowExStyle hWndControl, WS_EX_STATICEDGE
                  W9RemoveWindowExStyle hWndControl, WS_EX_DLGMODALFRAME
               Case 3  '凹边框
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
         Case "TEXTSCROLLBARS"
            Select Case ValInt(vv)
               Case 0  '无滚动条
                  W9RemoveWindowStyle hWndControl, WS_HSCROLL
                  W9RemoveWindowStyle hWndControl, WS_VSCROLL
                  W9RemoveWindowStyle hWndControl, ES_AUTOVSCROLL
                  W9AddWindowStyle hWndControl, ES_AUTOHSCROLL
               Case 1  '垂直滚动条
                  W9RemoveWindowStyle hWndControl, WS_HSCROLL
                  W9AddWindowStyle hWndControl, WS_VSCROLL
                  W9AddWindowStyle hWndControl, ES_AUTOVSCROLL
                  W9AddWindowStyle hWndControl, ES_AUTOHSCROLL
               Case 2  '水平滚动条
                  W9RemoveWindowStyle hWndControl, WS_VSCROLL
                  W9AddWindowStyle hWndControl, WS_HSCROLL
                  W9AddWindowStyle hWndControl, ES_AUTOVSCROLL
                  W9AddWindowStyle hWndControl, ES_AUTOHSCROLL
               Case 3  '垂直和水平
                  W9AddWindowStyle hWndControl, WS_VSCROLL
                  W9AddWindowStyle hWndControl, WS_HSCROLL
                  W9AddWindowStyle hWndControl, ES_AUTOVSCROLL
                  W9AddWindowStyle hWndControl, ES_AUTOHSCROLL
            End Select
         Case "TEXT"
            SetWindowTextW hWndControl, cvv.WstrPtr
         Case "MAXLENGTH"
            
         Case "TEXTALIGN"
            Select Case ValInt(vv)
               Case 0  '左对齐
                  'W9RemoveWindowStyle hWndControl, ES_LEFT
                  W9RemoveWindowStyle hWndControl, ES_CENTER
                  W9RemoveWindowStyle hWndControl, ES_RIGHT
               Case 1  '居中
                  W9AddWindowStyle hWndControl, ES_CENTER
                  W9RemoveWindowStyle hWndControl, ES_RIGHT
               Case 2  '右对齐
                  W9RemoveWindowStyle hWndControl, ES_CENTER
                  W9AddWindowStyle hWndControl, ES_RIGHT
            End Select
         Case "LEFTMARGIN"
            SendMessage hWndControl, EM_SETMARGINS, EC_LEFTMARGIN, ValInt(vv)
         Case "RIGHTMARGIN"
            SendMessage hWndControl, EM_SETMARGINS, EC_RIGHTMARGIN, ValInt(vv)
         Case "LOCKED"   '只读
            
         Case "HIDESELECTION"   '隐藏所选
         Case "MULTILINE"   '多行编辑
            If UCase(vv) = "TRUE" Then
               W9AddWindowStyle hWndControl, ES_MULTILINE
               W9AddWindowStyle hWndControl, ES_WANTRETURN
            Else
               W9RemoveWindowStyle hWndControl, ES_WANTRETURN
               W9RemoveWindowStyle hWndControl, ES_MULTILINE
            End if
      End Select
   Next
   Function = 0
End Function

Function Edit_ControlPropertyAlter(hWndForm As hWnd, hWndList As hWnd, nType As Long, value As String, default As String, AllList As String, nName As String, FomName As String) As Long Export  ' 控件属性修改
   '字符全部是UTF8 编辑：用户点击窗口属性，修改属性时，1--6由EXE处理，7 或其它由本DLL处理
   'hWndForm   EXE 主窗口句柄
   'hWndList   控件属性显示窗口句柄（是List控件）Dim z As ZString Ptr = Cast(Any Ptr ,FF_ListBox_GetItemData(aa.hWndList,Index)) '当前属性值
   'nType      类型，由 Attribute.ini 里设置，7 或其它由本DLL处理
   'value      当前的值
   'default    默认值，由 Attribute.ini 里设置
   'AllList    所有值，由 Attribute.ini 里设置
   Select Case nType  '这里根据需要编写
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
         value = aa.Rvalue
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
   Dim ii As Long
   Dim As String clClName, clName, clStyle, clExStyle, clPro
   Dim As Long   否允许, 否显示
   
   Dim As Long clType '为了解释代码里用，>=100 为虚拟控件  100=LABEL 1=TEXT
   clName = Control.nName
   If Control.Index > -1 Then clName &= "(" & Control.Index & ")"
   clClName  = "RICHEDIT"
   clType    = 1
   clStyle   = "WS_CHILD,WS_VISIBLE,WS_CLIPSIBLINGS,WS_TABSTOP,ES_LEFT,WS_HSCROLL,WS_VSCROLL"
   clExStyle = "WS_EX_CLIENTEDGE"
   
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
                  clExStyle = TextAddWindowStyle(clExStyle, "WS_EX_DLGMODALFRAME")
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
         Case "TEXTSCROLLBARS" '\滚动条\2\多行编辑时将为控件显示哪些滚动条的控件。\0 - 无滚动条\0 - 无滚动条,1 - 垂直滚动条,2 - 水平滚动条,3 - 垂直和水平
            Select Case ValInt(Control.pValue(ii))
               Case 0 '无滚动条
                  clStyle = TextRemoveWindowStyle(clStyle, "WS_HSCROLL")
                  clStyle = TextRemoveWindowStyle(clStyle, "WS_VSCROLL")
               Case 1 '垂直滚动条
                  clStyle = TextRemoveWindowStyle(clStyle, "WS_HSCROLL")
                  clStyle = TextAddWindowStyle(clStyle, "WS_VSCROLL")
               Case 2 '水平滚动条
                  clStyle = TextRemoveWindowStyle(clStyle, "WS_VSCROLL")
                  clStyle = TextAddWindowStyle(clStyle, "WS_HSCROLL")
               Case 3 '垂直和水平
                  clStyle = TextAddWindowStyle(clStyle, "WS_VSCROLL")
                  clStyle = TextAddWindowStyle(clStyle, "WS_HSCROLL")
            End Select
         Case "MAXLENGTH" '\最大字数\0\设置可以在控件中输入最多的字符数。零等于无限的文本。\0\
            If ValInt(Control.pValue(ii)) > 0 Then clPro &= "      This." & clName & ".MaxLength = " & Control.pValue(ii) & vbCrLf
         Case "TEXTALIGN" '\对齐\2\将在控件上显示的文本的对齐方式。\0 - 左对齐\0 - 左对齐,1 - 居中,2 - 右对齐
            Select Case ValInt(Control.pValue(ii))
               Case 0 '左对齐
                  clStyle = TextRemoveWindowStyle(clStyle, "ES_CENTER")
                  clStyle = TextRemoveWindowStyle(clStyle, "ES_RIGHT")
               Case 1 '居中
                  clStyle = TextAddWindowStyle(clStyle, "ES_CENTER")
                  clStyle = TextRemoveWindowStyle(clStyle, "ES_RIGHT")
               Case 2 '右对齐
                  clStyle = TextRemoveWindowStyle(clStyle, "ES_CENTER")
                  clStyle = TextAddWindowStyle(clStyle, "ES_RIGHT")
            End Select
         Case "LOCKED" '\只读模式\2\是否可以更改编辑控件中的文本。\TRUE\TRUE,FALSE
            If UCase(Control.pValue(ii)) = "TRUE" Then clStyle = TextAddWindowStyle(clStyle, "ES_READONLY")
         Case "HIDESELECTION" '\隐藏所选\2\当编辑控件失去焦点时隐藏所选内容。\FALSE\TRUE,FALSE
            If UCase(Control.pValue(ii)) <> "TRUE" Then clStyle = TextAddWindowStyle(clStyle, "ES_NOHIDESEL")
         Case "MULTILINE" '\多行编辑\2\编辑控件的文本是否可以跨越多行。\FALSE\TRUE,FALSE
            If UCase(Control.PVALUE(ii)) = "TRUE" Then
               clStyle = TextAddWindowStyle(clStyle, "ES_MULTILINE")
               clStyle = TextAddWindowStyle(clStyle, "ES_WANTRETURN")
            End If
         Case "SAVESEL" '\保持选择\2\失去焦点时保持选择\True\True,False
            If UCase(Control.pValue(ii)) = "TRUE" Then clStyle = TextAddWindowStyle(clStyle, "ES_SAVESEL")
         Case "KEEPSCROLL" '\禁用滚条\2\滚动条被禁止使用，而不是在不需要时被删除。\False\True,False
            If UCase(Control.PVALUE(ii)) = "TRUE" Then clStyle = TextAddWindowStyle(clStyle, "ES_DISABLENOSCROLL")
         Case "LEFTMARGIN" '\左边距\0\设置文本框左边距（像素）。自动响应DPI缩放。\0\
            If ValInt(Control.pValue(ii)) > 0 Then clPro &= "      This." & clName & ".MarginLeft = " & Control.pValue(ii) & vbCrLf
         Case "RIGHTMARGIN" '\右边距\0\设置文本框右边距（像素）。自动响应DPI缩放。\0\
            If ValInt(Control.pValue(ii)) > 0 Then clPro &= "      This." & clName & ".MarginRight = " & Control.pValue(ii) & vbCrLf
         Case "CONTEXTMENU"
            If UCase(Control.pValue(ii)) = "TRUE" Then
               Dim ca    As String = "      Case WM_CONTEXTMENU  'Right click menu  "
               Dim other As String = "          If GetDlgCtrlId(hWndControl) = fIDC+" & IDC & " Then  ' " & clName & vbCrLf
               Dim ff    As Long
               other &= "             "    & Form_clName & "." & clName & ".hWndForm = GetParent(hWndControl)" & vbCrLf
               other &= "             "    & Form_clName & "." & clName & ".PopMenu" & vbCrLf
               other &= "          End If" & vbCrLf
               ff    = InStr(ProWinCode, ca)
               If ff = 0 Then '不存在
                  Insert_code(ProWinCode, "'[CONTROL_CASE_OTHER]", ca & vbCrLf & other)
               Else '已经有了
                  ProWinCode = Left(ProWinCode, ff + Len(ca) -1) & vbCrLf & other & Mid(ProWinCode, ff + Len(ca))
               End If
            End If
         Case "AUTOHSCROLL" '\水平滚动\2\当用户在行尾键入一个字符时，自动向右滚动10个字符。当用户按下ENTER键时，控件将所有文本回滚到零位。\True\True,False
            If UCase(Control.pValue(ii)) = "TRUE" Then clStyle = TextAddWindowStyle(clStyle, "ES_AUTOHSCROLL")
         case "AUTOVSCROLL" '\垂直滚动\2\当用户按下最后一行的ENTER键时，自动将文本向上滚动一页\False\True,False
            If UCase(Control.pValue(ii)) = "TRUE" Then clStyle = TextAddWindowStyle(clStyle, "ES_AUTOVSCROLL")
      End Select
      
   Next
   
   
   Dim CONTROL_CODExx As String
   If Len(clExStyle) = 0 Then clExStyle = "0"
   If Len(clStyle) = 0   Then clStyle   = "0"
   '真实控件========
   Dim CaptionTxt As String = GetTextToOutText(Control.Caption) '为编译输出文本转换输出文本，可能是多国语言，转换为多国语言字符
   'If InStr(ProWinCode, "Dim As Any Ptr Richedlibrary") = 0 Then
   '   CONTROL_CODExx &= "     Dim As Any Ptr Richedlibrary = DyLibLoad(""Msftedit"")" & vbCrLf
   '   CONTROL_CODExx &= "     If Richedlibrary = 0 Then Richedlibrary = DyLibLoad(""Riched32"")" & vbCrLf
   'End If
   'CONTROL_CODExx &= "   hWndControl = pWindow->AddControl(""" & clClName & """, hWnd, " & IDC & ", , " & _
   '   Control.nLeft          & ", "        & Control.nTop       & ", " & Control.nWidth & ", " & Control.nHeight & "," & YF_Replace(clStyle, ",", " Or ") & " ," & YF_Replace(clExStyle, ",", " Or ") & _
   '   " , , Cast(Any Ptr, @" & Form_clName & "_CODEPROCEDURE))" & vbCrLf
   CONTROL_CODExx &= "   hWndControl = EditorGadget(fIDC+" & IDC & ", " & _
      " DpiScaleI(" & Control.nLeft          & "), DpiScaleI(" & Control.nTop & "), DpiScaleI(" & Control.nWidth & "),DpiScaleI(" & Control.nHeight & ")," & CaptionTxt & "," & _
      YF_Replace(clStyle, ",", " Or ") & ")" & vbCrLf
   CONTROL_CODExx &= "   If hWndControl Then " & vbCrLf
   CONTROL_CODExx &= "      W9SetWindowStyle(hWndControl, " & YF_Replace(clStyle, ",", " Or ") & ")" & vbCrLf
   CONTROL_CODExx &= "      W9SetWindowExStyle(hWndControl, " & YF_Replace(clExStyle, ",", " Or ") & ")" & vbCrLf
   CONTROL_CODExx &= "      SetPropW(hWndControl, ""OLDWNDPROC"", Cast(HANDLE, .SetWindowLongPtrW(hWndControl, GWLP_WNDPROC, Cast(LONG_PTR, @" & Form_clName & "_CODEPROCEDURE))))" & vbCrLf
   CONTROL_CODExx &= "      Dim fp As FormControlsPro_TYPE ptr = new FormControlsPro_TYPE" & vbCrLf
   CONTROL_CODExx &= "      vfb_Set_Control_Ptr(hWndControl,fp)" & vbCrLf
   CONTROL_CODExx &= "      fp->hWndParent = hWnd" & vbCrLf
   CONTROL_CODExx &= "      fp->Index = "          & Control.Index & vbCrLf
   CONTROL_CODExx &= "      fp->IDC = "            & IDC           & vbCrLf
   'CONTROL_CODExx &= "      fp->nText = "                                                  & CaptionTxt    & vbCrLf
   'CONTROL_CODExx &= "      fp->ControlType = " & clType & vbCrLf
   CONTROL_CODExx &= "      This." & clName & ".hWnd = hWndControl " & vbCrLf '真实控件========
   CONTROL_CODExx &= "      This." & clName & ".IDC =" & IDC & vbCrLf
   If 否允许 Then CONTROL_CODExx &= "      This." & clName & ".Enabled = False" & vbCrLf
   If 否显示 Then CONTROL_CODExx &= "      This." & clName & ".Visible = False" & vbCrLf
   
   CONTROL_CODExx &= clPro
   CONTROL_CODExx &= "   End IF" & vbCrLf
   
   Insert_code(ProWinCode, "'[Create control]", CONTROL_CODExx)
   
   
   '事件处理 ------------------------------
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
            Case "EN_ERRSPACE", "EN_HSCROLL", "EN_KILLFOCUS", "EN_MAXTEXT", "EN_SETFOCUS", "EN_UPDATE", "EN_VSCROLL"
               ProWinCode = YF_Replace(ProWinCode, "'{CONTROL_WM_COMMAND}", "         Dim As Long IDC =LoWord(wParam) ,CODE = HiWord(wParam)")
               Dim CONTROL_WM_COMMAND As String = "          If IDC = fIDC+" & IDC & " And CODE = " & ColTool.EveList(ii).tMsg & " Then  ' " & clName & vbCrLf
               If Right(ColTool.EveList(ii).Param, 1) = ")" Then '是SUB
                  CONTROL_WM_COMMAND &= "             " & sim
               Else
                  CONTROL_WM_COMMAND &= "              tLResult = " & sim
               End If
               If Control.Index > -1 Then CONTROL_WM_COMMAND &= Control.Index & ","
               CONTROL_WM_COMMAND &= ColTool.EveList(ii).gCall & "  " & nFile & ff -1 & "]" & vbCrLf
               If Right(ColTool.EveList(ii).Param, 1) <> ")" Then CONTROL_WM_COMMAND &= "            If tLResult Then Return tLResult" & vbCrLf
               CONTROL_WM_COMMAND &= "           End If"
               Insert_code(ProWinCode, "'[CONTROL_WM_COMMAND]", CONTROL_WM_COMMAND)
            Case "EN_CHANGE", "EN_CORRECTTEXT", "EN_DROPFILES", "EN_MSGFILTER", "EN_OLEOPFAILED", "EN_PROTECTED", "EN_REQUESTRESIZE", "EN_SAVECLIPBOARD", _
                  "EN_SELCHANGE", "EN_STOPNOUNDO", "EN_DRAGDROPDONE"
               '处理NOTIFY事件代码 ----------------
               Dim CONTROLS_NOTIFY As String = "         If (FLY_pNotify->idFrom = fIDC+" & IDC & ") And (FLY_pNotify->Code = " & ColTool.EveList(ii).tMsg & ") Then" & vbCrLf
               If Right(ColTool.EveList(ii).Param, 1) = ")" Then '是SUB
                  CONTROLS_NOTIFY &= "             " & sim
               Else
                  CONTROLS_NOTIFY &= "              tLResult = " & sim
               end if
               If Control.Index > -1 Then CONTROLS_NOTIFY &= Control.Index & ","
               CONTROLS_NOTIFY &= ColTool.EveList(ii).gCall & "  " & nFile & ff -1 & "]" & vbCrLf
               If Right(ColTool.EveList(ii).Param, 1) <> ")" Then CONTROLS_NOTIFY &= "            If tLResult Then Return tLResult" & vbCrLf
               CONTROLS_NOTIFY &= "         End If"
               Insert_code(ProWinCode, "'[CONTROLS_NOTIFY]", CONTROLS_NOTIFY)
               
            Case "CUSTOM"
               '处理自定义事件代码 ----------------
               dim CALL_CONTROL_CUSTOM As String = "    If IDC = fIDC+" & IDC & " Then  ' " & clName & vbCrLf
               CALL_CONTROL_CUSTOM &= "       tLResult = " & sim
               If Control.Index > -1 Then CALL_CONTROL_CUSTOM &= Control.Index & ","
               CALL_CONTROL_CUSTOM &= ColTool.EveList(ii).gCall & "  " & nFile & ff -1 & "]" & vbCrLf
               CALL_CONTROL_CUSTOM &= "       If tLResult Then Return tLResult" & vbCrLf
               CALL_CONTROL_CUSTOM &= "    End If" & vbCrLf
               Insert_code(ProWinCode, "'[CALL_CONTROL_CUSTOM]", CALL_CONTROL_CUSTOM)
               
            Case Else
               '处理其它通用消息事件代码 ----------------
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
         End Select
      End If
   Next
   
   If LeaveHoverI > 0 Then
      dim CONTROL_LEAVEHOVER As String = "          If wMsg = WM_MouseMove AndAlso IDC = fIDC+" & IDC & " Then  ' " & clName & vbCrLf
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
























