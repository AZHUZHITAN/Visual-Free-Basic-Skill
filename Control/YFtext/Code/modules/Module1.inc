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
   ColTool.sName     = "YFtext" 'Name      控件名称，必须英文
   ColTool.sTips     = vfb_LangString("文字输入控件，带标签显示。") 'Tips      鼠标停留在控件图标上提示的内容
   ColTool.uName     = UCase(ColTool.sName)
   ColTool.vIco      = "b01TP00?TWZBbwWu+a.41TP.7VnVPZdVP+a*6XdVPXdbN+a*6VnbPZZbP+e200TPTP0:0_ASfX_X`"                          'Ico       字体图标的字符值，字体文件在：VisualFreeBasic5\Settings\iconfont.ttf  如果有 *.ico 文件则优先显示图标文件，而不是字体图标。
   ColTool.Feature   = 2                               'Feature   特征 =0 不使用 =1 主窗口(只能有1个，且永远在第一个) =2 普通控件（有窗口句柄） =3 虚拟控件有界面（无句柄） =4 虚拟控件无界面（组件）
   ColTool.ClassFile = "ClsYFtext.inc"                 'ClassFile 控件类文件名
   ColTool.Only      = 0                               'Only      是否是唯一的，就是一个窗口只能有1个此控件
   ColTool.GROUP     = vfb_LangString("勇芳系列,文本") 'Group     分组名称，2个中文到4个最佳，属于多个分组，用英文豆号分割
   
   '设置控件的属性（窗口编辑器里的属性和选项，写代码的属性是控件类负责，代码提示则在帮助里修改。）和事件（代码编辑时可选的事件）
   '从配置文件中读取属性和事件，必须保证和DLL同文件下的 Attribute.ini Event.ini 配置文件正常
   '若不想用配置文件，也可以直接用代码赋值配置。
   'language <>0支持多国语言，会去VFB主语言文件里读取语言，修改配置里的文字。
   If AttributeOREvent(ColTool ,True) Then Return -1 '返回 -1 表示发生问题，VFB将会直接退出。
   
   Function = 59  '返回 排序号，控件在 IDE 中控件列表的先后位置，必须从2开始，主窗口 Form=0  Pointer=1 ，其它 2--n  从小到大排列
   
End Function
Function Edit_AddControls(cw As CWindow Ptr,hParent As HWND,IDC As ULong ,Caption As WString, x As Long, y As Long, w As Long, h As Long,WndProc As Any Ptr) As HWND Export '增加1个控件 
   '编辑：窗口刚被打开，需要新建，返回新建后的控件窗口句柄
   'cw      基于CWindow创建，这是当前窗口的 CWindow 指针
   'hParent 父窗口句柄
   'IDC     控件IDC号
   'Caption 控件标题
   'xywh    位置
   'WndProc 主窗口处理消息的函数地址(窗口消息回调函数)

    Function = cw->AddControl("LABEL", hParent, IDC, Caption, x, y, w, h,WS_CHILD Or WS_VISIBLE Or WS_CLIPSIBLINGS Or SS_LEFT Or WS_GROUP Or SS_OWNERDRAW , , , WndProc)

End Function

Function Edit_SetControlProperty(ByRef Control As clsControl, ByRef ColTool As ColToolType, ki As Long) As Long Export '设置控件属性
   '编辑：新创建控件、修改控件属性后，都调用1次
   'Control  窗口中的控件
   'ColTool  当前控件配置和属性
   'ki       被修改的属性索引，=0为全部
   Dim hWndControl As hWnd = Control.nHwnd
   Dim vv          As String, cvv As StringW, i As Long
   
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
            Dim pa  As WString * 266 = GetProRunFile(0, 4)
            Dim svv As String, fvv As Long = InStr(vv, "|")
            If fvv = 0 Then svv = vv Else svv = Left(vv, fvv -1)
            pa &= "images\" & Utf8toStringW(svv)
            Dim hIcon As HICON = LoadImageW(Null, pa, IMAGE_ICON, 0, 0, LR_DEFAULTSIZE Or LR_LOADFROMFILE)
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
            
         Case "TEXTSCROLLBARS"
            
         Case "TEXT"
            Control.Caption = vv
            'SetWindowTextW hWndControl, cvv
         Case "PASSWORDCHAR"
            
         Case "MAXLENGTH"
            
         Case "TEXTALIGN"
            
         Case "LOCKED" '只读
            
         Case "HIDESELECTION" '隐藏所选
         Case "MULTILINE"     '多行编辑
         Case "PRESETS"       '
            If ki Then
               Dim ii As Long, Li As Long, Ri As Long, Mi As Long, Lk As Long, Rk As Long, ni As Long, ui As Long, LVi As Long, RVi As Long
               For ii = 1 To ColTool.plU
                  Select Case ColTool.ProList(ii).uName
                     Case "LTEXT"
                        Li = ii
                     Case "RTEXT"
                        Ri = ii
                     Case "PASSWORDCHAR"
                        Mi = ii
                     Case "LSPACE"
                        lk = ii
                     Case "RSPACE"
                        Rk = ii
                     Case "NUMBER" '\数字模式\2\只运行输入0到9的数字\FALSE\TRUE,FALSE
                        ni = ii
                     Case "UPDOWN"
                        ui = ii
                     Case "LVICO"
                        LVi = ii
                     Case "RVICO"
                        Rvi = ii
                        
                  End Select
               Next
               Select Case ValInt(vv) '0 - 控件预设选择,1 - 账号,2 - 密码,3 - 查找,4 - 数值输入
                  Case 0
                     
                  Case 1 ' 主要
                     Control.PVALUE(Li)  = ""
                     Control.PVALUE(Ri)  = ""
                     Control.PVALUE(Mi)  = ""
                     Control.PVALUE(Lk)  = "20"
                     Control.PVALUE(Rk)  = "0"
                     Control.PVALUE(ni)  = "False" '
                     Control.PVALUE(ui)  = "False" '
                     Control.PVALUE(LVi) = "c01TZX`Uv[L[Q+d.42TZ22.5VZ^Z_G\dVkUp" '
                     Control.PVALUE(RVi) = "" '
                  Case 2 ' 次要
                     Control.PVALUE(Li)  = ""
                     Control.PVALUE(Ri)  = "*"
                     Control.PVALUE(Mi)  = "*"
                     Control.PVALUE(Lk)  = "20"
                     Control.PVALUE(Rk)  = "20"
                     Control.PVALUE(ni)  = "False" '
                     Control.PVALUE(ui)  = "False" '
                     Control.PVALUE(LVi) = "b100SiSs?TtZTam]g+d.41UA.7WvTS[i\TUtW[+c200ZB\[WcW`+a.42UU2.6\Oap\O_l" '
                     Control.PVALUE(RVi) = "f00101UU.7UL[YZL`Y^B`UcP[_]iVVZ[VlUL[Y+c200Z^YnV_V_" '
                  Case 3 ' 成功
                     Control.PVALUE(Li)  = ""
                     Control.PVALUE(Ri)  = ""
                     Control.PVALUE(Mi)  = ""
                     Control.PVALUE(Lk)  = "0"
                     Control.PVALUE(Rk)  = "20"
                     Control.PVALUE(ni)  = "False" '
                     Control.PVALUE(ui)  = "False" '
                     Control.PVALUE(LVi) = ""      '
                     Control.PVALUE(RVi) = "c01TdTmTg^[^[+a.41UU03.5caci_^_w+c200XcX`VbVb" '
                  Case 4 '
                     Control.PVALUE(Li)  = ""
                     Control.PVALUE(Ri)  = ""
                     Control.PVALUE(Mi)  = ""
                     Control.PVALUE(Lk)  = "0"
                     Control.PVALUE(Rk)  = "0"
                     Control.PVALUE(ni)  = "True" '
                     Control.PVALUE(ui)  = "True" '
                     Control.PVALUE(LVi) = ""     '
                     Control.PVALUE(RVi) = ""     '
                     
               End Select
               Control.PVALUE(i) = wStrToUtf8("0 - 控件预设选择")
            End If
      End Select
   Next
   Function = 0
End Function

Function Edit_ControlPropertyAlter(hWndForm As hWnd, hWndList As hWnd, nType As Long, value As String, default As String, AllList As String, nName As String, FomName As String) As Long Export ' 控件属性修改
   '字符全部是UTF8 编辑：用户点击窗口属性，修改属性时，1--6由EXE处理，7 或其它由本DLL处理
   'hWndForm   EXE 主窗口句柄
   'hWndList   控件属性显示窗口句柄（是List控件）Dim z As ZString Ptr = Cast(Any Ptr ,FF_ListBox_GetItemData(aa.hWndList,Index)) '当前属性值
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
         aa.nName = nName : aa.FomName = FomName '当前被编辑的控件名和窗口名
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
   Dim gg     As yGDI = nDc
   Dim tip文本     As WString * 50
   Dim L文本       As WString * 30
   Dim R文本       As WString * 30
   Dim F外框       As Boolean '外框在控件周围，标签显示也在其中，否则只在输入文字的地方，标签显示在外面。
   Dim Up上下      As Boolean '控件后面添加上下调节控件，来调节数字
   Dim 密码        As WString * 2 '
   Dim L左边空间   As Long '左边空间大小，100%DPI时的像素单位，自动感知DPI缩放，数值为100%DPI。
   Dim R右边空间   As Long '右边空间大小，100%DPI时的像素单位，自动感知DPI缩放，数值为100%DPI。
   Dim Color主文本 As Long ' 主文本的颜色，就是输入文字的显示的颜色。（GDI颜色值，用BGR(r,g,b)）
   Dim Color提示   As Long '显示提示时的文本的颜色，就是输入文字的显示的颜色（GDI颜色值，用BGR(r,g,b)）
   Dim Color左边   As Long '左边标签文本的颜色。（GDI颜色值，用BGR(r,g,b)）
   Dim Color右标   As Long '右标签文本的颜色 （GDI颜色值，用BGR(r,g,b)）
   Dim Color底色   As Long '控件整体的底色（GDI颜色值，用BGR(r,g,b)）
   Dim Color主底   As Long '主文本显示的底色（GDI颜色值，用BGR(r,g,b)）
   Dim Color线框   As Long '平常或失去焦点显示的线框颜色（GDI颜色值，用BGR(r,g,b)）
   Dim Color焦点   As Long '控件获取到焦点显示的线框颜色（GDI颜色值，用BGR(r,g,b)）
   Dim lvico       As String
   Dim rvico       As String
   Dim ii          As Long
   For ii = 1 To ColTool.plU
      Select Case ColTool.ProList(ii).uName
         Case "TIPTEXT"
            tip文本 = Utf8toStringW(Control.PVALUE(ii))
         Case "LTEXT"
            L文本 = Utf8toStringW(Control.PVALUE(ii))
         Case "RTEXT"
            R文本 = Utf8toStringW(Control.PVALUE(ii))
         Case "LVICO"
            lvico = Utf8toStr(Control.PVALUE(ii))
         Case "RVICO"
            rvico = Utf8toStr(Control.PVALUE(ii))
         Case "FRAME"
            F外框 = IIf(UCase(Control.PVALUE(ii)) = "TRUE", True, False)
         Case "UPDOWN"
            Up上下 = IIf(UCase(Control.PVALUE(ii)) = "TRUE", True, False)
         Case "PASSWORDCHAR"
            密码 = Utf8toStringW(Control.PVALUE(ii))
         Case "LSPACE"
            L左边空间 = ValInt(Control.PVALUE(ii))
         Case "RSPACE"
            R右边空间 = ValInt(Control.PVALUE(ii))
         Case "ZCOLOR"
            Color主文本 = GetCodeColorGDI(GetColorText(Control.PVALUE(ii)))
         Case "TCOLOR"
            Color提示 = GetCodeColorGDI(GetColorText(Control.PVALUE(ii)))
         Case "LCOLOR"
            Color左边 = GetCodeColorGDI(GetColorText(Control.PVALUE(ii)))
         Case "RCOLOR"
            Color右标 = GetCodeColorGDI(GetColorText(Control.PVALUE(ii)))
         Case "DCOLOR"
            Color底色 = GetCodeColorGDI(GetColorText(Control.PVALUE(ii)))
         Case "ZDCOLOR"
            Color主底 = GetCodeColorGDI(GetColorText(Control.PVALUE(ii)))
         Case "KCOLOR"
            Color线框 = GetCodeColorGDI(GetColorText(Control.PVALUE(ii)))
         Case "JCOLOR"
            Color焦点 = GetCodeColorGDI(GetColorText(Control.PVALUE(ii)))
      End Select
   Next
   gg.Cls IIf(Color底色 = -1, WinCc, Color底色)
   
   Dim dpi As Single = gg.Dpi
   gg.dpi = 1
   Dim ww As Long = gg.m_Width, hh As Long = gg.m_Height
   Dim As Long x = 3, y = 3, w = ww -6, h = hh - 6, k
   If F外框 = 0 Then
      x += dpi * L左边空间
      w -= dpi * (R右边空间 + L左边空间)
   End If
   gg.Brush Color主底
   If Color焦点 = -1 And Color线框 = -1 Then
      gg.Pen 0, 0
   ElseIf Color焦点 = -1 Then
      gg.Pen 1, Color线框
   Else
      If Control.IsSelected Then
         gg.Pen 1, Color焦点
         k = 1
      Else
         gg.Pen 1, Color线框
      End If
   End If
   gg.DrawFrame x, y, w, h
   If k Then
      Dim As UByte r, g, b, r1 = GetRValue(Color焦点), g1 = GetGValue(Color焦点), b1 = GetBValue(Color焦点), r2 = GetRValue(Color底色), g2 = GetGValue(Color底色), b2 = GetBValue(Color底色)
      Dim a As Single
      gg.Brush
      For k = 1 To 2
         a = 1 - k * 0.35
         r = Int((r1 * a) + (r2 * (1 - a)))
         g = Int((g1 * a) + (g2 * (1 - a)))
         b = Int((b1 * a) + (b2 * (1 - a)))
         gg.Pen 1, BGR(r, g, b)
         gg.DrawFrame x - k, y - k, w + k * 2, h + k * 2
      Next
   End If
   
   
   Dim evv() As String, cc As Long
   vbSplit(Control.Font, ",", evv())
   ReDim Preserve evv(5)

   If ValInt(evv(1)) = 0 Then evv(1) = "9"
   If Len(evv(0)) = 0    Then evv(0) = "SimSun" '宋体
   gg.Font(Utf8toStringW(evv(0)), DpiScaleI(ValInt(evv(1))), ValInt(evv(2)), ValInt(evv(3)), ValInt(evv(4)), ValInt(evv(5)))
   
   Dim bi       As Single = DpiScaleF(ValInt(evv(1)) / 9)
   Dim 图标尺寸 As Single = bi * 14
   If L左边空间 Then
      cc = IIf(Color左边 = -1, IIf(Color主文本 = -1, 0, Color主文本), Color左边)
      gg.SetColor cc
      x = IIf(F外框, DpiScaleI(3) + 3, 0)
      w = DpiScaleI(L左边空间)
      If Len(lvico) > 0 And Len(L文本) > 0 Then '有文字有图标
         gg.GpDrawVectorIcon(x, (hh - 图标尺寸) / 2, 图标尺寸, 图标尺寸, lvico)
         gg.DrawTextS x + 图标尺寸 + DpiScaleI(3), 3, w - 图标尺寸 - DpiScaleI(6), h, L文本, DT_VCENTER Or DT_SINGLELINE Or DT_NOPREFIX Or DT_WORD_ELLIPSIS
      ElseIf Len(lvico) > 0 Then '只有图标
         gg.GpDrawVectorIcon(x + (w - 图标尺寸) / 2, (hh - 图标尺寸) / 2, 图标尺寸, 图标尺寸, lvico)
      ElseIf Len(L文本) > 0 Then '只有文字
         gg.DrawTextS x, 3, w - DpiScaleI(3), h, L文本, DT_VCENTER Or DT_SINGLELINE Or DT_NOPREFIX Or DT_WORD_ELLIPSIS
      End If
   End If
   If R右边空间 Then
      cc = IIf(Color右标 = -1, IIf(Color主文本 = -1, 0, Color主文本), Color右标)
      gg.SetColor cc
      w = DpiScaleI(R右边空间)
      x = ww - w + 1 - IIf(F外框, DpiScaleI(3) + 3, 0)
      If Len(rvico) > 0 And Len(R文本) > 0 Then '有文字有图标
         gg.GpDrawVectorIcon(x, (hh - 图标尺寸) / 2, 图标尺寸, 图标尺寸, rvico)
         gg.DrawTextS x + 图标尺寸 + DpiScaleI(3), 3, w - 图标尺寸 - DpiScaleI(6), h, R文本, DT_VCENTER Or DT_SINGLELINE Or DT_NOPREFIX Or DT_WORD_ELLIPSIS
      ElseIf Len(rvico) > 0 Then '只有图标
         gg.GpDrawVectorIcon(x + (w - 图标尺寸) / 2, (hh - 图标尺寸) / 2, 图标尺寸, 图标尺寸, rvico)
      ElseIf Len(R文本) > 0 Then '只有文字
         gg.DrawTextS x, 3, w - DpiScaleI(3), h, R文本, DT_VCENTER Or DT_SINGLELINE Or DT_NOPREFIX Or DT_WORD_ELLIPSIS
      End If
   End If
   'If L左边空间 Then
   '   cc = IIf(Color左边 = -1, IIf(Color主文本 = -1, 0, Color主文本), Color左边)
   '   If DrawIco(gg, lvico, ValInt(evv(1)), cc, DpiScaleI(3) + 3, 3, DpiScaleI(L左边空间), h) = 0 Then
   '      gg.SetColor cc
   '      gg.DrawTextS DpiScaleI(3) + 3, 3, DpiScaleI(L左边空间), h, L文本, DT_VCENTER Or DT_SINGLELINE Or DT_NOPREFIX Or DT_WORD_ELLIPSIS
   '   End If
   'End If
   'If R右边空间 Then
   '   cc = IIf(Color右标 = -1, IIf(Color主文本 = -1, 0, Color主文本), Color右标)
   '   If DrawIco(gg, rvico, ValInt(evv(1)), cc, w - DpiScaleI(R右边空间) -3, 3, DpiScaleI(R右边空间), h) = 0 Then
   '      gg.SetColor cc
   '      gg.DrawTextS w - DpiScaleI(R右边空间) -3, 3, DpiScaleI(R右边空间), h, R文本, DT_VCENTER Or DT_SINGLELINE Or DT_NOPREFIX Or DT_WORD_ELLIPSIS Or DT_RIGHT
   '   End If
   'End If
   x = 3 + dpi * L左边空间 + dpi * 5
   w = ww -6 - dpi * (R右边空间 + L左边空间) - dpi * 10
   If Up上下 Then w -= 18 *dpi
   If Len(Control.Caption) Then
      gg.SetColor IIf(Color主文本 = -1, 0, Color主文本)
      Dim k As Long = Len(密码)
      If k Then
         gg.DrawTextS x, 3, w, h, Wstring(LenW(Utf8toStringW(Control.Caption)), 密码), DT_VCENTER Or DT_SINGLELINE Or DT_NOPREFIX Or DT_WORD_ELLIPSIS
      Else
         gg.DrawTextS x, 3, w, h, Utf8toStringW(Control.Caption), DT_VCENTER Or DT_SINGLELINE Or DT_NOPREFIX Or DT_WORD_ELLIPSIS
      end if
   Else
      If Len(tip文本) Then
         gg.SetColor IIf(Color提示 = -1, 0, Color提示)
         gg.DrawTextS x, 3, w, h, tip文本, DT_VCENTER Or DT_SINGLELINE Or DT_NOPREFIX Or DT_WORD_ELLIPSIS
      End If
   End If
   If Up上下 Then
      x = ww       - (R右边空间 + 18) *dpi -3
      h = (hh -12) / 2
      w = dpi      * 16
      gg.Brush GetSysColor(COLOR_BTNFACE) '按钮表面
      gg.Pen 1, 0
      gg.DrawFrame x, 5, w, h
      gg.DrawFrame x, 7 + h, w, h
      gg.Brush 0
      gg.Pen 0, 0
      gg.DrawEllipse x + w * 0.4, 5 + h * 0.2, w * 0.3, h * 0.6
      gg.DrawEllipse x + w * 0.4, 7 + h + h * 0.3, w * 0.3, h * 0.6
      
      
   End If
   Function = 1
End Function
Function DrawIco(gg As yGDI, Tico As String, z As Long, c As Long, x As Long, y As Long, w As Long, h As Long) As Long '描绘图标，非图标返回0，图标返回非0
   If Tico = "" Then Return 0
   Dim bi   As Single = DpiScaleF(z / 9)
   Dim 尺寸 As Single = bi         * 14
   Dim As Long tx = (w - 尺寸) / 2 + x, ty = (h - 尺寸) / 2 + y, tw = 尺寸, th = 尺寸
   gg.GpDrawVectorIcon(tx, ty, tw, th, Tico)
   
   Function = 1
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
   Dim ii As Long, UpDown As Long
   Dim As String clClName, clName, clStyle, clExStyle, clPro
   Dim As Long   否允许, 否显示
   
   Dim As Long clType '为了解释代码里用，>=100 为虚拟控件  100=LABEL 1=TEXT
   clName = Control.nName
   If Control.Index > -1 Then clName &= "(" & Control.Index & ")"
   clClName  = "YFtext"
   clType    = 1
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
            
         Case "MAXLENGTH" '\最大字数\0\设置可以在控件中输入最多的字符数。零等于无限的文本。\0\
            If ValInt(Control.PVALUE(ii)) > 0 Then clPro &= "      This." & clName & ".MaxLength = " & Control.PVALUE(ii) & vbCrLf
         Case "PASSWORDCHAR" '\密码文字\1\为编辑控件中键入的每个字符显示一个星号（*）或其它字符。仅适用于单行编辑控件。\\
            If Len(Control.PVALUE(ii)) > 0 Then clPro &= "      This." & clName & ".PasswordChar = """ & Control.PVALUE(ii) & """" & vbCrLf
         Case "LOCKED" '\只读模式\2\是否可以更改编辑控件中的文本。\TRUE\TRUE,FALSE
            If UCase(Control.PVALUE(ii)) = "TRUE" Then clStyle = TextAddWindowStyle(clStyle, "ES_READONLY")
         Case "HIDESELECTION" '\隐藏所选\2\当编辑控件失去焦点时隐藏所选内容。\FALSE\TRUE,FALSE
            If UCase(Control.PVALUE(ii)) <> "TRUE" Then clStyle = TextAddWindowStyle(clStyle, "ES_NOHIDESEL")
         Case "MULTILINE" '\多行编辑\2\编辑控件的文本是否可以跨越多行。\FALSE\TRUE,FALSE
            If UCase(Control.PVALUE(ii)) = "TRUE" Then
               clStyle = TextAddWindowStyle(clStyle, "ES_MULTILINE")
               
            End If
         Case "NUMBER" '\数字模式\2\只运行输入0到9的数字\FALSE\TRUE,FALSE
            clPro &= "      This." & clName & ".Number = " & IIf(UCase(Control.PVALUE(ii)) = "TRUE", "True", "False") & vbCrLf
         Case "LEFTMARGIN" '\左边距\0\设置文本框左边距（像素）。自动响应DPI缩放。\0\
            If ValInt(Control.pValue(ii)) > 0 Then clPro &= "      This." & clName & ".MarginLeft = " & Control.pValue(ii) & vbCrLf
         Case "RIGHTMARGIN" '\右边距\0\设置文本框右边距（像素）。自动响应DPI缩放。\0\
            If ValInt(Control.pValue(ii)) > 0 Then clPro &= "      This." & clName & ".MarginRight = " & Control.pValue(ii) & vbCrLf
         Case "AUTOHSCROLL" '\水平滚动\2\当用户在行尾键入一个字符时，自动向右滚动10个字符。当用户按下ENTER键时，控件将所有文本回滚到零位。\True\True,False
            If UCase(Control.PVALUE(ii)) = "TRUE" Then clStyle = TextAddWindowStyle(clStyle, "ES_AUTOHSCROLL")
         Case "AUTOVSCROLL" '\垂直滚动\2\当用户按下最后一行的ENTER键时，自动将文本向上滚动一页\False\True,False
            If UCase(Control.PVALUE(ii)) = "TRUE" Then clStyle = TextAddWindowStyle(clStyle, "ES_AUTOVSCROLL")
         Case "TIPTEXT"
            If Len(Control.PVALUE(ii)) > 0 Then clPro &= "      This." & clName & ".TipText = " & GetTextToOutText(Control.PVALUE(ii)) & vbCrLf
         Case "LTEXT"
            If Len(Control.PVALUE(ii)) > 0 Then clPro &= "      This." & clName & ".LeftText = " & GetTextToOutText(Control.PVALUE(ii)) & vbCrLf
         Case "RTEXT"
            If Len(Control.PVALUE(ii)) > 0 Then clPro &= "      This." & clName & ".RightText = " & GetTextToOutText(Control.PVALUE(ii)) & vbCrLf
         Case "LVICO"
            If Len(Control.PVALUE(ii)) > 0 Then clPro &= "      This." & clName & ".LvIco = """ & Control.PVALUE(ii) & """" & vbCrLf
         Case "RVICO"
            If Len(Control.PVALUE(ii)) > 0 Then clPro &= "      This." & clName & ".RvIco = """ & Control.PVALUE(ii) & """" & vbCrLf
         Case "FRAME"
            clPro &= "      This." & clName & ".Frame = " & IIf(UCase(Control.PVALUE(ii)) = "TRUE", "True", "False") & vbCrLf
         Case "UPDOWN"
            UpDown = IIf(UCase(Control.PVALUE(ii)) = "TRUE", True, False)
            clPro  &= "      This." & clName & ".UpDown = " & IIf(UCase(Control.PVALUE(ii)) = "TRUE", "True", "False") & vbCrLf
         Case "UPMAX"
            clPro &= "      This." & clName & ".UpMax = " & ValInt(Control.PVALUE(ii)) & vbCrLf
         Case "UPMIN"
            clPro &= "      This." & clName & ".UpMin = " & ValInt(Control.PVALUE(ii)) & vbCrLf
         Case "LSPACE"
            clPro &= "      This." & clName & ".LSpace = " & ValInt(Control.PVALUE(ii)) & vbCrLf
         Case "RSPACE"
            clPro &= "      This." & clName & ".RSpace = " & ValInt(Control.PVALUE(ii)) & vbCrLf
         Case "ZCOLOR"
            clPro &= "      This." & clName & ".ZColor = GetCodeColorGDI(&H" & Hex(GetColorText(Control.PVALUE(ii)), 8) & ",-1)" & vbCrLf
         Case "TCOLOR"
            clPro &= "      This." & clName & ".TColor = GetCodeColorGDI(&H" & Hex(GetColorText(Control.PVALUE(ii)), 8) & ",-1)" & vbCrLf
         Case "LCOLOR"
            clPro &= "      This." & clName & ".LColor = GetCodeColorGDI(&H" & Hex(GetColorText(Control.PVALUE(ii)), 8) & ",-1)" & vbCrLf
         Case "RCOLOR"
            clPro &= "      This." & clName & ".RColor = GetCodeColorGDI(&H" & Hex(GetColorText(Control.PVALUE(ii)), 8) & ",-1)" & vbCrLf
         Case "DCOLOR"
            clPro &= "      This." & clName & ".DColor = GetCodeColorGDI(&H" & Hex(GetColorText(Control.PVALUE(ii)), 8) & ",-1)" & vbCrLf
         Case "ZDCOLOR"
            clPro &= "      This." & clName & ".ZDColor = GetCodeColorGDI(&H" & Hex(GetColorText(Control.PVALUE(ii)), 8) & ",-1)" & vbCrLf
         Case "KCOLOR"
            clPro &= "      This." & clName & ".kColor = GetCodeColorGDI(&H" & Hex(GetColorText(Control.PVALUE(ii)), 8) & ",-1)" & vbCrLf
         Case "JCOLOR"
            clPro &= "      This." & clName & ".jColor = GetCodeColorGDI(&H" & Hex(GetColorText(Control.PVALUE(ii)), 8) & ",-1)" & vbCrLf
            
      End Select
      
   Next
   clStyle = TextAddWindowStyle(clStyle, "ES_WANTRETURN")
   clStyle = TextAddWindowStyle(clStyle, "ES_AUTOHSCROLL")
   Dim CONTROL_CODExx As String
   '真实控件========
   If Len(clExStyle) = 0 Then clExStyle = "0"
   If Len(clStyle) = 0   Then clStyle   = "0"
   Dim CaptionTxt As String = GetTextToOutText(Control.Caption) '为编译输出文本转换输出文本，可能是多国语言，转换为多国语言字符
   'CONTROL_CODExx &= "   hWndControl = pWindow->AddControl(""TEXTBOX"", hWnd, " & IDC+1  & ", """ & YF_Replace(Control.Caption ,Chr(34) ,Chr(34 ,34)) & """, " & _
   '   Control.nLeft+20          & ", "        & Control.nTop+2       & ", " & Control.nWidth-22 & ", " & Control.nHeight-4 & ",WS_CHILD Or WS_CLIPSIBLINGS Or ES_LEFT Or WS_VISIBLE Or ES_MULTILINE Or ES_AUTOHSCROLL Or WS_TABSTOP Or ES_WANTRETURN,0 , , Cast(Any Ptr, @" & Form_clName & "_CODEPROCEDURE))" & vbCrLf
   'CONTROL_CODExx &= "   hWndControl = pWindow->AddControl(""TEXTBOX"", hWnd, " & IDC + 1 & ", """ & YF_Replace(Control.Caption, Chr(34), Chr(34, 34)) & """, " & _
   '   20 & ", " & 2 & ", " & Control.nWidth -22 & ", " & Control.nHeight -4 & "," & YF_Replace(clStyle, ",", " Or ") & " ,0 , , Cast(Any Ptr, @" & Form_clName & "_CODEPROCEDURE))" & vbCrLf
   
   CONTROL_CODExx &= "   hWndControl = StringGadget(fIDC+" & IDC + 1 & ", " & _
      " DpiScaleI(" & 20 & "), DpiScaleI(" & 2 & "), DpiScaleI(" & Control.nWidth -22 & "),DpiScaleI(" & Control.nHeight -4 & ")," & CaptionTxt & "," & _
      "WS_CHILD Or WS_CLIPSIBLINGS Or ES_LEFT Or WS_VISIBLE Or ES_MULTILINE Or ES_AUTOHSCROLL Or WS_TABSTOP Or ES_WANTRETURN ,0)" & vbCrLf
   
   CONTROL_CODExx &= "   If hWndControl Then " & vbCrLf
   CONTROL_CODExx &= "      SetPropW(hWndControl, ""OLDWNDPROC"", Cast(HANDLE, .SetWindowLongPtrW(hWndControl, GWLP_WNDPROC, Cast(LONG_PTR, @" & Form_clName & "_CODEPROCEDURE))))" & vbCrLf
   CONTROL_CODExx &= "      Dim fp As FormControlsPro_TYPE ptr = new FormControlsPro_TYPE" & vbCrLf
   CONTROL_CODExx &= "      vfb_Set_Control_Ptr(hWndControl,fp)" & vbCrLf
   CONTROL_CODExx &= "      fp->hWndParent = hWnd" & vbCrLf
   CONTROL_CODExx &= "      fp->Index = -1"        & vbCrLf
   CONTROL_CODExx &= "      fp->IDC = "            & IDC + 1 & vbCrLf
   CONTROL_CODExx &= "      This."                 & clName & ".TextBox.hWnd = hWndControl " & vbCrLf '真实控件========
   CONTROL_CODExx &= "      This."                 & clName & ".TextBox.IDC =" & IDC + 1 & vbCrLf
   CONTROL_CODExx &= "   End IF"                   & vbCrLf
   
   CONTROL_CODExx &= "   hWndControl = W9CustomGadget(""msctls_updown32"", fIDC+" & IDC + 2 & ",0,0,0,0,"""",WS_CHILD Or WS_CLIPSIBLINGS Or UDS_ARROWKEYS Or UDS_SETBUDDYINT Or UDS_NOTHOUSANDS,0) " & vbCrLf
   'CONTROL_CODExx &= "   hWndControl = pWindow->AddControl(""UPDOWN"", hWnd, " & IDC + 2 & ","""",0,0,0,0, , , Cast(Any Ptr, @" & Form_clName & "_CODEPROCEDURE))" & vbCrLf
   CONTROL_CODExx &= "   If hWndControl Then " & vbCrLf
   CONTROL_CODExx &= "      SetPropW(hWndControl, ""OLDWNDPROC"", Cast(HANDLE, .SetWindowLongPtrW(hWndControl, GWLP_WNDPROC, Cast(LONG_PTR, @" & Form_clName & "_CODEPROCEDURE))))" & vbCrLf
   CONTROL_CODExx &= "      Dim fp As FormControlsPro_TYPE ptr = new FormControlsPro_TYPE" & vbCrLf
   CONTROL_CODExx &= "      vfb_Set_Control_Ptr(hWndControl,fp)" & vbCrLf
   CONTROL_CODExx &= "      fp->hWndParent = hWnd" & vbCrLf
   CONTROL_CODExx &= "      fp->Index = -1"        & vbCrLf
   CONTROL_CODExx &= "      fp->IDC = "            & IDC + 2 & vbCrLf
   CONTROL_CODExx &= "      This."                 & clName & ".UpDownBox.hWnd = hWndControl " & vbCrLf '真实控件========
   CONTROL_CODExx &= "      This."                 & clName & ".UpDownBox.IDC =" & IDC + 2 & vbCrLf
   CONTROL_CODExx &= "   End IF"                   & vbCrLf
   
   
   '创建本控件
   CONTROL_CODExx &= "   hWndControl = W9CustomGadget(""" & clClName & """, fIDC+" & IDC & ", " & _
      " DpiScaleI(" & Control.nLeft           & "), DpiScaleI(" & Control.nTop           & "), DpiScaleI(" & Control.nWidth & "),DpiScaleI(" & Control.nHeight & ")," & CaptionTxt & "," & _
      YF_Replace(clStyle, ",", " Or ") & " ," & YF_Replace(clExStyle, ",", " Or ") & ")" & vbCrLf
   'CONTROL_CODExx &= "   hWndControl = pWindow->AddControl(""" & clClName & """, hWnd, " & IDC & ", """ & YF_Replace(Control.Caption, Chr(34), Chr(34, 34)) & """, " & _
   '   Control.nLeft          & ", "        & Control.nTop       & ", " & Control.nWidth & ", " & Control.nHeight & ",WS_CHILD Or WS_VISIBLE Or SS_NOTIFY or WS_CLIPCHILDREN or WS_CLIPSIBLINGS ," & YF_Replace(clExStyle, ",", " Or ") & _
   '   " , , Cast(Any Ptr, @" & Form_clName & "_CODEPROCEDURE))" & vbCrLf
   CONTROL_CODExx &= "   If hWndControl Then " & vbCrLf
   CONTROL_CODExx &= "      SetPropW(hWndControl, ""OLDWNDPROC"", Cast(HANDLE, .SetWindowLongPtrW(hWndControl, GWLP_WNDPROC, Cast(LONG_PTR, @" & Form_clName & "_CODEPROCEDURE))))" & vbCrLf
   CONTROL_CODExx &= "      Dim fp As FormControlsPro_TYPE ptr = new FormControlsPro_TYPE" & vbCrLf
   CONTROL_CODExx &= "      vfb_Set_Control_Ptr(hWndControl,fp)" & vbCrLf
   CONTROL_CODExx &= "      fp->hWndParent = hWnd" & vbCrLf
   CONTROL_CODExx &= "      fp->Index = "          & Control.Index & vbCrLf
   CONTROL_CODExx &= "      fp->IDC = "            & IDC           & vbCrLf
   'CONTROL_CODExx &= "      fp->nText = "                                                  & CaptionTxt    & vbCrLf
   '   CONTROL_CODExx &= "      fp->ControlType = " & clType & vbCrLf
   CONTROL_CODExx &= "      This."           & clName & ".hWnd = hWndControl " & vbCrLf '真实控件========
   CONTROL_CODExx &= "      This."           & clName & ".IDC =" & IDC & vbCrLf
   CONTROL_CODExx &= "      SetParent This." & clName & ".TextBox.hWnd,hWndControl"   & vbCrLf
   CONTROL_CODExx &= "      SetParent This." & clName & ".UpDownBox.hWnd,hWndControl" & vbCrLf
   If UpDown Then
      CONTROL_CODExx &= "      This." & clName & ".UpDownBox.Buddy =This." & clName & ".TextBox.hWnd" & vbCrLf
   End If
   If 否允许 Then CONTROL_CODExx &= "      This." & clName & ".Enabled = False" & vbCrLf
   If 否显示 Then CONTROL_CODExx &= "      This." & clName & ".Visible = False" & vbCrLf
   CONTROL_CODExx &= clPro
   CONTROL_CODExx &= "   End IF" & vbCrLf
   
   
   Insert_code(ProWinCode, "'[Create control]", CONTROL_CODExx)
   
   
   '事件处理 ------------------------------
   Dim CALL_CONTROL_CUSTOM As String = "    If IDC = fIDC+" & IDC & " Or  IDC = fIDC+" & IDC + 1 & " Or  IDC = fIDC+" & IDC + 2 & "  Then  ' " & clName & vbCrLf
   CALL_CONTROL_CUSTOM &= "       tLResult = " & Form_clName & "." & clName
   CALL_CONTROL_CUSTOM &= ".MsgProcedure(hWndControl,wMsg, wParam, lParam,IDC-fIDC-" & IDC & ")" & vbCrLf
   CALL_CONTROL_CUSTOM &= "       If tLResult Then Return tLResult" & vbCrLf
   CALL_CONTROL_CUSTOM &= "    End If" & vbCrLf
   
   
   Insert_code(ProWinCode, "'[CALL_CONTROL_CUSTOM]", CALL_CONTROL_CUSTOM)
   Dim LeaveHoverI As Long
   '控件事件
   For ii = 1 To ColTool.elU
      Dim sim As String '事件函数名组合
      sim = " " & UCase(Form_clName & "_" & Control.nName & "_" & ColTool.EveList(ii).sName) & "("
      Dim ff As Long
      For fi As Long = 0 To UBound(ussl)
         If Left(ussl(fi), 1) <> "'" AndAlso InStr(ussl(fi), sim) > 0 Then
            ff = fi + 1
            Exit For
         End If
      Next
      If ff > 0 Then 'EN_
         If IsEventComparison(Control, ColTool, ii, ff, nFile, ussl(ff -1), Form_clName) Then Return 3 '检查事件是不是正确
         Select Case ColTool.EveList(ii).tMsg
            Case "EN_CHANGE", "EN_ERRSPACE", "EN_HSCROLL", "EN_KILLFOCUS", "EN_MAXTEXT", "EN_SETFOCUS", "EN_UPDATE", "EN_VSCROLL"
               ProWinCode = YF_Replace(ProWinCode, "'{CONTROL_WM_COMMAND}", "         Dim As Long IDC =LoWord(wParam) ,CODE = HiWord(wParam)")
               Dim CONTROL_WM_COMMAND As String = "          If IDC = fIDC+" & IDC + 1 & " And CODE = " & ColTool.EveList(ii).tMsg & " Then  ' " & clName & vbCrLf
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
            Case "UDN_DELTAPOS"
               Dim CONTROLS_NOTIFY As String = "         If (FLY_pNotify->idFrom = fIDC+" & IDC + 2 & ") And (FLY_pNotify->Code = " & ColTool.EveList(ii).tMsg & ") Then" & vbCrLf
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
               Dim CALL_CONTROL_CUSTOM As String = "    If IDC = fIDC+" & IDC + 1 & " Then  ' " & clName & vbCrLf
               CALL_CONTROL_CUSTOM &= "       tLResult = " & sim
               If Control.Index > -1 Then CALL_CONTROL_CUSTOM &= Control.Index & ","
               CALL_CONTROL_CUSTOM &= ColTool.EveList(ii).gCall & "  " & nFile & ff -1 & "]" & vbCrLf
               CALL_CONTROL_CUSTOM &= "       If tLResult Then Return tLResult" & vbCrLf
               CALL_CONTROL_CUSTOM &= "    End If" & vbCrLf
               Insert_code(ProWinCode, "'[CALL_CONTROL_CUSTOM]", CALL_CONTROL_CUSTOM)
               
            Case Else
               If ColTool.EveList(ii).tMsg = "WM_MOUSEHOVER" Then LeaveHoverI Or= 1
               If ColTool.EveList(ii).tMsg = "WM_MOUSELEAVE" Then LeaveHoverI Or= 10
               Dim ca    As String = "      Case "         & ColTool.EveList(ii).tMsg & " ''' "
               Dim other As String = "          If IDC =fIDC+ " & IIf(instr(ColTool.EveList(ii).tMsg, "WM_USER"), IDC, IDC + 1) & " Then  ' " & clName & vbCrLf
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
   
   If LeaveHoverI > 0 And LeaveHoverI <> 10 Then '单独=10的离开消息，系统自带，不需要启用
      Dim CONTROL_LEAVEHOVER As String = "          If wMsg = WM_MouseMove AndAlso IDC = fIDC+" & IDC + 1 & " Then  ' " & clName & vbCrLf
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
   IDC += 2 '需要加1，给滚动条留一个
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
