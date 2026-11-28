' ============ 典型使用流程 ============
'
'   Dim As webview_t w = webview_create(0, NULL)   ' 1. 创建(独立窗口)
'   webview_set_title(w, "我的应用")               ' 2. 配置
'   webview_set_size(w, 1024, 768, 0)
'   webview_set_event_callback(w, @on_event, NULL) '   (可选)挂事件回调
'   webview_navigate(w, "https://www.baidu.com")   '   导航等会内部排队，就绪后自动执行
'   webview_run(w)                                 ' 3. 消息循环(阻塞到窗口关闭)
'   webview_destroy(w)                             ' 4. 销毁
'
' 要点：
'   - webview_create 返回时 WebView2 尚未就绪，navigate/init/bind/eval 会被排队，
'     就绪后自动应用；需要精确感知就绪时刻用 WV_EVT_WEBVIEW_READY 事件。
'   - 所有事件回调在 UI 线程触发，回调里可直接操作 UI，但别做耗时操作。
'   - FB 字符串/字面量可直接传 ZString Ptr 参数；反向取值用 *ptr。
'   - 编码：库入口(set_html/set_title/navigate/exec/bind...)和事件回调
'     (url/title/message)的字符串一律按 UTF-8 处理。若 .bas 源文件按
'     GBK 保存，中文传给库前要转 UTF-8，回调里打印要转回 GBK

#ifdef __FB_64BIT__
   #inclib "webview64"
#else
   #inclib "webview32"
#endif

Type webview_t           As Any Ptr ' WebView 实例句柄(不透明指针，由 webview_create 返回)
Type webview_dispatch_fn As Sub(ByVal w As webview_t, ByVal arg As Any Ptr) ' dispatch 回调：webview_dispatch 投递的函数，在 UI 线程执行

' bind 回调：页面 JS 调用绑定函数时触发
'   seq  - 本次调用序号，原样传给 webview_return 用于配对
'   req  - 参数，JSON 数组字符串，如页面调 add(1,2) 时收到 "[1,2]"
'   arg  - webview_bind 时传入的 arg 原样传回(回调里没有 w，靠它传入)
Type webview_bind_fn As Sub(ByVal seq As ZString Ptr, ByVal req As ZString Ptr, ByVal arg As Any Ptr)

' ---- 事件类型(webview_event_t.event 的取值)----
Enum
   WV_EVT_NAVIGATION_STARTING    = 1  ' 导航开始，可取消(置 e->cancel=1)
   WV_EVT_NAVIGATION_COMPLETED   = 2  ' 导航完成(成功或失败)
   WV_EVT_CONTENT_LOADING        = 3  ' 内容加载中
   WV_EVT_SOURCE_CHANGED         = 4  ' 地址变化
   WV_EVT_TITLE_CHANGED          = 5  ' 标题变化
   WV_EVT_HISTORY_CHANGED        = 6  ' 前进/后退状态变化
   WV_EVT_NEW_WINDOW_REQUESTED   = 7  ' 新窗口请求，可拦截(置 e->cancel=1)
   WV_EVT_WEB_MESSAGE_RECEIVED   = 8  ' 收到页面 postMessage
   WV_EVT_WEBVIEW_READY          = 9  ' WebView2 初始化完成，此后可安全调用交互 API
   WV_EVT_WINDOW_CLOSE_REQUESTED = 10 ' 页面请求 window.close()，宿主决定是否 webview_terminate
   WV_EVT_DOWNLOAD_STARTING      = 11 ' 下载开始，可取消(置 e->cancel=1)；需运行库支持 ICoreWebView2_4
   WV_EVT_PROCESS_FAILED         = 12 ' WebView2 进程失败(渲染进程崩溃等)，见 process_failed_kind
   WV_EVT_SCRIPT_DIALOG_OPENING  = 13 ' JS 弹窗 alert/confirm/prompt/beforeunload，置 e->accept=1 自动确认；需 webview_set_script_dialogs_enabled(w,0) 配合
   WV_EVT_PERMISSION_REQUESTED   = 14 ' 页面请求权限(定位/摄像头等)，置 e->permission_state 1=允许 2=拒绝
   WV_EVT_CONTEXT_MENU_REQUESTED = 15 ' 页面右键菜单弹出前，置 e->cancel=1 屏蔽默认菜单；需运行库支持 ICoreWebView2_11
   WV_EVT_WEB_RESOURCE_REQUESTED = 16 ' 资源请求(需先 webview_add_resource_filter 注册)，置 e->cancel=1 拦截
End Enum

' 事件结构体(回调参数，各字段仅在对应事件中有效)
Type webview_event_t
   Event  As Long ' 事件类型(WV_EVT_*)
   cancel As Long ' 入参0；回调中置1取消导航/拦截新窗口/取消下载
   is_user_initiated   As Long ' NAVIGATION_STARTING：是否用户点击触发
   is_success          As Long ' NAVIGATION_COMPLETED：是否成功
   web_error_status    As Long ' NAVIGATION_COMPLETED：0=成功，其余为 WEB_ERROR_STATUS 错误码
   is_new_document     As Long ' SOURCE_CHANGED：是否新文档
   can_go_back         As Long ' HISTORY_CHANGED：是否可后退
   can_go_forward      As Long ' HISTORY_CHANGED：是否可前进
   process_failed_kind As Long ' PROCESS_FAILED：0浏览器进程退出 1渲染进程退出 2渲染进程无响应 3框架渲染进程退出 4工具进程退出 5沙箱工具进程退出 6GPU进程退出 7帧工具进程退出 8实用程序进程退出
   dialog_kind         As Long ' SCRIPT_DIALOG_OPENING：0=alert 1=confirm 2=prompt 3=beforeunload
   accept              As Long ' SCRIPT_DIALOG_OPENING：入参0；回调中置1自动确认弹窗(Accept)
   permission_kind     As Long ' PERMISSION_REQUESTED：0未知 1麦克风 2摄像头 3定位 4通知 5其他传感器 6剪贴板读取 7多次自动下载 8文件读写 9自动播放 10本地字体
   permission_state    As Long ' PERMISSION_REQUESTED：入参0默认；回调中置1允许/2拒绝(不设则走运行库默认提示)
   RESOURCE_CONTEXT    As Long ' WEB_RESOURCE_REQUESTED：0全部 1文档 2样式表 3图片 4媒体 5字体 6脚本 7XHR 8Fetch ...
   x As Long ' CONTEXT_MENU_REQUESTED：菜单位置(视图区坐标)
   y As Long ' CONTEXT_MENU_REQUESTED：菜单位置(视图区坐标)
   navigation_id  As ULongInt    ' 导航 ID，STARTING 与 COMPLETED 配对用
   url            As ZString Ptr ' 仅回调期间有效，需保留请复制到自己的缓冲区
   title          As ZString Ptr ' 仅回调期间有效
   message        As ZString Ptr ' 仅回调期间有效(WEB_MESSAGE_RECEIVED 的原文)
   dialog_message As ZString Ptr ' SCRIPT_DIALOG_OPENING：弹窗文本，仅回调期间有效
End Type

Type webview_event_fn As Sub(ByVal w As webview_t, ByVal e As webview_event_t Ptr, ByVal arg As Any Ptr) ' 事件回调：所有事件走这一个函数，按 e->event 分发
Type webview_exec_cb  As Sub(ByVal result_json As ZString Ptr, ByVal arg As Any Ptr) ' exec 回调：webview_exec 的 JS 执行结果，result_json 为 JSON 字符串

' 版本信息(webview_version 返回，注意是本库自身版本，非运行库版本)
Type webview_version_info_t
   major          As ULong
   minor          As ULong
   patch          As ULong
   prerelease     As ULong
   build          As ULong
   version_number As ZString Ptr ' 如 "0.1.0-webviewex"
End Type

Declare Function webview_version stdcall Alias "webview_version"() As webview_version_info_t Ptr ' 取本库自身版本("0.1.0-webviewex")。不是 WebView2 运行库版本

' 创建 WebView 实例。
'   debug_ - 0=正式版；1=允许调试(开启 devtools 相关能力)
'   wnd   - NULL=新建独立窗口；传父窗口 HWND 的地址(@hwnd)则嵌入为子控件填满客户区
' 返回实例句柄；失败返回 NULL。未装 WebView2 运行库时仍返回句柄但显示空白窗口(不崩溃)，
' 可先用 GetAvailableCoreWebView2BrowserVersionString 检测(见文件末尾)。
' 注意：返回时 WebView2 尚未就绪，后续 navigate/init/bind/eval 会被内部排队，就绪后自动应用。
Declare Function webview_create stdcall Alias "webview_create"(ByVal debug_ As Long, ByVal wnd As Any Ptr) As webview_t
Declare Sub webview_destroy StdCall Alias "webview_destroy"(ByVal w As webview_t) ' 销毁实例、释放资源。webview_run 返回后调用；就绪前销毁也安全(内部引用计数保证)。
Declare Sub webview_run stdcall Alias "webview_run"(ByVal w As webview_t)         ' 进入消息循环(阻塞)，窗口关闭后才返回。通常整个程序只调一次，一般是独立窗口并希望它在其它窗口关闭后还能保持时调用。
Declare Sub webview_terminate stdcall Alias "webview_terminate"(ByVal w As webview_t) ' 请求退出消息循环(webview_run 随后返回)。可在事件回调或其他线程调用。
Declare Sub webview_dispatch stdcall Alias "webview_dispatch"(ByVal w As webview_t, ByVal fn As webview_dispatch_fn, ByVal arg As Any Ptr) ' 把函数投递到 UI 线程执行(线程安全)，工作线程想更新界面时用。fn/arg - 到 UI 线程后以 fn(w, arg) 调用
Declare Function webview_get_window StdCall Alias "webview_get_window"(ByVal w As webview_t) As Any Ptr ' 取窗口句柄 HWND(As Any Ptr)，可用 Win32 API 进一步操作窗口。
Declare Sub webview_get_title stdcall Alias "webview_get_title"(ByVal w As webview_t, ByVal buf As ZString Ptr, ByVal buflen As Long) ' 取当前页面标题(UTF-8)，用法同 webview_get_url。
Declare Sub webview_set_title stdcall Alias "webview_set_title"(ByVal w As webview_t, ByVal title_ As ZString Ptr) ' 设置窗口标题(UTF-8)。
Declare Sub webview_set_size stdcall Alias "webview_set_size"(ByVal w As webview_t, ByVal width_ As Long, ByVal height_ As Long, ByVal hints As Long) ' 设置窗口尺寸(像素)。hints 当前未用，传 0。
Declare Sub webview_get_url stdcall Alias "webview_get_url"(ByVal w As webview_t, ByVal buf As ZString Ptr, ByVal buflen As Long) ' 取当前实际 URL(UTF-8)，拷贝到调用方缓冲区 buf(最多 buflen-1 字符，保证 NUL 结尾)。
Declare Sub webview_navigate stdcall Alias "webview_navigate"(ByVal w As webview_t, ByVal url As ZString Ptr)  ' 导航到 URL。支持 http/https/file/data: 协议。
Declare Sub webview_set_html stdcall Alias "webview_set_html"(ByVal w As webview_t, ByVal html As ZString Ptr) ' 直接设置 HTML 内容(不经过网络，相当于显示本地字符串)。
Declare Sub webview_init stdcall Alias "webview_init"(ByVal w As webview_t, ByVal js As ZString Ptr)           ' 页面加载前注入 JS，每次导航都会先于页面脚本执行(适合注入全局垫片)。
Declare Sub webview_eval stdcall Alias "webview_eval"(ByVal w As webview_t, ByVal js As ZString Ptr)           ' 立即执行 JS，无返回值(要拿结果用 webview_exec)。

' 异步执行 JS 并取结果(比 eval 强在能拿返回值)。
'   cb - 结果回调，result_json 为 JSON 字符串：执行 1+1 收到 "2"，
'        执行 document.title 收到带双引号转义的 "\"标题\""；传 NULL 等同 eval
' 注意：必须在 WV_EVT_WEBVIEW_READY 事件之后调用(未就绪时静默丢弃)。
' 示例：webview_exec(w, "document.title", @on_result, NULL)
Declare Sub webview_exec StdCall Alias "webview_exec"(ByVal w As webview_t, ByVal js As ZString Ptr, ByVal cb As webview_exec_cb, ByVal arg As Any Ptr)

' 注册页面可调用的原生函数(RPC)。页面 JS 里直接 await name(...)，返回 Promise。
'   name_ - 函数名(页面侧调用名)
'   fn   - 回调，参数见 webview_bind_fn 类型说明；回调内用 webview_return 回传结果
'   arg  - 原样传给回调(回调里没有 w，通常把 w 传进去：webview_bind(w,"add",@cb,w))
Declare Sub webview_bind StdCall Alias "webview_bind"(ByVal w As webview_t, ByVal name_ As ZString Ptr, ByVal fn As webview_bind_fn, ByVal arg As Any Ptr)
Declare Sub webview_unbind StdCall Alias "webview_unbind"(ByVal w As webview_t, ByVal name_ As ZString Ptr) ' 注销绑定(页面再调用该名字会失败)。

' 在 bind 回调中调用，把结果回传给页面的 Promise。
'   seq    - bind 回调收到的 seq，原样传回
'   status - 0=成功(页面 Promise resolve)；非 0=失败(Promise reject)
'   result - 结果字符串(JSON 值，如数字 "42"、字符串 "\"hi\"")
Declare Sub webview_return StdCall Alias "webview_return"(ByVal w As webview_t, ByVal seq As Const ZString Ptr, ByVal Status As Long, ByVal result As Const ZString Ptr)

' 设置事件回调(所有 16 种事件走这一个回调，回调内按 e->event 分发)。
'   fn  - 回调过程(可不写约定，默认  与库一致)；arg 原样传回
' 示例：
'   Sub on_event  (ByVal w As webview_t, ByVal e As webview_event_t Ptr, ByVal arg As Any Ptr)
'       Select Case e->event
'       Case WV_EVT_NAVIGATION_STARTING : If Instr(*e->url, "baidu.com") Then e->cancel = 1
'       Case WV_EVT_TITLE_CHANGED       : webview_set_title(w, *e->title)
'       Case WV_EVT_NEW_WINDOW_REQUESTED: e->cancel = 1   ' 拦截所有弹窗
'       Case WV_EVT_WINDOW_CLOSE_REQUESTED: webview_terminate(w) ' 页面想关窗，宿主同意
'       Case WV_EVT_DOWNLOAD_STARTING   : e->cancel = 1   ' 拦截所有下载
'       End Select
'   End Sub
Declare Sub webview_set_event_callback stdcall Alias "webview_set_event_callback"(ByVal w As webview_t, ByVal fn As webview_event_fn, ByVal arg As Any Ptr)
Declare Sub webview_goback StdCall Alias "webview_goback"(ByVal w As webview_t)       ' 历史后退一页(无历史时无操作)。
Declare Sub webview_goforward StdCall Alias "webview_goforward"(ByVal w As webview_t) ' 历史前进一页。
Declare Sub webview_reload StdCall Alias "webview_reload"(ByVal w As webview_t)       ' 刷新当前页。
Declare Sub webview_reload_ignore_cache StdCall Alias "webview_reload_ignore_cache"(ByVal w As webview_t) '强制刷新当前页，相当于Ctrl+F5
Declare Sub webview_stop StdCall Alias "webview_stop"(ByVal w As webview_t) ' 停止加载当前页。
Declare Function webview_can_goback StdCall Alias "webview_can_goback"(ByVal w As webview_t)       As Long ' 是否可后退(非 0=可以)。配合 HISTORY_CHANGED 事件更新界面按钮状态。
Declare Function webview_can_goforward StdCall Alias "webview_can_goforward"(ByVal w As webview_t) As Long ' 是否可前进(非 0=可以)。

' 宿主 -> 页面发消息(text 原文送达)。
' 页面 JS 接收：window.chrome.webview.addEventListener("message", Function(e) ... End Function)
' 反向(页面 -> 宿主)用 window.chrome.webview.postMessage(...)，触发 WV_EVT_WEB_MESSAGE_RECEIVED。
Declare Sub webview_post_message stdcall Alias "webview_post_message"(ByVal w As webview_t, ByVal text As ZString Ptr)
Declare Sub webview_set_zoom StdCall Alias "webview_set_zoom"(ByVal w As webview_t, ByVal Zoom As Double) ' 设置页面缩放，1.0 = 100%，2.0 = 200%。
Declare Function webview_get_zoom StdCall Alias "webview_get_zoom"(ByVal w As webview_t) As Double ' 取当前缩放(1.0 = 100%)。
Declare Sub webview_open_devtools StdCall Alias "webview_open_devtools"(ByVal w As webview_t) ' 打开开发者工具窗口(相当于 F12)。

' 子窗口模式(webview_create 传父窗口)下，父窗口大小变化时 WebView 自动铺满客户区。
' 默认开启；传 0 关闭(改由宿主自行布局)，重新传 1 会立即同步一次当前尺寸。
Declare Sub webview_set_auto_fit StdCall Alias "webview_set_auto_fit"(ByVal w As webview_t, ByVal enable As Long)

' 自定义用户数据目录(存 Cookie/缓存等，UTF-8 路径)。
' 必须在 webview_create 之前调用(全局设置，只影响之后创建的实例)。
' 默认 %LOCALAPPDATA%\<exe基名>，不会在 exe 同目录产生缓存。
Declare Sub webview_set_user_data_folder stdcall Alias "webview_set_user_data_folder"(ByVal path As ZString Ptr)

' 禁用(0)/启用(1)系统默认 alert/confirm/prompt 对话框。
' 禁用后页面弹窗只触发 WV_EVT_SCRIPT_DIALOG_OPENING 事件而不弹系统框，
' 宿主可在事件回调里置 e->accept=1 自动确认(模拟用户点确定)。
' 必须在 WV_EVT_WEBVIEW_READY 事件之后调用(未就绪时静默忽略)。
Declare Sub webview_set_script_dialogs_enabled stdcall Alias "webview_set_script_dialogs_enabled"(ByVal w As webview_t, ByVal enabled As Long)

' 注册 WV_EVT_WEB_RESOURCE_REQUESTED 事件的过滤器(可多次调用注册多条)。
'   uri     - 匹配规则："https://a.com/x" 精确匹配；"https://a.com/*" 前缀通配
'   context - 资源类型(resource_context 取值)：0全部 1文档 2样式表 3图片 4媒体 5字体 6脚本 7XHR 8Fetch
' 过滤命中后触发事件，置 e->cancel=1 拦截(替换为 404 空响应)。
' 必须在 WV_EVT_WEBVIEW_READY 之后、触发请求的导航之前调用。
Declare Sub webview_add_resource_filter stdcall Alias "webview_add_resource_filter"(ByVal w As webview_t, ByVal uri As ZString Ptr, ByVal CONTEXT As Long)

' 把虚拟域名映射到本地目录：之后导航 https://<host>/... 即读取 folder 里的文件，
' 视为安全源(可触发定位等权限)。需运行库支持 ICoreWebView2_3(1.0.622+)。
' 必须在 WV_EVT_WEBVIEW_READY 之后、导航之前调用。
Declare Sub webview_map_virtual_host StdCall Alias "webview_map_virtual_host"(ByVal w As webview_t, ByVal host As ZString Ptr, ByVal Folder As ZString Ptr)

' ---- 运行库检测(官方 Loader 导出，已并入静态库。CoTaskMemFree 在 ole32) ----
' 检测 WebView2 运行库是否安装(注意参数是宽字符 WString)。
'   folder - 通常传 NULL(检测 Evergreen 公共运行库)
'   ver    - 返回版本字符串(WString)，用完必须 CoTaskMemFree 释放
' 返回 0 (S_OK) 且 *ver 非空 = 已安装；否则未安装。
' 示例：
'   Dim As WString Ptr vwp
'   If GetAvailableCoreWebView2BrowserVersionString(NULL, @vwp) = 0 AndAlso vwp <> NULL Then
'       Print "运行库版本: " & *vwp : CoTaskMemFree(vwp)
'   Else
'       Print "未安装 WebView2 运行库"
'   End If
Declare Function GetAvailableCoreWebView2BrowserVersionString stdcall Alias "GetAvailableCoreWebView2BrowserVersionString"(ByVal Folder As Wstring Ptr, ByVal ver As Wstring Ptr Ptr) As Long
