#VisualFreeBasic_Form#  Version=5.8.2
Locked=0

[Form]
Name=Form3
ClassStyle=CS_VREDRAW,CS_HREDRAW,CS_DBLCLKS
ClassName=
WinStyle=WS_SYSMENU,WS_MINIMIZEBOX,WS_MAXIMIZEBOX,WS_VISIBLE,WS_EX_CONTROLPARENT,WS_EX_LEFT,WS_EX_LTRREADING,WS_EX_RIGHTSCROLLBAR,WS_CLIPSIBLINGS,WS_CLIPCHILDREN,WS_CHILD
Style=0 - 无边框
Icon=
Caption=Form3
StartPosition=0 - 手动
WindowState=0 - 正常
Enabled=True
Repeat=True
Left=0
Top=0
Width=420
Height=300
TopMost=False
Child=True
MdiChild=False
TitleBar=False
SizeBox=False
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

[YFbutton]
Name=YFbutton1
Index=-1
Style=1 - 有边框
Rounded=3
Caption=YFbutton1
Ico=0
TextAlign=4 - 置中
Enabled=True
Visible=True
ForeColor=SYS,8
IcoColor=SYS,8
FrameColor=SYS,8
BackColor=SYS,25
MouseMove=SYS,24
MouseDown=SYS,2
Font=微软雅黑,9,0
Left=64
Top=126
Width=156
Height=34
Layout=0 - 不锚定
MousePointer=0 - 默认
Tag=
ToolTip=
ToolTipBalloon=False

[Label]
Name=Label1
Index=-1
Style=0 - 无边框
Caption=Label1eewersdrsr
Enabled=True
Visible=True
ForeColor=SYS,8
BackColor=SYS,25
Font=微软雅黑,9,0
TextAlign=0 - 左对齐
Prefix=True
Ellipsis=False
Left=81
Top=59
Width=143
Height=44
Layout=5 - 宽度和高度
MousePointer=0 - 默认
Tag=
ToolTip=
ToolTipBalloon=False


[AllCode]
'这是标准的工程模版，你也可做自己的模版。
'写好工程，复制全部文件到VFB软件文件夹里【template】里即可，子文件夹名为 VFB新建工程里显示的名称
'快去打造属于你自己的工程模版吧。

Sub Form3_Shown(hWndForm As hWnd,UserData As Integer)  '窗口完全显示后。
   'hWndForm  当前窗口的句柄(WIN系统用来识别窗口的一个编号，如果多开本窗口，必须 Me.hWndForm = hWndForm 后才可以执行后续操作本窗口的代码)
   'UserData  来自显示窗口最后1个参数，例： Form2.Show(父窗口句柄,模式,UserData)
    Label1 .hWndForm =hWndForm 
    Label1.Caption =Hex(hWndForm )
End Sub

Sub Form3_YFbutton1_Clicked(hWndForm As hWnd )  '用户点击了按钮
   'hWndForm    当前窗口的句柄(WIN系统用来识别窗口的一个编号，如果多开本窗口，必须 Me.hWndForm = hWndForm 后才可以执行后续操作本窗口的代码)
    Print "用户点击了按钮"
End Sub



