#VisualFreeBasic_Form#  Version=6.0.0
Locked=0

[Form]
Name=Form2
Help=False
ClassStyle=CS_VREDRAW,CS_HREDRAW,CS_DBLCLKS
ClassName=
WinStyle=WS_THICKFRAME,WS_CAPTION,WS_SYSMENU,WS_MINIMIZEBOX,WS_MAXIMIZEBOX,WS_CLIPSIBLINGS,WS_CLIPCHILDREN,WS_VISIBLE,WS_EX_WINDOWEDGE,WS_EX_CONTROLPARENT,WS_EX_LEFT,WS_EX_LTRREADING,WS_EX_RIGHTSCROLLBAR,WS_POPUP,WS_SIZEBOX
Style=3 - 常规窗口
Icon=
Caption=Form2111
StartPosition=1 - 屏幕中心
WindowState=0 - 正常
Enabled=True
Repeat=True
Left=0
Top=0
Width=428
Height=308
TopMost=False
Child=False
MdiChild=False
TitleBar=True
SizeBox=True
SysMenu=True
MaximizeBox=True
MinimizeBox=True
Help=False
Hscroll=False
Vscroll=False
MinWidth=0
MinHeight=0
MaxWidth=0
MaxHeight=0
NoActivate=False
MousePass=False
TransPer=0
TransColor=SYS,25
Shadow=0 - 无阴影
BackColor=SYS,15
MousePointer=0 - 默认
Tag=
Tab=True
ToolTip=
ToolTipBalloon=False
AcceptFiles=False

[ToolBar]
Name=ToolBar1
Help=
Button=Form2_ToolBar1_Button_1110010100Form2_ToolBar1_Button_2220010100Form2_ToolBar1_Button_3330010100
BStyle=3 - 凹边框
ImagesSize=SIZE_24
Flat=False
List=False
ToolTips=True
Transparent=False
Wrapable=False
Indent=0
Enabled=True
Visible=True
Tag=

[TopMenu]
Name=TopMenu1
Help=
Menu=新菜单0Form2_TopMenu1_Menu10-10新菜单1Form2_TopMenu1_Menu20-10新菜单2Form2_TopMenu1_Menu30-10
Tag=

[StatusBar]
Name=Status1
Help=
Status=
SizeGrip=True
ToolTips=True
Enabled=True
Visible=True
Font=微软雅黑,9,0
BackColor=SYS,15
MinHeight=0
Tag=
Tab=True


[AllCode]
'这是标准的工程模版，你也可做自己的模版。
'写好工程，复制全部文件到VFB软件文件夹里【template】里即可，子文件夹名为 VFB新建工程里显示的名称
'快去打造属于你自己的工程模版吧。

'[Form2.Command1]事件 : 单击
'hWndForm    当前窗口的句柄(WIN系统用来识别窗口的一个编号，如果多开本窗口，必须 Me.hWndForm = hWndForm 后才可以执行后续操作本窗口的代码)
'hWndControl 当前控件的句柄(也是窗口句柄，如果多开本窗口，必须 Me.控件名.hWndForm = hWndForm 后才可以执行后续操作本控件的代码 )
Sub Form2_Command1_BN_Clicked(hWndForm As hWnd, hWndControl As hWnd)
     'MsgBox Hex(hWndForm),Hex(hWndControl),0,hWndForm

End Sub

'[Form2.ToolBar1]事件 : 点击了按钮
'hWndForm    当前窗口的句柄(WIN系统用来识别窗口的一个编号，如果多开本窗口，必须 Me.hWndForm = hWndForm 后才可以执行后续操作本窗口的代码)
Sub Form2_ToolBar1_WM_Command(hWndForm As hWnd,wID As ULong)
      Print wID 
   Select Case wID
      Case Form2_ToolBar1_Button_1 ' 11
          Print "Form2_ToolBar1_Button_1"
      Case Form2_ToolBar1_Button_2 ' 22

      Case Form2_ToolBar1_Button_3 ' 33

   End Select

End Sub

'[Form2.TopMenu1]事件 : 点击了菜单项
'hWndForm 当前窗口的句柄(WIN系统用来识别窗口的一个编号，如果多开本窗口，必须 Me.hWndForm = hWndForm 后才可以执行后续操作本窗口的代码)
''           本控件为功能控件，就是无窗口，无显示，只有功能。如果多开本窗口，必须 Me.控件名.hWndForm = hWndForm 后才可以执行后续操作本控件的代码 
'wID      菜单项命令ID
Sub Form2_TopMenu1_WM_Command(hWndForm As hWnd,wID As ULong)
      Print wID 
   Select Case wID
      Case Form2_TopMenu1_Menu1 ' 新菜单0
          Print "新菜单0"
      Case Form2_TopMenu1_Menu2 ' 新菜单1

      Case Form2_TopMenu1_Menu3 ' 新菜单2

   End Select

End Sub




