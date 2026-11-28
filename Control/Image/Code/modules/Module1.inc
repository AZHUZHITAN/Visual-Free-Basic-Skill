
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
   ColTool.sName     = "Image"                                  'Name      控件名称，必须英文
   ColTool.sTips     = vfb_LangString("图像，用来显示一个图像") 'Tips      鼠标停留在控件图标上提示的内容
   ColTool.uName     = UCase(ColTool.sName)
   ColTool.vIco      = "b01TZ00?UCUCaeae+c200WAWhW^WZ+g101.:TFUP^MZl^a_JZmcX^gbbcTWgcTUNbh"         'Ico       字体图标的字符值，字体文件在：VisualFreeBasic5\Settings\iconfont.ttf  如果有 *.ico 文件则优先显示图标文件，而不是字体图标。
   ColTool.Feature   = 3              'Feature   特征 =0 不使用 =1 主窗口(只能有1个，且永远在第一个) =2 普通控件（有窗口句柄） =3 虚拟控件有界面（无句柄） =4 虚拟控件无界面（组件）
   ColTool.ClassFile = "ClsImage.inc" 'ClassFile 控件类文件名
   ColTool.Only      = 0              'Only      是否是唯一的，就是一个窗口只能有1个此控件
   ColTool.GROUP     = vfb_LangString("常用控件,虚拟控件,图形") 'Group     分组名称，2个中文到4个最佳，属于多个分组，用英文豆号分割
   
   '设置控件的属性（窗口编辑器里的属性和选项，写代码的属性是控件类负责，代码提示则在帮助里修改。）和事件（代码编辑时可选的事件）
   '从配置文件中读取属性和事件，必须保证和DLL同文件下的 Attribute.ini Event.ini 配置文件正常
   '若不想用配置文件，也可以直接用代码赋值配置。
   'language <>0支持多国语言，会去VFB主语言文件里读取语言，修改配置里的文字。
   If AttributeOREvent(ColTool ,True) Then Return -1 '返回 -1 表示发生问题，VFB将会直接退出。
   
   Function = 5 '返回 排序号，控件在 IDE 中控件列表的先后位置，必须从2开始，主窗口 Form=0  Pointer=1 ，其它 2--n  从小到大排列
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
      vv = Control.PVALUE(i) '值是 Utf8 格式
      cvv = Utf8toStringW(YF_Replace(vv, Chr(3, 1), vbCrLf))
      '先设置通用部分
      Select Case ColTool.ProList(i).uName
         Case "CAPTION"
            if ColTool.uName <> "STATUSBAR" Then
               SetWindowTextW hWndControl, cvv.WstrPtr
            End If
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
         Case "PERCENT"  ' \调光\0\调光百分比（1-99）\0\
            Dim sy As UInteger = ValUInt(vv)
            If sy < 0 Then sy = 0
            If sy > 99 Then sy = 99
            Control.Style = (Control.Style And &H00FFFFFF) Or (sy Shl 24)
         Case "GRAYSCALE"  '\灰度\2\转换为灰度\False\True,False
            If UCase(vv) = "TRUE" Then Control.Style Or= &H4 Else Control.Style And= Not &H4
         Case "PICTURE" '在控件中显示的图像\\
           Control.Caption = vv
         Case "VICO" '在控件中显示的图像\\

         Case "STRETCH" '是否调整图像大小来适应控件大小\ 0 - 自动适应,1 - 原始大小,2 - 宽度适应,3 - 高度适应,4 - 宽度高度调整
            Dim sy As UInteger = ValUInt(vv)
            If sy < 0 Then sy = 0
            If sy > 15 Then sy = 15
            Control.Style = (Control.Style And &HFFFFF0FF) Or (sy Shl 8)
         Case "ENABLED"
            If UCase(vv) = "TRUE" Then Control.Style Or= &H1 Else Control.Style And= Not &H1
         Case "VISIBLE"
            If UCase(vv) = "TRUE" Then Control.Style Or= &H2 Else Control.Style And= Not &H2
      End Select
   Next
   Function = 0
End Function

Function Edit_ControlPropertyAlter(hWndForm As hWnd, hWndList As hWnd, nType As Long, value As String, default As String, AllList As String,nName As String,rr As String) As Long Export  ' 控件属性修改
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
'         aa.hWndForm = hWndForm
'         aa.hWndList = hWndList
'         aa.nType = nType
'         aa.value = @value
'         aa.default = @default
'         aa.AllList = @AllList
'         aa.Rvalue = value
'  aa.nName = nName : aa.FomName = FomName '当前被编辑的控件名和窗口名
'         StyleForm.Show hWndForm, True, Cast(Integer, @aa)
         value = aa.Rvalue
         Function = len(value)

   End Select
End Function
Function Edit_OnPaint(nDc As HDC, Control As clsControl, ColTool As ColToolType, WinCc As Long, nFile As WString) As Long Export '描绘控件
   '编辑：当被刷新窗口，需要重绘控件时，窗口和实控件由系统绘画，不需要我们在这里处理，虚拟控件必须由此画出来。
   'nDc      目标DC，是内存DC，画在这个DC里。所有控件画完后才输出到窗口显示。一般画虚拟控件，真实控件不需要画。
   'Control  窗口中的控件
   'ColTool  当前控件配置和属性
   'WinCc    主窗口底色，不是本控件底色
   'nFile    当前工程主文件名，带文件夹，用来提取路径用。
   '返回非0  将会立即结束描绘操作，就是在此之后的控件就不会画了。按照最底层的控件先画。
   
   '样式结构：&H12345678   6适应   78 选项 &H1=允许 &H2=显示
   Dim As Long Stretch = (Control.Style And &H00000F00) Shr 8, g = (Control.Style And &H4), s = ((Control.Style And &HFF000000) Shr 24)
   Dim gg     As yGDI = yGDI(nDc, 0, DpiScaleI(Control.nLeft), DpiScaleI(Control.nTop), DpiScaleI(Control.nWidth)+1, DpiScaleI(Control.nHeight)+1)
   Dim vico As String 
   For ii As Long = 1 To ColTool.plU
      Select Case ColTool.ProList(ii).uName
         Case "VICO"
            vico = Utf8toStr(Control.PVALUE(ii))
       End Select
   Next   
   
   If Len(Control.Caption) = 0 And Len(vico)=0 Then
      gg.Brush
      gg.Pen 1, GetSysColor(COLOR_WINDOWTEXT), PS_DASHDOTDOT
      'gg.Font "iconfont", 12

      Dim As Long w = 20, h = 20
      If w > Control.nWidth -6  Then w = Control.nWidth -6
      if h > Control.nHeight -6 then h = Control.nHeight -6
      if w > 5 And h > 5 Then
         
         If ColTool.sIco Then
            DrawIconEx gg.m_Dc,DpiScaleI  (3), DpiScaleI(3), ColTool.sIco, DpiScaleI(16), DpiScaleI(16), NULL, NULL, DI_NORMAL   '   Control.nLeft Control.nTop 
         Else
            'gg.DrawTextS(Control.nLeft + 3, Control.nTop + 3, w, h, WChr(, DT_CENTER Or DT_VCENTER Or DT_SINGLELINE)
            gg.GpDrawVectorIcon(3,3,18,18,ColTool.vico)
         End if
      end if
      gg.Font
      Dim nn As StringW = Utf8toStringW(Control.nName)
      if Control.Index > -1 Then nn &= "(" & Control.Index & ")"
      w = Control.nWidth -26
      if w > 5 And h > 5 Then
         gg.DrawTextS  23, 3, Control.nWidth -6, Control.nHeight -6, nn    '   Control.nLeft +    Control.nTop + 
      End if
      gg.DrawFrame 0, 0, Control.nWidth, Control.nHeight     '     Control.nLeft      Control.nTop
   Else
      Dim pp As String = Control.Caption
      Dim As Long x, y, w, h, ww, hh, iw, ih, p
      ww = Control.nWidth
      hh = Control.nHeight
      If Len(vico) Then
         iw = IIf(ww > hh, hh, ww)
         ih = iw
      Else
         x = InStr(pp, "|")
         If x > 0 Then pp = Left(pp, x -1)
         Dim tFile As StringW = nFile
         gg.GpLoadImgFile Getpathpart(tFile) & "\images\" & Utf8toStringW(pp)
         
         'iw = gg.m_ImgWidth  '/ gg.m_DpiX
         'ih = gg.m_ImgHeight '/ gg.m_DpiY
         GdipGetImageWidth(gg.nGpimage, @iw) '获得图像宽和高'
         GdipGetImageHeight(gg.nGpimage, @ih)
      End If
      x = 0 : y = 0 '  Control.nLeft   Control.nTop 
      
      Select Case Stretch
         Case 0
            w = ww
            h = (ww / iw) * ih
            If h > hh Then
               w = (hh / ih) *iw
               h = hh
            End If
            x += (ww - w) / 2 : y += (hh - h) / 2
         Case 1
            x += (ww - iw) / 2 : y += (hh - ih) / 2 : w = iw : h = ih
         Case 2
            w = ww
            h = (ww / iw) * ih
            x += (ww - w) / 2 : y += (hh - h) / 2
         Case 3
            w = (hh / ih) *iw
            h = hh
            x += (ww - w) / 2 : y += (hh - h) / 2
         Case 4
            w = ww
            h = hh
      End Select
      If Len(vico) Then
         gg.GpDrawVectorIcon(x, y, w, h,vico)
      Else
         gg.GpDrawCopyImg (x, y, w, h, 0, 0, iw, ih)
      end if
   End If
   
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
   clType   = 103
   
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
         Case "PERCENT" ' \调光\0\调光百分比（1-99）\0\
            clPro &= "      This." & clName & ".Percent = " & ValInt(Control.pValue(ii)) & vbCrLf
         Case "GRAYSCALE" '\灰度\2\转换为灰度\False\True,False
            clPro &= "      This." & clName & ".GrayScale = " & Control.PVALUE(ii) & vbCrLf
         Case "PICTURE" '在控件中显示的图像\\     Picture
            If Len(Control.PVALUE(ii)) Then
               Dim sst As String = *FileToResourceName(Control.PVALUE(ii))
               If Len(sst) = 0 Then
                  clPro &= "      fp->nText = """"" & vbCrLf
               Else
                  clPro &= "      fp->nText = """ & sst & """" & vbCrLf
               End If
            End If
         Case "VICO" '在控件中显示的图像\\     Picture
            If Len(Control.PVALUE(ii)) Then
               clPro &= "      This." & clName & ".VICO = """ & Control.PVALUE(ii) & """" & vbCrLf
            End If
         Case "STRETCH" '是否调整图像大小来适应控件大小\ 0 - 自动适应,1 - 原始大小,2 - 宽度适应,3 - 高度适应,4 - 宽度高度调整
            clPro &= "      This." & clName & ".Stretch = " & ValInt(Control.PVALUE(ii)) & vbCrLf
      End Select
   Next
   
   Dim CONTROL_CODExx As String
   Dim CaptionTxt     As String = GetTextToOutText(Control.Caption) '为编译输出文本转换输出文本，可能是多国语言，转换为多国语言字符
   '虚拟控件，直接画窗口的 ============
   CONTROL_CODExx &= "   fp->VrControls = new FormControlsPro_TYPE '" & StringWtoUtf8(WStr("创建虚拟控件链表")) & vbCrLf
   CONTROL_CODExx &= "   fp = fp->VrControls" & vbCrLf
   CONTROL_CODExx &= "   If fp Then "         & vbCrLf
   CONTROL_CODExx &= "      This."            & clName & ".hWndForm = hWnd " & vbCrLf
   
   CONTROL_CODExx &= "      fp->hWndParent = hWnd" & vbCrLf
   CONTROL_CODExx &= "      fp->Index = "          & Control.Index & vbCrLf
   CONTROL_CODExx &= "      fp->IDC = "            & IDC           & vbCrLf
   CONTROL_CODExx &= "      fp->nText = "          & CaptionTxt    & vbCrLf
   '   CONTROL_CODExx &= "      fp->ControlType = " & clType & vbCrLf
   CONTROL_CODExx &= "      This." & clName & ".IDC =" & IDC & vbCrLf
   If 否允许 Then CONTROL_CODExx &= "      This." & clName & ".Enabled = False" & vbCrLf
   If 否显示 Then CONTROL_CODExx &= "      This." & clName & ".Visible = False" & vbCrLf
   
   CONTROL_CODExx &= clPro
   CONTROL_CODExx &= "   End IF" & vbCrLf
   Insert_code(ProWinCode, "'[Create control]", CONTROL_CODExx)
   
   
   '事件处理 ------------------------------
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
         dim VIRTUAL_CONTROL_EVENTS As String = "   If wMsg = " & ColTool.EveList(ii).tMsg & " Then " & vbCrLf
         VIRTUAL_CONTROL_EVENTS &= "      "    & Form_clName & "." & clName & ".hWndForm = hWndForm "    & vbCrLf
         VIRTUAL_CONTROL_EVENTS &= "      If " & Form_clName & "." & clName & ".HitTest(xPos,yPos) Then" & vbCrLf
         VIRTUAL_CONTROL_EVENTS &= "         " & sim
         If Control.Index > -1 Then VIRTUAL_CONTROL_EVENTS &= Control.Index & ","
         VIRTUAL_CONTROL_EVENTS &= ColTool.EveList(ii).gCall & "  " & nFile & ff -1 & "]" & vbCrLf
         VIRTUAL_CONTROL_EVENTS &= "          Return 0 "     & vbCrLf
         VIRTUAL_CONTROL_EVENTS &= "      End if "           & vbCrLf
         VIRTUAL_CONTROL_EVENTS &= "   End If "              & vbCrLf
         Insert_code(ProWinCode, "'[VIRTUAL_CONTROL_EVENTS]", VIRTUAL_CONTROL_EVENTS)
      End If
   Next
   
   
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
























