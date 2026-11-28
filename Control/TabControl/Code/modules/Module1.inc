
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
   ColTool.sName     = "TabControl"             'Name      控件名称，必须英文
   ColTool.sTips     = vfb_LangString("多标签") 'Tips      鼠标停留在控件图标上提示的内容
   ColTool.uName     = UCase(ColTool.sName)
   ColTool.vIco      = "h.321TP.7ZnXd0ZnUD0VdUA2U]UBTwUiUAVd0UAa_2TubWU_cLVncK0bFcK2brcIcYbmcUai0cUW_2cPVjbnVKa_VP0ZnVP+a.41TP.7UAXdcKXd+a*6_KVP_KXa+a*12Td.7XW^F_s^F"                          'Ico       字体图标的字符值，字体文件在：VisualFreeBasic5\Settings\iconfont.ttf  如果有 *.ico 文件则优先显示图标文件，而不是字体图标。
   ColTool.Feature   = 2                               'Feature   特征 =0 不使用 =1 主窗口(只能有1个，且永远在第一个) =2 普通控件（有窗口句柄） =3 虚拟控件有界面（无句柄） =4 虚拟控件无界面（组件）
   ColTool.ClassFile = "ClsTab.inc"                    'ClassFile 控件类文件名
   ColTool.Only      = 0                               'Only      是否是唯一的，就是一个窗口只能有1个此控件
   ColTool.GROUP     = vfb_LangString("扩展控件,列表") 'Group     分组名称，2个中文到4个最佳，属于多个分组，用英文豆号分割
   
   '设置控件的属性（窗口编辑器里的属性和选项，写代码的属性是控件类负责，代码提示则在帮助里修改。）和事件（代码编辑时可选的事件）
   '从配置文件中读取属性和事件，必须保证和DLL同文件下的 Attribute.ini Event.ini 配置文件正常
   '若不想用配置文件，也可以直接用代码赋值配置。
   'language <>0支持多国语言，会去VFB主语言文件里读取语言，修改配置里的文字。
   If AttributeOREvent(ColTool ,True) Then Return -1 '返回 -1 表示发生问题，VFB将会直接退出。
   
   Function = 23 '返回 排序号，控件在 IDE 中控件列表的先后位置，必须从2开始，主窗口 Form=0  Pointer=1 ，其它 2--n  从小到大排列
End Function


Function Edit_AddControls(cw As CWindow Ptr,hParent As HWND,IDC As ULong ,Caption As WString, x As Long, y As Long, w As Long, h As Long,WndProc As Any Ptr) As HWND Export '增加1个控件 
   '编辑：窗口刚被打开，需要新建，返回新建后的控件窗口句柄
   'cw      基于CWindow创建，这是当前窗口的 CWindow 指针
   'hParent 父窗口句柄
   'IDC     控件IDC号
   'Caption 控件标题
   'xywh    位置
   'WndProc 主窗口处理消息的函数地址(窗口消息回调函数)
   
   Function = cw->AddControl("TABCONTROL", hParent, IDC, Caption, x, y, w, h, , , , WndProc)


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
            Dim HICON As HICON = LoadImageW(NULL, pa , IMAGE_ICON, 0, 0, LR_DEFAULTSIZE Or LR_LOADFROMFILE)
            If hIcon Then
               HICON = W9SetWindowIcon(hWndControl, ICON_SMALL, HICON)
               If HICON Then DestroyIcon(HICON)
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
         Case "STYLE"  '\样式\2\指示控件边界的外观和行为。\0 - 标签在顶部,1 - 标签在底部,2 - 标签在左边,3 - 标签在右边
            Select Case ValUInt(vv)
               Case 0
                  W9RemoveWindowStyle hWndControl, TCS_VERTICAL
                  W9RemoveWindowStyle hWndControl, TCS_BOTTOM
                  W9RemoveWindowStyle hWndControl, TCS_RIGHT
               Case 1
                  W9RemoveWindowStyle hWndControl, TCS_VERTICAL
                  W9RemoveWindowStyle hWndControl, TCS_RIGHT
                  W9AddWindowStyle hWndControl, TCS_BOTTOM
               Case 2
                  W9RemoveWindowStyle hWndControl, TCS_BOTTOM
                  W9RemoveWindowStyle hWndControl, TCS_RIGHT
                  W9AddWindowStyle hWndControl, TCS_VERTICAL
               Case 3
                  W9RemoveWindowStyle hWndControl, TCS_BOTTOM
                  W9AddWindowStyle hWndControl, TCS_VERTICAL
                  W9AddWindowStyle hWndControl, TCS_RIGHT
            End Select
            if FF_TabControl_GetTabCount(hWndControl) = 0 Then
               'FF_TabControl_RemoveAllTabs hWndControl
               FF_TabControl_AddTab hWndControl, "Tab 1", 0
               FF_TabControl_AddTab hWndControl, "Tab 2", 1
               FF_TabControl_AddTab hWndControl, "Tab 3", 2
            End if
         Case "FIXEDWIDTH"  '\固定宽度\2\所有标签都是一样的宽度\False\True,False
            If UCase(vv) = "TRUE" Then
               W9RemoveWindowStyle hWndControl, TCS_RAGGEDRIGHT
               W9AddWindowStyle hWndControl, TCS_RIGHTJUSTIFY
               W9AddWindowStyle hWndControl, TCS_FIXEDWIDTH
            Else
               W9RemoveWindowStyle hWndControl, TCS_RIGHTJUSTIFY
               W9RemoveWindowStyle hWndControl, TCS_FIXEDWIDTH
               W9AddWindowStyle hWndControl, TCS_RAGGEDRIGHT
            End If
         Case "MULTILINE"  '\多行\2\一行不够显示时，是否多行显示全部标签。\False\True,False
            If UCase(vv) = "TRUE" Then
               W9RemoveWindowStyle hWndControl, TCS_SINGLELINE
               W9AddWindowStyle hWndControl, TCS_MULTILINE
            Else
               W9RemoveWindowStyle hWndControl, TCS_MULTILINE
               W9AddWindowStyle hWndControl, TCS_SINGLELINE
            End If
         Case "BUTTONS"  '\按钮模式\2\标签显示为按钮\False\True,False
            If UCase(vv) = "TRUE" Then W9AddWindowStyle hWndControl, TCS_BUTTONS Else W9RemoveWindowStyle hWndControl, TCS_BUTTONS
         Case "NOSCROLL"  '\不滚动\2\选择其他标签时不需要标签页滚动到空间的另一侧\False\True,False
            If UCase(vv) = "TRUE" Then W9AddWindowStyle hWndControl, TCS_SCROLLOPPOSITE Else W9RemoveWindowStyle hWndControl, TCS_SCROLLOPPOSITE
         Case "MULTISELECT"  '\多选\2\当使用按钮模式时，可以选择多个标签。\False\True,False
            If UCase(vv) = "TRUE" Then W9AddWindowStyle hWndControl, TCS_MULTISELECT Else W9RemoveWindowStyle hWndControl, TCS_MULTISELECT
         Case "FLATBUTTON"  '\平按钮\2\选定的标签缩进到背景和其它标签绘制持平。\False\True,False
            If UCase(vv) = "TRUE" Then W9AddWindowStyle hWndControl, TCS_FLATBUTTONS Else W9RemoveWindowStyle hWndControl, TCS_FLATBUTTONS
         Case "ICONLEFT"  '\左图标\2\固定宽度时，图标被放置在左边。\False\True,False
            If UCase(vv) = "TRUE" Then W9AddWindowStyle hWndControl, TCS_FORCEICONLEFT Else W9RemoveWindowStyle hWndControl, TCS_FORCEICONLEFT
         Case "LABELLEFT"  '\左标签\2\固定宽度时，标签被放置在左边。\False\True,False
            If UCase(vv) = "TRUE" Then W9AddWindowStyle hWndControl, TCS_FORCELABELLEFT Else W9RemoveWindowStyle hWndControl, TCS_FORCELABELLEFT
         Case "HOTTRACK"  '\热点追踪\2\鼠标悬停在标签时，自动突出显示。\False\True,False
            If UCase(vv) = "TRUE" Then W9AddWindowStyle hWndControl, TCS_HOTTRACK Else W9RemoveWindowStyle hWndControl, TCS_HOTTRACK
         Case "FOCUSBUTTON"  '\焦点按钮\2\按钮模式时，当标签被鼠标点击时接收输入焦点。\False\True,False
            If UCase(vv) = "TRUE" Then W9AddWindowStyle hWndControl, TCS_FOCUSONBUTTONDOWN Else W9RemoveWindowStyle hWndControl, TCS_FOCUSONBUTTONDOWN
         Case "FOCUSNEVER"  '\无焦点\2\标签永远不接收输入焦点。\False\True,False
            If UCase(vv) = "TRUE" Then W9AddWindowStyle hWndControl, TCS_FOCUSNEVER Else W9RemoveWindowStyle hWndControl, TCS_FOCUSNEVER
         Case "TOOLTIPS"
            If UCase(vv) = "TRUE" Then W9AddWindowStyle hWndControl, TCS_TOOLTIPS Else W9RemoveWindowStyle hWndControl, TCS_TOOLTIPS
         Case "OWNDRAW"  '\自绘\2\控件由自己写代码绘制。\False\True,False
         Case "HEADERTOPPADDING"  '\垂直空位\0\设置每个标签的图标和标签中的标签控件的垂直填充量。\4\
            Dim wi As Long = GetColToolProIndex(ColTool , "HEADERSIDEPADDING")
            Dim w As Long
            If wi > 0 Then w = ValInt(Control.pValue(wi))
            TabCtrl_SetPadding(hWndControl, DpiScaleI(w), DpiScaleI(ValInt(vv)))
         Case "HEADERSIDEPADDING"  '\水平空位\0\设置每个标签的图标和标签中的标签控件的水平填充量。\4\
            Dim wi As Long = GetColToolProIndex(ColTool , "HEADERTOPPADDING")
            Dim h As Long
            If wi > 0 Then h = ValInt(Control.pValue(wi))
            TabCtrl_SetPadding(hWndControl, DpiScaleI(ValInt(vv)), DpiScaleI(h))
         Case "TABHEIGHT"  '\标签高度\0\设置选项卡控件选项卡的高度（用于TCM_SETITEMSIZE）\0\
            Dim wi As Long = GetColToolProIndex(ColTool , "TABWIDTH")
            Dim w As Long
            If wi > 0 Then w = ValInt(Control.pValue(wi))
            TabCtrl_SetItemSize(hWndControl, DpiScaleI(w), DpiScaleI(ValInt(vv)))
         Case "TABWIDTH"  '\位置Y\0\设置选项卡控件选项卡的高度（用于TCM_SETITEMSIZE）此属性仅影响固定宽度模式设置。\0\
            Dim wi As Long = GetColToolProIndex(ColTool , "TABHEIGHT")
            Dim h As Long
            If wi > 0 Then h = ValInt(Control.pValue(wi))
            TabCtrl_SetItemSize(hWndControl, DpiScaleI(ValInt(vv)), DpiScaleI(h))
         Case "CUSTOM"
            If len(vv) > 0 And (ki > 0 Or FF_TabControl_GetTabCount(hWndControl) = 3) Then
               vv = YF_Replace(vv, "\|", Chr(0))
               Dim cc() As String
               Dim u As Long = vbSplit(vv, "|", cc()) -1
               Dim i As Long, xu As Long, ci As Long = -1
               i = ValInt(cc(0))
               if i > 0 Then
                  if i > 999 Then i = 999
                  if u > 0 Then
                     xu = ValInt(cc(1))
                     '创建此选项卡控件的ImageList
                     FF_TabControl_RemoveAllTabs hWndControl
                     Dim FLY_hPicture As HIMAGELIST = TabCtrl_GetImageList(hWndControl)
                     Dim FLY_hIcon As HICON
                     if FLY_hPicture Then ImageList_Destroy FLY_hPicture
                     FLY_hPicture = ImageList_Create(DpiScaleI(16), DpiScaleI(16), ILC_MASK Or ILC_COLOR32, 2, 10)
                     '附加ImageList到选项卡控件
                     TabCtrl_SetImageList(hWndControl, FLY_hPicture)
                     for i = 2 To u -4 Step 4
                        ci += 1
                        Dim TabText As StringW = Utf8toStringW(YF_Replace(cc(i), Chr(0), "|"))
                        Dim iImage As Long = -1
                        if i + 1 <= u Then
                           FLY_hIcon = ImgFileToIcon(YF_Replace(cc(i + 1), Chr(0), "|"))
                           if FLY_hIcon Then
                              ImageList_AddIcon(FLY_hPicture, FLY_hIcon)
                              DestroyIcon FLY_hIcon
                              iImage = ImageList_GetImageCount(FLY_hPicture) -1
                           End if
                        End if
                        TabCtrl_AddTab(hWndControl, iImage, TabText.WstrPtr, 0)
                        if i + 2 > u Then Exit for
                     Next
                     SendMessage(hWndControl, TCM_SETCURSEL, xu, 0)
                     
                  End if
               end if
            end if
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
         aa.hWndForm = hWndForm
         aa.hWndList = hWndList
         aa.nType = nType
         aa.value = @value
         aa.default = @default
         aa.AllList = @AllList
         aa.Rvalue = value
         aa.nName = nName : aa.FomName = FomName '当前被编辑的控件名和窗口名
         customTAB.Show hWndForm, True, Cast(Integer, @aa)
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
   clClName  = "TABCONTROL"
   clType    = 0
   clStyle   = "WS_CHILD,WS_VISIBLE,WS_GROUP,WS_TABSTOP,WS_CLIPCHILDREN,WS_CLIPSIBLINGS,TCS_TABS,TCS_SINGLELINE,TCS_RAGGEDRIGHT"
   clExStyle = "WS_EX_CONTROLPARENT"
   Dim As Long ph, pw, th, tw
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
         Case "STYLE" '\样式\2\指示控件边界的外观和行为。\0 - 标签在顶部,1 - 标签在底部,2 - 标签在左边,3 - 标签在右边
            Select Case ValInt(Control.pValue(ii))
               Case 0
                  clStyle = TextRemoveWindowStyle(clStyle, "TCS_VERTICAL")
                  clStyle = TextRemoveWindowStyle(clStyle, "TCS_BOTTOM")
                  clStyle = TextRemoveWindowStyle(clStyle, "TCS_RIGHT")
               Case 1
                  clStyle = TextRemoveWindowStyle(clStyle, "TCS_VERTICAL")
                  clStyle = TextAddWindowStyle(clStyle, "TCS_BOTTOM")
                  clStyle = TextRemoveWindowStyle(clStyle, "TCS_RIGHT")
               Case 2
                  clStyle = TextAddWindowStyle(clStyle, "TCS_VERTICAL")
                  clStyle = TextRemoveWindowStyle(clStyle, "TCS_BOTTOM")
                  clStyle = TextRemoveWindowStyle(clStyle, "TCS_RIGHT")
               Case 3
                  clStyle = TextAddWindowStyle(clStyle, "TCS_VERTICAL")
                  clStyle = TextRemoveWindowStyle(clStyle, "TCS_BOTTOM")
                  clStyle = TextAddWindowStyle(clStyle, "TCS_RIGHT")
            End Select
         Case "FIXEDWIDTH" '\固定宽度\2\所有标签都是一样的宽度\False\True,False
            If UCase(Control.pValue(ii)) = "TRUE" Then
               clStyle = TextRemoveWindowStyle(clStyle, "TCS_RAGGEDRIGHT")
               clStyle = TextAddWindowStyle(clStyle, "TCS_RIGHTJUSTIFY")
               clStyle = TextAddWindowStyle(clStyle, "TCS_FIXEDWIDTH")
            Else
               clStyle = TextRemoveWindowStyle(clStyle, "TCS_RIGHTJUSTIFY")
               clStyle = TextRemoveWindowStyle(clStyle, "TCS_FIXEDWIDTH")
               clStyle = TextAddWindowStyle(clStyle, "TCS_RAGGEDRIGHT")
            End If
         Case "MULTILINE" '\多行\2\一行不够显示时，是否多行显示全部标签。\False\True,False
            If UCase(Control.pValue(ii)) = "TRUE" Then
               clStyle = TextRemoveWindowStyle(clStyle, "TCS_SINGLELINE")
               clStyle = TextAddWindowStyle(clStyle, "TCS_MULTILINE")
            Else
               clStyle = TextRemoveWindowStyle(clStyle, "TCS_MULTILINE")
               clStyle = TextAddWindowStyle(clStyle, "TCS_SINGLELINE")
            End If
         Case "BUTTONS" '\按钮模式\2\标签显示为按钮\False\True,False
            If UCase(Control.pValue(ii)) = "TRUE" Then clStyle = TextAddWindowStyle(clStyle, "TCS_BUTTONS") Else clStyle = TextRemoveWindowStyle(clStyle, "TCS_BUTTONS")
         Case "NOSCROLL" '\不滚动\2\选择其他标签时不需要标签页滚动到空间的另一侧\False\True,False
            If UCase(Control.pValue(ii)) = "TRUE" Then clStyle = TextAddWindowStyle(clStyle, "TCS_SCROLLOPPOSITE") Else clStyle = TextRemoveWindowStyle(clStyle, "TCS_SCROLLOPPOSITE")
         Case "MULTISELECT" '\多选\2\当使用按钮模式时，可以选择多个标签。\False\True,False
            If UCase(Control.pValue(ii)) = "TRUE" Then clStyle = TextAddWindowStyle(clStyle, "TCS_MULTISELECT") Else clStyle = TextRemoveWindowStyle(clStyle, "TCS_MULTISELECT")
         Case "FLATBUTTON" '\平按钮\2\选定的标签缩进到背景和其它标签绘制持平。\False\True,False
            If UCase(Control.pValue(ii)) = "TRUE" Then clStyle = TextAddWindowStyle(clStyle, "TCS_FLATBUTTONS") Else clStyle = TextRemoveWindowStyle(clStyle, "TCS_FLATBUTTONS")
         Case "ICONLEFT" '\左图标\2\固定宽度时，图标被放置在左边。\False\True,False
            If UCase(Control.pValue(ii)) = "TRUE" Then clStyle = TextAddWindowStyle(clStyle, "TCS_FORCEICONLEFT") Else clStyle = TextRemoveWindowStyle(clStyle, "TCS_FORCEICONLEFT")
         Case "LABELLEFT" '\左标签\2\固定宽度时，标签被放置在左边。\False\True,False
            If UCase(Control.pValue(ii)) = "TRUE" Then clStyle = TextAddWindowStyle(clStyle, "TCS_FORCELABELLEFT") Else clStyle = TextRemoveWindowStyle(clStyle, "TCS_FORCELABELLEF")
         Case "HOTTRACK" '\热点追踪\2\鼠标悬停在标签时，自动突出显示。\False\True,False
            If UCase(Control.pValue(ii)) = "TRUE" Then clStyle = TextAddWindowStyle(clStyle, "TCS_HOTTRACK") Else clStyle = TextRemoveWindowStyle(clStyle, "TCS_HOTTRACK")
         Case "FOCUSBUTTON" '\焦点按钮\2\按钮模式时，当标签被鼠标点击时接收输入焦点。\False\True,False
            If UCase(Control.pValue(ii)) = "TRUE" Then clStyle = TextAddWindowStyle(clStyle, "TCS_FOCUSONBUTTONDOWN") Else clStyle = TextRemoveWindowStyle(clStyle, "TCS_FOCUSONBUTTONDOWN")
         Case "FOCUSNEVER" '\无焦点\2\标签永远不接收输入焦点。\False\True,False
            If UCase(Control.PVALUE(ii)) = "TRUE" Then clStyle = TextAddWindowStyle(clStyle, "TCS_FOCUSNEVER") Else clStyle = TextRemoveWindowStyle(clStyle, "TCS_FOCUSNEVER")
         Case "TOOLTIPS"
            If UCase(Control.pValue(ii)) = "TRUE" Then clStyle = TextAddWindowStyle(clStyle, "TCS_TOOLTIPS") Else clStyle = TextRemoveWindowStyle(clStyle, "TCS_TOOLTIPS")
         Case "OWNDRAW" '\自绘\2\控件由自己写代码绘制。\False\True,False
            If UCase(Control.pValue(ii)) = "TRUE" Then clStyle = TextAddWindowStyle(clStyle, "TCS_OWNERDRAWFIXED")
         Case "HEADERTOPPADDING" '\垂直空位\0\设置每个标签的图标和标签中的标签控件的垂直填充量。\4\
            ph = ValInt(Control.pValue(ii))
         Case "HEADERSIDEPADDING" '\水平空位\0\设置每个标签的图标和标签中的标签控件的水平填充量。\4\
            pw = ValInt(Control.pValue(ii))
         Case "TABHEIGHT" '\标签高度\0\设置选项卡控件选项卡的高度（用于TCM_SETITEMSIZE）\0\
            th = ValInt(Control.pValue(ii))
         Case "TABWIDTH" '\位置Y\0\设置选项卡控件选项卡的高度（用于TCM_SETITEMSIZE）此属性仅影响固定宽度模式设置。\0\
            tw = ValInt(Control.pValue(ii))
         Case "CUSTOM"
            If len(Control.pValue(ii)) > 0 Then
               Dim vv   As String = YF_Replace(Control.pValue(ii), "\|", Chr(0))
               Dim cc() As String
               Dim u    As Long = vbSplit(vv, "|", cc()) -1
               Dim i    As Long, xu As Long, ci As Long = -1
               i = ValInt(cc(0))
               if i > 0 Then
                  if i > 999 Then i = 999
                  if u > 0 Then
                     xu    = ValInt(cc(1))
                     clPro &= StringWtoUtf8(WStr("       '创建此选项卡控件的ImageList")) & vbCrLf
                     clPro &= "       Dim FLY_hPicture As HIMAGELIST = ImageList_Create(DpiScaleI(16), DpiScaleI(16), ILC_MASK Or ILC_COLOR32, 2, 10) " & vbCrLf
                     clPro &= "       Dim FLY_hIcon As HICON " & vbCrLf
                     clPro &= StringWtoUtf8(WStr("       '附加ImageList到选项卡控件 ")) & vbCrLf
                     clPro &= "       TabCtrl_SetImageList(hWndControl, FLY_hPicture) " & vbCrLf
                     clPro &= "       Dim iImage As Long,ti As Long  " & vbCrLf
                     
                     for i = 2 To u -4 Step 4
                        ci += 1
                        Dim TabText As String = YF_Replace(cc(i), Chr(0), "|")
                        TabText = YF_Replace(TabText, Chr(34), Chr(34, 34))
                        clPro   &= "       iImage =-1 " & vbCrLf
                        if i + 1 <= u Then
                           Dim ticon As String = YF_Replace(cc(i + 1), Chr(0), "|")
                           If Len(ticon) Then
                              ticon = *FileToResourceName(ticon)
                              clPro &= "       FLY_hIcon = FLY_ResourceToIcon(""" & ticon & """)" & vbCrLf
                              clPro &= "       if FLY_hIcon Then " & vbCrLf
                              clPro &= "           ImageList_AddIcon(FLY_hPicture, FLY_hIcon)" & vbCrLf
                              clPro &= "           DestroyIcon FLY_hIcon" & vbCrLf
                              clPro &= "           iImage = ImageList_GetImageCount(FLY_hPicture) -1" & vbCrLf
                              clPro &= "       End if " & vbCrLf
                           End If
                        End if
                        Dim ItemData As Long
                        if i + 3 <= u        Then ItemData = ValInt(cc(i + 3))
                        clPro &= "        ti = This." & clName & ".AddTab(" & GetTextToOutText(TabText) & "," & ItemData & ",iImage)" & vbCrLf
                        If i + 2 > u Then Exit For
                        Dim chuanko As String = YF_Replace(cc(i + 2), Chr(0), "|")
                        If CurProIsChildWindow(chuanko) Then
                           clPro &= "      This." & clName & ".BindWindow(ti) = " & chuanko & ".Show(hWndControl)" & vbCrLf
                           clPro &= "      ShowWindow This." & clName & ".BindWindow(ti), SW_HIDE" & vbCrLf
                           clPro &= "     UseGadgetList(NewhWnd) " & vbCrLf
                        End If
                     Next
                     clPro &= "       SendMessage(hWndControl, TCM_SETCURSEL, " & xu & ", 0)" & vbCrLf
                     clPro &= "       ShowWindow This." & clName & ".BindWindow(" & xu & "), SW_SHOW" & vbCrLf
                     
                  End if
               End If
            End if
      End Select
   Next
   clPro &= "      TabCtrl_SetItemSize( hWndControl,DpiScaleI(" & tw & "), DpiScaleI(" & th & "))" & vbCrLf
   clPro &= "      TabCtrl_SetPadding( hWndControl,DpiScaleI("  & pw & "), DpiScaleI(" & ph & "))" & vbCrLf
   clPro &= "      This." & clName & ".SetSize " & vbCrLf
   Dim CONTROLS_NOTIFY As String
   CONTROLS_NOTIFY &= "         If (FLY_pNotify->idFrom = fIDC+" & IDC & ") Then " & vbCrLf
   CONTROLS_NOTIFY &= "             If FLY_pNotify->Code = TCN_SELCHANGING Then" & vbCrLf
   CONTROLS_NOTIFY &= "                 ShowWindow " & Form_clName & "." & clName & ".BindWindow(TabCtrl_GetCurSel(FLY_pNotify->hwndFrom)), SW_HIDE" & vbCrLf
   CONTROLS_NOTIFY &= "             ElseIf FLY_pNotify->Code = TCN_SELCHANGE Then" & vbCrLf
   CONTROLS_NOTIFY &= "                 ShowWindow " & Form_clName & "." & clName & ".BindWindow(TabCtrl_GetCurSel(FLY_pNotify->hwndFrom)), SW_SHOW" & vbCrLf
   CONTROLS_NOTIFY &= "                 SetFocus FLY_pNotify->hwndFrom" & vbCrLf
   CONTROLS_NOTIFY &= "             End If" & vbCrLf
   CONTROLS_NOTIFY &= "         End If"
   Insert_code(ProWinCode, "'[CONTROLS_NOTIFY]", CONTROLS_NOTIFY)
   
   Dim ca    As String = "      Case WM_SIZE" & " ''' "
   Dim other As String = "          If GetDlgCtrlId(hWndControl) = fIDC+" & IDC & " Then  ' " & clName & vbCrLf
   other &= "          "       & Form_clName & "." & clName & ".SetSize " & vbCrLf
   other &= "          End If" & vbCrLf
   Dim ff As Long = InStr(ProWinCode, ca)
   If ff = 0 Then '不存在
      Insert_code(ProWinCode, "'[CONTROL_CASE_OTHER]", ca & vbCrLf & other)
   Else '已经有了
      ProWinCode = Left(ProWinCode, ff + Len(ca) -1) & vbCrLf & other & Mid(ProWinCode, ff + Len(ca))
   End If
   
   Dim CONTROL_CODExx As String
   If Len(clExStyle) = 0 Then clExStyle = "0"
   If Len(clStyle) = 0   Then clStyle   = "0"
   Dim CaptionTxt As String = GetTextToOutText(Control.Caption) '为编译输出文本转换输出文本，可能是多国语言，转换为多国语言字符
   'CONTROL_CODExx &= "   hWndControl = pWindow->AddControl(""" & clClName & """, hWnd, " & IDC & ", " & CaptionTxt & ", " & _
   '   Control.nLeft          & ", "        & Control.nTop       & ", " & Control.nWidth & ", " & Control.nHeight & "," & YF_Replace(clStyle ,"," ," Or ") & " ," & YF_Replace(clExStyle ,"," ," Or ") & _
   '   " , , Cast(Any Ptr, @" & Form_clName & "_CODEPROCEDURE))" & vbCrLf
   CONTROL_CODExx &= "   hWndControl = PanelGadget(fIDC+" & IDC & ", " & _
      " DpiScaleI(" & Control.nLeft          & "), DpiScaleI(" & Control.nTop & "), DpiScaleI(" & Control.nWidth & "),DpiScaleI(" & Control.nHeight & "),DpiScaleI(" & 16 & ")," & _
      YF_Replace(clStyle, ",", " Or ") & ")" & vbCrLf
   
   CONTROL_CODExx &= "   If hWndControl Then " & vbCrLf
   CONTROL_CODExx &= "      SetPropW(hWndControl, ""OLDWNDPROC"", Cast(HANDLE, .SetWindowLongPtrW(hWndControl, GWLP_WNDPROC, Cast(LONG_PTR, @" & Form_clName & "_CODEPROCEDURE))))" & vbCrLf
   CONTROL_CODExx &= "      Dim fp As FormControlsPro_TYPE ptr = new FormControlsPro_TYPE" & vbCrLf
   CONTROL_CODExx &= "      vfb_Set_Control_Ptr(hWndControl,fp)" & vbCrLf
   CONTROL_CODExx &= "      fp->hWndParent = hWnd" & vbCrLf
   CONTROL_CODExx &= "      fp->Index = "          & Control.Index & vbCrLf
   CONTROL_CODExx &= "      fp->IDC = "            & IDC           & vbCrLf
   CONTROL_CODExx &= "      fp->nText = "          & CaptionTxt    & vbCrLf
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
   '真实控件事件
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
            Case "TCN_SELCHANGE", "TCN_KEYDOWN", "TCN_SELCHANGING", "NM_CLICK", "NM_DBLCLK", "NM_RCLICK", "NM_RDBLCLK", "NM_RELEASEDCAPTURE", _
                  "TCN_FOCUSCHANGE", "TCN_GETOBJECT"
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
               dim CALL_CONTROL_CUSTOM As String = "    If IDC = fIDC+" & IDC & " Then  ' " & clName & vbCrLf
               CALL_CONTROL_CUSTOM &= "       tLResult = " & sim
               If Control.Index > -1 Then CALL_CONTROL_CUSTOM &= Control.Index & ","
               CALL_CONTROL_CUSTOM &= ColTool.EveList(ii).gCall & "  " & nFile & ff -1 & "]" & vbCrLf
               CALL_CONTROL_CUSTOM &= "       If tLResult Then Return tLResult" & vbCrLf
               CALL_CONTROL_CUSTOM &= "    End If" & vbCrLf
               Insert_code(ProWinCode, "'[CALL_CONTROL_CUSTOM]", CALL_CONTROL_CUSTOM)
            Case "OWNERDRAW"
               ProWinCode = YF_Replace(ProWinCode, "'{FORM_WM_DRAWITEM}", "      Case WM_DRAWITEM" & vbCrLf & "         Dim lpdis As DRAWITEMSTRUCT Ptr = Cast(Any Ptr, lParam)")
               Dim FORM_WM_DRAWITEM As String = "         If Cast(Long, wParam) = fIDC+" & IDC & "  Then ' " & clName & vbCrLf
               FORM_WM_DRAWITEM &= "           tLResult = " & sim
               If Control.Index > -1 Then FORM_WM_DRAWITEM &= Control.Index & ","
               FORM_WM_DRAWITEM &= ColTool.EveList(ii).gCall & "  " & nFile & ff -1 & "]" & vbCrLf
               FORM_WM_DRAWITEM &= "           If tLResult Then Return tLResult" & vbCrLf
               FORM_WM_DRAWITEM &= "         End If" & vbCrLf
               Insert_code(ProWinCode, "'[FORM_WM_DRAWITEM]", FORM_WM_DRAWITEM)
               
            Case Else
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


Function ImgFileToIcon(ByVal ResImg As String) As HICON  '从资源文件获取图标句柄
   Dim nIcon As HICON
   if Len(ResImg)=0  Then  Return 0
   Dim ffi As Long = InStr(ResImg, "|")
   if ffi > 0 Then ResImg = left(ResImg, ffi -1)
   Dim pa  As WString *266 = GetProRunFile(0,4) & "images\" & ResImg
   nIcon = Load_Icon(pa)

   Function = nIcon
End Function





















