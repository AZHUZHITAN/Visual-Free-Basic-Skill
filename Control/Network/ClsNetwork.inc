
#if defined( __FB_WIN32__)
   #Include Once "win/winsock2.bi"
   #Include Once "win/winbase.bi"
   #Include Once "win/iphlpapi.bi"
#elseif defined( __FB_LINUX__)
   #Include Once "crt/netdb.bi"
   #Include Once "crt/sys/socket.bi"
   #Include Once "crt/netinet/in.bi"
   #Include Once "crt/arpa/inet.bi"
   #Include Once "crt/unistd.bi"
   #Include Once "crt/sys/select.bi"
#else
   #error Platform Not supported
#endif

Type Class_Network
   Private : 
   m_hWndForm                  As hWnd '控件句柄
   m_IDC                       As Long '控件IDC
   m_YF_Network_Event_Callback As Any Ptr
   
   Declare Function GetFP() As FormControlsPro_TYPE Ptr '返回控件保存数据的指针（一般是类自己用）
   Public : 
   '{代码不提示}
   m_Udp_Port            As UShort ' UDP的端口号
   m_Udp_SOCKET          As SOCKET ' UDP服务 SOCKET 句柄，可以用来判断是不是启动了UDP服务
   m_Tcp_Server_ThreadID As ULong  ' TCP服务端循环线程FB句柄
   m_Tcp_Server_Port     As UShort '  TCP服务端的端口号
   m_Tcp_Server_SOCKET   As SOCKET '  TCP服务端 SOCKET 句柄，可以用来判断是不是启动了TCP服务端
   m_Tcp_Server_Timer    As ULong  '  TCP服务端设置客户端连接超时的时间（秒），超过就断开和客户连接
   m_Tcp_Server_Max      As Long   '  TCP服务端设置同一个IP的客户端最大连接数
   m_Tcp_Server_MaxU     As Long   '  TCP服务端当前有多少个的客户端连接
   m_Tcp_Server_Upload   As Long   '  服务端向客户端发送数据时，每次最大发送多少字节，用此来控制上传速度。
   m_Tcp_Client_SOCKET As SOCKET '  TCP客户端 SOCKET 句柄，可以用来判断是不是启动了TCP客户端
   Declare Constructor
   '{代码可提示}
   
   Declare Property hWndForm() As .hWnd '返回/设置控件所在的窗口句柄，主要用于多开同一个窗口后，要使用控件前，必须先指定控件所在的窗口句柄，才能正常使用控件。
   Declare Property hWndForm(ByVal hWndParent As .hWnd) '获取控件所在的窗口句柄（父窗口）
   
   Declare Property UdpPort() As UShort '返回/设置UDP的端口号
   Declare Property UdpPort(NewPort As UShort)
   Declare Function UdpOpen()  As SOCKET '开启UDP服务器，成功返回 SOCKET 句柄，失败为0
   Declare Function UdpClose() As SOCKET '关闭UDP服务器，成功返回 SOCKET 句柄，失败为0
   Declare Function UdpIS()    As SOCKET '判断是否开启UDP服务器，没开启返回0，开启返回 SOCKET 句柄
   Declare Sub UdpPostData(Url As String ,Port As UShort ,nData As String) '发送消息到 UDP服务器，不管有没发送完成，将会立即返回。nData一次最大发送4096字节，超过后分段多次发送。
   Declare Function UdpSendData(Url As String ,Port As UShort ,nData As String) As BOOLEAN '发送消息到 UDP服务器，等待发送完成否才返回，网络慢时会卡界面。nData一次最大发送4096字节，超过后分段多次发送。成功返回非0 失败0{=.True.False}
   
   Declare Property TcpServerPort() As UShort '返回/设置TCP的端口号
   Declare Property TcpServerPort(NewPort As UShort)
   Declare Property TcpServerOverTime() As Long '返回/设置超时，当服务器和客户端连接后，超过多少时间客户端没发数据（服务端发客户端不算），服务器端就自动和客户端断开。（单位毫秒）
   Declare Property TcpServerOverTime(NewTime As Long)
   Declare Property TcpServerIPmaxNumber() As Long '返回/设置 客户端同一个IP的最大连接数，超过此数就拒绝连接，预防被攻击。
   Declare Property TcpServerIPmaxNumber(IPNumber As Long)
   Declare Property TcpServerUpload() As Long '返回/设置 服务端向客户端发送数据时，每次最大发送多少字节，用此来控制上传速度。
   Declare Property TcpServerUpload(mByte As Long)
   Declare Function TcpServerOpen()  As SOCKET                          '开启TCP服务器，成功返回 SOCKET 句柄，失败为0
   Declare Function TcpServerClose() As SOCKET                          '关闭TCP服务器，成功返回 SOCKET 句柄，失败为0
   Declare Function TcpServerIS()    As SOCKET                          '判断是否开启TCP服务器，没开启返回0，开启返回 SOCKET 句柄
   Declare Function TcpServerSend(s As SOCKET ,nData As String) As Long '非阻塞模式：发送数据给客户端，成功非0，失败为0
   Declare Function TcpServerCloseClient(s As SOCKET) As Long           '非阻塞模式：主动断开客户端，成功非0，失败为0 ，当还有数据没发送给客户端，就会等待发完后才被断开。
   Declare Function TcpServerClientConnect()          As Long           '获取当前TCP服务端和多少个客户端连接
   Declare Function TcpServerClientIS(s As SOCKET)    As Long           '判断 s 客户端是否还处于连接中，连接中返回非0，没连接为0
   
   Declare Function TcpClientOpen(Url As String ,Port As UShort) As SOCKET                     '创建TCP客户端，和服务端连接，成功返回 SOCKET 句柄，失败为0，建议用多线程，不然网络不稳定会卡界面。
   Declare Function TcpClientSend(nData As String)               As Long                       '同步：发送数据给服务器，成功返回已经发送多少字节，-1 表示失败
   Declare Function TcpClientClose()                             As SOCKET                     '同步：关闭和服务端连接，返回0 表示失败
   Declare Function TcpClientIS()                                As SOCKET                     '判断是否开启TCP服务器，没开启返回0，开启返回 SOCKET 句柄
   Declare Function TcpClientSendGet(Url As String ,Port As UShort ,nData As String) As String '同步：发送数据后等待返回数据，然后断开连接。注意网络返回延迟，卡界面。'Url=网,IP(不需要http) Port=端口 nData=发送数据
   
   Declare Function LocalIP()                                    As String '获取当前联网的网卡的本机IP，返回空表示没有联网。
   Declare Function LocalHostName()                              As String '返回本地计算机名称
   Declare Function UrltoIPnumeric(Url As String)                As ULong  '将网址或IP字符，解析为数字IP值(解析需要联网且需网络反应，可能会卡顿)，失败返回 0（就是IP无效或网址无效）
   Declare Function IPtoIPnumeric(IP As String ,php As Long = 0) As ULong  '将文本的IP字符转为IP数字(PHP模式，PHP代码使用 ip2long 和 WIN系统的 API 里是相反的)
   Declare Function ResolveUrl(Url As String)                    As String '解析Url网址，返回IP地址，(解析需要联网且需网络反应，可能会卡顿)假如电脑没联网或网址不存在或无效的，返回空
   Declare Property IDC()                                        As Long   '返回/设置控件IDC，控件标识符，1个窗口里每个控件IDC都是唯一的，包括控件数组。（不可随意修改，系统自动处理）
   Declare Property IDC(NewIDC As Long)
   
   Declare Property EventCallback() As Any Ptr '返回/设置 事件回调，不用经过操作系统处理，直接用回调来高速响应事件。设置0是不使用。回调函数定义： Sub Network事件函数(code As Long ,LastError As Long ,nd As Network_Data)
   Declare Property EventCallback(ec As Any Ptr)
   
   Declare Property Tag() As StringW '存储程序所需的附加数据。
   Declare Property Tag(sText As Wstring)
   Declare Property UserData(idx As Long) As Integer '返回/设置用户数据，idx索引号，范围为0至99。就是1个控件可以存放100个数值。
   Declare Property UserData(idx As Long ,bValue As Integer)
   
   
End Type
Declare Sub YF_Network_UDP_do_Server(nt As Class_Network Ptr) ' UDP 消息循环
Declare Sub YF_Network_UDP_do_DataP(n As Any Ptr Ptr)         ' UDP 发送消息
Declare Function YF_Network_UDP_do_Data(nt As Class_Network Ptr ,Url As String ,Port As UShort ,nData As String) As Long ' UDP 发送消息

Declare Sub YF_Network_TCP_do_Server(nt As Class_Network Ptr) ' TCP 消息循环
Declare Sub YF_Network_TCP_do_Client(nt As Class_Network Ptr) ' TCP 消息循环

Type Network_Data Extends NMHDR
   SOCKET    As SOCKET '连接的 SOCKET号
   tStamp    As ULong  '时间戳，创建连接时的时间和最后接收消息时间 GetTickCount()
   SendTime  As ULong  '上次发送消息时间，主要用在TCP发送，不可连续发送，需要间隔
   ip        As String '对方的IP地址
   Port      As UShort '用于UDP对方的端口
   LastError As Long   '当发生错误时，这是个错误代码。0=无错误
   Dat       As String '收到的数据（是数据不一定是文本）
   nLen      As ULong  '用于TCP服务端接收客户端数据的总长度。TCP是流数据，需要自己搞个协议确定长度，然后收到数据后给这个赋值长度，.Dat 就累计数据，直到全部数据。
End Type
Declare Sub YF_Network_Event_Send(Event_Callback As Any Ptr ,code As Long ,LastError As Long ,nd As Network_Data) ' 发送事件


'----------------------------------------------------------------------------------------------------------------------------------------------------------------
Constructor Class_Network
   '注意：由于窗口类是永久的，全局变量，因此这里从开软件到关软件只执行1次。
   #ifdef __FB_WIN32__ 'WIn系统才需要,其它系统就自己有了。
      Dim wd As WSADATA
      WSAStartup(WINSOCK_VERSION ,@wd)
   #else
      Return 0
   #endif
End Constructor

Function Class_Network.GetFP() As FormControlsPro_TYPE Ptr '返回自己控件的指针
   Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(m_hWndForm)
   While fp
      If fp->IDC = m_IDC Then Return fp
      fp = fp->VrControls
   Wend
   
End Function
Property Class_Network.hWndForm() As .hWnd         '返回/设置控件所在的窗口句柄
      Return m_hWndForm
End Property
Property Class_Network.hWndForm(ByVal hWndParent As .hWnd)
   m_hWndForm = hWndParent
End Property

Property Class_Network.IDC() As Long                  '返回/设置两次调用 Timer 控件的 Timer 事件间隔的毫秒数。
   Return m_IDC
End Property
Property Class_Network.IDC(ByVal NewIDC As Long)
   m_IDC  =NewIDC
End Property
Property Class_Network.EventCallback() As Any Ptr
   Return m_YF_Network_Event_Callback
End Property
Property Class_Network.EventCallback(ec As Any Ptr)
   m_YF_Network_Event_Callback  =ec
End Property

Property Class_Network.Tag() As StringW 
   Dim fp As FormControlsPro_TYPE ptr = GetFP()
   if fp then
      Return fp->Tag
   End If
End Property
Property Class_Network.Tag(sText As WString)
   Dim fp As FormControlsPro_TYPE ptr = GetFP()
   if fp then
      fp->Tag = sText
   End If
End Property
Property Class_Network.UserData(idx As Long) As Integer      '返回/设置用户数据，就是1个控件可以存放100个数值。
   If idx < 0 Or idx > 99 Then Return 0
   Dim fp As FormControlsPro_TYPE ptr = GetFP()
   If fp  Then
      Return fp->UserData(idx)
   End If   

End Property
Property Class_Network.UserData(idx As Long, bValue As Integer)
   If idx < 0 Or idx > 99 Then Return 
   Dim fp As FormControlsPro_TYPE Ptr = GetFP()
   If fp  Then
      fp->UserData(idx) = bValue
   End If    
End Property
Function Class_Network.UrltoIPnumeric(Url As String) As ULong '将网址或IP字符，转为 数字IP值，失败返回 0（就是IP无效或网址无效）
   Dim p        As Integer = InStr(Url ,"://")
   Dim hostname As String  = IIf(p = 0 ,Trim(Url) ,Trim(Mid(Url ,p + 3)))
   p = InStr(hostname ,Any "/\:")
   If p Then hostname = Left(hostname ,p -1)
   Dim ia        As IN_ADDR
   Dim hostentry As hostent Ptr
   Dim ip        As Integer
   '' 检查它是否是一个IP地址
   ia.s_addr = inet_addr(hostname)
   If (ia.s_addr = INADDR_NONE) Then
      '' 如果没有，假设它是一个名字，解决它
      hostentry = gethostbyname(hostname)
      If (hostentry = 0) Then  Return 0
      Function = *Cast(Integer Ptr , *hostentry->h_addr_list)
   Else
      '' 只是返回地址
      Function = ia.s_addr
   End If
End Function
Function Class_Network.ResolveUrl(Url As String) As String '解析Url网址，返回IP地址，假如电脑没联网或网址不存在或无效的，返回空
   Dim p As ULong = This.UrltoIPnumeric(Url)
   If p = 0 Then Return ""
   Dim b As UByte Ptr = Cast(Any Ptr ,@p)
   Function = b[0] & "." & b[1] & "." & b[2] & "." & b[3]
   
End Function
Function Class_Network.IPtoIPnumeric(IP As String ,php As Long = 0) As ULong '将文本的IP字符转为IP数字
   Dim cc(3) As String ,i As Long ,ff As Long
   ff = InStr(IP ,".")
   If ff Then
      cc(0) = Left(IP ,ff -1)
      cc(1) = Mid(IP ,ff + 1)
      ff    = InStr(cc(1) ,".")
      If ff Then
         cc(2) = Mid(cc(1) ,ff + 1)
         cc(1) = Left(cc(1) ,ff -1)
         ff    = InStr(cc(2) ,".")
         If ff Then
            cc(3) = Mid(cc(2) ,ff + 1)
            cc(2) = Left(cc(2) ,ff -1)
         End If
      End If
   Else
      cc(0) = IP
   End If
   Dim p As ULong
   Dim b As UByte Ptr = Cast(Any Ptr ,@p)
   If php Then 'php 代码使用 ip2long 和 WIN系统的 API 里是相反的。
       For i = 0 To 3
         b[3-i] = ValInt(cc(i))
      Next     
   Else
      For i = 0 To 3
         b[i] = ValInt(cc(i))
      Next
   End If
   Function = p
End Function


Function Class_Network.LocalIP() As String
   Dim bufferLength As ULong
   Dim pAdapterInfo As IP_ADAPTER_INFO Ptr
   Dim pAdapter     As PIP_ADAPTER_INFO
   '根据该函数先故意失败获取,得到链表真正大小
   GetAdaptersInfo(NULL ,@bufferLength)
   pAdapterInfo = Allocate(bufferLength)
   '//获取网卡信息结构体第一个节点.
   If GetAdaptersInfo(pAdapterInfo ,@bufferLength) Then
      Function ="" ' "error IN GetAdaptersInfo"
   Else
      '//因为网卡之间链接成一个单链表,通过一个指针遍历该链表
      pAdapter = pAdapterInfo '->PIP_ADDR_STRING.Next
      While (pAdapter)
         If Len(pAdapter->GatewayList.IpAddress.String) Then
            If pAdapter->GatewayList.IpAddress.String <> "0.0.0.0" Then
               Function = pAdapter->IpAddressList.IpAddress.String
               Exit While
            End If
         End If
         pAdapter = pAdapter->Next
      Wend
   End if
   Deallocate pAdapterInfo   
   
End Function
Function Class_Network.LocalHostName() As String '返回本地计算机名称
   Dim hostname As ZString * 256
   If gethostname(@hostname ,SizeOf(hostname)) = SOCKET_ERROR Then Return "" '"失败！！"
   Function = hostname
End Function



Property Class_Network.UdpPort() As UShort  '返回/设置UDP的端口号 
    Return m_UDP_Port
End Property
Property Class_Network.UdpPort(NewPort As UShort)
   m_UDP_Port = NewPort
End Property
Function Class_Network.UdpIS() As SOCKET
   Return m_Udp_SOCKET
End Function
Function Class_Network.UdpOpen() As SOCKET
   If m_Udp_SOCKET <> 0 Then Return m_Udp_SOCKET
   Dim vv As Network_Data
   vv.hwndFrom = m_hWndForm
   vv.idFrom   = m_IDC
   vv.tStamp   = GetTickCount()
   '建立监听socket
   Dim socketId As SOCKET = socket_(AF_INET, SOCK_DGRAM, IPPROTO_UDP)
   If socketId = Cast(SOCKET, SOCKET_ERROR) Then
      YF_Network_Event_Send(m_YF_Network_Event_Callback, 12, WSAGetLastError(), vv) '发生事件
      Return 0
   End If
   'Dim sendBuf As Long = 1024 * 1024
   'setsockopt(socketId, SOL_SOCKET, SO_SNDBUF, Cast(ZString Ptr, @sendBuf), SizeOf(sendBuf)) ' 设置UDP发送缓冲区
   'Dim recvBuf As Long = 1024 * 1024 * 2 'UDP 必设 2 倍接收缓存
   'setsockopt(socketId, SOL_SOCKET, SO_RCVBUF, Cast(ZString Ptr, @recvBuf), SizeOf(recvBuf)) ' 设置UDP接收缓冲区 (重中之重！防丢包核心，优先级最高)
   
   Dim serverAddr As SOCKADDR_IN
   serverAddr.sin_family      = AF_INET
   serverAddr.sin_port        = htons(This.UdpPort)
   serverAddr.sin_addr.s_addr = htonl(INADDR_ANY)
   '绑定本机进行监听
   Dim iResult As Integer = bind(socketId, CPtr(SOCKADDR Ptr, @serverAddr), SizeOf(serverAddr))
   If (iResult < 0) Then
      YF_Network_Event_Send(m_YF_Network_Event_Callback, 12, WSAGetLastError(), vv) '发生事件
      closesocket(socketId)
      Return 0
   End If
   m_Udp_SOCKET = socketId
   '监听线程
   Threaddetach ThreadCreate(Cast(Any Ptr, @YF_Network_UDP_do_Server), @This)
   Function = socketId
End Function
Function Class_Network.UdpClose() As SOCKET
   Function     = m_Udp_SOCKET
   m_Udp_SOCKET = 0
End Function

Sub Class_Network.UdpPostData(Url As String ,Port As UShort ,nData As String)  '发送消息到 UDP服务器，不管有没发送完成，将会立即返回。发送成功否见事件，这里永远返回 True {=.True.False}
   Dim n As Any Ptr Ptr = CAllocate(4 ,8)  '创建内存传给多线程，这样就避免搞个类来传递了。
   n[0] =@This
   n[1] = New String 
   *CPtr(String Ptr ,n[1]) = Url
   n[2] = New UShort 
   *CPtr(UShort Ptr ,n[2]) = Port
   n[3] = New String 
   *CPtr(String Ptr ,n[3]) = nData
   Threaddetach ThreadCreate(Cast(Any Ptr,@YF_Network_UDP_do_DataP),n) '经典调用方法

End Sub 
Function Class_Network.UdpSendData(Url As String ,Port As UShort ,nData As String) As Boolean '发送消息到 UDP服务器，等待发送完成否才返回。成功返回非0 失败0{=.True.False}
   Function = YF_Network_UDP_do_Data(@This,Url ,Port ,nData )
End Function

Sub YF_Network_UDP_do_Server(nt As Class_Network Ptr) ' UDP 消息循环
   Dim hWndForm                  As hWnd    = nt->hWndForm
   Dim IDC                       As Long    = nt->IDC
   Dim socketId                  As SOCKET  = nt->m_Udp_SOCKET
   Dim YF_Network_Event_Callback As Any Ptr = nt->EventCallback
   Dim ClientAddr                As SOCKADDR_IN ,ClientAddrLen As Long = SizeOf(ClientAddr)
   Dim recvbuf                   As Network_Data
   recvbuf.hwndFrom = hWndForm
   recvbuf.idFrom   = IDC
   recvbuf.tStamp   = GetTickCount()
   
   Dim buf     As String = String(4096 ,0)
   Dim iResult As Long ,b As UByte Ptr
   While (nt->m_Udp_SOCKET <> 0)
      iResult = recvfrom(socketId ,StrPtr(buf) ,4096 ,0 ,CPtr(SOCKADDR Ptr ,@ClientAddr) ,@ClientAddrLen)
      'iResult = recv(socketId ,StrPtr(buf) ,4096 ,0 )
      If (iResult >= 0) Then
         recvbuf.Dat  = Left(buf ,iResult)
         recvbuf.Port = ntohs(ClientAddr.sin_port)
         b            = Cast(Any Ptr ,@ClientAddr.sin_addr.s_addr)
         recvbuf.ip   = b[0] & "." & b[1] & "." & b[2] & "." & b[3]
         YF_Network_Event_Send(YF_Network_Event_Callback ,11 ,0 ,recvbuf) '发生事件
      Else ' recv失败
         YF_Network_Event_Send(YF_Network_Event_Callback ,12 ,WSAGetLastError() ,recvbuf) '发生事件
         Sleep 100
      End If
   Wend
   iResult      = closesocket(socketId)
   nt->m_Udp_SOCKET = 0
End Sub



Function YF_Network_UDP_do_Data(nt As Class_Network Ptr ,Url As String ,Port As UShort ,nData As String) As Long ' UDP 发送消息
   Dim hWndForm As hWnd                     = nt->hWndForm
   Dim IDC      As Long                     = nt->IDC

   Dim YF_Network_Event_Callback As Any Ptr  = nt->EventCallback
   Dim sendbuf                   As Network_Data
   sendbuf.hwndFrom = hWndForm
   sendbuf.idFrom   = IDC
   sendbuf.tStamp   = GetTickCount()
   Dim socketId   As SOCKET = nt->UdpIS() ,linsi As Long ,iResult As Long
   Dim serverAddr As SOCKADDR_IN
   serverAddr.sin_family      = AF_INET
   serverAddr.sin_port        = htons(Port)
   serverAddr.sin_addr.s_addr = nt->UrltoIPnumeric(Url)
   
   If socketId = 0 Then
      linsi    = 1 '表示临时创建，没有启动UDP服务
      socketId = socket_(AF_INET ,SOCK_DGRAM ,IPPROTO_UDP)
      If socketId = Cast(SOCKET ,SOCKET_ERROR) Then
         YF_Network_Event_Send(YF_Network_Event_Callback ,12 ,WSAGetLastError() ,sendbuf) '发生事件
         Return False
      End If
   'Dim sendbufzip As Long = 1024 * 1024
   'setsockopt(socketId, SOL_SOCKET, SO_SNDBUF, Cast(ZString Ptr, @sendbufzip), SizeOf(sendbufzip)) ' 设置UDP发送缓冲区
   'Dim recvBuf As Long = 1024 * 1024 * 2 'UDP 必设 2 倍接收缓存
   'setsockopt(socketId, SOL_SOCKET, SO_RCVBUF, Cast(ZString Ptr, @recvBuf), SizeOf(recvBuf)) ' 设置UDP接收缓冲区 (重中之重！防丢包核心，优先级最高)
      
      iResult = connect(socketId ,CPtr(SOCKADDR Ptr ,@serverAddr) ,SizeOf(serverAddr))
      If (iResult < 0) Then
         YF_Network_Event_Send(YF_Network_Event_Callback ,12 ,WSAGetLastError() ,sendbuf) '发生事件
         closesocket(socketId)
         Return False
      End If
   End If
   
   Dim i As Long = 1 ,u As Long = Len(nData) ,k As Long '
   
   Do
      If i + 4096 > u Then k = u - i + 1 Else k = 4096
      sendbuf.Dat = IIf(k = 0 ,"" ,Mid(nData ,i ,k))
      sendbuf.SendTime = GetTickCount() '更新时间
      If linsi Then
         iResult = send(socketId ,StrPtr(sendbuf.Dat) ,k ,0)
      Else
         iResult = sendto(socketId ,StrPtr(sendbuf.Dat) ,k ,0 ,CPtr(SOCKADDR Ptr ,@serverAddr) ,SizeOf(serverAddr))
      End If
      If (iResult = SOCKET_ERROR) Then
         YF_Network_Event_Send(YF_Network_Event_Callback ,12 ,WSAGetLastError() ,sendbuf) '发生事件
         Exit Do
      End If
      i += 4096
      If i > u Then Exit Do
   Loop
   If linsi Then '临时连接的就关闭
      shutdown(socketId ,SD_SEND) 'Print "关闭连接" ,iResult
      closesocket(socketId)
   End If
   Function = iResult <> SOCKET_ERROR
End Function

Sub YF_Network_UDP_do_DataP(n As Any Ptr Ptr)
   YF_Network_UDP_do_Data(n[0] , *CPtr(String Ptr ,n[1]) , *CPtr(UShort Ptr ,n[2]) , *CPtr(String Ptr ,n[3]))
   Delete Cast(String Ptr ,n[1]) '使用完成后，需要把内存还给系统
   Delete Cast(UShort Ptr ,n[2])
   Delete Cast(String Ptr ,n[3])
   Deallocate n
End Sub
'==============================================================================
Property Class_Network.TcpServerPort() As UShort '返回/设置TCP的端口号
   Return m_Tcp_Server_Port
End Property
Property Class_Network.TcpServerPort(NewPort As UShort)
   m_Tcp_Server_Port = NewPort
End Property
Property Class_Network.TcpServerOverTime() As Long '返回/设置超时，当连接了客户端超过多少时间无任何通信后就自动断开客户端（单位毫秒）
   Return m_Tcp_Server_Timer
End Property
Property Class_Network.TcpServerOverTime(NewTime As Long)
   m_Tcp_Server_Timer = NewTime
End Property
Property Class_Network.TcpServerIPmaxNumber() As Long '返回/设置 客户端同一个IP的最大连接数，超过此数就拒绝连接，预防被攻击。
   Return m_Tcp_Server_Max
End Property
Property Class_Network.TcpServerIPmaxNumber(IPNumber As Long)
   m_Tcp_Server_Max = IPNumber
End Property
Property Class_Network.TcpServerUpload() As Long
   Return m_Tcp_Server_Upload
End Property
Property Class_Network.TcpServerUpload(mByte As Long)
   m_Tcp_Server_Upload = mByte
End Property
Function Class_Network.TcpServerIS() As SOCKET 
   Return m_Tcp_Server_SOCKET 
End Function
Function Class_Network.TcpClientIS() As SOCKET 
   Return m_Tcp_Client_SOCKET 
End Function

Function Class_Network.TcpClientOpen(Url As String ,Port As UShort) As SOCKET
   Dim vv As Network_Data
   vv.hwndFrom = m_hWndForm
   vv.idFrom   = m_IDC
   vv.tStamp   = GetTickCount()
   Dim socketId As SOCKET = socket_(AF_INET ,SOCK_STREAM ,IPPROTO_TCP)
   If socketId = Cast(SOCKET ,SOCKET_ERROR) Then
      YF_Network_Event_Send(m_YF_Network_Event_Callback ,26 ,WSAGetLastError() ,vv) '发生事件
      Return False
   End If
      'Dim opt         As Long = 1
      'Dim BUFFER_SIZE As Long = 1024 * 1024 ' 1MB 缓存
      'setsockopt(socketId, SOL_SOCKET, SO_SNDBUF, Cast(ZString Ptr, @BUFFER_SIZE), SizeOf(BUFFER_SIZE)) ' 发送缓存
      'setsockopt(socketId, SOL_SOCKET, SO_RCVBUF, Cast(ZString Ptr, @BUFFER_SIZE), SizeOf(BUFFER_SIZE)) ' 接收缓存
      'setsockopt(socketId, IPPROTO_TCP, TCP_NODELAY, Cast(ZString Ptr, @opt), SizeOf(opt)) ' 关闭Nagle   
   
   Dim serverAddr As SOCKADDR_IN
   serverAddr.sin_family      = AF_INET
   serverAddr.sin_port        = htons(Port)
   serverAddr.sin_addr.s_addr = This.UrltoIPnumeric(Url)
   Dim iResult As Integer = connect(socketId ,CPtr(SOCKADDR Ptr ,@serverAddr) ,SizeOf(serverAddr))
   If (iResult < 0) Then
      YF_Network_Event_Send(m_YF_Network_Event_Callback ,26 ,WSAGetLastError() ,vv) '发生事件
      closesocket(socketId)
      Return False
   End If
   m_Tcp_Client_SOCKET = socketId
   Threaddetach ThreadCreate(Cast(Any Ptr ,@YF_Network_TCP_do_Client) ,@This) '经典调用方法
   Function = socketId
End Function
Function Class_Network.TcpClientSendGet(Url As String, Port As UShort, nData As String) As String
    'Return .TcpClientSendGet(Url,Port,ndata)
    Dim vv As Network_Data
   vv.hwndFrom = m_hWndForm
   vv.idFrom   = m_IDC
   vv.tStamp   = GetTickCount()
   '建立一个TCP通道 --------------
   Dim socketId As SOCKET = socket_(AF_INET, SOCK_STREAM, IPPROTO_TCP)
   If socketId = Cast(SOCKET, SOCKET_ERROR) Then
      YF_Network_Event_Send(m_YF_Network_Event_Callback, 26, WSAGetLastError(), vv) '发生事件
      Return ""
   End If
      'Dim opt         As Long = 1
      'Dim BUFFER_SIZE As Long = 1024 * 1024 ' 1MB 缓存
      'setsockopt(socketId, SOL_SOCKET, SO_SNDBUF, Cast(ZString Ptr, @BUFFER_SIZE), SizeOf(BUFFER_SIZE)) ' 发送缓存
      'setsockopt(socketId, SOL_SOCKET, SO_RCVBUF, Cast(ZString Ptr, @BUFFER_SIZE), SizeOf(BUFFER_SIZE)) ' 接收缓存
      'setsockopt(socketId, IPPROTO_TCP, TCP_NODELAY, Cast(ZString Ptr, @opt), SizeOf(opt)) ' 关闭Nagle   
   ' 连接目标服务器 ------------------
   Dim serverAddr As SOCKADDR_IN
   serverAddr.sin_family      = AF_INET
   serverAddr.sin_port        = htons(Port)
   serverAddr.sin_addr.s_addr = This.UrltoIPnumeric(Url)
   Dim iResult As Integer = connect(socketId, CPtr(SOCKADDR Ptr, @serverAddr), SizeOf(serverAddr))
   If (iResult < 0) Then
      YF_Network_Event_Send(m_YF_Network_Event_Callback, 26, WSAGetLastError(), vv) '发生事件
      closesocket(socketId)
      Return ""
   End If
   '给服务器发送数据 ----------------
   If Len(nData) = 0 Then nData = " " '不可以空数据，不然就卡死
   Dim czit As Long = Len(nData)
   Dim rez  As Long
   vv.SOCKET = socketId
   '可能数据太大，一次发不完，需要很多次发 ------------
   Do
      vv.SendTime = GetTickCount() '更新时间
      rez         = send(socketId, StrPtr(nData) + iResult, czit, 0)
      If (rez = SOCKET_ERROR) Then
         Dim we As Long = WSAGetLastError()
         If we = 10054 Then '客户已经断开
            YF_Network_Event_Send(m_YF_Network_Event_Callback, 27, 0, vv) '客户主动关闭
            closesocket(socketId)
            Return ""
         Else
            YF_Network_Event_Send(m_YF_Network_Event_Callback, 26, we, vv) '发生事件
            closesocket(socketId)
            Return ""
         End If
         Exit Do
      ElseIf rez = 0 Then
         Exit Do
      ElseIf rez < czit Then '表示还没发送完成，继续发
         iResult += rez
         czit    -= rez
      Else
         iResult += rez
         Exit Do
      End If
   Loop
   '获取服务器返回数据 ----------------
   Dim buf  As String = String(4099, 0)
   Dim nlen As Integer
   Dim re   As String
   Do '可能数据比较多，循环获取。
      nlen = recv(socketId, Str(buf), 4096, 0)
      If (nlen = 0) Or (nlen = SOCKET_ERROR) Then
         Exit Do
      Else
         vv.Dat = Left(buf, nlen)
         re     &= vv.Dat
         YF_Network_Event_Send(m_YF_Network_Event_Callback, 25, 0, vv) '发生事件
      End If
   Loop
   closesocket(socketId)
   Function = re
End Function
     
Function Class_Network.TcpClientSend(nData As String) As Long
   If m_Tcp_Client_SOCKET = 0 Then Return -1
   Dim s    As SOCKET = m_Tcp_Client_SOCKET
   Dim czit As Long   = Len(nData)
   Dim rez  As Long ,iResult As Integer
   Dim vv   As Network_Data
   vv.hwndFrom = m_hWndForm
   vv.idFrom   = m_IDC
   vv.tStamp   = GetTickCount()
   vv.SOCKET = s
   '可能数据太大，一次发不完，需要很多次发 ------------
   Do 
      vv.SendTime = GetTickCount() '更新时间
      rez = send(s ,StrPtr(nData) + iResult ,czit ,0)
      If (rez = SOCKET_ERROR) Then
         Dim we As Long = WSAGetLastError()
         If we = 10054 Then '客户已经断开
            YF_Network_Event_Send(m_YF_Network_Event_Callback ,27 ,0 ,vv) '客户主动关闭
            closesocket(s)
         Else
            YF_Network_Event_Send(m_YF_Network_Event_Callback ,26 ,we ,vv) '发生事件
         End If
         Exit Do
      ElseIf rez = 0 Then
         Exit Do
      ElseIf rez < czit Then '表示还没发送完成，继续发
         iResult += rez
         czit    -= rez
      Else
         iResult += rez
         Exit Do
      End If
   Loop
   Function = iResult
End Function
Function Class_Network.TcpServerSend(s As SOCKET ,nData As String) As Long
   Dim rr As Long
   If m_Tcp_Server_ThreadID<>0 And m_Tcp_Server_SOCKET<>0 Then
      Dim ts As String Ptr = New String
       *ts = nData
      rr = PostThreadMessage(m_Tcp_Server_ThreadID ,100 ,Cast(wParam ,s) ,Cast(lParam ,ts)) '发消息给服务器线程
      If rr = 0 Then Delete ts
   End If
   Function = rr
End Function
Function Class_Network.TcpServerCloseClient(s As SOCKET) As Long '主动断开客户端
   If m_Tcp_Server_SOCKET = 0 Then Return 0
   Dim rr As Long
   If m_Tcp_Server_ThreadID Then
      rr = PostThreadMessage(m_Tcp_Server_ThreadID ,101 ,Cast(wParam ,s) ,0) '发消息给服务器线程
   End If
   Function = rr
End Function
Function Class_Network.TcpServerClientConnect() As Long
   If m_Tcp_Server_SOCKET = 0 Then Return 0
   Function = m_Tcp_Server_MaxU
End Function
Function Class_Network.TcpServerClientIS(s As SOCKET)    As Long           '判断 s 客户端是否还处于连接中，连接中返回非0，没连接为0
   If m_Tcp_Server_SOCKET = 0 Then Return 0
   Dim rr As Long
   If m_Tcp_Server_ThreadID Then
      Dim xx As Long 
      rr = PostThreadMessage(m_Tcp_Server_ThreadID ,102 ,Cast(wParam ,s) ,Cast(lParam ,@xx)) '发消息给服务器线程
      If rr = 0 Then Return 0
      While xx = 0
         Sleep 5
      Wend  
      Sleep 5 
      If xx = -1 Then Return 0
      Return xx    
   End If   
   Function = 0
End Function
               
Function Class_Network.TcpClientClose() As SOCKET
   If m_Tcp_Client_SOCKET = 0 Then Return -1
   Function = m_Tcp_Client_SOCKET
   closesocket(m_Tcp_Client_SOCKET)
   m_Tcp_Client_SOCKET = 0
End Function
Function Class_Network.TcpServerOpen() As SOCKET
   
   If m_Tcp_Server_SOCKET <> 0 Then Return m_Tcp_Server_SOCKET
   Dim vv As Network_Data
   vv.hwndFrom = m_hWndForm
   vv.idFrom   = m_IDC
   vv.tStamp   = GetTickCount()
   Dim socketId As SOCKET = socket_(AF_INET ,SOCK_STREAM ,IPPROTO_TCP)
   If socketId = Cast(SOCKET ,SOCKET_ERROR) Then
      YF_Network_Event_Send(m_YF_Network_Event_Callback ,24 ,WSAGetLastError() ,vv) '发生事件
      Return 0
   end If
   
      'Dim opt         As Long = 1
      'Dim BUFFER_SIZE As Long = 1024 * 1024 ' 1MB 缓存
      'setsockopt(socketId, SOL_SOCKET, SO_SNDBUF, Cast(ZString Ptr, @BUFFER_SIZE), SizeOf(BUFFER_SIZE)) ' 发送缓存
      'setsockopt(socketId, SOL_SOCKET, SO_RCVBUF, Cast(ZString Ptr, @BUFFER_SIZE), SizeOf(BUFFER_SIZE)) ' 接收缓存
      'setsockopt(socketId, IPPROTO_TCP, TCP_NODELAY, Cast(ZString Ptr, @opt), SizeOf(opt)) ' 关闭Nagle   
   
   Dim serverAddr As SOCKADDR_IN
   serverAddr.sin_family      = AF_INET
   serverAddr.sin_port        = htons(This.TcpServerPort)
   serverAddr.sin_addr.s_addr = INADDR_ANY
   Dim unblock As ULong = 1 '非0为非阻塞模式
   If bind(socketId ,CPtr(SOCKADDR Ptr ,@serverAddr) ,SizeOf(serverAddr)) = SOCKET_ERROR OrElse _ '绑定本机为服务器
      listen(socketId ,SOMAXCONN)              = SOCKET_ERROR OrElse _                                           '设置客户连接数
      ioctlsocket(socketId ,FIONBIO ,@unblock) = SOCKET_ERROR Then '设置为非阻塞模式，让单线程处理所有客户连接。
         YF_Network_Event_Send(m_YF_Network_Event_Callback ,24 ,WSAGetLastError() ,vv) '发生事件
      closesocket(socketId)
      socketId = 0
   Else
      Threaddetach ThreadCreate(Cast(Any Ptr ,@YF_Network_TCP_do_Server) ,@This) '经典调用方法
   End If
   m_Tcp_Server_SOCKET = socketId
   Function            = socketId
   
End Function
Function Class_Network.TcpServerClose() As SOCKET
   Function            = m_Tcp_Server_SOCKET
   m_Tcp_Server_SOCKET = 0
End Function
Sub YF_Network_TCP_do_Server(nt As Class_Network Ptr) ' TCP 消息循环
   Dim hWndForm As hWnd = nt->hWndForm
   Dim IDC      As Long = nt->IDC
   
   Dim YF_Network_Event_Callback As Any Ptr = nt->EventCallback
   Dim socketId                  As SOCKET  = nt->m_Tcp_Server_SOCKET
   Dim OverTime                  As Integer = nt->m_Tcp_Server_Timer '超时，就断开连接
   If OverTime <= 0 Then OverTime = 7200000
   Dim IPmaxNumber As Integer = nt->m_Tcp_Server_Max '客户端同一个IP的最大连接数，超过此数就拒绝连接，预防被攻击
   nt->m_Tcp_Server_ThreadID = GetCurrentThreadId() '自己线程ID，方便消息发来
   'Print "TCP开始" ,socketId ,nt->LocalIP
   '======================= winsock编程select模型  ========================
   ' select模型的基本思想是，同时管理一组socket。每次调用select，系统会检查这一组socket的状态，并返回可读、可写、异常socket的信息。
   '有了socket信息，便可进行recv、send操作。为了不阻塞主线程，对一组socket的轮询操作仅需要开辟一个线程即可。
   '当然，这一组socket的大小不能无限制增长，windows定义了select调用参数socket数组的最大长度为64。
   '如果当前socket数组的长度大于64，需要将该数组划分成长度小于等于64的小数组，分别进行轮询。
   Dim unblock As ULong = 1 '非0为非阻塞模式
   
   Dim socks() As Network_Data ,senDate() As String ,senDateV() As ULong '连接信息，发送数据，已经发送多少数据
   ReDim socks(0) ,senDate(0) ,senDateV(0)
   socks(0).SOCKET   = socketId
   socks(0).hwndFrom = hWndForm
   socks(0).idFrom   = IDC
   socks(0).code     = 2
   socks(0).ip       = nt->LocalIP
   socks(0).tStamp   = GetTickCount()
   Dim sa    As SOCKADDR_IN
   Dim salen As Long
   Dim tv    As timeval
   tv.tv_sec  = 0
   tv.tv_usec = 100000
   Dim readset  As FD_SET
   Dim writeset As FD_SET
   Dim uu       As Long   ,i        As Long   ,ii   As Long ,uk As Long ,res As Integer ,buf As String ,gz As Long
   Dim t_sock() As SOCKET ,t_Date() As String ,t_uu As Long '发送数据临时存放处
   buf = String(4096 ,0)
   Dim uMsg As MSG
   nt->m_Tcp_Server_MaxU = uu '客户端连接数
   While (nt->m_Tcp_Server_SOCKET <> 0)
      While PeekMessageW(@uMsg ,NULL ,0 ,0 ,PM_REMOVE) '查询线程消息
         Select Case uMsg.message
            Case 100 '增加发送消息
               Dim ts As String Ptr = Cast(Any Ptr ,uMsg.lParam)
               If ts Then
                  If t_uu > UBound(t_sock) Then ReDim Preserve t_sock(t_uu + 30) ,t_Date(t_uu + 30)
                  t_sock(t_uu) = uMsg.wParam : t_Date(t_uu) = *ts
                  'Print "增加发送消息", t_Date(t_uu)
                  t_uu += 1
                  Delete ts
               End If
            Case 101 '主动关闭客户端，等待发送的全部完成后再关闭
               If uu Then '=0时，只有服务端
                  For ii = 1 To uu
                     If socks(ii).SOCKET = uMsg.wParam Then
                        'socks(ii).tStamp = 0 '让它过期，不可以直接强退，因为还有发送内存等
                        '上面的直接过期有BUG，会导致数据没发完而直接关闭，需要用数据来列队
                        If t_uu > UBound(t_sock) Then ReDim Preserve t_sock(t_uu + 30) ,t_Date(t_uu + 30)
                        t_sock(t_uu) = uMsg.wParam : t_Date(t_uu) = "" '空数据时，才表示要关闭
                        t_uu         += 1
                        Exit For
                     End If
                  Next
               End If
            Case 102 '判断客户端是不是在连接中
               Dim xx As Long Ptr = Cast(Long Ptr ,uMsg.lParam)
               Dim xn As Long     = -1
               If uu Then '=0时，只有服务端
                  For ii = 1 To uu
                     If socks(ii).SOCKET = uMsg.wParam Then
                        xn = ii
                        Exit For
                     End If
                  Next
               End If
                *xx = xn
         End Select
      Wend
      '将需要发送的临时内容，放到发送变量
      If uu > 0 Then
         If t_uu > 0 Then
            Dim ti As Long ,jj As Long ,st As ULong = GetTickCount() - 100 '必须要间隔一定时间才可以，不能连续发送
            For ti = 0 To t_uu -1
               For ii = 1 To uu
                  If socks(ii).SOCKET = t_sock(ti) Then
                     jj += 1
                     If Len(senDate(ii)) = 0 And socks(ii).SendTime < st Then
                        'Print "发送变量", t_Date(ti)
                        If t_Date(ti) = "" Then '空数据时，表示要关闭
                           socks(ii).tStamp = 0 '让它过期
                        Else
                           senDate(ii) = t_Date(ti)
                        End If
                        senDateV(ii) = 0
                        t_sock(ti)   = 0
                        t_Date(ti)   = ""
                        t_uu         -= 1
                        Exit For ,For '每次只取一个即可。简化后面代码编写
                     End If
                  End If
               Next
            Next
            If jj = 0 Then t_uu = 0 '无发送数据，但是有临时数据，证明某连接被关闭了，没来得及发送，成为遗漏数据，需要清空。
            '清除空记录
            If t_uu > 0 Then
               For ii = 0 To t_uu -1
                  If t_sock(ii) = 0 Then
                     Swap t_sock(ii) ,t_sock(ii + 1) '把后面数据逐个向上面移动
                     Swap t_Date(ii) ,t_Date(ii + 1)
                  End If
               Next
            End If
         End If
      Else
         If t_uu > 0 Then t_uu = 0 '没有连接，但有发送数据，就清理掉
      End If
      
      '创建查询列表 -----------------
      FD_ZERO(@readset)
      FD_ZERO(@writeset)
      uk = uu - i
      If uk > 63 Then uk = 63 ' select_ 一次最多64个连接
      For ii = i To i + uk
         FD_SET_(socks(ii).SOCKET ,@readset)
         FD_SET_(socks(ii).SOCKET ,@writeset)
      Next
      res = select_(0 ,@readset ,@writeset ,NULL ,@tv) '检查连接
      If (res = SOCKET_ERROR) Then                     '连接中有错误
         tv.tv_usec = 1000
         For ii = i To i + uk '逐个检查，是那个连接错误
            FD_ZERO(@readset)
            FD_SET_(socks(ii).SOCKET ,@readset)
            res = select_(0 ,@readset ,0 ,NULL ,@tv) '检查连接
            If res = SOCKET_ERROR Then               '有错误，证明连接被客服端关闭了。
               closesocket(socks(ii).SOCKET)
               YF_Network_Event_Send(YF_Network_Event_Callback ,23 ,1 ,socks(ii)) '客户主动关闭
               socks(ii).SOCKET = 0
               senDate(ii)      = ""
               senDateV(ii)     = 0
            End If
         Next
         tv.tv_usec = 100000
      Else
         If res Then
            For ii = i To i + uk
               'Print ii,socks(ii).SOCKET,(FD_ISSET(socks(ii).SOCKET ,@readset)),(FD_ISSET(socks(ii).SOCKET ,@writeset))
               If (FD_ISSET(socks(ii).SOCKET ,@readset)) Then
                  If socks(ii).SOCKET = socketId Then
                     'socketId可读,表示连接到达
                     salen = SizeOf(sa)
                     Dim acp As SOCKET = accept(socketId ,CPtr(PSOCKADDR ,@sa) ,@salen)
                     If (acp = INVALID_SOCKET) Then
                        ' cout<<"accept error,error code "<<WSAGetLastError()<<endl;
                     Else
                        '设置新到达socket为非阻塞模式，并加入socks以及fdset
                        If (ioctlsocket(acp ,FIONBIO ,@unblock) = SOCKET_ERROR) Then
                           'cout<<"ioctlsocket(acp) error,error code "<<WSAGetLastError()<<endl;
                        End If
                        '预防攻击---统计相同IP连接数量，是不是超过 IPmaxNumber 个
                        Dim b   As UByte Ptr = Cast(Any Ptr ,@sa.sin_addr.s_addr)
                        Dim IpU As Long ,IpI As Long ,IP As String = b[0] & "." & b[1] & "." & b[2] & "." & b[3]
                        'PrintA "新连接" ,IP ,AnyToChr(@sa ,salen)
                        'salen  = SizeOf(sa)
                        'getpeername(acp ,CPtr(PSOCKADDR ,@sa), @salen) '检索套接字连接到的对等方的地址
                        'PrintA AnyToChr(@sa ,salen)
                        'getsockname(acp ,CPtr(PSOCKADDR ,@sa), @salen) '检索套接字的 本地名称。
                        'PrintA AnyToChr(@sa ,salen)
                        If uu Then
                           For IpI = 1 To uu
                              If socks(IpI).SOCKET > 0 AndAlso socks(IpI).IP = IP Then IpU += 1
                           Next
                        End If
                        If IpU > IPmaxNumber Then
                           closesocket(acp) '直接关闭连接，可能网站遭受攻击
                        Else
                           gz                    += 30 '表示有工作，就开全速
                           uu                    += 1
                           nt->m_Tcp_Server_MaxU = uu '客户端连接数
                           If UBound(socks) < uu Then ReDim Preserve socks(uu + 30) ,senDate(uu + 30) ,senDateV(uu + 30)
                           socks(uu).SOCKET    = acp
                           socks(uu).hwndFrom  = hWndForm
                           socks(uu).idFrom    = IDC
                           socks(uu).code      = 3 '有新用户
                           socks(uu).LastError = 0
                           socks(uu).Dat       = ""
                           socks(uu).tStamp    = GetTickCount()
                           socks(uu).IP        = IP
                           YF_Network_Event_Send(YF_Network_Event_Callback ,22 ,0 ,socks(uu))
                        End If
                     End If
                  Else
                     Dim nlen As Integer
                     If socks(ii).nlen = 0 Then
                        nlen = 4096
                     Else '用于接收大数据
                        nlen = socks(ii).nlen - Len(socks(ii).Dat) '算出剩余数据
                        If nlen > 4096 Or nlen < 1 Then nlen = 4096 '一次最多收4096，规范编程下 nlen < 1 永远不发生，但是架不住乱写和捣乱的，就发生问题了。
                     End If
                     gz   += 30 '表示有工作，就开全速
                     nlen = recv(socks(ii).SOCKET ,StrPtr(buf) ,nlen ,0)
                     If (nlen = 0) Then
                        
                     ElseIf (nlen = SOCKET_ERROR) Then
                        closesocket(socks(ii).SOCKET)
                        YF_Network_Event_Send(YF_Network_Event_Callback ,23 ,0 ,socks(ii)) '客户主动关闭
                        socks(ii).SOCKET = 0
                     Else
                        socks(ii).tStamp = GetTickCount() '更新时间
                        If socks(ii).nlen Then
                           socks(ii).Dat &= Left(buf ,nlen) '累积数据
                        Else
                           socks(ii).Dat = Left(buf ,nlen) '新数据
                        End If
                        Do
                           socks(ii).nlen = 0
                           YF_Network_Event_Send(YF_Network_Event_Callback ,21 ,0 ,socks(ii)) '发生事件
                           If socks(ii).nlen = 0 Then Exit Do
                           '事件有反馈数据包长度
                           If socks(ii).nlen > Len(socks(ii).Dat) Then Exit Do '表示数据包还没接收完成，发生拆包，继续下一个包
                           If socks(ii).nlen = Len(socks(ii).Dat) Then
                              '表示刚好
                              socks(ii).nlen = 0
                              Exit Do
                           End If
                           '表示数据包有多出数据，发生粘包
                           socks(ii).Dat = Mid(socks(ii).Dat ,socks(ii).nlen + 1)
                           '循环发生下一个数据事件
                        Loop
                     End If
                  End If
               End If
               If (FD_ISSET(socks(ii).SOCKET ,@writeset)) Then
                  If Len(senDate(ii)) Then
                     '包含2个指针，0=要发送字符指针 1=下一个发送的sout指针
                     'Print "正在发送", senDate(ii)
                     socks(ii).SendTime = GetTickCount() '更新时间
                     Dim rez   As Long = Len(senDate(ii)) - senDateV(ii) '算出剩余数据
                     Dim mxrez As Long = nt->m_Tcp_Server_Upload
                     If rez > mxrez Then rez = mxrez '每次最多发mxrez，主要为了限速
                     gz  += 30 '表示有工作，就开全速
                     rez = send(socks(ii).SOCKET ,StrPtr(senDate(ii)) + senDateV(ii) ,rez ,0) '假如数据太大，一次发不完，需要很多次发
                     If (rez = SOCKET_ERROR) Then
                        '发生错误，就清理所有内存
                        closesocket(socks(ii).SOCKET)
                        YF_Network_Event_Send(YF_Network_Event_Callback ,23 ,0 ,socks(ii)) '客户主动关闭
                        socks(ii).SOCKET = 0
                        senDate(ii)      = ""
                        senDateV(ii)     = 0
                     Else
                        'Print rez,Len(senDate(ii))
                        senDateV(ii) += rez                     '累计发送数据量
                        If senDateV(ii) < Len(senDate(ii)) Then '还没发送完，等待下次发送
                           'senDate(ii) = Mid(senDate(ii) ,rez + 1)
                        Else
                           senDate(ii)  = ""
                           senDateV(ii) = 0
                        End If
                     End If
                  End If
               End If
            Next
         End If
      End If
      i += 64
      If i > uu Then
         i = 0
         '检查是后连接关闭了
         'Print uu
         ii = 1
         Dim ttt As ULong = GetTickCount() - OverTime ,tj As Long
         While ii <= uu
            If socks(ii).SOCKET <> 0 Then
               tj = 0
               If t_uu > 0 Then
                  For ti As Long = 0 To t_uu -1
                     If socks(ii).SOCKET = t_sock(ti) Then
                        tj = 1 '证明还有发送，不可以断开。
                        Exit For
                     End If
                  Next
               End If
               If socks(ii).tStamp < ttt AndAlso tj = 0 AndAlso Len(senDate(ii)) = 0 Then '超时   senDate(ii)有值，就让它先发完。
                  'Print GetTickCount() - socks(ii).tStamp ,socks(ii).SOCKET ,uu
                  YF_Network_Event_Send(YF_Network_Event_Callback ,23 ,2 ,socks(ii)) '服务器主动断开的客户
                  shutdown(socks(ii).SOCKET ,SD_SEND)
                  closesocket(socks(ii).SOCKET)
                  socks(ii).SOCKET = 0
               End If
            End If
            If socks(ii).SOCKET = 0 Then
               senDate(ii)  = ""
               senDateV(ii) = 0
               If ii < uu Then
                  For pi As Long = ii To uu -1
                     Swap socks(pi)    ,socks(pi + 1)
                     Swap senDate(pi)  ,senDate(pi + 1)
                     Swap senDateV(pi) ,senDateV(pi + 1)
                  Next
               End If
               uu                    -= 1
               nt->m_Tcp_Server_MaxU = uu '客户端连接数
            Else
               ii += 1
            End If
         Wend
         If uu + 50 < UBound(socks) Then ReDim Preserve socks(uu + 30) ,senDate(uu + 30) ,senDateV(uu + 30) '发现数组太大，就变小点，节约内存
         'Print gz
         If gz = 0 Then
            Sleep 300 '没工作，就悠哉等待，不要浪费CPU
         Else
            '有工作需要全速运行
            Sleep 5
            gz -= 1 '工作完成
         End If
      End If
   Wend
   For i = 0 To uu '清理
      If socks(i).SOCKET Then closesocket(socks(i).SOCKET)
   Next
   nt->m_Tcp_Server_SOCKET   = 0
   nt->m_Tcp_Server_ThreadID = 0
   'Print "TCP服务结束"
End Sub

Sub YF_Network_TCP_do_Client(nt As Class_Network Ptr) ' TCP 消息循环
   Dim hWndForm As hWnd = nt->hWndForm
   Dim IDC      As Long = nt->IDC
   
   Dim YF_Network_Event_Callback As Any Ptr = nt->EventCallback
   Dim socketId                  As SOCKET  = nt->m_Tcp_Client_SOCKET
   
   Dim unblock As ULong = 1 '非0为非阻塞模式
   
   Dim socks As Network_Data
   socks.SOCKET   = socketId
   socks.hwndFrom = hWndForm
   socks.idFrom   = IDC
   Dim buf  As String= String(4096 ,0)
   Dim nlen As Integer
   While (nt->m_Tcp_Client_SOCKET <> 0)
      If socks.nlen = 0 Then
         nlen = 4096
      Else '用于接收大数据
         nlen = socks.nlen - Len(socks.Dat) '算出剩余数据
         If nlen > 4096 Or nlen < 1 Then nlen = 4096 '一次最多收4096，规范编程下 nlen < 1 永远不发生，但是架不住乱写和捣乱的，就发生问题了。
      End If
      nlen = recv(socketId ,StrPtr(buf) ,nlen ,0)
      If (nlen = 0) Or (nlen = SOCKET_ERROR) Then
         'If (nlen = SOCKET_ERROR) Then 'cout<<"recv error,error code "<<WSAGetLastError()<<endl;
         'End If
         Exit While
      Else
         If socks.nlen Then
            socks.Dat &= Left(buf ,nlen) '累积数据
         Else
            socks.Dat = Left(buf ,nlen) '新数据
         End If
         Do
            socks.nlen = 0
            YF_Network_Event_Send(YF_Network_Event_Callback ,25 ,0 ,socks) '发生事件
            If socks.nlen = 0 Then Exit Do
            '事件有反馈数据包长度
            If socks.nlen > Len(socks.Dat) Then Exit Do '表示数据包还没接收完成，发生拆包，继续下一个包
            If socks.nlen = Len(socks.Dat) Then
               '表示刚好
               socks.nlen = 0
               Exit Do
            End If
            '表示数据包有多出数据，发生粘包
            socks.Dat = Mid(socks.Dat ,socks.nlen + 1)
            '循环发生下一个数据事件
         Loop
         
         
      End If
   Wend
   YF_Network_Event_Send(YF_Network_Event_Callback ,27 ,0 ,socks) '发生事件
   closesocket(socketId)
   nt->m_Tcp_Client_SOCKET = 0
   'Print "TCP服务结束"
End Sub
Sub YF_Network_Event_Send(Event_Callback As Any Ptr ,code As Long ,LastError As Long ,nd As Network_Data) ' 发送事件
   '使用回调函数 ===========
   If Event_Callback Then  
      Dim ec As Sub(code As Long ,LastError As Long ,nd As Any Ptr) =Event_Callback
      ec(27 ,0 ,@nd)
      Return 
   End If
   If IsWindow(nd.hwndFrom) = 0 Then Return
   '产生事件 =================
   nd.code      = code
   nd.LastError = LastError   
   SendMessage(nd.hwndFrom ,WM_NOTIFY ,nd.idFrom ,Cast(lParam ,@nd))
End Sub



