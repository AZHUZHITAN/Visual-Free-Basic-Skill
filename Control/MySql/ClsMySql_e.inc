
#include Once "mysql/mysql.bi"

Type Class_MySql
   Private : 
   m_hWndForm      As hWnd   '控件句柄
   m_IDC           As Long   '控件IDC
   ErrStr          As String '输出错误信息
   Transaction     As Long   '是否开启事务
   EventsEn        As Long   '<>0 时 为内部查询，不产生查询事件
   Declare Function GetFP()                    As FormControlsPro_TYPE Ptr '返回控件保存数据的指针（一般是类自己用）
   Declare Function Event_Send(code As Long ,Event_Data As String ) As Long ' 发送事件
   Public : 

   Declare Property hWndForm() As .hWnd '返回/设置控件所在的窗口句柄，主要用于多开同一个窗口后，要使用控件前，必须先指定控件所在的窗口句柄，才能正常使用控件。
   Declare Property hWndForm(ByVal hWndParent As .hWnd) '获取控件所在的窗口句柄（父窗口）
   Declare Property IDC() As Long '返回/设置控件IDC，控件标识符，1个窗口里每个控件IDC都是唯一的，包括控件数组。（不可随意修改，系统自动处理）
   Declare Property IDC(NewIDC As Long)
   Declare Property Tag() As StringW '存储程序所需的附加数据。
   Declare Property Tag(sText As Wstring)
   
   Declare Function Open(host As String ,user As String ,passwd As String ,db As String ,port As UInteger) As Boolean '打开数据库，成功返回True 失败为False ，失败错误信息看.ErrMsg 参数（服务器IP,账号,密码,数据库名,端口) {=.True.False}
   Declare Function Find(Table As Wstring ,Cond As Wstring ,rs_Utf8() As String ,Col As Wstring = "*" ,Orderby As Wstring = "" ,Page As Long = 1 ,Pagesize As Long = 0) As Long '查询数据库，成功返回二维数组（多条记录）行数，失败返回 0 , rs()是utf8编码，rs(0,*)是列表名称 rs(1--*,*)是数据
   Declare Function FindUtf(Table_Utf8 As String ,Cond_Utf8 As String ,rs_Utf8() As String ,Col_Utf8 As String = "*" ,Orderby_Utf8 As String = "" ,Page As Long = 1 ,Pagesize As Long = 0) As Long '查询数据库(UTF8字符版)，成功返回二维数组（多条记录）行数，失败返回 0 , rs()是utf8编码，rs(0,*)是列表名称 rs(1--*,*)是数据
   Declare Function FindOne(Table As Wstring ,Cond As Wstring ,rs_Utf8() As String ,Col As Wstring = "*" ,Orderby As Wstring = "") As Long '查询数据库，成功返回一维数组（一条记录)的字段个数，失败返回 0
   Declare Function FindOneUtf(Table_Utf8 As String ,Cond_Utf8 As String ,rs_Utf8() As String ,Col_Utf8 As String = "*" ,Orderby_Utf8 As String = "") As Long '查询数据库(UTF8字符版)，成功返回一维数组（一条记录)的字段个数，失败返回 0
   Declare Function FindOnly(Table As Wstring ,Cond As Wstring ,Col As Wstring = "*" ,Orderby As Wstring = "") As String '查询数据库，成功返回一条记录的第一个字段，失败返回空字符，如果是字符返回是UTF8字符。
   Declare Function FindOnlyUtf(Table_Utf8 As String ,Cond_Utf8 As String ,Col_Utf8 As String = "*" ,Orderby_Utf8 As String = "") As String '查询数据库，成功返回一条记录的第一个字段，失败返回空字符，如果是字符返回是UTF8字符。
   Declare Function Insert(Table As Wstring ,nList As Wstring)                                      As Long        '插入一条记录，成功返回插入的 ID，失败返回 FALSE。
   Declare Function InsertUtf(Table_Utf8 As String ,nList_Utf8 As String)                       As Long        '插入一条记录(UTF8字符版)，成功返回插入的 ID，失败返回 FALSE。
   Declare Function AddItem(Table As Wstring ,nList As Wstring)                                     As Long        '新增一条记录(与insert()相同)，成功返回插入的 ID，失败返回 FALSE。
   Declare Function AddItemUtf(Table_Utf8 As String ,nList_Utf8 As String)                      As Long        '新增一条记录(UTF8字符版)，成功返回插入的 ID，失败返回 FALSE。
   Declare Function Update(Table As Wstring ,Cond As Wstring ,upList As Wstring)                      As Long        '更新记录，成功返回受影响的行数，失败返回 -1。
   Declare Function UpdateUtf(Table_Utf8 As String ,Cond_Utf8 As String ,upList_Utf8 As String) As Long        '更新记录(UTF8字符版)，成功返回受影响的行数，失败返回 -1。
   Declare Function DeleteItem(Table As Wstring ,Cond As Wstring)                                       As Long    '删除记录，成功返回受影响的行数，失败返回 -1。
   Declare Function DeleteItemUtf(Table_Utf8 As String ,Cond_Utf8 As String)                        As Long    '删除记录，成功返回受影响的行数，失败返回 -1。
   Declare Function Count(Table As Wstring ,Cond As Wstring = "")                                       As Long    '统计满足条件的行数，无条件返回全部行数，成功返回总行数，失败返回 0。
   Declare Function CountUtf(Table_Utf8 As String ,Cond_Utf8 As String = "")                        As Long    '统计满足条件的行数，无条件返回全部行数，成功返回总行数，失败返回 0。
   Declare Function Sum(Table As Wstring ,Cond As Wstring ,ColName As Wstring)                            As LongInt '获取ColName字段值的总和，ColName 需要是数值字段
   Declare Function SumUtf(Table_Utf8 As String ,Cond_Utf8 As String ,ColName_Utf8 As String)       As LongInt '获取ColName字段值的总和，ColName 需要是数值字段
   Declare Function MaxID(Table As Wstring ,nField As Wstring ,Cond As Wstring = "")                      As Long    '查找表中某列最大值，成功返回最大值，失败返回 0。
   Declare Function MaxIDUtf(Table_Utf8 As String ,nField_Utf8 As String ,Cond_Utf8 As String = "") As Long    '查找表中某列最大值，成功返回最大值，失败返回 0。
   '
   Declare Function Exec(Sql_Utf8 As String) As Long '执行一条 SQL，成功返回受影响的行数，失败返回 -1。
   '
   Declare Function SqlFind(Sql_Utf8 As String ,rs_Utf8() As String)    As Long '通过 SQL 的方式查询满足条件的记录，字符全是UTF8编码，成功返回rs_Utf8()（包含多条记录二维数组）的行数，失败返回 0 。rs()是utf8编码，rs(0,*)是列表名称 rs(1--*,*)是数据
   Declare Function SqlFindOne(Sql_Utf8 As String ,rs_Utf8() As String) As Long '通过 SQL 的方式查询一行记录，字符全是UTF8编码，成功返回一维数组（一条记录)的字段个数，失败返回 0 。
   
   Declare Function GetMySqlPtr() As MySql Ptr '获取数据库指针，可以自己自己操作数据库。失败返回 0
   
   Declare Function Ping()          As Boolean '检查与服务器的连接是否工作。如果连接丢失，将自动尝试再连接。连接成功返回True 失败为False ，失败错误信息看.ErrMsg {=.True.False}
   Declare Function VersionServer() As String  '服务器MySql 版本号，ANSI编码
   Declare Function VersionClient() As String  '客户端MySql 版本号，ANSI编码
   Declare Function ErrMsg()        As String  '输出错误信息，ANSI编码
   Declare Sub Close() '关闭数据库
   Declare Property UserData(idx As Long) As Integer '返回/设置用户数据，idx索引号，范围为0至99。就是1个控件可以存放100个数值。
   Declare Property UserData(idx As Long ,bValue As Integer)
   '{代码不提示}
   Declare Sub UnLoadControl() ' 当窗口被销毁时，最后需要清理的工作，由控件内部调用。
End Type

Sub Class_MySql.UnLoadControl() ' 当窗口被销毁时，最后需要清理的工作，由控件内部调用。
   'fp->CtlData(0) m_DB 是数据库指针 就是 MySql Ptr 
   Dim fp As FormControlsPro_TYPE Ptr = GetFP()
   If fp Then
      This.Close 
      fp->CtlData(0) = 0
   End If    
End Sub

Function Class_MySql.GetFP() As FormControlsPro_TYPE Ptr '返回自己控件的指针
   Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(m_hWndForm)
   While fp
      If fp->IDC = m_IDC Then Return fp
      fp = fp->VrControls
   Wend
   
End Function
Property Class_MySql.hWndForm() As .hWnd         '返回/设置控件所在的窗口句柄
      Return m_hWndForm
End Property
Property Class_MySql.hWndForm(ByVal hWndParent As .hWnd)
   m_hWndForm = hWndParent
End Property
Property Class_MySql.IDC() As Long                  '返回/设置两次调用 Timer 控件的 Timer 事件间隔的毫秒数。
   Return m_IDC
End Property
Property Class_MySql.IDC(ByVal NewIDC As Long)
   m_IDC  =NewIDC
End Property
Property Class_MySql.Tag() As StringW 
   Dim fp As FormControlsPro_TYPE Ptr = GetFP()
   if fp then
      Return fp->Tag
   End If
End Property
Property Class_MySql.Tag(sText As WString )
   Dim fp As FormControlsPro_TYPE ptr = GetFP()
   if fp then
      fp->Tag = sText
   End If
End Property
Function Class_MySql.Open(host As String ,user As String ,passwd As String ,db As String ,port As UInteger) As Boolean
   Dim fp As FormControlsPro_TYPE Ptr = GetFP()
   If fp = 0 Then ErrStr = "无初始化" : This.Event_Send(12 ,ErrStr) : Return False
   Dim MySqlConn As MYSQL Ptr = Cast(Any Ptr ,fp->CtlData(0))
   If MySqlConn Then mysql_close(MySqlConn)
   MySqlConn = mysql_init(NULL)
   'Print hex(MySqlConn)
   fp->CtlData(0) = Cast(Integer ,MySqlConn)
   If MySqlConn = 0 Then ErrStr = "初始化MySql失败" : This.Event_Send(12 ,ErrStr) : Return False
   Dim rr As MYSQL Ptr = mysql_real_connect(MySqlConn ,host ,user ,passwd ,db ,port ,NULL ,0)
   If rr = 0 Then
      ErrStr = Utf8toStr( *mysql_error(MySqlConn))
      This.Event_Send(12 ,ErrStr)
      mysql_close(MySqlConn)
      fp->CtlData(0) = 0
      Return False
   End If
   EventsEn = 0
   ErrStr   = "" ' 无错误
   mysql_query(MySqlConn ,"set names utf8") '必须设置字符编码，不然不支持中文
   Function = True
End Function

Sub Class_MySql.Close()
   Dim fp As FormControlsPro_TYPE ptr = GetFP()
   If fp = 0 Then ErrStr = "无初始化" :This.Event_Send(12,ErrStr) : Return
   ErrStr = "" ' 无错误"
   If fp->CtlData(0) Then
      mysql_close(Cast(Any Ptr, fp->CtlData(0)))
       fp->CtlData(0) = 0
   End If
End Sub
Function Class_MySql.GetMySqlPtr() As MySql Ptr
   Dim fp As FormControlsPro_TYPE Ptr = GetFP()
   If fp = 0 Then ErrStr = "无初始化":This.Event_Send(12,ErrStr)  : Return 0
   ErrStr = "" ' 无错误"
   Function =Cast(Any Ptr, fp->CtlData(0))
End Function
Function Class_MySql.ErrMsg() As String
        Function = ErrStr
End Function
Function Class_MySql.VersionServer() As String '版本号  服务器MySql 版本号，ANSI编码
   Dim fp As FormControlsPro_TYPE Ptr = GetFP()
   If fp = 0 Then ErrStr = "无初始化":This.Event_Send(12,ErrStr)  : Return ""  
   Dim m_DB As MySql Ptr = Cast(Any Ptr ,fp->CtlData(0))
   If m_DB =0 Then Return "" 
  Function = *mysql_get_server_info(m_DB)
End Function
Function Class_MySql.VersionClient() As String                                             '版本号 客户端MySql 版本号，ANSI编码
  Function = *mysql_get_client_info()
End Function

Function Class_MySql.SqlFind(Sql_Utf8 As String ,rs() As String) As Long
   Dim fp As FormControlsPro_TYPE Ptr = GetFP()
   If fp = 0 Then ErrStr = "无初始化":This.Event_Send(12,ErrStr)  : Return 0
   Dim m_DB As MySql Ptr = Cast(Any Ptr ,fp->CtlData(0))
   If m_DB = NULL Then ErrStr = "数据库未打开" : This.Event_Send(12 ,ErrStr) : Return 0
   If This.Event_Send(11 ,Sql_Utf8) <> 0 Then Return 0
   mysql_query(m_DB, "set names utf8") '必须设置字符编码，不然不支持中文
   '执行SQL---------------------------------------------------------------------------------
   If mysql_real_query(m_DB ,StrPtr(Sql_Utf8) ,Len(Sql_Utf8)) Then
      ErrStr = Utf8toStr(*mysql_error(m_DB))
      This.Event_Send(12,ErrStr) 
      Return 0
   End If
   
   '查询成功，处理其返回的任何数据
   Dim result     As MYSQL_RES Ptr = mysql_store_result(m_DB) '返回结果
   Dim num_fields As Integer '列数
   Dim num_rows   As Integer '行
   Dim x As Long ,y As Long
   If (result) Then ' 有几行             
      num_fields = mysql_num_fields(result) -1 '检索列数
      num_rows = mysql_num_rows(result) '检索行数
      If num_fields > -1 Then
         ReDim rs(num_rows ,num_fields)
         Dim fields As MYSQL_FIELD Ptr
         For x = 0 To num_fields '获取字段名
            fields   = mysql_fetch_field_direct(result ,x)
            rs(0 ,x) = *fields->Name
         Next
         If num_rows > 0 Then
            Dim row As ZString Ptr Ptr
            Dim lengths As ULong Ptr 
            For y = 1 To num_rows
               row = mysql_fetch_row(result)
               If row Then
                  lengths = Cast(Any Ptr ,mysql_fetch_lengths(result))
                  'Print "y=" & y & "," & Hex(lengths) & "," & Hex(row)
                  For x = 0 To num_fields
                     'rs(y ,x) = *row[x]
                     rs(y ,x) = String(lengths[x] ,0)
                     memcpy StrPtr(rs(y ,x)) ,row[x] ,lengths[x]  '自己拷贝内存，是为了遇到2进制字段也可以正常获取。                     
                  Next
               End If
            Next
         End If
      End If
   End If
   mysql_free_result(result)
   Function = num_rows
End Function
Function Class_MySql.SqlFindOne(Sql_Utf8 As String ,rs() As String) As Long
   Dim fp As FormControlsPro_TYPE Ptr = GetFP()
   If fp = 0 Then ErrStr = "无初始化":This.Event_Send(12,ErrStr)  : Return 0
   Dim m_DB As MySql Ptr = Cast(Any Ptr ,fp->CtlData(0))
   If m_DB = NULL Then ErrStr = "数据库未打开":This.Event_Send(12,ErrStr)  : Return 0
   If This.Event_Send(11 ,Sql_Utf8) <> 0 Then Return 0
   mysql_query(m_DB, "set names utf8") '必须设置字符编码，不然不支持中文
   '执行SQL---------------------------------------------------------------------------------
   If mysql_real_query(m_DB ,StrPtr(Sql_Utf8) ,Len(Sql_Utf8)) Then
      ErrStr =Utf8toStr( *mysql_error(m_DB) )
      This.Event_Send(12,ErrStr) 
      Return 0
   End If
   'Print Sql_Utf8
   '查询成功，处理其返回的任何数据
   Dim result     As MYSQL_RES Ptr = mysql_store_result(m_DB) '返回结果
   Dim num_fields As Integer '列数
   Dim num_rows   As Integer '行
   Dim x          As Long
   If (result) Then ' 有几行
      num_fields = mysql_num_fields(result) '检索列数
      num_rows   = mysql_num_rows(result)   '检索行数
      If num_fields > 0 And num_rows > 0 Then
         ReDim rs(num_fields -1)
         Dim row As ZString Ptr Ptr
         row = mysql_fetch_row(result)
         If row Then
            Dim lengths As ULong Ptr = Cast(Any Ptr, mysql_fetch_lengths(result) )
            For x = 0 To num_fields -1
               If lengths[x] Then
                  rs(x) = String(lengths[x] ,0)
                  memcpy StrPtr(rs(x)) ,row[x] ,lengths[x] '自己拷贝内存，是为了遇到2进制字段也可以正常获取。
               End If
            Next
         Else
            num_fields = 0
         End If
      Else
         num_fields = 0
      End If
   End If
   mysql_free_result(result)
   Function = num_fields
End Function
Function Class_MySql.Find(Table As WString ,Cond As WString ,rs() As String ,Col As WString = "*" ,Orderby As WString = "" ,Page As Long = 1 ,Pagesize As Long = 0) As Long
   Dim fp As FormControlsPro_TYPE Ptr = GetFP()
   If fp = 0              Then ErrStr = "无初始化":This.Event_Send(12,ErrStr)    : Return 0
   Dim m_DB As MySql Ptr = Cast(Any Ptr, fp->CtlData(0))
   If m_DB = NULL    Then ErrStr = "数据库未打开":This.Event_Send(12,ErrStr)  : Return 0
   If Len(Table) = 0 Then ErrStr = "无表名":This.Event_Send(12,ErrStr)       : Return 0 ' 无表名"
   Dim Col_Utf8 As String = wStrToUtf8(Col)
   Dim Sql_Utf8 As String = "SELECT " & Col_Utf8 & " FROM " & wStrToUtf8(Table)
   
   If Len(Cond)    Then Sql_Utf8 &= " WHERE "    & wStrToUtf8(Cond)
   If Len(Orderby) Then Sql_Utf8 &= " ORDER BY " & wStrToUtf8(Orderby)
   If Pagesize > 0 Then
      Dim n As Long = (Page -1) * Pagesize
      Sql_Utf8 &= " LIMIT " & n & "," & Pagesize
   End If
   Function = SqlFind(Sql_Utf8 ,rs())
End Function
Function Class_MySql.FindUtf(Table_Utf8 As String ,Cond_Utf8 As String ,rs_Utf8() As String ,Col_Utf8 As String = "*" ,Orderby_Utf8 As String = "" ,Page As Long = 1 ,Pagesize As Long = 0) As Long
   Dim fp As FormControlsPro_TYPE ptr = GetFP()
   If fp = 0              Then ErrStr = "无初始化":This.Event_Send(12,ErrStr)     : Return 0
   Dim m_DB As MySql Ptr = Cast(Any Ptr, fp->CtlData(0))
   If m_DB = NULL         Then ErrStr = "数据库未打开":This.Event_Send(12,ErrStr)  : Return 0
   If Len(Table_Utf8) = 0 Then ErrStr = "无表名":This.Event_Send(12,ErrStr)        : Return 0 ' 无表名"
   Dim Sql_Utf8 As String = "SELECT " & Col_Utf8 & " FROM " & Table_Utf8
   
   If len(Cond_Utf8)    Then Sql_Utf8 &= " WHERE "    & Cond_Utf8
   If Len(Orderby_Utf8) Then Sql_Utf8 &= " ORDER BY " & Orderby_Utf8
   If Pagesize > 0 Then
      Dim n As Long = (Page -1) * Pagesize
      Sql_Utf8 &= " LIMIT " & n & "," & Pagesize
   End If
   Function = SqlFind(Sql_Utf8 ,rs_Utf8())
End Function
Function Class_MySql.FindOne(Table As WString ,Cond As WString ,rs() As String ,Col As WString = "*" ,Orderby As WString = "") As Long
   Dim fp As FormControlsPro_TYPE Ptr = GetFP()
   If fp = 0 Then ErrStr = "无初始化":This.Event_Send(12,ErrStr)  : Return 0
   If fp->CtlData(0) = 0 Then ErrStr = "数据库未打开":This.Event_Send(12,ErrStr)  : Return 0
   
   If Len(Table) = 0 Then ErrStr = "无表名":This.Event_Send(12,ErrStr)  : Return 0 ' 无表名"
   Dim Col_Utf8 As String = "*"
   If Col Then Col_Utf8 = wStrToUtf8(Col)
   Dim Sql_Utf8 As String = "SELECT " & Col_Utf8 & " FROM " & wStrToUtf8(Table)
   If Len(Cond) > 0 Then Sql_Utf8 &= " WHERE "    & wStrToUtf8(Cond)
   If Len(Orderby)  Then Sql_Utf8 &= " ORDER BY " & wStrToUtf8(Orderby)
   Sql_Utf8 &= " LIMIT 1"
   '   Print Utf8toStr(Sql_Utf8)
   Function = SqlFindOne(Sql_Utf8 ,rs())
End Function
Function Class_MySql.FindOneUtf(Table_Utf8 As String ,Cond_Utf8 As String ,rs_Utf8() As String ,Col_Utf8 As String = "*" ,Orderby_Utf8 As String = "") As Long 
   Dim fp As FormControlsPro_TYPE ptr = GetFP()
   If fp = 0              Then ErrStr = "无初始化":This.Event_Send(12,ErrStr)      : Return 0
   If  fp->CtlData(0) = 0  Then ErrStr = "数据库未打开":This.Event_Send(12,ErrStr)  : Return 0
   
   If Len(Table_Utf8) = 0 Then ErrStr = "无表名":This.Event_Send(12,ErrStr)  : Return 0 ' 无表名"
   Dim Sql_Utf8 As String = "SELECT " & Col_Utf8 & " FROM " & Table_Utf8
   If Len(Cond_Utf8) > 0 Then Sql_Utf8 &= " WHERE "    & Cond_Utf8
   If Len(Orderby_Utf8)  Then Sql_Utf8 &= " ORDER BY " & Orderby_Utf8
   Sql_Utf8 &= " LIMIT 1"
   Function = SqlFindOne(Sql_Utf8 ,rs_Utf8())
End Function
Function Class_MySql.FindOnly(Table As WString ,Cond As WString ,Col As WString = "*" ,Orderby As WString = "") As String
   Dim rs() As String
   If This.FindOne(Table ,Cond ,rs() ,Col ,Orderby) Then
      Return rs(0)
   end if
End Function
Function Class_MySql.FindOnlyUtf(Table_Utf8 As String ,Cond_Utf8 As String ,Col_Utf8 As String = "*" ,Orderby_Utf8 As String = "") As String 
   Dim rs() As String
   if This.FindOneUtf(Table_Utf8 ,Cond_Utf8 ,rs() ,Col_Utf8 ,Orderby_Utf8) Then
      Return rs(0)
   End If
End Function      
Function Class_MySql.Insert(Table As WString, nList As WString) As Long    '插入一条记录，成功返回插入的 ID，失败返回 FALSE。
   'nList   要新增的列表，字段名=值 ，如：  字段名1=1,字段名2= 'dd'  字符用单引号，2个单引号表示 1个单引号字符
   Dim Table_Utf8 As String = wStrToUtf8(Table)
   Dim nList_Utf8 As String = wStrToUtf8(nList)
   Function = This.InsertUtf(Table_Utf8,nList_Utf8)
End Function
Function Class_MySql.InsertUtf(Table_Utf8 As String ,nList_Utf8 As String)                                       As Long    '插入一条记录，成功返回插入的 ID，失败返回 FALSE。
   'nList   要新增的列表，字段名=值 ，如：  字段名1=1,字段名2= 'dd'  字符用单引号，2个单引号表示 1个单引号字符
   Dim fp As FormControlsPro_TYPE ptr = GetFP()
   If fp = 0 Then ErrStr = "无初始化":This.Event_Send(12,ErrStr)  : Return 0
   Dim m_DB As MySql Ptr = Cast(Any Ptr, fp->CtlData(0))
   If m_DB = NULL Then ErrStr = "数据库未打开":This.Event_Send(12,ErrStr) : Return 0
   If Len(Table_Utf8) = 0 Then ErrStr = "无表名":This.Event_Send(12,ErrStr)  : Return 0   ' 无表名"
   If Len(nList_Utf8) = 0 Then ErrStr = "无内容":This.Event_Send(12,ErrStr)  : Return 0
   Dim zd As String = nList_Utf8, vl As String = ")VALUES(" & nList_Utf8
   Dim i As Long, zdi As Long = 1, vli As Long = 8, zv As Long
   zd[0] = 40 ' (
   Dim zz As Long '字符状态
   For i = 0 To Len(nList_Utf8) -1
      If zz <> 0 Then '字符状态
         If zv = 0 Then ErrStr = "数据出错":This.Event_Send(12,ErrStr)  : Return 0 ' "
         If nList_Utf8[i] = 39 Then
            zz = 0 '退出字符状态
         End If
         vl[vli] = nList_Utf8[i]
         vli += 1
      Else
         Select Case nList_Utf8[i]
            Case 39 ' 单引号
               zz = 1 '进入字符状态
               If zv = 0 Then ErrStr = "数据出错":This.Event_Send(12,ErrStr)  : Return 0   ' 数据出错"
               vl[vli] = nList_Utf8[i]
               vli += 1
            Case 44 ' ,
               zv = 0 '进入下一字段
               zd[zdi] = 44
               zdi += 1
               vl[vli] = 44
               vli += 1
            Case 61 ' =
               zv = 1 '进入值模式
            Case Else
               If zv = 0 Then
                  zd[zdi] = nList_Utf8[i]
                  zdi += 1
               Else
                  vl[vli] = nList_Utf8[i]
                  vli += 1
               End If
         End Select
      End If
   Next
   vl[vli] = 41 ' )
   vli += 1
   Dim Sql_Utf8 As String = "INSERT INTO " & Table_Utf8 & Left(zd, zdi) & Left(vl, vli)
   
   If This.Exec(Sql_Utf8 ) = -1 Then
      ErrStr = "数据出错":This.Event_Send(12,ErrStr) ' 数据出错"
      Return 0
   End If
   zdi = mysql_insert_id(m_DB) ' 获取新插入数据自增长的ID值  ValInt(rs_Utf8(0))
   If zdi = 0 Then 
      For i = 1 To 20
         Sleep 10
         zdi = mysql_insert_id(m_DB)
         If zdi Then Exit For 
      Next    
   End If  
   Function = zdi
   If Transaction Then Transaction += 1
End Function
Function Class_MySql.Exec(Sql_Utf8 As String) As Long
   Dim fp As FormControlsPro_TYPE ptr = GetFP()
   If fp = 0 Then ErrStr = "无初始化" : This.Event_Send(12 ,ErrStr) : Return -1
   
   Dim m_DB As MySql Ptr = Cast(Any Ptr ,fp->CtlData(0))
   If m_DB = NULL                        Then ErrStr = "数据库未打开" : This.Event_Send(12 ,ErrStr) : Return -1
   If Len(Sql_Utf8) = 0                  Then ErrStr = "无Sql"        : This.Event_Send(12 ,ErrStr) : Return -1 ' "
   If This.Event_Send(11 ,Sql_Utf8) <> 0 Then Return -1
   mysql_query(m_DB ,"set names utf8") '必须设置字符编码，不然不支持中文
   '执行SQL---------------------------------------------------------------------------------
   If mysql_real_query(m_DB ,StrPtr(Sql_Utf8) ,Len(Sql_Utf8)) Then
      ErrStr = Utf8toStr( *mysql_error(m_DB))
      This.Event_Send(12 ,ErrStr)
      Return -1
   End If
   
   If Transaction = 0 Then
      'Dim rr As Long =
      ''Print "影响行数=" & rr
      'Function = rr
   Else
      Transaction += 1
      
   End If
   ErrStr   = ""
   Function = mysql_affected_rows(m_DB)
End Function
Function Class_MySql.AddItem(Table As WString ,nList As WString) As Long   '新增一条记录(与insert()相同)，成功返回插入的 ID
   Function = This.Insert(Table ,nList)
End Function
Function Class_MySql.AddItemUtf(Table_Utf8 As String ,nList_Utf8 As String) As Long   '新增一条记录(与insert()相同)，成功返回插入的 ID
   Function = This.InsertUtf(Table_Utf8 ,nList_Utf8)
End Function
Function Class_MySql.Update(Table As WString ,Cond As WString ,upList As WString) As Long    '更新记录，成功返回受影响的行数，失败返回 -1。
   Dim Table_Utf8  As String = wStrToUtf8(Table)
   Dim Cond_Utf8   As String = wStrToUtf8(Cond)
   Dim upList_Utf8 As String = wStrToUtf8(upList)
   Function = This.UpdateUtf(Table_Utf8 ,Cond_Utf8 ,upList_Utf8)
End Function
Function Class_MySql.UpdateUtf(Table_Utf8 As String ,Cond_Utf8 As String ,upList_Utf8 As String) As Long '更新记录，成功返回受影响的行数，失败返回 -1。
   Dim fp As FormControlsPro_TYPE ptr = GetFP()
   If fp = 0               Then ErrStr = "无初始化"     : This.Event_Send(12 ,ErrStr) : Return -1
   If fp->CtlData(0) = 0   Then ErrStr = "数据库未打开" : This.Event_Send(12 ,ErrStr) : Return -1
   If Len(Table_Utf8) = 0  Then ErrStr = "无表名"       : This.Event_Send(12 ,ErrStr) : Return -1 ' 无表名"
   If Len(Cond_Utf8) = 0   Then ErrStr = "无条件"       : This.Event_Send(12 ,ErrStr) : Return -1 ' "
   If Len(upList_Utf8) = 0 Then ErrStr = "无内容"       : This.Event_Send(12 ,ErrStr) : Return -1 ' "
   Dim Sql_Utf8 As String = "UPDATE " & Table_Utf8 & " SET " & upList_Utf8 & " WHERE " & Cond_Utf8
   Function = This.Exec(Sql_Utf8)
End Function
Function Class_MySql.DeleteItem(Table As WString, Cond As WString) As Long    '删除记录，成功返回受影响的行数，失败返回 -1。
   Function = This.DeleteItemUtf(wStrToUtf8(Table),wStrToUtf8(Cond))
End Function
Function Class_MySql.DeleteItemUtf(Table_Utf8 As String ,Cond_Utf8 As String) As Long
   Dim fp As FormControlsPro_TYPE ptr = GetFP()
   If fp = 0              Then ErrStr = "无初始化"     : This.Event_Send(12 ,ErrStr) : Return -1
   If fp->CtlData(0) = 0  Then ErrStr = "数据库未打开" : This.Event_Send(12 ,ErrStr) : Return -1
   If Len(Table_Utf8) = 0 Then ErrStr = "无表名"       : This.Event_Send(12 ,ErrStr) : Return -1 ' 无表名"
   If Len(Cond_Utf8) = 0  Then ErrStr = "无条件"       : This.Event_Send(12 ,ErrStr) : Return -1 ' "
   Dim Sql_Utf8 As String = "DELETE FROM  " & Table_Utf8 & " WHERE " & Cond_Utf8
   Function = This.Exec(Sql_Utf8)
   '("DELETE FROM test WHERE name='Jerry'")
   '("DELETE FROM test WHERE id IN('003','005'")
End Function
Function Class_MySql.Count(Table As WString ,Cond As WString = "") As Long '
   Function = This.CountUtf(wStrToUtf8(Table),wStrToUtf8(Cond))
End Function
Function Class_MySql.CountUtf(Table_Utf8 As String ,Cond_Utf8 As String = "") As Long
   Dim fp As FormControlsPro_TYPE ptr = GetFP()
   If fp = 0              Then ErrStr = "无初始化"     : This.Event_Send(12 ,ErrStr) : Return 0
   If fp->CtlData(0) = 0  Then ErrStr = "数据库未打开" : This.Event_Send(12 ,ErrStr) : Return 0
   If Len(Table_Utf8) = 0 Then ErrStr = "无表名"       : This.Event_Send(12 ,ErrStr) : Return 0 ' 无表名"
   Dim Sql_Utf8 As String = "SELECT count(*) As mcount FROM " & Table_Utf8
   If Len(Cond_Utf8) > 0 Then Sql_Utf8 &= " WHERE " & Cond_Utf8
   Dim rs_Utf8() As String
   EventsEn = 1
   If This.SqlFindOne(Sql_Utf8 ,rs_Utf8()) = 0 Then
      Function = 0
   Else
      Function = ValInt(rs_Utf8(0))
   End If
   EventsEn = 0
End Function
Function Class_MySql.Sum(Table As WString ,Cond As WString ,ColName As WString) As LongInt
   Function = This.SumUtf(wStrToUtf8(Table) ,wStrToUtf8(Cond),wStrToUtf8(ColName))
End Function
Function Class_MySql.SumUtf(Table_Utf8 As String ,Cond_Utf8 As String ,ColName_Utf8 As String) As LongInt
   Dim fp As FormControlsPro_TYPE Ptr = GetFP()
   If fp = 0              Then ErrStr = "无初始化"     : This.Event_Send(12 ,ErrStr) : Return 0
   If fp->CtlData(0) = 0  Then ErrStr = "数据库未打开" : This.Event_Send(12 ,ErrStr) : Return 0
   If Len(Table_Utf8) = 0 Then ErrStr = "无表名"       : This.Event_Send(12 ,ErrStr) : Return 0 ' 无表名"
   Dim Sql_Utf8 As String = "SELECT sum(" & ColName_Utf8 & ") As mcount FROM " & Table_Utf8
   If Len(Cond_Utf8) > 0 Then Sql_Utf8 &= " WHERE " & Cond_Utf8
   Dim rs_Utf8() As String
   EventsEn = 1
   If This.SqlFindOne(Sql_Utf8 ,rs_Utf8()) = 0 Then
      Function = 0
   Else
      Function = ValLng(rs_Utf8(0))
   End If
   EventsEn = 0
End Function



Function Class_MySql.MaxID(Table As WString ,nField As WString ,Cond As WString = "") As Long '查找表中某列最大值，成功返回最大值，失败返回 FALSE。
   Function = This.MaxIDUtf(wStrToUtf8(Table) ,wStrToUtf8(nField) ,wStrToUtf8(Cond))
End Function
Function Class_MySql.MaxIDUtf(Table_Utf8 As String ,nField_Utf8 As String ,Cond_Utf8 As String = "") As Long
   Dim fp As FormControlsPro_TYPE ptr = GetFP()
   If fp = 0             Then ErrStr = "无初始化"     : This.Event_Send(12 ,ErrStr) : Return False
   If fp->CtlData(0) = 0 Then ErrStr = "数据库未打开" : This.Event_Send(12 ,ErrStr) : Return False
   Dim rs_Utf8() As String
   If Len(Table_Utf8) = 0  Then ErrStr = "无表名" : This.Event_Send(12 ,ErrStr) : Return 0 ' 无表名"
   If Len(nField_Utf8) = 0 Then ErrStr = "无字段" : This.Event_Send(12 ,ErrStr) : Return 0 ' "
   Dim Sql_Utf8 As String = "SELECT MAX(" & nField_Utf8 & ") As mid FROM " & Table_Utf8
   If Len(Cond_Utf8) > 0 Then Sql_Utf8 &= " WHERE " & Cond_Utf8
   EventsEn = 1
   If This.SqlFindOne(Sql_Utf8 ,rs_Utf8()) = 0 Then Return 0
   EventsEn = 0
   Function = ValInt(rs_Utf8(0))
End Function

Property Class_MySql.UserData(idx As Long) As Integer      '返回/设置用户数据，就是1个控件可以存放100个数值。
   If idx < 0 Or idx > 99 Then Return 0
   Dim fp As FormControlsPro_TYPE ptr = GetFP()
   If fp  Then
      Return fp->UserData(idx)
   End If   

End Property
Property Class_MySql.UserData(idx AS LONG, bValue As Integer)
   If idx < 0 Or idx > 99 Then Return 
   Dim fp As FormControlsPro_TYPE ptr = GetFP()
   If fp  Then
      fp->UserData(idx) = bValue
   End If    
End Property
Function Class_MySql.Ping() As Boolean
   Dim fp As FormControlsPro_TYPE Ptr = GetFP()
   If fp = 0 Then ErrStr = "无初始化" : This.Event_Send(12 ,ErrStr) : Return False
   Dim m_DB As MySql Ptr = Cast(Any Ptr ,fp->CtlData(0))
   If m_DB = 0 Then ErrStr = "数据库未打开" : This.Event_Send(12 ,ErrStr) : Return False
   Function = mysql_ping(m_DB) = 0
End Function
Function Class_MySql.Event_Send(code As Long ,Event_Data As String) As Long ' 发送事件
   If IsWindow(m_hWndForm) = 0 Then Return 0
   '产生事件 =================
   Dim nd As NMHDR
   nd.code     = code
   nd.hwndFrom = m_hWndForm
   nd.idFrom   = m_IDC
  Function = SendMessage(nd.hwndFrom ,WM_NOTIFY ,Cast(wParam ,@Event_Data) ,Cast(lParam ,@nd))
End Function






