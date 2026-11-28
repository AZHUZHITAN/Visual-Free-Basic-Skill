#FireFly_Form#  Version=3.91
Locked=0
ClientOffset=0
ClientWidth=596
ClientHeight=409


[ControlType] MDIForm | PropertyCount=23 | zorder=1 | tabindex=0 | 
name=MDIForm1
mdiclient=MDIClient
classstyles=CS_VREDRAW, CS_HREDRAW, CS_DBLCLKS
windowstyles=WS_OVERLAPPEDWINDOW, WS_THICKFRAME, WS_CAPTION, WS_CLIPSIBLINGS, WS_CLIPCHILDREN, WS_VISIBLE, MDIS_ALLCHILDSTYLES|WS_EX_WINDOWEDGE, WS_EX_CONTROLPARENT, WS_EX_LEFT, WS_EX_LTRREADING, WS_EX_RIGHTSCROLLBAR
autosizeclient=False
backbitmap=
backbitmapmode=0 - 平铺
backcolor=SYS,12
caption=MDIForm1
height=447
icon=
left=100
mdiscrollbars=True
minwidth=0
minheight=0
maxwidth=0
maxheight=0
startupposition=0 - 手动
tag=
tag2=
top=0
width=612
windowstate=0 - 正常

[StatusBarItems]
StatusBarInfo=0|0|1|1||宋体|9|0|0|0|0


[AllCode]


'--------------------------------------------------------------------------------
Function MDIFORM1_WM_CREATE ( _
                            hWndForm As HWnd, _          ' 窗体句柄
                            ByVal UserData As Integer _  ' 可选的用户定义的值
                            ) As Long
 Form1_Show HWND_MDIFORM1_MDICLIENT,0
 
   Function = 0   ' 根据你的需要改变
End Function


 Function write_callback_null  _
    ( _
        ByVal buffer As Byte Ptr, _
        ByVal size As Integer, _
        ByVal nitems As Integer, _
        ByVal outstream As Any Ptr _
    ) As Integer
    Dim sizes As Long = size * nitems
    Dim temp As String =String(sizes,0) 
    memcpy( StrPtr(temp), buffer, sizes )
    *CPtr(String Ptr,outstream) &=temp 
    Return sizes
End Function




'--------------------------------------------------------------------------------
Function MDIFORM1_WM_SIZE ( _
                          hWndForm      As HWnd, _      ' 窗体句柄
                          fwSizeType    As Long,  _     ' 请求要调整大小的类型
                          nWidth        As Long,  _     ' 客户区新的宽度
                          nHeight       As Long   _     ' 客户区新的高度
                          ) As Long
 FF_Control_SetLoc HWND_MDIFORM1_MDICLIENT,100,0
 FF_Control_SetSize HWND_MDIFORM1_MDICLIENT,500,500
   Function = 1  ' 根据你的需要改变
End Function

