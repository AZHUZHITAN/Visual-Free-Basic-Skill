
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
   ColTool.sName     = "TopMenu"                                  'Name      控件名称，必须英文
   ColTool.sTips     = vfb_LangString("窗口菜单，永远在窗口顶部") 'Tips      鼠标停留在控件图标上提示的内容
   ColTool.uName     = UCase(ColTool.sName)
   ColTool.vIco      = "a.41TP.7Vk]iZX]i+a*7j`SZW`S+b01TP00?TiZsZi[n+b*7jTdawUU+a.41TP.7XIUAXIVn+a*6\BTt\BVi+a*6_pTv_pVk+e2.53TnTDWaXJUb"                     'Ico       字体图标的字符值，字体文件在：VisualFreeBasic5\Settings\iconfont.ttf  如果有 *.ico 文件则优先显示图标文件，而不是字体图标。
   ColTool.Feature   = 4                          'Feature   特征 =0 不使用 =1 主窗口(只能有1个，且永远在第一个) =2 普通控件（有窗口句柄） =3 虚拟控件有界面（无句柄） =4 虚拟控件无界面（组件）
   ColTool.ClassFile = "ClsTopMenu.inc"           'ClassFile 控件类文件名
   ColTool.Only      = 1                          'Only      是否是唯一的，就是一个窗口只能有1个此控件
   ColTool.GROUP     = vfb_LangString("常用控件") 'Group     分组名称，2个中文到4个最佳，属于多个分组，用英文豆号分割
   
   '设置控件的属性（窗口编辑器里的属性和选项，写代码的属性是控件类负责，代码提示则在帮助里修改。）和事件（代码编辑时可选的事件）
   '从配置文件中读取属性和事件，必须保证和DLL同文件下的 Attribute.ini Event.ini 配置文件正常
   '若不想用配置文件，也可以直接用代码赋值配置。
   'language <>0支持多国语言，会去VFB主语言文件里读取语言，修改配置里的文字。
   If AttributeOREvent(ColTool ,True) Then Return -1 '返回 -1 表示发生问题，VFB将会直接退出。
   
   Function = 17 '返回 排序号，控件在 IDE 中控件列表的先后位置，必须从2开始，主窗口 Form=0  Pointer=1 ，其它 2--n  从小到大排列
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
         Case "MENU"  '
           Dim hWndForm As hWnd  = GetParent(hWndControl) 
            Dim yMenu As HMENU = GetMenu(hWndForm)
            if yMenu Then DestroyMenu yMenu
            yMenu = CreateMenu()
            SetMenu(hWndForm, yMenu)
            if Len(vv) = 0 Then
               AppendMenuW yMenu, MF_STRING, 20000, "菜单" '子菜单
            Else
               Dim el() As String, ftvi As Long
               Dim u As Long = vbSplit(vv, chr(1), el())
               for i As Long = 0 To u -1
                  if Len(el(i)) Then
                     Select Case el(i)
                        Case "{"
                           ftvi += 1
                        Case "}"
                           ftvi -= 1
                        Case Else
                           if ftvi = 0 Then
                              dim ff As Long = InStr(el(i), chr(2))
                              if ff > 0 Then el(i) = Left(el(i), ff -1)
                              if el(i) = "-" Then
                                 AppendMenuW yMenu, MF_SEPARATOR, 0, ""
                              Else
                                 Dim mws As StringW = Utf8toStringW(el(i))
                                 AppendMenuW yMenu, MF_STRING, 20000,mws.WStr 
                              end if
                           End if
                     End Select
                  End if
               Next
               
            end if
            DrawMenuBar hWndForm
      End Select
   Next
   Function = 0
End Function
Function Edit_SetControlEvent(ByRef Control As clsControl ,ByRef ColTool As ColToolType ,ByRef ucc As String ,ByRef ss As String) As Long Export '设置控件额外的事件代码
   '编辑：新键控件的事件时，是否需要添加额外的事件代码
   'Control  窗口中的控件,不可修改内容
   'ColTool  控件类型,不可修改内容
   'ucc      大写的，事件名称（窗口名+控件名+事件名） 不要修改这个内容
   'ss       要添加的事件代码，会插入到事件代码里
   '返回     0 不添加额外的事件代码，非0 添加代码
   If InStr(ucc ,"_WM_COMMAND") > 0 Then
      Dim wi As Long = GetColToolProIndex(ColTool ,"MENU")
      If wi > 0 Then
         If Len(Control.PVALUE(wi)) > 0 Then
            ss &= "   Select Case wID" & vbCrLf
            Dim mi   As Long
            Dim el() As String ,ftvi As Long
            Dim meu  As Long = vbSplit(Control.PVALUE(wi) ,!"\&h01" ,el())
            For mi = 0 To meu -1
               el(mi) = Trim(el(mi))
               If Len(el(mi)) Then
                  Select Case el(mi)
                     Case "{"
                        ftvi += 1
                     Case "}"
                        ftvi -= 1
                     Case Else
                        Dim sl() As String
                        Dim uu   As Long = vbSplit(el(mi) ,!"\&h02" ,sl())
                        If uu > 6 Then
                           'MenuEditList(si).zText = sl(0)   'utf8 格式  菜单文字
                           'MenuEditList(si).mnuText = sl(1)  'utf8 格式  代码里的名字
                           'MenuEditList(si).nKeys = sl(2)    '快捷键
                           'MenuEditList(si).nSel = ValInt(sl(3))       '选中
                           'MenuEditList(si).Usable = ValInt(sl(4))      '可用状态
                           'MenuEditList(si).nDraw = ValInt(sl(5))      '自绘
                           'MenuEditList(si).nIco = sl(6)       '图标
                           If sl(0) <> "-" Then ss &= "      Case " & sl(1) & " ' " & sl(0) & vbCrLf & vbCrLf
                        End If
                  End Select
               End if
            Next
            ss &= "   End Select" & vbCrLf
         End If
      End If
      Return 1      
   End If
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
         MenuEditForm.Show hWndForm, True, Cast(Integer, @aa)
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
   clClName = "TOPMENU"
   clType   = 106
   Dim As Long MENUmin, MENUmax '工具栏需要
   MENUmin = IDC
   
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
         Case "MENU" '
            clPro &= "      This." & clName & ".hMenu = CreateMenu " & vbCrLf
            if Len(Control.pValue(ii)) > 0 Then
               Dim mi   As Long
               Dim el() As String, ftv(999) As String, ftvi As Long
               dim meu  As Long = vbSplit(Control.pValue(ii), chr(1), el())
               ftv(0) = "0"
               for mi = 0 To meu -1
                  el(mi) = Trim(el(mi))
                  If Len(el(mi)) Then
                     Select Case el(mi)
                        Case "{"
                           ftvi += 1
                           if ftvi > 99 Then ftvi = 99
                        Case "}"
                           ftvi -= 1
                           if ftvi < 0 Then ftvi = 0
                        Case Else
                           Dim sl() As String
                           Dim uu   As Long = vbSplit(el(mi), chr(2), sl())
                           If uu > 6 Then
                              If Left(sl(6), 9) <> "iconfont|" And Left(sl(6), 6) <> "<vico>" Then sl(6) = *FileToResourceName(sl(6))
                              If sl(0) <> "-"  Then 
                                 clPro &= "      This." & clName & ".AddMenu(" & ftv(ftvi) & "," & GetTextToOutText(sl(0)) & "," & sl(1) & ",""" & sl(6) & """," & _
                                    ValInt(sl(4)) & "," & ValInt(sl(3)) & "," & ValInt(sl(5)) & ",""" & sl(2) & """)" & vbCrLf
                              Else
                                 clPro &= "      This." & clName & ".AddMenu(" & ftv(ftvi) & ",""" & sl(0) & """," & sl(1) & ",""" & sl(6) & """," & _
                                    ValInt(sl(4)) & "," & ValInt(sl(3)) & "," & ValInt(sl(5)) & ",""" & sl(2) & """)" & vbCrLf
                              End if
                              'TopMenu1.AddMenu ( 0,"xxx",1000)
                              'MenuEditList(si).zText = sl(0)   'utf8 格式  菜单文字
                              'MenuEditList(si).mnuText = sl(1)  'utf8 格式  代码里的名字
                              'MenuEditList(si).nKeys = sl(2)    '快捷键
                              'MenuEditList(si).nSel = ValInt(sl(3))       '选中
                              'MenuEditList(si).Usable = ValInt(sl(4))      '可用状态
                              'MenuEditList(si).nDraw = ValInt(sl(5))      '自绘
                              'MenuEditList(si).nIco = sl(6)       '图标
                              if Trim(sl(1)) = "" Then
                                 
                                 MsgBox("VisualFreeBasic", vfb_LangString("菜单名称未设置") & vbCrLf & _
                                    vfb_LangString("菜单控件：") & Utf8toStringW(Form_clName & "." & Control.nName) & vbCrLf & _
                                    vfb_LangString("菜单名称：") & Utf8toStringW(sl(0)), _
                                    MB_OK Or MB_ICONERROR Or MB_DEFBUTTON1 Or MB_APPLMODAL Or MB_TOPMOST, GetMainWinHandle())
                                 Return 3
                              end if
                              DECLARESdim &= "#define " & sl(1) & " " & IDC & vbCrLf
                              IDC           += 1
                              ftv(ftvi + 1) = sl(1)
                           End if
                     End Select
                  End if
               Next
            End if
            If ColTool.uName = "TOPMENU" Then
               clPro &= "      SetMenu hWnd, This." & clName & ".hMenu " & vbCrLf
            end if
      End Select
   Next
   MENUmax = IDC
   
   Insert_code(ProWinCode, "'[CALL_FORM_WM_DESTROY]", _ '主窗口销毁事件，用于虚拟控件和功能控件，处理清理工作
      "       " & Form_clName & "." & clName & ".hWndForm = hWndForm " & vbCrLf & _
      "       " & Form_clName & "." & clName & ".UnLoadControl() "     & vbCrLf)
   
   Dim CONTROL_CODExx As String
   Dim CaptionTxt     As String = GetTextToOutText(Control.Caption) '为编译输出文本转换输出文本，可能是多国语言，转换为多国语言字符
   '虚拟控件，直接画窗口的 ============
   CONTROL_CODExx &= "   fp->VrControls = new FormControlsPro_TYPE '" & StringWtoUtf8(WStr("创建虚拟控件链表")) & vbCrLf
   CONTROL_CODExx &= "   fp = fp->VrControls" & vbCrLf
   CONTROL_CODExx &= "   If fp Then "         & vbCrLf
   CONTROL_CODExx &= "      This."            & clName & ".hWndForm = hWnd " & vbCrLf
   CONTROL_CODExx &= "      fp->hWndParent = hWnd" & vbCrLf
   CONTROL_CODExx &= "      fp->Index = " & Control.Index & vbCrLf
   CONTROL_CODExx &= "      fp->IDC = "   & IDC           & vbCrLf
   CONTROL_CODExx &= "      fp->nText = " & CaptionTxt    & vbCrLf
   '   CONTROL_CODExx &= "      fp->ControlType = " & clType & vbCrLf
   CONTROL_CODExx &= "      This." & clName & ".IDC =" & IDC & vbCrLf
   If 否允许 Then CONTROL_CODExx &= "      This." & clName & ".Enabled = False" & vbCrLf
   If 否显示 Then CONTROL_CODExx &= "      This." & clName & ".Visible = False" & vbCrLf
   
   CONTROL_CODExx &= clPro
   CONTROL_CODExx &= "   End IF" & vbCrLf
   CONTROL_CODExx &= StringWtoUtf8(WStr("   .GetClientRect(hWnd, @rcParent) '加窗口菜单后引起客户区大小改变，必须重新获取")) & vbCrLf & _
      "   rcParent.Right = DpiUnScaleI(rcParent.Right) "  & vbCrLf & _
      "   rcParent.Bottom = DpiUnScaleI(rcParent.Bottom)" & vbCrLf
   Insert_code(ProWinCode, "'[Create control top]", CONTROL_CODExx)
   
   
   '事件处理 ------------------------------
   Dim LeaveHoverI As Long
   '控件事件
   '虚拟控件，直接画窗口的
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
         Dim VIRTUAL_CONTROL_EVENTS As String
         Select Case ColTool.EveList(ii).tMsg
            Case "WM_COMMAND"
               VIRTUAL_CONTROL_EVENTS &= "   If wMsg = " & ColTool.EveList(ii).tMsg & " Then " & vbCrLf
               VIRTUAL_CONTROL_EVENTS &= "      Dim wID As ULong = LoWord(wParam)" & vbCrLf
               VIRTUAL_CONTROL_EVENTS &= "      If wID >= " & MENUmin     & " And wID <= " & MENUmax & " Then"     & vbCrLf
               VIRTUAL_CONTROL_EVENTS &= "         "        & Form_clName & "." & clName & ".hWndForm = hWndForm " & vbCrLf
               VIRTUAL_CONTROL_EVENTS &= "        "         & sim
               If Control.Index > -1 Then VIRTUAL_CONTROL_EVENTS &= Control.Index & ","
               VIRTUAL_CONTROL_EVENTS &= ColTool.EveList(ii).gCall & "  " & nFile & ff -1 & "]" & vbCrLf
               VIRTUAL_CONTROL_EVENTS &= "      End If "           & vbCrLf
               VIRTUAL_CONTROL_EVENTS &= "   End If "              & vbCrLf
            Case "WM_ENTERMENULOOP", "WM_EXITMENULOOP", "WM_MENUCOMMAND", "WM_MENURBUTTONUP"
               VIRTUAL_CONTROL_EVENTS &= "   If wMsg = " & ColTool.EveList(ii).tMsg & " Then " & vbCrLf
               VIRTUAL_CONTROL_EVENTS &= "         "     & Form_clName & "." & clName & ".hWndForm = hWndForm " & vbCrLf
               VIRTUAL_CONTROL_EVENTS &= "        "      & sim
               If Control.Index > -1 Then VIRTUAL_CONTROL_EVENTS &= Control.Index & ","
               VIRTUAL_CONTROL_EVENTS &= ColTool.EveList(ii).gCall & "  " & nFile & ff -1 & "]" & vbCrLf
               VIRTUAL_CONTROL_EVENTS &= "   End If " & vbCrLf
            Case "WM_MEASUREITEM"
               VIRTUAL_CONTROL_EVENTS &= "   If wMsg = " & ColTool.EveList(ii).tMsg & " Then " & vbCrLf
               VIRTUAL_CONTROL_EVENTS &= "      If wParam = 0 Then" & vbCrLf
               VIRTUAL_CONTROL_EVENTS &= "         Dim lPmis As MEASUREITEMSTRUCT Ptr = Cast(Any Ptr, lParam)" & vbCrLf
               VIRTUAL_CONTROL_EVENTS &= "         If lPmis->CtlType = ODT_MENU AndAlso lPmis->itemID >= "     & MENUmin & " AndAlso lPmis->itemID <= " & MENUmax & " Then" & vbCrLf
               VIRTUAL_CONTROL_EVENTS &= "            " & Form_clName & "." & clName & ".hWndForm = hWndForm " & vbCrLf
               VIRTUAL_CONTROL_EVENTS &= "           " & sim
               If Control.Index > -1 Then VIRTUAL_CONTROL_EVENTS &= Control.Index & ","
               VIRTUAL_CONTROL_EVENTS &= ColTool.EveList(ii).gCall & "  " & nFile & ff -1 & "]" & vbCrLf
               VIRTUAL_CONTROL_EVENTS &= "         End If "        & vbCrLf
               VIRTUAL_CONTROL_EVENTS &= "      End If "           & vbCrLf
               VIRTUAL_CONTROL_EVENTS &= "   End If "              & vbCrLf
            Case "WM_DRAWITEM"
               VIRTUAL_CONTROL_EVENTS &= "   If wMsg = " & ColTool.EveList(ii).tMsg & " Then " & vbCrLf
               VIRTUAL_CONTROL_EVENTS &= "      If wParam = 0 Then" & vbCrLf
               VIRTUAL_CONTROL_EVENTS &= "         Dim lPdis As DRAWITEMSTRUCT Ptr = Cast(Any Ptr, lParam)" & vbCrLf
               VIRTUAL_CONTROL_EVENTS &= "         If lPdis->CtlType = ODT_MENU AndAlso lPdis->itemID >= "  & MENUmin & " AndAlso lPdis->itemID <= " & MENUmax & " Then" & vbCrLf
               VIRTUAL_CONTROL_EVENTS &= "            "           & Form_clName & "." & clName & ".hWndForm = hWndForm " & vbCrLf
               VIRTUAL_CONTROL_EVENTS &= "           tLResult = " & sim
               If Control.Index > -1 Then VIRTUAL_CONTROL_EVENTS &= Control.Index & ","
               VIRTUAL_CONTROL_EVENTS &= ColTool.EveList(ii).gCall & "  " & nFile & ff -1 & "]" & vbCrLf
               VIRTUAL_CONTROL_EVENTS &= "           If tLResult Then Return tLResult" & vbCrLf
               VIRTUAL_CONTROL_EVENTS &= "         End If " & vbCrLf
               VIRTUAL_CONTROL_EVENTS &= "      End If "    & vbCrLf
               VIRTUAL_CONTROL_EVENTS &= "   End If "       & vbCrLf
         End Select
         Insert_code(ProWinCode, "'[CALL_FORM_CUSTOM]", VIRTUAL_CONTROL_EVENTS)
         
      End If
   Next
   
   '成功返回0，失败非0
   Function = 0
End Function


























