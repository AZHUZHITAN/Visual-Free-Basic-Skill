
'由 QQ：243303453 逝去的风 制作
'控件类
'注意： hWnd 成员存在 Class_Control 类里，因此使用 API的类型 hWnd 需要前面加个点 .hWnd
#INCLUDE Once "system\Afx\CAxHost/CWebCtx.inc"
#include Once "WebView\WebView.bi"

Type Class_WebView Extends Class_Control
   Private : '私有区

   
   Public : '公共区
   Declare Function hWebview_widget() As .hWnd     'webview主窗口句柄
   Declare Property Version()         As String    'webview版本号
   Declare Property WebViewPrt()      As webview_t '返回webview指针
   Declare Property URL()             As StringW   '返回/设置网址
   Declare Property URL(nUrl As Wstring)
   Declare Property URL_utf8() As String '返回/设置网址，utf8字符编码
   Declare Property URL_utf8(nUrl_utf8 As String)
   Declare Property Html() As StringW '返回/设置Html代码
   Declare Property Html(nHtml As Wstring)    
   Declare Property Html_utf8() As String '返回/设置Html代码，utf8字符编码
   Declare Property Html_utf8(nHtml_utf8 As String) 
   Declare Property Title() As StringW '返回/设置前页面标题
   Declare Property Title(text As Wstring) 
   Declare Property Title_utf8() As String '返回/设置前页面标题，utf8字符编码
   Declare Property Title_utf8(text_utf8 As String)  
   Declare Property CanGoBack()    As Long   '是否可以后退
   Declare Property CanGoForward() As Long   '是否可以前进
   Declare Property Zoom()         As Double '取当前缩放(1.0 = 100%)
   Declare Property Zoom(z As Double) '设置页面缩放，1.0 = 100%，2.0 = 200%
   Declare Property AutoFit(ByVal enable As Boolean) '子窗口模式下，WebView窗口随父窗口大小自适应调整(0=关闭，1=开启，默认开启){=.True.False}
   Declare Property ScriptDialogsEnabled(ByVal enabled As Boolean) '禁用(0)/启用(1)系统默认 alert/confirm/prompt 对话框,禁用后页面弹窗只触发 WV_EVT_SCRIPT_DIALOG_OPENING 事件而不弹系统框{=.True.False}
   Declare Sub ElementByIdSetValue(ID As Wstring,value As Wstring) '设置网页中ID属性的值 
   Declare Sub Init(js As Wstring)          '在初始化新页面时注入js代码
   Declare Sub Init_utf8(js_utf8 As String)          '在初始化新页面时注入js代码，utf8字符编码
   Declare Sub ExecuteScript(js As Wstring) '运行js代码
   Declare Sub ExecuteScript_utf8(js_utf8 As String) '运行js代码，utf8字符编码
   Declare Sub ExecuteScriptAsync(js_utf8 As String, ByVal cb As webview_exec_cb, ByVal arg As Any Ptr) '异步执行js代码并取结果
   Declare Sub ExecuteScriptAsync_utf8(js_utf8 As String, ByVal cb As webview_exec_cb, ByVal arg As Any Ptr) '异步执行js代码并取结果，utf8字符编码
   Declare Sub BindFun(FunName As String, fun As webview_bind_fn, arg As Any Ptr) '绑定一个FB函数，将函数名映射给js，js可直接调用。FunName=函数名（区分大小写，不能是中文) fun=FB写的函数指针 arg=自定义参数指针
   Declare Sub UnBind(FunName As String) '解除函数绑定
   Declare Sub Dispatch(Fun As webview_dispatch_fn, arg As Any Ptr) '发送一个在主线程上运行的函数
   Declare Sub ReturnJs(seq As Const ZString Ptr, Status As Long, result As Const ZString Ptr) '将结果返回给js的调用
   Declare Sub PostMessage(ByVal text As ZString Ptr) '向WebView页面发送文本消息的函数，以原文的形式，不做任何包装和转义
   Declare Sub GoBack()       '后退
   Declare Sub GoForward()    '前进
   Declare Sub Refresh()      '刷新
   Declare Sub Refresh2()     '强制刷新(相当于Ctrl+F5)
   Declare Sub Stop()         '停止加载当前页
   Declare Sub OpenDevTools() '打开开发者工具窗口(相当于 F12)
   Declare Sub AddResourceFilter(ByVal uri As String, ByVal CONTEXT As Long) '注册 WV_EVT_WEB_RESOURCE_REQUESTED 事件的过滤器(可多次调用注册多条)，context值：0全部 1文档 2样式表 3图片 4媒体 5字体 6脚本 7XHR 8Fetch
   Declare Sub MapVirtualHost(ByVal host As String, ByVal Folder As String) '把虚拟域名映射到本地目录：之后导航 https://<host>/... 即读取 folder 里的文件
   
   '{代码不提示}
   Declare Sub SetEventProc(EventId As Long, PROC As Any Ptr) '注册WebView事件函数指针(编译器生成调用，无需手写)
   Declare Function MsgProcedure(vhWnd As .hWnd, wMsg As UInteger, nwParam As wParam, nlParam As lParam) As LResult '消息处理（控件自用）
   Declare Constructor '创建时
   Declare Sub UnLoadControl() ' 当窗口被销毁时，最后需要清理的工作，由控件内部调用。
   Declare Function IsInstall() As Boolean '电脑是否安装webview运行时   
   '{代码可提示}
End Type
'fp->CtlData(0) 保存创建的WebView指针
'fp->CtlData(1) 保存事件表指针(WebView_EventProcs，16个事件的用户函数指针)
'fp->CtlData(2) 保存创建的IE指针(未检测到WebView运行时会生效)
'fp->CtlData(3) 保存创建的webview主窗口句柄

'16个事件的函数指针类型(与 Event.ini 各事件 Param 一一对应，签名不可乱改)
Type EVTNavigationStarting   As Sub(hWndForm As hWnd, hWndControl As hWnd, ByVal Url As ZString Ptr, ByVal IsUserInitiated As Long, ByRef Cancel As Long)
Type EVTNavigationCompleted  As Sub(hWndForm As hWnd, hWndControl As hWnd, ByVal Url As ZString Ptr, ByVal IsSuccess As Long, ByVal WebErrorStatus As Long)
Type EVTContentLoading       As Sub(hWndForm As hWnd, hWndControl As hWnd, ByVal Url As ZString Ptr, ByVal IsNewDocument As Long)
Type EVTSourceChanged        As Sub(hWndForm As hWnd, hWndControl As hWnd, ByVal Url As ZString Ptr, ByVal IsNewDocument As Long)
Type EVTTitleChanged         As Sub(hWndForm As hWnd, hWndControl As hWnd, ByVal Title As ZString Ptr)
Type EVTHistoryChanged       As Sub(hWndForm As hWnd, hWndControl As hWnd, ByVal CanGoBack As Long, ByVal CanGoForward As Long)
Type EVTNewWindowRequested   As Sub(hWndForm As hWnd, hWndControl As hWnd, ByVal Url As ZString Ptr, ByRef Cancel As Long)
Type EVTWebMessageReceived   As Sub(hWndForm As hWnd, hWndControl As hWnd, ByVal Message As ZString Ptr)
Type EVTWebviewReady         As Sub(hWndForm As hWnd, hWndControl As hWnd)
Type EVTWindowCloseRequested As Sub(hWndForm As hWnd, hWndControl As hWnd)
Type EVTDownloadStarting     As Sub(hWndForm As hWnd, hWndControl As hWnd, ByVal Url As ZString Ptr, ByRef Cancel As Long)
Type EVTProcessFailed        As Sub(hWndForm As hWnd, hWndControl As hWnd, ByVal ProcessFailedKind As Long)
Type EVTScriptDialogOpening  As Sub(hWndForm As hWnd, hWndControl As hWnd, ByVal DialogKind As Long, ByVal DialogMessage As ZString Ptr, ByRef Accept As Long)
Type EVTPermissionRequested  As Sub(hWndForm As hWnd, hWndControl As hWnd, ByVal PermissionKind As Long, ByVal Url As ZString Ptr, ByRef PermissionState As Long)
Type EVTContextMenuRequested As Sub(hWndForm As hWnd, hWndControl As hWnd, ByVal X As Long, ByVal Y As Long, ByRef Cancel As Long)
Type EVTWebResourceRequested As Sub(hWndForm As hWnd, hWndControl As hWnd, ByVal Url As ZString Ptr, ByVal ResourceContext As Long, ByRef Cancel As Long)

'每个控件实例一份的事件表(由 SetEventProc 建立，fp->CtlData(1) 指向)
Type WebView_EventProcs
   PROC(1 To 16) As Any Ptr '16个事件的用户函数指针，0=未注册
End Type

Dim Shared WebView_Ctl_NullStr As ZString * 1 '空字符串(库没给的字符字段用空串代替，防止用户取内容崩溃)

'WebView库事件总回调：在UI线程同步调用，按事件号查表后以专属签名直接调用用户事件过程(不发消息)。
'ByRef 参数(Cancel/Accept/PermissionState)直接写库的 event 结构，本过程返回后库立即生效。
Sub WebView_Ctl_EventThunk(ByVal w As webview_t, ByVal e As webview_event_t Ptr, ByVal arg As Any Ptr)
   If e = 0 Then Exit Sub
   Dim fp As FormControlsPro_TYPE Ptr = Cast(FormControlsPro_TYPE Ptr, arg)
   If fp = 0 Then Exit Sub
   Dim ev As WebView_EventProcs Ptr = Cast(Any Ptr, fp->CtlData(1))
   If ev = 0 Then Exit Sub
   Dim u           As ZString Ptr = @WebView_Ctl_NullStr '字符字段缺省时用空串
   Dim hWndForm    As .hwnd       = fp->hWndParent
   Dim hWndControl As .hwnd = GetParent(webview_get_window(w))
   Select Case e->Event
      Case WV_EVT_NAVIGATION_STARTING
         Dim p1 As EVTNavigationStarting = Cast(EVTNavigationStarting, ev->Proc(1))
         If e->url Then u = e->url
         If p1     Then p1(hWndForm, hWndControl, u, e->is_user_initiated, e->cancel)
      Case WV_EVT_NAVIGATION_COMPLETED
         Dim p2 As EVTNavigationCompleted = Cast(EVTNavigationCompleted, ev->Proc(2))
         If e->url Then u = e->url
         If p2     Then p2(hWndForm, hWndControl, u, e->is_success, e->web_error_status)
      Case WV_EVT_CONTENT_LOADING
         Dim p3 As EVTContentLoading = Cast(EVTContentLoading, ev->Proc(3))
         If e->url Then u = e->url
         If p3     Then p3(hWndForm, hWndControl, u, e->is_new_document)
      Case WV_EVT_SOURCE_CHANGED
         Dim p4 As EVTSourceChanged = Cast(EVTSourceChanged, ev->Proc(4))
         If e->url Then u = e->url
         If p4     Then p4(hWndForm, hWndControl, u, e->is_new_document)
      Case WV_EVT_TITLE_CHANGED
         Dim p5 As EVTTitleChanged = Cast(EVTTitleChanged, ev->Proc(5))
         If e->title Then u = e->title
         If p5       Then p5(hWndForm, hWndControl, u)
      Case WV_EVT_HISTORY_CHANGED
         Dim p6 As EVTHistoryChanged = Cast(EVTHistoryChanged, ev->Proc(6))
         If p6 Then p6(hWndForm, hWndControl, e->can_go_back, e->can_go_forward)
      Case WV_EVT_NEW_WINDOW_REQUESTED
         Dim p7 As EVTNewWindowRequested = Cast(EVTNewWindowRequested, ev->Proc(7))
         If e->url Then u = e->url
         If p7     Then p7(hWndForm, hWndControl, u, e->cancel)
      Case WV_EVT_WEB_MESSAGE_RECEIVED
         Dim p8 As EVTWebMessageReceived = Cast(EVTWebMessageReceived, ev->Proc(8))
         If e->message Then u = e->message
         If p8         Then p8(hWndForm, hWndControl, u)
      Case WV_EVT_WEBVIEW_READY
         Dim p9 As EVTWebviewReady = Cast(EVTWebviewReady, ev->Proc(9))
         If p9 Then p9(hWndForm, hWndControl)
      Case WV_EVT_WINDOW_CLOSE_REQUESTED
         Dim p10 As EVTWindowCloseRequested = Cast(EVTWindowCloseRequested, ev->Proc(10))
         If p10 Then p10(hWndForm, hWndControl)
      Case WV_EVT_DOWNLOAD_STARTING
         Dim p11 As EVTDownloadStarting = Cast(EVTDownloadStarting, ev->Proc(11))
         If e->url Then u = e->url
         If p11    Then p11(hWndForm, hWndControl, u, e->cancel)
      Case WV_EVT_PROCESS_FAILED
         Dim p12 As EVTProcessFailed = Cast(EVTProcessFailed, ev->Proc(12))
         If p12 Then p12(hWndForm, hWndControl, e->process_failed_kind)
      Case WV_EVT_SCRIPT_DIALOG_OPENING
         Dim p13 As EVTScriptDialogOpening = Cast(EVTScriptDialogOpening, ev->Proc(13))
         If e->dialog_message Then u = e->dialog_message
         If p13 Then p13(hWndForm, hWndControl, e->dialog_kind, u, e->accept)
      Case WV_EVT_PERMISSION_REQUESTED
         Dim p14 As EVTPermissionRequested = Cast(EVTPermissionRequested, ev->Proc(14))
         If e->url Then u = e->url
         If p14    Then p14(hWndForm, hWndControl, e->permission_kind, u, e->permission_state)
      Case WV_EVT_CONTEXT_MENU_REQUESTED
         Dim p15 As EVTContextMenuRequested = Cast(EVTContextMenuRequested, ev->Proc(15))
         If p15 Then p15(hWndForm, hWndControl, e->x, e->y, e->cancel)
      Case WV_EVT_WEB_RESOURCE_REQUESTED
         Dim p16 As EVTWebResourceRequested = Cast(EVTWebResourceRequested, ev->Proc(16))
         If e->url Then u = e->url
         If p16    Then p16(hWndForm, hWndControl, u, e->RESOURCE_CONTEXT, e->cancel)
   End Select
End Sub

Constructor Class_WebView '注意：由于窗口类是永久的，全局变量，因此这里从开软件到关软件只执行1次。
End Constructor

Function  Class_WebView.IsInstall() As Boolean '查找是否安装了webview运行时
   Dim As WString Ptr pVer
   If GetAvailableCoreWebView2BrowserVersionString(NULL, @pVer) = 0 AndAlso pVer <> NULL Then
      CoTaskMemFree(pVer)
      Return True
   End If
   Return False
End Function

Sub Class_WebView.UnLoadControl() ' 当窗口被销毁时，最后需要清理的工作，由控件内部调用。
   Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(hWndControl)
   If fp Then
      Dim evp As WebView_EventProcs Ptr = Cast(Any Ptr, fp->CtlData(1))
      fp->CtlData(1) = 0 '先断开事件表，销毁过程中库再回调直接忽略
      Dim wbt As webview_t = Cast(Any Ptr, fp->CtlData(0))
      If wbt Then
         webview_destroy(wbt)
         fp->CtlData(0) = 0
      End If
      Dim cwb As CWebCtx Ptr = Cast(Any Ptr, fp->CtlData(2)) '未检测到WebView运行时才会触发
      If cwb Then
         Delete cwb
         fp->CtlData(2) = 0
      End If
      If evp Then Delete evp '删除事件表
      '1，每次窗口销毁  就执行1次
   End If
End Sub

Sub Class_WebView.SetEventProc(EventId As Long, proc As Any Ptr) '注册WebView事件函数(编译器生成调用，无需手写)
   Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(hWndControl)
   If fp Then
      Dim ev As WebView_EventProcs Ptr = Cast(Any Ptr, fp->CtlData(1))
      If ev = 0 Then
         ev = New WebView_EventProcs
         fp->CtlData(1) = Cast(Integer, ev)
      End If
      If EventId >= 1 AndAlso EventId <= 16 Then ev->proc(EventId) = proc
   End If
End Sub

Function Class_WebView.MsgProcedure(vhWnd As .hWnd, wMsg As UInteger, nwParam As wParam, nlParam As lParam) As LResult
   Dim fp As FormControlsPro_TYPE Ptr
   Select Case wMsg
      'Case &H9901 '延迟创建创建webview 
      '   fp = vfb_Get_Control_Ptr(vhWnd)
      '   If fp = 0        Then Return 0
      '   If Not IsInstall Then '没安装运行时就弹出IE控件并引导用户下载运行时
      '      Dim cw As CWindow
      '      cw.hWindow = vhWnd
      '      Dim cwb As CWebCtx Ptr = New CWebCtx(@cw, 10086, 0, 0, cw.Width, cw.Height)
      '      cwb->WriteHtml("<!DOCTYPE html><html><head><meta charset='UTF-8'><meta http-equiv='X-UA-Compatible' content='IE=edge'></head>" _
      '         & "<body style='margin:0;padding:24px;font-family:Microsoft YaHei;background:#f5f7fa;color:#333;'>" _
      '         & "<h2 style='margin:0 0 10px;'>未检测到 WebView2 运行时组件</h2>" _
      '         & "<p style='margin:0 0 20px;color:#666;'>点击下方按钮下载安装包（约 2MB），双击运行并按提示完成安装，然后重启本软件。</p>" _
      '         & "<a href='https://go.microsoft.com/fwlink/p/?LinkId=2124703' style='display:inline-block;background:#0078d7;color:#fff;padding:10px 32px;font-size:15px;text-decoration:none;border-radius:4px;'>下载 WebView2 运行时</a>" _
      '         & "<p style='margin:16px 0 0;color:#666;font-size:12px;'>下载文件为 MicrosoftEdgeWebview2Setup.exe，自动匹配系统位数（x64 / x86），无需选择。</p>" _
      '         & "</body></html>")
      '      fp->CtlData(2) = Cast(Integer, cwb) '保存指针用于销毁
      '      Return 0
      '   End If
      '   Dim navigate As String Ptr = Cast(Any Ptr, nlParam)          'nlParam是上头 New String
      '   Dim wbt      As webview_t  = webview_create(nwParam, @vhWnd) '保存指针
      '   fp->CtlData(0) = Cast(Integer, wbt)
      '   If wbt Then
      '      webview_set_event_callback(wbt, @WebView_Ctl_EventThunk, fp) '挂事件总回调，按事件号分发到用户事件过程
      '      fp->CtlData(3) = Cast(Integer, webview_get_window(wbt))
      '      If navigate Then webview_navigate(wbt, *navigate)
      '   Else
      '      fp->CtlData(3) = 0
      '   End If
      '   If navigate Then Delete navigate
      Case WM_SIZE
         '为了工具提示时，鼠标指针挡住了提示文字，因此需要我们自己调整显示位置。
         fp = vfb_Get_Control_Ptr(vhWnd)
         If fp = 0 Then Return 0
         If nwParam = SIZE_MINIMIZED Then Return 0
         Dim As Long w = LoWord(nlParam), h = HiWord(nlParam)
         SetWindowPos(Cast(.hWnd, fp->CtlData(3)), 0, 0, 0, w, h, SWP_NOZORDER)
   End Select
   Function = 0
End Function

Property Class_WebView.Version() As String
   Dim ver As webview_version_info_t Ptr = webview_version()
   Return *ver->version_number
End Property

Property Class_WebView.WebViewPrt() As webview_t
   Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(hWndControl)
   If fp Then Return Cast(webview_t, fp->CtlData(0))
End Property

Property Class_WebView.URL_utf8() As String
   Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(hWndControl)
   If fp Then
      Dim wbt As webview_t = Cast(Any Ptr, fp->CtlData(0))
      If wbt Then
         Dim buf As ZString * 2048
         webview_get_url(wbt, @buf, 2048)
         Return buf
      End If
   End If
End Property

Property Class_WebView.URL_utf8(nUrl_utf8 As String)
   If Len(nUrl_utf8) Then
      Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(hWndControl)
      If fp Then
         Dim wbt As webview_t = Cast(Any Ptr, fp->CtlData(0))
         If wbt Then webview_navigate(wbt, nUrl_utf8)
      End If
   End If
End Property
Property Class_WebView.URL() As StringW
   Return Utf8toStringW(This.URL_utf8)
End Property

Property Class_WebView.URL(nUrl As WString)
   This.URL_utf8=wStrToUtf8(nUrl)
End Property
Sub Class_WebView_js_webview_gethtml(ByVal seq As ZString Ptr, ByVal req As ZString Ptr, ByVal arg As String Ptr) '获取网页，返回的内容是"[arg1, arg2]"，比如只有一个参数则是"[xxxxx]"
    *arg = *Cast(ZString Ptr, req) '这个就是js返回的html
End Sub
Property Class_WebView.Html_utf8() As String '返回属性
   Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(hWndControl)
   If fp Then
      Dim wbt As webview_t = Cast(webview_t, fp->CtlData(0))
      If wbt Then
         Dim ss As String
         webview_bind(wbt, "Class_WebView_js_webview_gethtml", Cast(webview_bind_fn, @Class_WebView_js_webview_gethtml), @ss)
         webview_eval(wbt, "function webview_gethtml(){window.Class_WebView_js_webview_gethtml(document.documentElement.outerHTML)};webview_gethtml();")
         Dim t0 As Double = Timer
         Do While Len(ss) = 0 '延迟等待一下，让回调能正常运行，最多1秒
            DoEventsEX 10
            If Timer - t0 >= 1.0 OrElse Timer < t0 Then Exit Do '第二条件防跨午夜回绕
         Loop
         webview_unbind(wbt, "Class_WebView_js_webview_gethtml")
         '返回的是JS转义字符，需要处理
         Dim i As Long, u As Long = Len(ss), ts As String, ti As Long
         If u > 2 Then
            ts = String(u, 0)
            For i = 2 To u -3 '前后有 ["  "] 包裹，去除掉   \
               If ss[i] = 92 Then
                  i += 1
                  Select Case ss[i]
                     Case 98 '\b  8
                        ts[ti] = 8 : ti += 1
                     Case 102 '\f  换页
                        ts[ti] = 12 : ti += 1
                     Case 110 '\n  回行
                        ts[ti] = 13 : ti += 1
                        ts[ti] = 10 : ti += 1
                     Case 114 '\r  回车，丢弃
                     Case 116 '\t  Tab
                        ts[ti] = 9 : ti += 1
                     Case 118 '\v  垂直制表符
                        ts[ti] = 11 : ti += 1
                     Case 34 '\"  "
                        ts[ti] = 34 : ti += 1
                     Case 39 '\'  '
                        ts[ti] = 39 : ti += 1
                     Case 92 '\\  \
                        ts[ti] = 92 : ti += 1
                     Case Else
                        '不知道是什么
                  End Select
               Else
                  ts[ti] = ss[i] : ti += 1
               End If
            Next
         End If
         Return RTrim(ts, Chr(0))
      End If
   End If
End Property

Property Class_WebView.Html_utf8(nHtml_utf8 As String) '给属性赋值
   Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(hWndControl)
   If fp Then
      Dim wbt As webview_t = Cast(Any Ptr, fp->CtlData(0))
      If wbt Then webview_set_html(wbt, nHtml_utf8)
   End If
End Property
Property Class_WebView.Html()As StringW '给属性赋值
   Return Utf8toStringW(This.Html_utf8)
End Property
Property Class_WebView.Html(nHtml As WString) '给属性赋值
   This.Html_utf8=wStrToUtf8(nHtml)
End Property

Property Class_WebView.Title_utf8() As String '返回前页面标题，utf8字符编码
   Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(hWndControl)
   If fp Then
      Dim wbt As webview_t = Cast(Any Ptr, fp->CtlData(0))
      If wbt Then
         Dim buf As ZString * 260
         webview_get_title(wbt, @buf, 260)
         Return buf
      End If
   End If
End Property

Property Class_WebView.Title_utf8(text_utf8 As String) '设置窗口标题，utf8字符编码
   Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(hWndControl)
   If fp Then
      Dim wbt As webview_t = Cast(Any Ptr, fp->CtlData(0))
      If wbt Then webview_set_title(wbt, text_utf8)
   End If
End Property
Property Class_WebView.Title() As StringW '返回前页面标题
   Return Utf8toStringW(This.Title_utf8)
End Property

Property Class_WebView.Title(text As WString) '设置窗口标题
   This.Title_utf8 = wStrToUtf8(text)
End Property
Property Class_WebView.CanGoBack() As Long '是否可以后退
   Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(hWndControl)
   If fp Then
      Dim wbt As webview_t = Cast(Any Ptr, fp->CtlData(0))
      If wbt Then Return webview_can_goback(wbt)
   End If
End Property

Property Class_WebView.CanGoForward() As Long '是否可以前进
   Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(hWndControl)
   If fp Then
      Dim wbt As webview_t = Cast(Any Ptr, fp->CtlData(0))
      If wbt Then Return webview_can_goforward(wbt)
   End If
End Property

Property Class_WebView.Zoom() As Double '取当前缩放(1.0 = 100%)
   Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(hWndControl)
   If fp Then
      Dim wbt As webview_t = Cast(Any Ptr, fp->CtlData(0))
      If wbt Then Return webview_get_zoom(wbt)
   End If
End Property

Property Class_WebView.Zoom(z As Double) '设置页面缩放，1.0 = 100%，2.0 = 200%
   Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(hWndControl)
   If fp Then
      Dim wbt As webview_t = Cast(Any Ptr, fp->CtlData(0))
      If wbt Then webview_set_zoom(wbt, z)
   End If
End Property

Property Class_WebView.AutoFit(ByVal enable As Boolean)
   Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(hWndControl)
   If fp Then
      Dim wbt As webview_t = Cast(Any Ptr, fp->CtlData(0))
      If wbt Then webview_set_auto_fit(wbt, enable)
   End If
End Property

Property Class_WebView.ScriptDialogsEnabled(ByVal enabled As Boolean)
   Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(hWndControl)
   If fp Then
      Dim wbt As webview_t = Cast(Any Ptr, fp->CtlData(0))
      If wbt Then webview_set_script_dialogs_enabled(wbt, enabled)
   End If
End Property

Sub Class_WebView.Init_utf8(js_utf8 As String)
   Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(hWndControl)
   If fp Then
      Dim wbt As webview_t = Cast(Any Ptr, fp->CtlData(0))
      If wbt Then webview_init(wbt, js_utf8)
   End If
End Sub
Sub Class_WebView.Init(js As WString)
   This.Init_utf8(wStrToUtf8(js))
End Sub
Sub Class_WebView.ExecuteScript_utf8(js_utf8 As String)
   Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(hWndControl)
   If fp Then
      Dim wbt As webview_t = Cast(Any Ptr, fp->CtlData(0))
      If wbt Then webview_eval(wbt, js_utf8)
   End If
End Sub
Sub Class_WebView.ExecuteScript(js As WString)
   This.ExecuteScript_utf8(wStrToUtf8(js))
End Sub
Sub Class_WebView.ExecuteScriptAsync_utf8 (js_utf8 As String, ByVal cb As webview_exec_cb, ByVal arg As Any Ptr)
   Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(hWndControl)
   If fp Then
      Dim wbt As webview_t = Cast(Any Ptr, fp->CtlData(0))
      If wbt Then webview_exec(wbt, js_utf8, cb, arg)
   End If
End Sub
Sub Class_WebView.ExecuteScriptAsync(js As String, ByVal cb As webview_exec_cb, ByVal arg As Any Ptr)
   This.ExecuteScriptAsync_utf8(wStrToUtf8(js), cb, arg)
End Sub
Sub Class_WebView.BindFun(FunName As String, fun As webview_bind_fn, arg As Any Ptr)
   Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(hWndControl)
   If fp Then
      Dim wbt As webview_t = Cast(Any Ptr, fp->CtlData(0))
      If wbt Then webview_bind(wbt, FunName, fun, arg)
   End If
End Sub

Sub Class_WebView.UnBind(FunName As String)
   Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(hWndControl)
   If fp Then
      Dim wbt As webview_t = Cast(Any Ptr, fp->CtlData(0))
      If wbt Then webview_unbind(wbt, FunName)
   End If
End Sub

Sub Class_WebView.Dispatch(Fun As webview_dispatch_fn, ByVal arg As Any Ptr)
   Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(hWndControl)
   If fp Then
      Dim wbt As webview_t = Cast(Any Ptr, fp->CtlData(0))
      If wbt Then webview_dispatch(wbt, Fun, arg)
   End If
End Sub

Sub Class_WebView.ReturnJs(seq As Const ZString Ptr, Status As Long, result As Const ZString Ptr)
   Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(hWndControl)
   If fp Then
      Dim wbt As webview_t = Cast(Any Ptr, fp->CtlData(0))
      If wbt Then webview_return(wbt, seq, Status, result)
   End If
End Sub

Sub Class_WebView.postMessage(ByVal text As ZString Ptr)
   Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(hWndControl)
   If fp Then
      Dim wbt As webview_t = Cast(Any Ptr, fp->CtlData(0))
      If wbt Then webview_post_message(wbt, text)
   End If
End Sub

Sub Class_WebView.GoBack() '后退
   Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(hWndControl)
   If fp Then
      Dim wbt As webview_t = Cast(Any Ptr, fp->CtlData(0))
      If wbt Then webview_goback(wbt)
   End If
End Sub

Sub Class_WebView.GoForward() '前进
   Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(hWndControl)
   If fp Then
      Dim wbt As webview_t = Cast(Any Ptr, fp->CtlData(0))
      If wbt Then webview_goforward(wbt)
   End If
End Sub

Sub Class_WebView.Refresh() '刷新
   Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(hWndControl)
   If fp Then
      Dim wbt As webview_t = Cast(Any Ptr, fp->CtlData(0))
      If wbt Then webview_reload(wbt)
   End If
End Sub

Sub Class_WebView.Refresh2() '强制刷新(相当于Ctrl+F5)
   Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(hWndControl)
   If fp Then
      Dim wbt As webview_t = Cast(Any Ptr, fp->CtlData(0))
      If wbt Then webview_reload_ignore_cache(wbt)
   End If
End Sub

Sub Class_WebView.Stop() '停止加载当前页
   Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(hWndControl)
   If fp Then
      Dim wbt As webview_t = Cast(Any Ptr, fp->CtlData(0))
      If wbt Then webview_stop(wbt)
   End If
End Sub

Sub Class_WebView.OpenDevTools() '打开开发者工具窗口(相当于 F12)
   Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(hWndControl)
   If fp Then
      Dim wbt As webview_t = Cast(Any Ptr, fp->CtlData(0))
      If wbt Then webview_open_devtools(wbt)
   End If
End Sub

Sub Class_WebView.AddResourceFilter(ByVal uri As String, ByVal CONTEXT As Long)
   Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(hWndControl)
   If fp Then
      Dim wbt As webview_t = Cast(Any Ptr, fp->CtlData(0))
      If wbt Then webview_add_resource_filter(wbt, uri, CONTEXT)
   End If
End Sub

Sub Class_WebView.MapVirtualHost(ByVal host As String, ByVal Folder As String)
   Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(hWndControl)
   If fp Then
      Dim wbt As webview_t = Cast(Any Ptr, fp->CtlData(0))
      If wbt Then webview_map_virtual_host(wbt, host, Folder)
   End If
End Sub
Function Class_WebView.hWebview_widget() As .hWnd 
   Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(hWndControl)
   If fp Then
      Function  = Cast(.hwnd, fp->CtlData(3))
   End If   
   
End Function
Sub  Class_WebView.ElementByIdSetValue(ID As WString, value As WString)
   Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(hWndControl)
   If fp Then
      Dim wbt As webview_t = Cast(Any Ptr, fp->CtlData(0))
      If wbt Then
         Dim jsCode As String
         Dim valStr As String
         
         ' 判断传入的值是不是数字或者布尔值，如果是，就不要加引号
         If LCase(value) = "true" Or LCase(value) = "false" Then
            valStr = LCase(value)
         ElseIf IsNumeric(value) Then
            valStr = value
         Else
            valStr = wStrToUtf8(value)
            valStr = YF_Replace(valStr, "\", "\\")
            valStr = YF_Replace(valStr, """", "\""")
            valStr = YF_Replace(valStr, vbCrLf, "\n")
            valStr = """" & valStr & """"
         End If
         ' ---- 通用赋值：按控件类型自动分派 ----
         jsCode = "var el=document.getElementById('" & ID & "');if(el){" & _
            "var v=" & valStr & ";" & _
            "var t=el.tagName.toLowerCase(),y=(el.type||'').toLowerCase();" & _
            "if(t==='select'&&el.multiple){" & _
            "var a=Array.isArray(v)?v:[v];"  & _
            "Array.prototype.forEach.call(el.options,function(o){o.selected=a.indexOf(o.value)>-1;});" & _
            "}else if(y==='checkbox'){" & _
            "el.checked=Array.isArray(v)?v.indexOf(el.value)>-1:!!v;" & _
            "}else if(y==='radio'){" & _
            "var g=document.getElementsByName(el.name);" & _
            "for(var i=0;i<g.length;i++)g[i].checked=(g[i].value===v);" & _
            "}else if(y==='file'){"           & _
            "if(v===''||v==null)el.value='';" & _
            "}else{el.value=v;}" & _
            "}"
         ' 执行 JS (无返回值)
         webview_eval(wbt, jsCode)
      End If
   End If
End Sub 


