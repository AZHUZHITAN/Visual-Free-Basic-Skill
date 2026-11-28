#VisualFreeBasic_Form#  Version=6.0.0
Locked=0

[Form]
Name=Form1
Help=False
ClassStyle=CS_VREDRAW, CS_HREDRAW, CS_DBLCLKS
ClassName=
WinStyle=WS_THICKFRAME,WS_CAPTION,WS_SYSMENU,WS_MINIMIZEBOX,WS_MAXIMIZEBOX,WS_CLIPSIBLINGS,WS_CLIPCHILDREN,WS_VISIBLE,WS_EX_WINDOWEDGE,WS_EX_CONTROLPARENT,WS_EX_LEFT,WS_EX_LTRREADING,WS_EX_RIGHTSCROLLBAR,WS_POPUP,WS_SIZEBOX
Style=3 - 常规窗口
Icon=
Caption=TreeView
StartPosition=1 - 屏幕中心
WindowState=0 - 正常
Enabled=True
Repeat=False
Left=0
Top=0
Width=320
Height=414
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

[TreeView]
Name=TreeView1
Help=
Index=-1
BStyle=3 - 凹边框
Theme=True
ImageList=ImageList1
HasButtons=True
HasLines=True
LinesRoot=True
EditLabels=False
DisableDragDrop=False
ShowSelAlways=True
RTLreading=False
NoToolTips=False
Check=False
TrackSelect=False
SingleExpand=False
InfoTip=False
FullRowSelect=False
NoScroll=False
NoNevenHeight=False
NoHScroll=False
Enabled=True
Visible=True
LineColor=SYS,25
ForeColor=SYS,8
BackColor=SYS,5
Font=微软雅黑,9,0
Left=12
Top=7
Width=283
Height=320
Layout=0 - 不锚定
MousePointer=0 - 默认
Tag=
Tab=True
ToolTip=
ToolTipBalloon=False
AcceptFiles=False

[Button]
Name=Command1
Help=
Index=-1
Caption=关闭
TextAlign=1 - 居中
Ico=
Enabled=True
Visible=True
Default=False
OwnDraw=False
MultiLine=False
Font=微软雅黑,9,0
Left=234
Top=339
Width=58
Height=26
Layout=0 - 不锚定
MousePointer=0 - 默认
Tag=
Tab=True
ToolTip=
ToolTipBalloon=False

[ImageList]
Name=ImageList1
Help=
Index=-1
Image=
SizeW=16
SizeH=16
DPI=True
BackColor=SYS,15
Left=26
Top=337
Tag=


[AllCode]

'32位与64位切换，或其它方式，点击工具栏右边。
'--------------------------------------------------------------------------------
Sub Form1_WM_Create(hWndForm As hWnd,UserData As Integer)  '完成创建窗口及所有的控件后，此时窗口还未显示。注：自定义消息里 WM_Create 此时还未创建控件和初始赋值。

  Dim cx As Long = AfxScaleX(16)                         
 Print  ImageList1.Add("PNG_ARROWRIGHT_GREEN_32")  '这里的名字是图像管理器（资源管理器里的资源，从那边复制过来）
 Print  ImageList1.Add("PNG_FOLDER_CLOSED_32")
 Print  ImageList1.Add("PNG_FOLDER_OPEN_32")
  'ImageList1 要和 TreeView1 绑定，在 TreeView1控件属性里设置绑定


   ' // Add items to the TreeView
   Dim As HTREEITEM hRoot, hNode, hItem
   ' // Create the root node             控件类和直接API函数操作对应方法，
   hRoot = TreeView1.AddItem(TVI_ROOT, "Root", , 2) '  TreeView_AddRootItem(TreeView1.hWnd, "Root", , , 2)
   ' // Create a node
   hNode = TreeView1.AddItem(hRoot, "Node 1", , , 2) '  TreeView_AppendItem(TreeView1.hWnd, hRoot, "Node 1", , , 2)
   ' // Insert items in the node
   hItem = TreeView1.AddItem(hNode, "Node 1 Item 1", , , 2) ' TreeView_AppendItem(TreeView1.hWnd, hNode, "Node 1 Item 1", , , 2)
   hItem = TreeView1.AddItem(hNode, "Node 1 Item 2", , , 2) 'TreeView_AppendItem(TreeView1.hWnd, hNode, "Node 1 Item 2", , , 2)
   hItem = TreeView1.AddItem(hNode, "Node 1 Item 3", , , 2) 'TreeView_AppendItem(TreeView1.hWnd, hNode, "Node 1 Item 3", , , 2)
   hItem = TreeView1.AddItem(hNode, "Node 1 Item 4", , , 2) 'TreeView_AppendItem(TreeView1.hWnd, hNode, "Node 1 Item 4", , , 2)
   hItem = TreeView1.AddItem(hNode, "Node 1 Item 5", , , 2) 'TreeView_AppendItem(TreeView1.hWnd, hNode, "Node 1 Item 5", , , 2)
   hItem = TreeView1.AddItem(hNode, "Node 1 Item 6", , , 2) 'TreeView_AppendItem(TreeView1.hWnd, hNode, "Node 1 Item 6", , , 2)
   ' // Expand the node      控件类和直接API函数操作对应方法
   TreeView1.Expand(hNode)= True
   ' // Create another node
   hNode = TreeView_AppendItem(TreeView1.hWnd , hRoot, "Node 2", , , 2)
   ' // Insert items in the node
   hItem = TreeView_AppendItem(TreeView1.hWnd, hNode, "Node 2 Item 1", , , 2)
   hItem = TreeView_AppendItem(TreeView1.hWnd, hNode, "Node 2 Item 2", , , 2)
   hItem = TreeView_AppendItem(TreeView1.hWnd, hNode, "Node 2 Item 3", , , 2)
   hItem = TreeView_AppendItem(TreeView1.hWnd, hNode, "Node 2 Item 4", , , 2)
   hItem = TreeView_AppendItem(TreeView1.hWnd, hNode, "Node 2 Item 5", , , 2)
   hItem = TreeView_AppendItem(TreeView1.hWnd, hNode, "Node 2 Item 6", , , 2)
   ' // Expand the node
   TreeView1.Expand(hNode)= True 
   ' // Create another node
   hNode = TreeView_AppendItem(TreeView1.hWnd, hRoot, "Node 3", , , 2)
   ' // Insert items in the node
   hItem = TreeView_AppendItem(TreeView1.hWnd, hNode, "Node 3 Item 1", , , 2)
   hItem = TreeView_AppendItem(TreeView1.hWnd, hNode, "Node 3 Item 2", , , 2)
   hItem = TreeView_AppendItem(TreeView1.hWnd, hNode, "Node 3 Item 3", , , 2)
   hItem = TreeView_AppendItem(TreeView1.hWnd, hNode, "Node 3 Item 4", , , 2)
   hItem = TreeView_AppendItem(TreeView1.hWnd, hNode, "Node 3 Item 5", , , 2)
   hItem = TreeView_AppendItem(TreeView1.hWnd, hNode, "Node 3 Item 6", , , 2)
   ' // Expand the node
   TreeView1.Expand(hNode)= True 
   ' // Create another node
   hNode = TreeView_AppendItem(TreeView1.hWnd, hRoot, "Node 4", , , 2)
   ' // Insert items in the node
   hItem = TreeView_AppendItem(TreeView1.hWnd, hNode, "Node 4 Item 1", , , 2)
   hItem = TreeView_AppendItem(TreeView1.hWnd, hNode, "Node 4 Item 2", , , 2)
   hItem = TreeView_AppendItem(TreeView1.hWnd, hNode, "Node 4 Item 3", , , 2)
   hItem = TreeView_AppendItem(TreeView1.hWnd, hNode, "Node 4 Item 4", , , 2)
   hItem = TreeView_AppendItem(TreeView1.hWnd, hNode, "Node 4 Item 5", , , 2)
   hItem = TreeView_AppendItem(TreeView1.hWnd, hNode, "Node 4 Item 6", , , 2)
   ' // Expand the node
  TreeView1.Expand(hNode)= True

   ' // Expand the root node
   TreeView1.Expand(hRoot)= True
End Sub


'                                                                                  
Sub Form1_Command1_BN_Clicked(hWndForm As hWnd, hWndControl As hWnd)  '单击

  Me.Close

End Sub

'                                                                                  

'                                                                                  
Sub Form1_TreeView1_TVN_ItemExpanded(hWndForm As hWnd, hWndControl As hWnd,pNMTV As NM_TREEVIEW)


  Dim tvi As TVITEM = pNMTV.itemNew
  If (pNMTV.itemNew.state And TVIS_EXPANDED) = TVIS_EXPANDED Then
      tvi.iImage = 1
  Else
      tvi.iImage = 0
  End If
  '// Set the item's new attributes
  'TreeView_SetItem(lpNMTV->hdr.hwndFrom, @tvi)

End Sub

'[Form1.TreeView1]事件 : 双击了鼠标左键
'hWndForm    当前窗口的句柄(WIN系统用来识别窗口的一个编号，如果多开本窗口，必须 Me.hWndForm = hWndForm 后才可以执行后续操作本窗口的代码)
'hWndControl 当前控件的句柄(也是窗口句柄，如果多开本窗口，必须 Me.控件名.hWndForm = hWndForm 后才可以执行后续操作本控件的代码 )
Function Form1_TreeView1_NM_DBLCLK(hWndForm As hWnd, hWndControl As hWnd) As LResult
   Dim hItem As HTREEITEM=TreeView1.Selection 
   Dim wszText As WString * 260 =TreeView1.Text(hItem)
   MsgBox  wszText
   Function = False '返回 TRUE 非零以防止默认处理，返回 False 零以允许默认处理。
End Function


