#include Once "wkeFB.bi"
Type Class_Miniblink
Private : 
   m_hWndForm As.HWnd   '父窗口
   hWndControl As.hwnd  '控件句柄
   m_IDC                As Long        '控件IDC
   m_wkeWebView         As wkeWebView  '览器句柄
   m_InternetStatusProc As Any Ptr     '回调函数
   
   Declare Function GetFP() As FormControlsPro_TYPE Ptr '返回控件保存数据的指针（一般是类自己用）
Public : 

   Declare Property hWnd() As.hWnd                    '返回/设置控件句柄
   Declare Property hWnd(ByVal hWndNew As.hWnd)
   Declare Property hWndForm() As.hWnd         '返回/设置控件所在的窗口句柄，主要用于多开同一个窗口后，要使用控件前，必须先指定控件所在的窗口句柄，才能正常使用控件。
   Declare Property hWndForm(ByVal hWndParent As.hWnd) '获取控件所在的窗口句柄（父窗口）
   Declare Property WebView() As wkeWebView  '返回/设置获取浏览器句柄
   Declare Property WebView(nwkeWebView As wkeWebView)  '
   Declare Property IDC() As Long             '返回/设置控件IDC，控件标识符，1个窗口里每个控件IDC都是唯一的，包括控件数组。（不可随意修改，系统自动处理）
   Declare Property IDC(NewIDC As Long)
   Declare Property Enabled() As Boolean                 '返回/设置控件是否允许操作。{=.True.False}
   Declare Property Enabled(ByVal bValue As Boolean)
   Declare Property Visible() As Boolean                 '显示或隐藏控件。{=.True.False}
   Declare Property Visible(ByVal bValue As Boolean)
   Declare Property Tag() As StringW                       '存储程序所需的附加数据。
   Declare Property Tag(sText As Wstring)
   Declare Property Left() As Long                 '返回/设置相对于父窗口的 X（像素，注：虚拟控件自动感知DPI，应为100%DPI时的数值）
   Declare Property Left(ByVal nLeft As Long)
   Declare Property Top() As Long                  '返回/设置相对于父窗口的 Y（像素，注：虚拟控件自动感知DPI，应为100%DPI时的数值）
   Declare Property Top(ByVal nTop As Long)
   Declare Property Width() As Long                '返回/设置控件宽度（像素，注：虚拟控件自动感知DPI，应为100%DPI时的数值）
   Declare Property Width(ByVal nWidth As Long)
   Declare Property Height() As Long               '返回/设置控件高度（像素，注：虚拟控件自动感知DPI，应为100%DPI时的数值）
   Declare Property Height(ByVal nHeight As Long)
   Declare Sub Move(ByVal nLeft As Long = -1 ,ByVal nTop As Long = -1 ,ByVal nWidth As Long = -1 ,ByVal nHeight As Long = -1) '设置窗口位置和大小，高度、宽度=-1时不修改(全部为-1时更新位置大小)。注：虚拟控件自动感知DPI，应为100%DPI时的数值
   Declare Sub Size(ByVal nWidth As Long ,ByVal nHeight As Long) '设置控件高度、宽度
   Declare Function VersionString() As String  'miniblink浏览器引擎版本
   Declare Sub StopLoading() ' 停止加载页面
   Declare Function Reload()    As BOOL    '重新加载页面
   Declare Function GetTitle()  As StringW   ' 获取页面标题
   Declare Function GetViewDC() As HDC     ' webview的DC
   Declare Property BackColor() As Long    '返回/设置背景色：设置用：BGR(r, g, b)
   Declare Property BackColor(nColor As Long)
   Declare Function IsGoBack()    As bool ' 页面是否可以后退
   Declare Function GoBack()      As bool ' 强制让页面后退
   Declare Function IsGoForward() As bool '  页面是否可以继续前进
   Declare Function GoForward()   As bool '  前进
   Declare Sub EditorSelectAll() '  给浏览器发送【全选】命令
   Declare Sub EditorUnSelect() '给浏览器发送【取消选择】命令
   Declare Sub EditorCopy()     '    给浏览器发送【拷贝】命令，复制页面里被选中的字符串
   Declare Sub EditorCut()      '     给浏览器发送【剪切】命令
   Declare Sub EditorDelete()   '  给浏览器发送【删除】命令
   Declare Sub EditorPaste()   '  给浏览器发送【粘贴】命令
   Declare Sub EditorUndo()     '    给浏览器发送【撤销】命令
   Declare Sub EditorRedo()     '    给浏览器发送【重做】命令
   Declare Function GetCookie() As StringW ' 获取页面的cookie
   Declare Sub SetCookie(url_ As Wstring ,cookie As Wstring) '设置页面cookie
   Declare Function FireMouseClick(x As Integer ,y As Integer ,Bun As Long = MK_LBUTTON ,CONTROL As bool = 0 ,SHIFT As bool = 0)               As bool '  向 发送鼠标单击 {3.MK_LBUTTON.MK_MBUTTON.MK_RBUTTON}{4.True.False}{5.True.False}{=.True.False}
   Declare Function FireMouseMove(x As Integer ,y As Integer ,Bun As Long = 0 ,CONTROL As bool = 0 ,SHIFT As bool = 0)                         As bool '  向 发送鼠标移动 {3.0.MK_LBUTTON.MK_MBUTTON.MK_RBUTTON}{4.True.False}{5.True.False}{=.True.False}
   Declare Function FireMouseBlclk(x As Integer ,y As Integer ,Bun As Long = 0 ,CONTROL As bool = 0 ,SHIFT As bool = 0)                        As bool '  向 发送鼠标双击 {3.0.MK_LBUTTON.MK_MBUTTON.MK_RBUTTON}{4.True.False}{5.True.False}{=.True.False}
   Declare Function FireMouseWheelEvent(x As Integer ,y As Integer ,delta As Integer ,Bun As Long = 0 ,CONTROL As bool = 0 ,SHIFT As bool = 0) As bool '发送滚轮消息{3.120 旋转的距离，向前旋转.-120 旋转的距离，向后旋转} {4.0.MK_LBUTTON.MK_MBUTTON.MK_RBUTTON}{5.True.False}{6.True.False}{=.True.False}
   Declare Function FireKeyDownUp(virtualKeyCode As UInteger) As BOOL      ' 发送 WM_KeyDown消息后再WM_KEYUP消息，
   Declare Function FireKeyUp(virtualKeyCode As UInteger)   As bool        ' 发送 WM_KEYUP消息，
   Declare Function FireKeyDown(virtualKeyCode As UInteger) As bool        ' 发送 WM_KeyDown消息，
   Declare Function FireKeyPress(charCode As UInteger)      As BOOL        '发送 WM_CHAR 键消息
   Declare Sub SetFocus() '设置webview是焦点态。如果webveiw关联了窗口，窗口也会有焦点
   Declare Function GetCaretRect() As wkeRect ' 获取编辑框的那个游标的位置
   Declare Function RunJS(script As Wstring)As jsValue                                 '运行一段js。返回js的值jsValue。
   Declare Function RunJSstr(script As Wstring)As StringW                                '运行一段js。返回 字符，
   Declare Function RunJSstrUTF(script As Wstring)As String                            '运行一段js。返回 utf8字符，
   Declare Function GetFormIdStr(Form_name As String ,Id_name As String)As StringW     '获取表单中某个ID值，ID可以是名称
   Declare Function GetFormIdStrUTF(Form_name As String ,Id_name As String)As String '获取表单中某个ID值，返回 utf8字符，
   Declare Property ZoomFactor() As Single ' 设置页面缩放系数，默认是1
   Declare Property ZoomFactor(factor As Single) ' 设置页面缩放系数，默认是1
   Declare Function IsMainFrame(frameId As Integer) As bool     ' 判断frameId是否是主frame
   Declare Function WebFrameGetMainFrame()          As Integer  ' 获取主frame的ID wkeWebFrameHandle
   Declare Function GetFrameUrl(frameId As Integer) As StringW    '获取frame对应的url字符串
   Declare Sub SetUserAgent(userAgent As Wstring) ' 设置用户代理
   Declare Property URL() As StringW    '返回/设置 主frame的url url必须是网络路径，如http://qq.com/
   Declare Property URL(url_ As Wstring)
   Declare Sub LoadHTML(html As Wstring)                    ' 加载一段html(A或W字符) 如果html里有相对路径，则是相对exe所在目录的路径
   Declare Sub LoadHTMLutf(html_utf8 As String)           ' 加载一段html(utf8编码) 如果html里有相对路径，则是相对exe所在目录的路径
   Declare Sub LoadFile(filename As Wstring)                ' 打开网页文件
   Declare Sub PostURL(url_ As Wstring ,postData As String) 'Post 数据到 url
   Declare Function UtilDecodeURLEscape(Encode_url As Wstring) As StringW ' URL解码
   Declare Function UtilEncodeURLEscape(url_ As Wstring) As StringW       ' URL编码
   Declare Function GetContentWidth()                  As Integer     '获取网页排版出来的宽度
   Declare Function GetContentHeight()                 As Integer     '获取网页排版出来的高度
   Declare Function GetSource()                        As String      '获取网页源码（utf8 编码）
   Declare Function callJSFunc(funcName As Wstring ,p1 As Wstring = "", p2 As Wstring = "", p3 As Wstring = "", p4 As Wstring = "", p5 As Wstring = "", p6 As Wstring = "", p7 As Wstring = "", p8 As Wstring = "") As StringW '调用JS函数(支持 0-8个参数)
   Declare Function callJSFuncUtf(funcName As String ,p1_utf8 As String=Chr(0),p2 As String=Chr(0),p3 As String=Chr(0),p4 As String=Chr(0),p5 As String=Chr(0),p6 As String=Chr(0),p7 As String=Chr(0),p8 As String=Chr(0)) As String '调用JS函数，返回utf8编码字符(支持 0-8个参数)
   
   Declare Function SetEventProc(EventName As Wstring ,pProc As Any Ptr) As Any Ptr      '设置Miniblink事件函数的指针，返回前一个事件函数的指针（一般由VFB内部设置）
   Declare Property UserData(idx AS LONG)                              As Integer      '返回/设置用户数据，idx索引号，范围为0至99。就是1个控件可以存放100个数值。
   Declare Property UserData(idx AS LONG ,bValue As Integer)
      '{代码不提示}
    Declare Constructor  
End Type
Declare Sub Miniblink_Event_TitleChanged cdecl(wkev As Any Ptr ,param As lParam ,title As wkeString)
Declare Sub Miniblink_Event_URLChanged2 cdecl(wkev As Any Ptr ,param As LPARAM ,frameId As Integer ,url_ As wkeString)
Declare Sub Miniblink_Event_PaintUpdated cdecl(wkev As Any Ptr ,param As LPARAM ,nDC As HDC ,x As Integer ,y As Integer ,cx As Integer ,cy As Integer)
Declare Sub Miniblink_Event_PaintBitUpdated cdecl(wkev As Any Ptr ,param As LPARAM ,buffer As Any Ptr ,r as wkeRect Ptr ,w As Integer ,h As Integer)
Declare Sub Miniblink_Event_PromptBox cdecl(wkev As Any Ptr ,param As LPARAM ,msg As wkeString ,defaultResult As wkeString ,result As wkeString)
Declare Sub Miniblink_Event_Navigation cdecl(wkev As Any Ptr ,param As LPARAM ,navigationType As Integer ,url_ As wkeString)
Declare Function Miniblink_Event_CreateView cdecl(wkev As Any Ptr ,param As LPARAM ,navigationType As Integer ,url_ As wkeString ,windowFeatures as wkeWindowFeatures) As Any Ptr
Declare Sub Miniblink_Event_DocumentReady cdecl(wkev As Any Ptr ,param As LPARAM)
Declare Sub Miniblink_Event_DocumentReady2 cdecl(wkev As Any Ptr ,param As LPARAM ,frameId As Integer)
Declare Function Miniblink_Event_Download cdecl(wkev As Any Ptr ,param As LPARAM ,rul_ As ZString Ptr) As Long
Declare Function Miniblink_Event_Download2 cdecl(wkev As Any Ptr ,param As LPARAM ,Length As size_t ,rul_ As ZString Ptr ,mime As ZString Ptr ,disposition As ZString Ptr ,job As wkeNetJob ,wkeNetJobDataBind As Any Ptr) As Integer
Declare Function Miniblink_Event_Response cdecl(wkev As Any Ptr ,param As LPARAM ,url_ As ZString Ptr ,job As wkeNetJob) As Long
Declare Sub Miniblink_Event_Console cdecl(wkev As Any Ptr ,param As LPARAM ,level As Integer ,message As wkeString ,sourceName As wkeString ,sourceLine As UInteger ,stackTrace As wkeString)
Declare Sub Miniblink_Event_LoadUrlEnd cdecl(wkev As Any Ptr ,param As LPARAM ,url_ As ZString Ptr ,job As wkeNetJob ,buf As Any Ptr ,nlen As Integer)
Declare Sub Miniblink_Event_DidCreateScriptContext cdecl(wkev As Any Ptr ,param As LPARAM ,frameId As Integer ,context As Any Ptr ,extensionGroup As Integer ,worldId As Integer)
Declare Sub Miniblink_Event_WillReleaseScriptContext cdecl(wkev As Any Ptr ,param As LPARAM ,frameId As Integer ,context As Any Ptr ,worldId As Integer)
Declare Sub Miniblink_Event_WillMediaLoad cdecl(wkev As Any Ptr ,param As LPARAM ,url_ As ZString Ptr ,info As wkeMediaLoadInfo)
Declare Function Miniblink_Event_WindowClosing cdecl(wkev As Any Ptr ,param As LPARAM) As bool
Declare Function Miniblink_Event_ContextMenuItemClick cdecl(wkev As Any Ptr ,param As LPARAM ,wkeOnContextMenuItemClickType As Integer ,wkeOnContextMenuItemClickStep As Integer ,frameId As Integer ,info As Any Ptr) As bool
Declare Sub Miniblink_Event_DraggableRegionsChanged cdecl(wkev As Any Ptr ,param As LPARAM ,rects as wkeDraggableRegion ,rectCount As Integer)
Declare Sub Miniblink_Event_LoadingFinish cdecl(wkev As Any Ptr ,param As LPARAM ,url_ As wkeString ,result As Integer ,failedReason As wkeString)
Declare Sub Miniblink_Event_LoadUrlFail cdecl(wkev As Any Ptr ,param As LPARAM ,url_ As ZString Ptr ,job As wkeNetJob)
Declare Sub Miniblink_Event_OtherLoad cdecl(wkev As Any Ptr ,param As LPARAM ,wkeOtherLoadType As Integer ,info As wkeTempCallbackInfo)
Declare Sub Miniblink_Event_Print cdecl(wkev As Any Ptr ,param As LPARAM ,frameId As Integer ,printParams As Any Ptr)
Declare Sub Miniblink_Event_StartDragging cdecl(wkev As Any Ptr ,param As LPARAM ,frameId As Integer ,webDragData As wkeWebDragData ,mask As wkeWebDragOperationsMask ,image As Any Ptr ,dragImageOffset As wkePoint)

'----------------------------------------------------------------------------------------------------------------------------------------------------------------
Constructor Class_Miniblink
   '注意：由于窗口类是永久的，全局变量，因此这里从开软件到关软件只执行1次。
   wkeInitialize()
End Constructor

Function Class_Miniblink.GetFP() As FormControlsPro_TYPE Ptr '返回自己控件的指针
   Dim fp As FormControlsPro_TYPE ptr = vfb_Get_Control_Ptr(m_hWndForm)
   While fp
      if fp->IDC = m_IDC Then Return fp      
      fp = fp->VrControls
   Wend

End Function
Property Class_Miniblink.hWndForm() As .hWnd         '返回/设置控件所在的窗口句柄
      Return m_hWndForm
End Property
Property Class_Miniblink.hWndForm(ByVal hWndParent As.hWnd)
   m_hWndForm = hWndParent
   Dim fp As FormControlsPro_TYPE ptr = GetFP()
   if fp then
      hWndControl  = Cast(Any Ptr ,fp->CtlData(0))
      m_wkeWebView = Cast(Any Ptr ,fp->CtlData(1))
   End If
   
End Property
Property Class_Miniblink.IDC() As Long                  '返回/设置两次调用
   Return m_IDC
End Property
Property Class_Miniblink.IDC(ByVal NewIDC As Long)
   m_IDC  =NewIDC
End Property
Property Class_Miniblink.hWnd() As .hWnd                    '句柄
  Return hWndControl
End Property
Property Class_Miniblink.hWnd(ByVal hWndNew As.hWnd)        '句柄
   hWndControl = hWndNew
   Dim fp As FormControlsPro_TYPE ptr = GetFP()
   if fp then
     fp->CtlData(0) = Cast(Integer ,hWndControl )
   End If
End Property
Property Class_Miniblink.Tag() As StringW 
   Dim fp As FormControlsPro_TYPE ptr = GetFP()
   If fp Then
      Return fp->Tag
   End If
End Property
Property Class_Miniblink.Tag(sText As WString )
   Dim fp As FormControlsPro_TYPE ptr = GetFP()
   if fp then
      fp->Tag = sText
   End If
End Property
Property Class_Miniblink.Enabled() As Boolean                 '使能
  Return IsWindowEnabled(hWndControl)
End Property
Property Class_Miniblink.Enabled(ByVal bValue As Boolean)
  EnableWindow(hWndControl, bValue)
End Property
Property Class_Miniblink.Visible() As Boolean                 '可见
  Return IsWindowVisible(hWndControl)
End Property
Property Class_Miniblink.Visible(ByVal bValue As Boolean)
  If bValue Then
      ShowWindow(hWndControl, SW_SHOW)
  Else
      ShowWindow(hWndControl, SW_HIDE)
  End If
End Property
Property Class_Miniblink.Left() As Long                '
  Dim rc As Rect
  GetWindowRect hWndControl, @rc          '获得窗体大小
  MapWindowPoints HWND_DESKTOP, GetParent(hWndControl), Cast(LPPOINT, @rc), 2
  Return rc.Left
End Property
Property Class_Miniblink.Left(ByVal nLeft As Long)
   If IsWindow(hWndControl) Then
      Dim rc As Rect
      GetWindowRect hWndControl    ,@rc          '获得窗体大小
      MapWindowPoints HWND_DESKTOP ,GetParent(hWndControl) ,Cast(LPPOINT ,@rc) ,2
      SetWindowPos(hWndControl ,0 ,nLeft ,rc.top ,0 ,0 ,SWP_NOZORDER Or SWP_NOSIZE Or SWP_NOACTIVATE)
      Dim fp As FormControlsPro_TYPE ptr = vfb_Get_Control_Ptr(hWndControl)
      if fp then
         fp->nLeft = DpiUnScaleI(nLeft)  'VFB 内部记录的是响应DPI的数值，就是永远是 DPI=100%时的数值
      end if
   End If
End Property
Property Class_Miniblink.Top() As Long     '
  Dim rc As Rect
  GetWindowRect hWndControl, @rc     '获得窗体大小
  MapWindowPoints HWND_DESKTOP, GetParent(hWndControl), Cast(LPPOINT, @rc), 2
  Return rc.Top
End Property
Property Class_Miniblink.Top(ByVal nTop As Long)
   If IsWindow(hWndControl) Then
      Dim rc As Rect
      GetWindowRect hWndControl    ,@rc          '获得窗体大小
      MapWindowPoints HWND_DESKTOP ,GetParent(hWndControl) ,Cast(LPPOINT ,@rc) ,2
      SetWindowPos(hWndControl ,0 ,rc.Left ,nTop ,0 ,0 ,SWP_NOZORDER Or SWP_NOSIZE Or SWP_NOACTIVATE)
      Dim fp As FormControlsPro_TYPE ptr = vfb_Get_Control_Ptr(hWndControl)
      if fp then
         fp->nTop = DpiUnScaleI(nTop)  'VFB 内部记录的是响应DPI的数值，就是永远是 DPI=100%时的数值
      end if
   End If
End Property
Property Class_Miniblink.Height() As Long                  '
  Dim rc As Rect
  GetWindowRect hWndControl, @rc          '获得窗体大小
  Return  rc.Bottom - rc.Top
End Property
Property Class_Miniblink.Height(ByVal nHeight As Long)
  If IsWindow(hWndControl) Then
      Dim rc As Rect
      GetWindowRect hWndControl, @rc          '获得窗体大小
      SetWindowPos(hWndControl, 0, 0, 0, rc.Right - rc.Left, nHeight, SWP_NOZORDER Or SWP_NOMOVE Or SWP_NOACTIVATE)
      Dim fp As FormControlsPro_TYPE ptr = vfb_Get_Control_Ptr(hWndControl)
      if fp then
         fp->nHeight = DpiUnScaleI(nHeight)  'VFB 内部记录的是响应DPI的数值，就是永远是 DPI=100%时的数值
      end if      
  End If
End Property
Property Class_Miniblink.Width() As Long
  Dim rc As Rect
  GetWindowRect hWndControl, @rc          '获得窗体大小
  Return rc.Right - rc.Left
End Property
Property Class_Miniblink.Width(ByVal nWidth As Long)
   If IsWindow(hWndControl) Then
      Dim rc As Rect
      GetWindowRect hWndControl ,@rc          '获得窗体大小
      SetWindowPos(hWndControl ,0 ,0 ,0 ,nWidth ,rc.Bottom - rc.Top ,SWP_NOZORDER Or SWP_NOMOVE Or SWP_NOACTIVATE)
      Dim fp As FormControlsPro_TYPE ptr = vfb_Get_Control_Ptr(hWndControl)
      if fp then
         fp->nWidth = DpiUnScaleI(nWidth)  'VFB 内部记录的是响应DPI的数值，就是永远是 DPI=100%时的数值
      end if
   End If
End Property
Sub Class_Miniblink.Move(ByVal nLeft As Long ,ByVal nTop As Long ,ByVal nWidth As Long ,ByVal nHeight As Long)
   if nLeft = -1 And nTop = -1 And nWidth = -1 And nHeight = -1 Then
      Dim fp As FormControlsPro_TYPE ptr = GetFP()
      if fp = 0 then Return
      nLeft   = DpiScaleI(fp->nLeft)
      nTop    = DpiScaleI(fp->nTop)
      nWidth  = DpiScaleI(fp->nWidth)
      nHeight = DpiScaleI(fp->nHeight)
   Else
      Dim rc As Rect
      GetWindowRect hWndControl ,@rc          '获得窗体大小
      If nWidth <= 0  Then nWidth  = rc.Right  - rc.Left
      If nHeight <= 0 Then nHeight = rc.Bottom - rc.Top
      Dim fp As FormControlsPro_TYPE ptr = vfb_Get_Control_Ptr(hWndControl)
      if fp then
         fp->nLeft   = DpiUnScaleI(nLeft)
         fp->nTop    = DpiUnScaleI(nTop)
         fp->nWidth  = DpiUnScaleI(nWidth)  'VFB 内部记录的是响应DPI的数值，就是永远是 DPI=100%时的数值
         fp->nHeight = DpiUnScaleI(nHeight)
      end if
   end if
   SetWindowPos(hWndControl ,0 ,nLeft ,nTop ,nWidth ,nHeight ,SWP_NOZORDER Or SWP_NOACTIVATE)
End Sub
Sub Class_Miniblink.Size( ByVal nWidth As Long, ByVal nHeight As Long)
   If IsWindow(hWndControl) Then   
      SetWindowPos(hWndControl ,0 ,0 ,0 ,nWidth ,nHeight ,SWP_NOZORDER Or SWP_NOMOVE Or SWP_NOACTIVATE)
      Dim fp As FormControlsPro_TYPE ptr = vfb_Get_Control_Ptr(hWndControl)
      if fp then
         fp->nWidth  = DpiUnScaleI(nWidth)  'VFB 内部记录的是响应DPI的数值，就是永远是 DPI=100%时的数值
         fp->nHeight = DpiUnScaleI(nHeight)
      end if      
   End if    
End Sub
Function Class_Miniblink.VersionString() As String 
   if m_wkeWebView Then 
      Dim r As ZString Ptr = wkeVersionString()
      Return *r
   End if 
End Function
Sub Class_Miniblink.StopLoading() ' 停止加载页面
   if m_wkeWebView Then 
      wkeStopLoading(m_wkeWebView)
   End if 
End Sub
Function Class_Miniblink.Reload() As bool '重新加载页面
   if m_wkeWebView Then 
      Return wkeReload(m_wkeWebView)
   End if 
End Function
Function Class_Miniblink.GetTitle() As StringW ' 获取页面标题
   if m_wkeWebView Then 
      Dim r As WString Ptr = wkeGetTitleW(m_wkeWebView)
      Return *r
   End if 
End Function
Function Class_Miniblink.GetViewDC() As HDC   ' webview的DC
   if m_wkeWebView Then 
      Return wkeGetViewDC(m_wkeWebView)
   End if 
End Function
Property Class_Miniblink.WebView(nwkeWebView As Any Ptr) 
   m_wkeWebView = nwkeWebView
   Dim fp As FormControlsPro_TYPE ptr = GetFP()
   if fp then
      fp->CtlData(1) = cast(Integer ,m_wkeWebView)
   End If   
End Property
Property Class_Miniblink.WebView() As Any Ptr  '获取浏览器句柄
   Return m_wkeWebView
End Property

Property Class_Miniblink.BackColor() As Long                  '返回/设置背景色： RGB 颜色值(用 BGR(r, g, b) 获取)
   Dim fp As FormControlsPro_TYPE ptr = GetFP()
   if fp then
      Dim cc As Long = GetCodeColorGDI(fp->BackColor,GetSysColor(COLOR_BTNFACE))
      Return cc
   end if
End Property
Property Class_Miniblink.BackColor(nColor As Long)
   Dim fp As FormControlsPro_TYPE ptr = GetFP()
   if fp then
      fp->BackColor = nColor
      if m_wkeWebView Then 
         Dim settings As wkeViewSettings
         settings.size = SizeOf(wkeViewSettings)
         settings.bgColor = nColor
         wkeSetViewSettings (m_wkeWebView,settings)
      End if 
   End If
End Property
Function Class_Miniblink.IsGoBack() As bool ' 页面是否可以后退
   if m_wkeWebView Then 
      Return wkeCanGoBack(m_wkeWebView)
   End if 
End Function
Function Class_Miniblink.GoBack() As bool ' 强制让页面后退
   if m_wkeWebView Then 
      Return wkeGoBack(m_wkeWebView)
   End if 
End Function
Function Class_Miniblink.IsGoForward() As bool '  页面是否可以继续前进
   if m_wkeWebView Then 
      Return wkeCanGoForward(m_wkeWebView)
   End if 
End Function
Function Class_Miniblink.GoForward() As bool '  前进
   if m_wkeWebView Then 
      Return wkeGoForward(m_wkeWebView)
   End if 
End Function
Sub Class_Miniblink.EditorSelectAll() '  给浏览器发送【全选】命令
   if m_wkeWebView Then 
       wkeEditorSelectAll(m_wkeWebView)
   End if 
End Sub
Sub Class_Miniblink.EditorUnSelect() '给浏览器发送【取消选择】命令
   if m_wkeWebView Then 
       wkeEditorUnSelect(m_wkeWebView)
   End if 
End Sub
Sub Class_Miniblink.EditorCopy() '    给浏览器发送【拷贝】命令，复制页面里被选中的字符串
   if m_wkeWebView Then 
       wkeEditorCopy(m_wkeWebView)
   End if 
End Sub
Sub Class_Miniblink.EditorCut() '     给浏览器发送【剪切】命令
   if m_wkeWebView Then 
       wkeEditorCut(m_wkeWebView)
   End if 
End Sub
Sub Class_Miniblink.EditorDelete() '  给浏览器发送【删除】命令
   If m_wkeWebView Then 
       wkeEditorDelete(m_wkeWebView)
   End If 
End Sub
Sub Class_Miniblink.EditorPaste() '  给浏览器发送【粘贴】命令
   If m_wkeWebView Then 
       wkeEditorPaste(m_wkeWebView)
   End if 
End Sub
Sub Class_Miniblink.EditorUndo() '    给浏览器发送【撤销】命令
   if m_wkeWebView Then 
       wkeEditorUndo(m_wkeWebView)
   End if 
End Sub
Sub Class_Miniblink.EditorRedo() '    给浏览器发送【重做】命令
   if m_wkeWebView Then 
       wkeEditorRedo(m_wkeWebView)
   End if 
End Sub
Function Class_Miniblink.GetCookie() As StringW ' 获取页面的cookie
   If m_wkeWebView Then 
      Dim r As Wstring Ptr = wkeGetCookieW(m_wkeWebView)
      Return *r
   End if 
End Function
Sub Class_Miniblink.SetCookie(url_ As WString, cookie As WString) '设置页面cookie
   if m_wkeWebView Then 
      Dim url_utf8 As String = wStrToUtf8(url_)
      Dim cookie_utf8 As String = wStrToUtf8(cookie)
       wkeSetCookie(m_wkeWebView,StrPtr(url_utf8),StrPtr(cookie_utf8) )
   End if 
End Sub
Function Class_Miniblink.FireMouseClick(x As Integer, y As Integer,Bun As Long= MK_LBUTTON,CONTROL As bool=0,SHIFT As bool=0) As bool '  向 发送鼠标消息
   if m_wkeWebView Then
      'WKE_LBUTTON = 0x01,
      'WKE_RBUTTON = 0x02,
      'WKE_SHIFT = 0x04,
      'WKE_CONTROL = 0x08,
      'WKE_MBUTTON = 0x10,
      'WM_LBUTTONDOWN  WM_LBUTTONUP   WM_RBUTTONDOWN  WM_RBUTTONUP  WM_MBUTTONDOWN  WM_MBUTTONUP  
      Dim message As UInteger, flags As UInteger ,r As bool
      if CONTROL Then flags Or= 8
      if SHIFT Then flags Or= 4
      
      Select Case Bun 
         Case MK_LBUTTON
            flags Or= 1
            wkeFireMouseEvent(m_wkeWebView,WM_LBUTTONDOWN,x,y,flags)
           r= wkeFireMouseEvent(m_wkeWebView,WM_LBUTTONUP,x,y,flags)
         Case MK_MBUTTON
            flags Or=16
            wkeFireMouseEvent(m_wkeWebView,WM_MBUTTONDOWN,x,y,flags)
           r=  wkeFireMouseEvent(m_wkeWebView,WM_MBUTTONUP,x,y,flags)
         Case MK_RBUTTON
            flags Or=2
            wkeFireMouseEvent(m_wkeWebView,WM_RBUTTONDOWN,x,y,flags)
          r= wkeFireMouseEvent(m_wkeWebView,WM_RBUTTONUP,x,y,flags)
      End Select 
      Return r
   End if
End Function
Function Class_Miniblink.FireMouseMove(x As Integer, y As Integer,Bun As Long= 0,CONTROL As bool=0,SHIFT As bool=0) As bool '  向 发送鼠标消息
   if m_wkeWebView Then
      'WKE_LBUTTON = 0x01,
      'WKE_RBUTTON = 0x02,
      'WKE_SHIFT = 0x04,
      'WKE_CONTROL = 0x08,
      'WKE_MBUTTON = 0x10,
      'WM_LBUTTONDOWN  WM_LBUTTONUP   WM_RBUTTONDOWN  WM_RBUTTONUP  WM_MBUTTONDOWN  WM_MBUTTONUP  
      Dim message As UInteger, flags As UInteger ,r As bool
      if CONTROL Then flags Or= 8
      if SHIFT Then flags Or= 4
      Select Case Bun 
         Case MK_LBUTTON
            flags Or= 1
         Case MK_MBUTTON
            flags Or=16
         Case MK_RBUTTON
            flags Or=2
      End Select 
      Return wkeFireMouseEvent(m_wkeWebView,WM_MOUSEMOVE,x,y,flags)
   End if
End Function 
Function Class_Miniblink.FireMouseBlclk(x As Integer, y As Integer,Bun As Long= 0,CONTROL As bool=0,SHIFT As bool=0) As bool '  向 发送鼠标消息
   if m_wkeWebView Then
      'WKE_LBUTTON = 0x01,
      'WKE_RBUTTON = 0x02,
      'WKE_SHIFT = 0x04,
      'WKE_CONTROL = 0x08,
      'WKE_MBUTTON = 0x10,
      'WM_LBUTTONDOWN  WM_LBUTTONUP   WM_RBUTTONDOWN  WM_RBUTTONUP  WM_MBUTTONDOWN  WM_MBUTTONUP  
      Dim message As UInteger, flags As UInteger ,r As bool
      if CONTROL Then flags Or= 8
      if SHIFT Then flags Or= 4
      
      Select Case Bun 
         Case MK_LBUTTON
            flags Or= 1
           r= wkeFireMouseEvent(m_wkeWebView,WM_LBUTTONDBLCLK,x,y,flags)
         Case MK_MBUTTON
            flags Or=16
           r=  wkeFireMouseEvent(m_wkeWebView,WM_MBUTTONDBLCLK,x,y,flags)
         Case MK_RBUTTON
            flags Or=2
          r= wkeFireMouseEvent(m_wkeWebView,WM_RBUTTONDBLCLK,x,y,flags)
      End Select 
      Return r
   End if
End Function 
Function Class_Miniblink.FireMouseWheelEvent(x As Integer, y As Integer, delta As Integer,Bun As Long= 0,CONTROL As bool=0,SHIFT As bool=0) As bool '发送滚轮消息
   if m_wkeWebView Then
      'WKE_LBUTTON = 0x01,
      'WKE_RBUTTON = 0x02,
      'WKE_SHIFT = 0x04,
      'WKE_CONTROL = 0x08,
      'WKE_MBUTTON = 0x10,
      'WM_LBUTTONDOWN  WM_LBUTTONUP   WM_RBUTTONDOWN  WM_RBUTTONUP  WM_MBUTTONDOWN  WM_MBUTTONUP  
      Dim flags As UInteger
      if CONTROL Then flags Or= 8
      if SHIFT Then flags Or= 4
      Select Case Bun 
         Case MK_LBUTTON
            flags Or= 1
         Case MK_MBUTTON
            flags Or=16
         Case MK_RBUTTON
            flags Or=2
      End Select 
      Return wkeFireMouseWheelEvent(m_wkeWebView,x,y,delta,flags)
   End if
End Function 
Function Class_Miniblink.FireKeyDown(virtualKeyCode As UInteger) As bool ' 发送 WM_KeyDown消息，
   if m_wkeWebView Then
      Return wkeFireKeyDownEvent(m_wkeWebView,virtualKeyCode,0,0)
   End if
End Function 
Function Class_Miniblink.FireKeyUp(virtualKeyCode As UInteger) As bool ' 发送 WM_KEYUP消息，
   if m_wkeWebView Then
      Return wkeFireKeyUpEvent(m_wkeWebView,virtualKeyCode,0,0)
   End if
End Function 
Function Class_Miniblink.FireKeyPress(charCode As UInteger) As BOOL        '发送 键 
   if m_wkeWebView Then
      Return wkeFireKeyPressEvent(m_wkeWebView,charCode,0,0)
   End if
End Function
Function Class_Miniblink.FireKeyDownUp(virtualKeyCode As UInteger) As bool ' 发送 WM_KeyDown消息后再WM_KEYUP消息，
   if m_wkeWebView Then
      wkeFireKeyDownEvent(m_wkeWebView, virtualKeyCode, 0, 0)
      Return wkeFireKeyUpEvent(m_wkeWebView,virtualKeyCode,0,0)
   End if
End Function 
Sub Class_Miniblink.SetFocus() '设置webview是焦点态。如果webveiw关联了窗口，窗口也会有焦点
   if m_wkeWebView Then
      wkeSetFocus(m_wkeWebView)
   End if
End Sub 
Function Class_Miniblink.GetCaretRect() As wkeRect ' 获取编辑框的那个游标的位置
   if m_wkeWebView Then
      Return wkeGetCaretRect(m_wkeWebView)
   End if
End Function 
Function Class_Miniblink.RunJS(script As WString)As jsValue '运行一段js。返回js的值jsValue。
   if m_wkeWebView Then
      Return wkeRunJSW(m_wkeWebView,script)
   End if
End Function 
Function Class_Miniblink.RunJSstr(script As WString)As StringW
   if m_wkeWebView Then
      Dim aa As jsValue = wkeRunJSW(m_wkeWebView ,script)
      Dim bb As Any Ptr = wkeGlobalExec(m_wkeWebView)
      Return *jsToStringW(bb ,aa)
   End if
End Function
Function Class_Miniblink.RunJSstrUTF(script As WString)As String 
   if m_wkeWebView Then
      Dim aa As jsValue = wkeRunJSW(m_wkeWebView ,script)
      Dim bb As Any Ptr = wkeGlobalExec(m_wkeWebView)
      Return *jsToString(bb ,aa)
   End if
End Function
Function Class_Miniblink.GetFormIdStr(Form_name As String ,Id_name As String )As StringW
   if m_wkeWebView Then
      Return This.RunJSstr("return " & Form_name & "." & Id_name & ".value;")
   End if
End Function
Function Class_Miniblink.GetFormIdStrUTF(Form_name As String,Id_name As String )As String 
   if m_wkeWebView Then
      Return This.RunJSstrUTF("return " & Form_name & "." & Id_name & ".value;")
   End if
End Function

Property Class_Miniblink.ZoomFactor(factor As Single) ' 设置页面缩放系数，默认是1
   if m_wkeWebView Then
      wkeSetZoomFactor(m_wkeWebView,factor)
   End if
End Property 
Property Class_Miniblink.ZoomFactor() As Single ' 设置页面缩放系数，默认是1
   if m_wkeWebView Then
     Return wkeGetZoomFactor(m_wkeWebView)
   End if
End Property 
Function Class_Miniblink.IsMainFrame(frameId As Integer) As bool ' 判断frameId是否是主frame
   if m_wkeWebView Then
      Return wkeIsMainFrame(m_wkeWebView,frameId)
   End if
End Function 
Function Class_Miniblink.WebFrameGetMainFrame() As Integer  ' 获取主frame的ID wkeWebFrameHandle
   if m_wkeWebView Then
      Return wkeWebFrameGetMainFrame(m_wkeWebView)
   End if
End Function 
Function Class_Miniblink.GetFrameUrl(frameId As Integer) As StringW '获取frame对应的url字符串
   if m_wkeWebView Then
      Dim r As zString Ptr = wkeGetFrameUrl(m_wkeWebView, frameId)
      Return Utf8toStringW(*r)
   End if
End Function 
Sub Class_Miniblink.SetUserAgent(userAgent As WString) ' 设置用户代理
   if m_wkeWebView Then
      wkeSetUserAgentW(m_wkeWebView,userAgent)
   End if
End Sub 
Property Class_Miniblink.URL(url_ As WString) '加载url。url必须是网络路径，如http://qq.com/
   if m_wkeWebView Then
      wkeLoadURLW(m_wkeWebView,url_)
   End if
End Property 
Sub Class_Miniblink.LoadHTML(html As WString) ' 加载一段html 如果html里有相对路径，则是相对exe所在目录的路径
   if m_wkeWebView Then
      If Len(html) Then 
         wkeLoadHTMLW(m_wkeWebView ,html)
      Else
         wkeLoadHTML(m_wkeWebView ,@"<html><head></head><body></body></html>")
      End If 
   End if
End Sub 
Sub Class_Miniblink.LoadHTMLutf(html_utf8 As String )
   if m_wkeWebView Then
      If Len(html_utf8) Then 
         wkeLoadHTML(m_wkeWebView ,StrPtr(html_utf8))
      Else
         wkeLoadHTML(m_wkeWebView ,@"<html><head></head><body></body></html>")
      End If 
   End if
End Sub 



Sub Class_Miniblink.LoadFile(filename As WString) ' 打开网页文件
   if m_wkeWebView Then
      wkeLoadFileW(m_wkeWebView,filename)
   End if
End Sub 
Property Class_Miniblink.URL() As StringW ' 获取webview主frame的url
   if m_wkeWebView Then
      Dim r As zString Ptr = wkeGetURL(m_wkeWebView)
      Return Utf8toStringW(*r) 
   End if
End Property 
Sub Class_Miniblink.PostURL(url_ As WString, postData As String) 'Post 数据到 url 
   if m_wkeWebView Then
      wkePostURLW(m_wkeWebView,url_,StrPtr(postData),Len(postData))
   End if
End Sub 
Function Class_Miniblink.UtilDecodeURLEscape(Encode_url As WString) As StringW ' URL解码
   if m_wkeWebView Then
      Dim r As ZString Ptr = wkeUtilDecodeURLEscape(wStrToUtf8(Encode_url))
      Return Utf8toStringW(*r) 
   End if
End Function 
Function Class_Miniblink.UtilEncodeURLEscape(url_ As WString) As StringW ' URL编码
   if m_wkeWebView Then
      Dim r As ZString Ptr = wkeUtilEncodeURLEscape(wStrToUtf8(url_))
      Return Utf8toStringW(*r) 
   End if
End Function 

Function Class_Miniblink.SetEventProc(EventName As WString, pProc As Any Ptr) As Any Ptr
   if m_wkeWebView = 0 Then Return 0 
   Dim r As Any Ptr 
   Select Case UCase(EventName)
      Case "ONTITLECHANGED"   '标题改变
         r = @Miniblink_Event_TitleChanged
         wkeOnTitleChanged(m_wkeWebView, r, Cast(LPARAM, pProc))
      Case "MOUSEOVERURLCHANGED" ' 鼠标划过a标签的元素，如果是，则调用此回调，并发送a标签的url
         r = @Miniblink_Event_TitleChanged
         wkeOnMouseOverUrlChanged(m_wkeWebView,r,Cast(LPARAM,pProc))
      Case "URLCHANGED" ' url改变
         r = @Miniblink_Event_TitleChanged
         wkeOnURLChanged(m_wkeWebView,r,Cast(LPARAM,pProc))
      Case "URLCHANGED2" ' 
         r = @Miniblink_Event_URLChanged2
         wkeOnURLChanged2(m_wkeWebView,r,Cast(LPARAM,pProc))
      Case "PAINTUPDATED" ' 页面有任何需要刷新的地方
         r = @Miniblink_Event_PaintUpdated
         wkeOnPaintUpdated(m_wkeWebView,r,Cast(LPARAM,pProc))
      Case "PAINTBITUPDATED" ' 页面有任何需要刷新的地方，填充好像素的buffer，而不是DC。方便嵌入到游戏中做离屏渲染
         r = @Miniblink_Event_PaintBitUpdated
         wkeOnPaintBitUpdated(m_wkeWebView,r,Cast(LPARAM,pProc))
      Case "ALERTBOX" ' 网页调用alert
         r = @Miniblink_Event_TitleChanged
         wkeOnAlertBox(m_wkeWebView,r,Cast(LPARAM,pProc))
      Case "CONFIRMBOX" ' 网页调用Confir
         r = @Miniblink_Event_TitleChanged
         wkeOnConfirmBox(m_wkeWebView,r,Cast(LPARAM,pProc))
      Case "PROMPTBOX" '网页调用Prompt 
         r = @Miniblink_Event_PromptBox
         wkeOnPromptBox(m_wkeWebView,r,Cast(LPARAM,pProc))
      Case "NAVIGATION" ' 网页开始浏览
         r = @Miniblink_Event_Navigation
         wkeOnNavigation(m_wkeWebView,r,Cast(LPARAM,pProc))
      Case "CREATEVIEW" '  网页点击a标签创建新窗口时
         r = @Miniblink_Event_CreateView
         wkeOnCreateView(m_wkeWebView,r,Cast(LPARAM,pProc))
      Case "DOCUMENTREADY" '  对应js里的body onload事件
         r = @Miniblink_Event_DocumentReady
         wkeOnDocumentReady(m_wkeWebView,r,Cast(LPARAM,pProc))
      Case "DOCUMENTREADY2" '对应js里的body onload事件 
         r = @Miniblink_Event_DocumentReady2
         wkeOnDocumentReady2(m_wkeWebView,r,Cast(LPARAM,pProc))
      Case "DOWNLOAD" ' 页面下载事件。点击某些链接，触发下载会调用
         r = @Miniblink_Event_Download
         wkeOnDownload(m_wkeWebView,r,Cast(LPARAM,pProc))
      Case "DOWNLOAD2" '页面下载事件。点击某些链接，触发下载会调用 
         r = @Miniblink_Event_Download2
         wkeOnDownload2(m_wkeWebView,r,Cast(LPARAM,pProc))
      Case "RESPONSE" '一个网络请求发送后，收到服务器response触发 
         r = @Miniblink_Event_Response
         wkeNetOnResponse(m_wkeWebView,r,Cast(LPARAM,pProc))
      Case "CONSOLE" ' 网页调用console触发
         r = @Miniblink_Event_Console
         wkeOnConsole(m_wkeWebView,r,Cast(LPARAM,pProc))
      Case "LOADURLBEGIN" '任何网络请求发起前会触发此事件 
         r = @Miniblink_Event_Response
         wkeOnLoadUrlBegin(m_wkeWebView,r,Cast(LPARAM,pProc))
      Case "LOADURLEND" ' 加载完成
         r = @Miniblink_Event_LoadUrlEnd
         wkeOnLoadUrlEnd(m_wkeWebView,r,Cast(LPARAM,pProc))
      Case "DIDCREATESCRIPTCONTEXT" ' 每个frame创建时都会触发此事件
         r = @Miniblink_Event_DidCreateScriptContext
         wkeOnDidCreateScriptContext(m_wkeWebView,r,Cast(LPARAM,pProc))
      Case "WILLRELEASESCRIPTCONTEXT" ' 每个frame的javascript的v8执行环境被关闭时触发此事件
         r = @Miniblink_Event_WillReleaseScriptContext
         wkeOnWillReleaseScriptContext(m_wkeWebView,r,Cast(LPARAM,pProc))
      Case "WILLMEDIALOAD" ' video等多媒体标签创建时触发此事件
         r = @Miniblink_Event_WillMediaLoad
         wkeOnWillMediaLoad(m_wkeWebView,r,Cast(LPARAM,pProc))
      Case "WINDOWCLOSING" ' 
         r = @Miniblink_Event_WindowClosing
         wkeOnWindowClosing(m_wkeWebView,r,Cast(LPARAM,pProc))
      Case "WINDOWDESTROY" '窗口即将被销毁时 
         r = @Miniblink_Event_DocumentReady
         wkeOnWindowDestroy(m_wkeWebView,r,Cast(LPARAM,pProc))
      Case "CONTEXTMENUITEMCLICK" ' 上下文菜单单击
         r = @Miniblink_Event_ContextMenuItemClick
         wkeOnContextMenuItemClick(m_wkeWebView,r,Cast(LPARAM,pProc))
      Case "DRAGGABLEREGIONSCHANGED" ' 可拖动区域已更改
         r = @Miniblink_Event_DraggableRegionsChanged
         wkeOnDraggableRegionsChanged(m_wkeWebView,r,Cast(LPARAM,pProc))
      Case "LOADINGFINISH" ' 装载完成
         r = @Miniblink_Event_LoadingFinish
         wkeOnLoadingFinish(m_wkeWebView,r,Cast(LPARAM,pProc))
      Case "LOADURLFAIL" ' 加载其他
         r = @Miniblink_Event_LoadUrlFail
         wkeOnLoadUrlFail(m_wkeWebView,r,Cast(LPARAM,pProc))
      Case "OTHERLOAD" ' 
         r = @Miniblink_Event_OtherLoad
         wkeOnOtherLoad(m_wkeWebView,r,Cast(LPARAM,pProc))
      Case "PRINT" ' 
         r = @Miniblink_Event_Print
         wkeOnPrint(m_wkeWebView,r,Cast(LPARAM,pProc))
      Case "STARTDRAGGING" '开始拖动 
         r = @Miniblink_Event_StartDragging
         wkeOnStartDragging(m_wkeWebView,r,Cast(LPARAM,pProc))
   End Select 
   Function = r 
End Function

Sub Miniblink_Event_TitleChanged cdecl(wkev As Any Ptr, param As LPARAM, title As wkeString)
   Dim OnEvent As Sub(hWndForm As hWnd, hWndControl As hWnd, wkev As Any Ptr, title As WString)
   if param =0 or wkev =0 Then Return 
   OnEvent = Cast(Any Ptr, param)
   Dim hWndControl As hWnd = wkeGetHostHWND(wkev)
   Dim hWndForm As hWnd = GetParent(hWndControl) 
   Dim ww As WString Ptr = wkeGetStringW(title)
   OnEvent (hWndForm,hWndControl,wkev,*ww)
End Sub

Sub Miniblink_Event_URLChanged2 cdecl(wkev As Any Ptr, param As LPARAM, frameId As Integer, url_ As wkeString)
   Dim OnEvent As Sub(hWndForm As hWnd, hWndControl As hWnd,wkev As Any Ptr,url_ As WString,frameId As Integer)
   if param =0 or wkev =0 Then Return 
   OnEvent = Cast(Any Ptr, param)
   Dim hWndControl As hWnd = wkeGetHostHWND(wkev)
   Dim hWndForm As hWnd = GetParent(hWndControl) 
   Dim ww As WString Ptr = wkeGetStringW(url_)
   OnEvent(hWndForm,hWndControl,wkev,*ww ,frameId)   

End Sub

Sub Miniblink_Event_PaintUpdated cdecl(wkev As Any Ptr, param As LPARAM,nDC As HDC ,x As Integer,y As Integer ,cx As Integer,cy As Integer)
   Dim OnEvent As Sub(hWndForm As hWnd, hWndControl As hWnd,wkev As Any Ptr,nDC As HDC ,x As Integer,y As Integer ,cx As Integer,cy As Integer)
   if param =0 or wkev =0 Then Return 
   OnEvent = Cast(Any Ptr, param)
   Dim hWndControl As hWnd = wkeGetHostHWND(wkev)
   Dim hWndForm As hWnd = GetParent(hWndControl) 
   OnEvent(hWndForm,hWndControl,wkev,nDC,x,y,cx,cy)    
End Sub

Sub Miniblink_Event_PaintBitUpdated cdecl(wkev As Any Ptr, param As LPARAM, buffer As Any Ptr, r as wkeRect Ptr, w As Integer, h As Integer)
   Dim OnEvent As Sub(hWndForm As hWnd, hWndControl As hWnd,wkev As Any Ptr,buffer As Any Ptr,r as wkeRect,w As Integer,h As Integer)
   if param =0 or wkev =0 Then Return 
   OnEvent = Cast(Any Ptr, param)
   Dim hWndControl As hWnd = wkeGetHostHWND(wkev)
   Dim hWndForm As hWnd = GetParent(hWndControl) 
   OnEvent(hWndForm,hWndControl,wkev,buffer,*r,w,h)    

End Sub

Sub Miniblink_Event_PromptBox cdecl(wkev As Any Ptr, param As LPARAM,msg As wkeString, defaultResult As wkeString, result As wkeString)
   Dim OnEvent As Sub(hWndForm As hWnd, hWndControl As hWnd,wkev As Any Ptr,msg As WString,defaultResult As WString,result As WString)
   if param =0 or wkev =0 Then Return 
   OnEvent = Cast(Any Ptr, param)
   Dim hWndControl As hWnd = wkeGetHostHWND(wkev)
   Dim hWndForm As hWnd = GetParent(hWndControl) 
   Dim ww As WString Ptr = wkeGetStringW(msg)
   Dim tmsg As StringW = *ww 
   ww = wkeGetStringW(defaultResult)
   Dim tdefaultResult As StringW = *ww 
   ww = wkeGetStringW(result)
   Dim tresult As StringW = *ww 
   OnEvent(hWndForm,hWndControl,wkev,tmsg,tdefaultResult,tresult)  
End Sub
Sub Miniblink_Event_Navigation cdecl(wkev As Any Ptr, param As LPARAM,navigationType As Integer,url_ As wkeString)
   Dim OnEvent As Sub(hWndForm As hWnd, hWndControl As hWnd,wkev As Any Ptr,navigationType As Integer,url_ As WString)
   if param =0 or wkev =0 Then Return 
   OnEvent = Cast(Any Ptr, param)
   Dim hWndControl As hWnd = wkeGetHostHWND(wkev)
   Dim hWndForm As hWnd = GetParent(hWndControl) 
   Dim ww As WString Ptr = wkeGetStringW(url_)
   OnEvent(hWndForm,hWndControl,wkev,navigationType,*ww )  
End Sub

Function Miniblink_Event_CreateView cdecl(wkev As Any Ptr, param As LPARAM,navigationType As Integer,url_ As wkeString,windowFeatures as wkeWindowFeatures) As Any Ptr  
   Dim OnEvent As Function(hWndForm As hWnd, hWndControl As hWnd,wkev As Any Ptr,navigationType As Integer,url As WString,windowFeatures As wkeWindowFeatures)As Any Ptr
   if param =0 or wkev =0 Then Return 0
   OnEvent = Cast(Any Ptr, param)
   Dim hWndControl As hWnd = wkeGetHostHWND(wkev)
   Dim hWndForm As hWnd = GetParent(hWndControl) 
   Dim ww As WString Ptr = wkeGetStringW(url_)
   Function=OnEvent(hWndForm,hWndControl,wkev,navigationType,*ww,windowFeatures) 
End Function

Sub Miniblink_Event_DocumentReady cdecl(wkev As Any Ptr, param As LPARAM)
   Dim OnEvent As Sub(hWndForm As hWnd, hWndControl As hWnd,wkev As Any Ptr)
   if param =0 or wkev =0 Then Return 
   OnEvent = Cast(Any Ptr, param)
   Dim hWndControl As hWnd = wkeGetHostHWND(wkev)
   Dim hWndForm As hWnd = GetParent(hWndControl) 
   OnEvent(hWndForm,hWndControl,wkev)  
End Sub

Sub Miniblink_Event_DocumentReady2 cdecl(wkev As Any Ptr, param As LPARAM,frameId As Integer)
   Dim OnEvent As Sub(hWndForm As hWnd, hWndControl As hWnd,wkev As Any Ptr,frameId As Integer)
   if param =0 or wkev =0 Then Return 
   OnEvent = Cast(Any Ptr, param)
   Dim hWndControl As hWnd = wkeGetHostHWND(wkev)
   Dim hWndForm As hWnd = GetParent(hWndControl) 
   OnEvent(hWndForm,hWndControl,wkev,frameId)  
End Sub

Function Miniblink_Event_Download cdecl(wkev As Any Ptr, param As LPARAM, rul_ As ZString Ptr) As Long 
   Dim OnEvent As Function(hWndForm As hWnd, hWndControl As hWnd,wkev As Any Ptr,url_ As WString) As bool
   if param =0 or wkev =0 Then Return 0
   OnEvent = Cast(Any Ptr, param)
   Dim hWndControl As hWnd = wkeGetHostHWND(wkev)
   Dim hWndForm As hWnd = GetParent(hWndControl) 
   Dim tmsg As StringW=Utf8toStringW(*rul_) 
   Function=OnEvent(hWndForm,hWndControl,wkev,tmsg)    
End Function

Function Miniblink_Event_Download2 cdecl(wkev As Any Ptr, param As LPARAM,Length As size_t,url_ As ZString Ptr, mime As ZString Ptr,disposition As ZString Ptr ,job As wkeNetJob,wkeNetJobDataBind As Any Ptr) As Integer  
   Dim OnEvent As Function(hWndForm As hWnd, hWndControl As hWnd,wkev As Any Ptr,expectedContentLength As size_t,url As WString,mime As WString,disposition As WString,job As wkeNetJob,wkeNetJobDataBind As Any Ptr ) As bool
   if param =0 or wkev =0 Then Return 0
   OnEvent = Cast(Any Ptr, param)
   Dim hWndControl As hWnd = wkeGetHostHWND(wkev)
   Dim hWndForm As hWnd = GetParent(hWndControl) 
   Dim tmsg As StringW  =Utf8toStringW(*url_)
   Dim tmime As StringW=Utf8toStringW(*mime)
   Dim tdi As StringW =Utf8toStringW(*disposition)
   Function=OnEvent(hWndForm,hWndControl,wkev,Length,tmsg,tmime,tdi,job,wkeNetJobDataBind)    
End Function

Function Miniblink_Event_Response cdecl(wkev As Any Ptr, param As LPARAM,url_ As ZString Ptr ,job As wkeNetJob) As Long 
   Dim OnEvent As Function(hWndForm As hWnd, hWndControl As hWnd,wkev As Any Ptr,url_ As WString,job As wkeNetJob) As bool
   if param =0 or wkev =0 Then Return 0
   OnEvent = Cast(Any Ptr, param)
   Dim hWndControl As hWnd = wkeGetHostHWND(wkev)
   Dim hWndForm As hWnd = GetParent(hWndControl) 
   Dim tmsg As StringW  =Utf8toStringW(*url_ )
   Function=OnEvent(hWndForm,hWndControl,wkev,tmsg,job)  
End Function

Sub Miniblink_Event_Console cdecl(wkev As Any Ptr, param As LPARAM,level As Integer,message As wkeString,sourceName As wkeString,sourceLine As UInteger,stackTrace As wkeString)
   Dim OnEvent As Sub(hWndForm As hWnd, hWndControl As hWnd,wkev As Any Ptr,level As Integer,message As WString,sourceName As WString,sourceLine As UInteger,stackTrace As WString)
   if param =0 or wkev =0 Then Return 
   OnEvent = Cast(Any Ptr, param)
   Dim hWndControl As hWnd = wkeGetHostHWND(wkev)
   Dim hWndForm As hWnd = GetParent(hWndControl) 
   Dim ww As WString Ptr = wkeGetStringW(message)
   Dim tmessage As StringW = *ww    
   ww=wkeGetStringW(sourceName)
   Dim tsourceName As StringW = *ww    
   ww=wkeGetStringW(stackTrace)
   Dim tstackTrace As StringW = *ww    
   OnEvent(hWndForm,hWndControl,wkev,level,tmessage,tsourceName,sourceLine,tstackTrace)  
End Sub

Sub Miniblink_Event_LoadUrlEnd cdecl(wkev As Any Ptr, param As LPARAM,url_ As ZString Ptr,job As wkeNetJob,buf As Any Ptr,nlen As Integer)
   Dim OnEvent As Sub(hWndForm As hWnd, hWndControl As hWnd,wkev As Any Ptr,url_ As WString,job As wkeNetJob,buf As Any Ptr,nlen As Integer)
   if param =0 or wkev =0 Then Return 
   OnEvent = Cast(Any Ptr, param)
   Dim hWndControl As hWnd = wkeGetHostHWND(wkev)
   Dim hWndForm As hWnd = GetParent(hWndControl) 
   Dim tt As StringW  =Utf8toStringW(*url_) 
   OnEvent(hWndForm,hWndControl,wkev,tt,job,buf,nlen) 
End Sub

Sub Miniblink_Event_DidCreateScriptContext cdecl(wkev As Any Ptr, param As LPARAM,frameId As Integer,context As Any Ptr,extensionGroup As Integer,worldId As Integer)
   Dim OnEvent As Sub(hWndForm As hWnd, hWndControl As hWnd,wkev As Any Ptr,frameId As Integer,context As Any Ptr,extensionGroup As Integer,worldId As Integer)
   if param =0 or wkev =0 Then Return 
   OnEvent = Cast(Any Ptr, param)
   Dim hWndControl As hWnd = wkeGetHostHWND(wkev)
   Dim hWndForm As hWnd = GetParent(hWndControl) 
   OnEvent(hWndForm,hWndControl,wkev,frameId,context,extensionGroup,worldId) 
End Sub

Sub Miniblink_Event_WillReleaseScriptContext cdecl(wkev As Any Ptr, param As LPARAM,frameId As Integer,context As Any Ptr,worldId As Integer)
   Dim OnEvent As Sub(hWndForm As hWnd, hWndControl As hWnd,wkev As Any Ptr,frameId As Integer,context As Any Ptr,worldId As Integer)
   if param =0 or wkev =0 Then Return 
   OnEvent = Cast(Any Ptr, param)
   Dim hWndControl As hWnd = wkeGetHostHWND(wkev)
   Dim hWndForm As hWnd = GetParent(hWndControl) 
   OnEvent(hWndForm,hWndControl,wkev,frameId,context,worldId) 
End Sub

Sub Miniblink_Event_WillMediaLoad cdecl(wkev As Any Ptr, param As LPARAM,url_ As ZString Ptr,info As wkeMediaLoadInfo)
   Dim OnEvent As Sub(hWndForm As hWnd, hWndControl As hWnd,wkev As Any Ptr,url_ As WString,info As wkeMediaLoadInfo)
   if param =0 or wkev =0 Then Return 
   OnEvent = Cast(Any Ptr, param)
   Dim hWndControl As hWnd = wkeGetHostHWND(wkev)
   Dim hWndForm As hWnd = GetParent(hWndControl) 
   Dim tt As StringW  =Utf8toStringW(*url_)    
   OnEvent(hWndForm,hWndControl,wkev,tt,info) 
End Sub

Function Miniblink_Event_WindowClosing cdecl(wkev As Any Ptr, param As LPARAM) As bool 
   Dim OnEvent As Function(hWndForm As hWnd, hWndControl As hWnd,wkev As Any Ptr) As bool
   if param =0 or wkev =0 Then Return 0
   OnEvent = Cast(Any Ptr, param)
   Dim hWndControl As hWnd = wkeGetHostHWND(wkev)
   Dim hWndForm As hWnd = GetParent(hWndControl) 
   Function=OnEvent(hWndForm,hWndControl,wkev) 
End Function

Function Miniblink_Event_ContextMenuItemClick cdecl(wkev As Any Ptr, param As LPARAM,wkeOnContextMenuItemClickType As Integer ,wkeOnContextMenuItemClickStep As Integer ,frameId As Integer,info As Any Ptr) As bool 
   Dim OnEvent As Function(hWndForm As hWnd, hWndControl As hWnd,wkev As Any Ptr,wkeOnContextMenuItemClickType As Integer ,wkeOnContextMenuItemClickStep As Integer ,frameId As Integer,info As Any Ptr)As bool
   if param =0 or wkev =0 Then Return 0
   OnEvent = Cast(Any Ptr, param)
   Dim hWndControl As hWnd = wkeGetHostHWND(wkev)
   Dim hWndForm As hWnd = GetParent(hWndControl) 
   Function=OnEvent(hWndForm,hWndControl,wkev,wkeOnContextMenuItemClickType,wkeOnContextMenuItemClickStep,frameId,info) 
End Function

Sub Miniblink_Event_DraggableRegionsChanged cdecl(wkev As Any Ptr, param As LPARAM,rects as wkeDraggableRegion,rectCount As Integer)
   Dim OnEvent As Sub(hWndForm As hWnd, hWndControl As hWnd,wkev As Any Ptr,rects as wkeDraggableRegion,rectCount As Integer)
   if param =0 or wkev =0 Then Return 
   OnEvent = Cast(Any Ptr, param)
   Dim hWndControl As hWnd = wkeGetHostHWND(wkev)
   Dim hWndForm As hWnd = GetParent(hWndControl) 
   OnEvent(hWndForm,hWndControl,wkev,rects,rectCount) 
End Sub

Sub Miniblink_Event_LoadingFinish cdecl(wkev As Any Ptr, param As LPARAM,url_ As wkeString,result As Integer,failedReason As wkeString)
   Dim OnEvent As Sub(hWndForm As hWnd, hWndControl As hWnd,wkev As Any Ptr,url As WString,result As Integer ,failedReason As WString)
   if param =0 or wkev =0 Then Return 
   OnEvent = Cast(Any Ptr, param)
   Dim hWndControl As hWnd = wkeGetHostHWND(wkev)
   Dim hWndForm As hWnd = GetParent(hWndControl) 
   Dim ww As WString Ptr = wkeGetStringW(url_)
   Dim turl As StringW  =Utf8toStringW(*ww)       
   ww= wkeGetStringW(failedReason)
   Dim tfailedReason As StringW  =Utf8toStringW(*ww)
   OnEvent(hWndForm,hWndControl,wkev,turl,result,tfailedReason) 
End Sub

Sub Miniblink_Event_LoadUrlFail cdecl(wkev As Any Ptr, param As LPARAM,url_ As ZString Ptr,job As wkeNetJob)
   Dim OnEvent As Sub(hWndForm As hWnd, hWndControl As hWnd,wkev As Any Ptr,url As WString,job As wkeNetJob)
   if param =0 or wkev =0 Then Return 
   OnEvent = Cast(Any Ptr, param)
   Dim hWndControl As hWnd = wkeGetHostHWND(wkev)
   Dim hWndForm As hWnd = GetParent(hWndControl) 
   Dim tmsg As StringW  =Utf8toStringW(*url_) 
   OnEvent(hWndForm,hWndControl,wkev,tmsg,job)  
End Sub

Sub Miniblink_Event_OtherLoad cdecl(wkev As Any Ptr, param As LPARAM,wkeOtherLoadType As Integer ,info As wkeTempCallbackInfo)
   Dim OnEvent As Sub(hWndForm As hWnd, hWndControl As hWnd,wkev As Any Ptr,wkeOtherLoadType As Integer ,info As wkeTempCallbackInfo)
   if param =0 or wkev =0 Then Return 
   OnEvent = Cast(Any Ptr, param)
   Dim hWndControl As hWnd = wkeGetHostHWND(wkev)
   Dim hWndForm As hWnd = GetParent(hWndControl) 
   OnEvent(hWndForm,hWndControl,wkev,wkeOtherLoadType,info)  
End Sub

Sub Miniblink_Event_Print cdecl(wkev As Any Ptr, param As LPARAM,frameId As Integer,printParams As Any Ptr)
   Dim OnEvent As Sub(hWndForm As hWnd, hWndControl As hWnd,wkev As Any Ptr,frameId As Integer,printParams As Any Ptr)
   if param =0 or wkev =0 Then Return 
   OnEvent = Cast(Any Ptr, param)
   Dim hWndControl As hWnd = wkeGetHostHWND(wkev)
   Dim hWndForm As hWnd = GetParent(hWndControl) 
   OnEvent(hWndForm,hWndControl,wkev,frameId,printParams) 
End Sub

Sub Miniblink_Event_StartDragging cdecl(wkev As Any Ptr, param As LPARAM,frameId As Integer,webDragData As wkeWebDragData,mask As wkeWebDragOperationsMask,image As Any Ptr,dragImageOffset As wkePoint)
   Dim OnEvent As Sub(hWndForm As hWnd, hWndControl As hWnd,wkev As Any Ptr,frameId As Integer,webDragData As wkeWebDragData,mask As wkeWebDragOperationsMask,image As Any Ptr,dragImageOffset As wkePoint)
   if param =0 or wkev =0 Then Return 
   OnEvent = Cast(Any Ptr, param)
   Dim hWndControl As hWnd = wkeGetHostHWND(wkev)
   Dim hWndForm As hWnd = GetParent(hWndControl) 
   OnEvent(hWndForm,hWndControl,wkev,frameId,webDragData,mask,image,dragImageOffset) 
End Sub
Property Class_Miniblink.UserData(idx AS LONG) As Integer      '返回/设置用户数据，就是1个控件可以存放100个数值。
   If idx < 0 Or idx > 99 Then Return 0
   Dim fp As FormControlsPro_TYPE ptr = GetFP()
   If fp Then
      Return fp->UserData(idx)
   End If
   
End Property
Property Class_Miniblink.UserData(idx AS LONG, bValue As Integer)
   If idx < 0 Or idx > 99 Then Return
   Dim fp As FormControlsPro_TYPE ptr = GetFP()
   If fp Then
      fp->UserData(idx) = bValue
   End If
End Property
Function Class_Miniblink.GetContentWidth () As Integer '获取网页排版出来的宽度
   if m_wkeWebView Then
      Function =  wkeGetContentWidth(m_wkeWebView) 
   End if
End Function
Function Class_Miniblink.GetContentHeight() As Integer '获取网页排版出来的高度
   if m_wkeWebView Then
      Function =  wkeGetContentHeight(m_wkeWebView) 
   End if
End Function
Function Class_Miniblink.GetSource() As String '获取网页源码
   if m_wkeWebView Then
      Function =  *wkeGetSource(m_wkeWebView) 
   End if
End Function
Function Class_Miniblink.callJSFunc(funcName As WString ,p1 As WString = "", p2 As WString = "", p3 As WString = "", p4 As WString = "", p5 As WString = "", p6 As WString = "", p7 As WString = "", p8 As WString = "") As StringW
   if m_wkeWebView Then
      dim es As jsExecState = wkeGlobalExec(m_wkeWebView)
      Dim funcName_utf8 As String = wStrToUtf8(funcName)
      Dim f  As jsValue = jsGetGlobal(es ,funcName_utf8)
      dim v(5) As jsValue ,s As Long 
      if p1<>"" Then
         v(0) = jsStringW(es ,p1) :s +=1
         If p2<>"" Then
            v(1) = jsStringW(es ,p2) :s +=1
            If p3<>"" Then
               v(2) = jsStringW(es ,p3) :s +=1
               If p4<>"" Then
                  v(3) = jsStringW(es ,p4) :s +=1
                  If p5<>"" Then
                     v(4) = jsStringW(es ,p5) :s +=1
                     If p6<>"" Then
                        v(5) = jsStringW(es ,p6) :s +=1
                        If p7<>"" Then
                           v(6) = jsStringW(es ,p7) :s +=1
                           If p8<>"" Then
                              v(7) = jsStringW(es ,p8) :s +=1
                           End if
                        End if
                     End if
                  End if
               End if
            End if
         End if
      End if
      dim R  As jsValue = jsCallGlobal(es ,f ,@v(0) ,s)
      return *jsToStringW(es ,r)
   End if
End Function
Function Class_Miniblink.callJSFuncUtf(funcName As String ,p1_utf8 As String=Chr(0),p2 As String=Chr(0),p3 As String=Chr(0),p4 As String=Chr(0),p5 As String=Chr(0),p6 As String=Chr(0),p7 As String=Chr(0),p8 As String=Chr(0)) As String
   if m_wkeWebView Then
      dim es As jsExecState = wkeGlobalExec(m_wkeWebView)
      Dim f  As jsValue = jsGetGlobal(es ,funcName)
      dim v(5) As jsValue ,s As Long 
      if .Left(p1_utf8,1)<>Chr(0) Then
         v(0) = jsString(es ,p1_utf8) :s +=1
         if .Left(p2,1)<>Chr(0) Then
            v(1) = jsString(es ,p2) :s +=1
            if .Left(p3,1)<>Chr(0) Then
               v(2) = jsString(es ,p3) :s +=1
               if .Left(p4,1)<>Chr(0) Then
                  v(3) = jsString(es ,p4) :s +=1
                  if .Left(p5,1)<>Chr(0) Then
                     v(4) = jsString(es ,p5) :s +=1
                     if .Left(p6,1)<>Chr(0) Then
                        v(5) = jsString(es ,p6) :s +=1
                        if .Left(p7,1)<>Chr(0) Then
                           v(6) = jsString(es ,p7) :s +=1
                           if .Left(p8,1)<>Chr(0) Then
                              v(7) = jsString(es ,p8) :s +=1
                           End if
                        End if
                     End if
                  End if
               End if
            End if
         End if
      End if
      dim R  As jsValue = jsCallGlobal(es ,f ,@v(0) ,s)
      return *jsToString(es ,r)
   End if
End Function
