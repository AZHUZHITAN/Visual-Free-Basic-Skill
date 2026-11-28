
#include Once "sqlite3.bi"



Type Class_SQLite3
   Private : 
   m_hWndForm  As hWnd   '控件句柄
   m_IDC       As Long   '控件IDC
   ErrStr      As String '输出错误信息
   Transaction As Long   '是否开启事务
   EventsEn    As Long   '<>0 时 为内部查询，不产生查询事件
   Declare Function GetFP() As FormControlsPro_TYPE Ptr '返回控件保存数据的指针（一般是类自己用）
   Declare Function Event_Send(code As Long, Event_Data As String) As Long ' 发送事件
   Public : 
   Declare Property hWndForm() As .hWnd '返回/设置控件所在的窗口句柄，主要用于多开同一个窗口后，要使用控件前，必须先指定控件所在的窗口句柄，才能正常使用控件。
   Declare Property hWndForm(ByVal hWndParent As .hWnd) '获取控件所在的窗口句柄（父窗口）
   Declare Property IDC() As Long '返回/设置控件IDC，控件标识符，1个窗口里每个控件IDC都是唯一的，包括控件数组。（不可随意修改，系统自动处理）
   Declare Property IDC(NewIDC As Long)
   Declare Property Tag() As StringW '存储程序所需的附加数据。
   Declare Property Tag(sText As Wstring)
   
   Declare Function Open(sFileName As Wstring, Password As Wstring = "") As BOOLEAN '打开数据库，成功返回True 失败为False ，失败错误信息看 .ErrMsg {=.True.False}
   Declare Function MemOpen(sFileName As Wstring = "", Password As Wstring = "", Synchronization As Boolean = 0) As Boolean '打开数据库，并且全部加载到内存中，成为内存数据库，无文件时表示纯内存，将会无法保存数据，成功返回True 失败为False ，失败错误信息看 .ErrMsg {=.True.False}{3.True.False}
   Declare Function MemSave() As Boolean '把内存数据库保存回文件中，成功返回True 失败为False ，失败错误信息看 .ErrMsg {=.True.False}
   Declare Function Find(Table As Wstring, Cond As Wstring, rs_Utf8() As String, Col As Wstring = "*", Orderby As Wstring = "", Page As Long = 1, Pagesize As Long = 0) As Long '查询数据库，成功返回二维数组（多条记录）行数，失败返回 0 , rs()是utf8编码，rs(0,*)是列表名称 rs(1--*,*)是数据
   Declare Function FindUtf(Table_Utf8 As String, Cond_Utf8 As String, rs_Utf8() As String, Col_Utf8 As String = "*", Orderby_Utf8 As String = "", Page As Long = 1, Pagesize As Long = 0) As Long '查询数据库(UTF8字符版)，成功返回二维数组（多条记录）行数，失败返回 0 , rs()是utf8编码，rs(0,*)是列表名称 rs(1--*,*)是数据
   Declare Function FindByte(Table As Wstring, Cond As Wstring, rs_Utf8() As String, Col As Wstring = "*", Orderby As Wstring = "", Page As Long = 1, Pagesize As Long = 0) As Long '查询数据库(2进制)，成功返回二维数组（多条记录）行数，失败返回 0
   Declare Function FindByteUtf(Table_Utf8 As String, Cond_Utf8 As String, rs_Utf8() As String, Col_Utf8 As String = "*", Orderby_Utf8 As String = "", Page As Long = 1, Pagesize As Long = 0) As Long '查询数据库(2进制)，成功返回二维数组（多条记录）行数，失败返回 0
   Declare Function FindOne(Table As Wstring, Cond As Wstring, rs_Utf8() As String, Col As Wstring = "*", Orderby As Wstring = "") As Long '查询数据库，成功返回一维数组（一条记录)的字段个数，失败返回 0
   Declare Function FindOneUtf(Table_Utf8 As String, Cond_Utf8 As String, rs_Utf8() As String, Col_Utf8 As String = "*", Orderby_Utf8 As String = "") As Long '查询数据库(UTF8字符版)，成功返回一维数组（一条记录)的字段个数，失败返回 0
   Declare Function FindOneByte(Table As Wstring, Cond As Wstring, rs_Utf8() As String, Col As Wstring = "*", Orderby As Wstring = "") As Long '查询数据库(2进制)，成功返回一维数组（一条记录)的字段个数，失败返回 0
   Declare Function FindOneByteUtf(Table_Utf8 As String, Cond_Utf8 As String, rs_Utf8() As String, Col_Utf8 As String = "*", Orderby_Utf8 As String = "") As Long '查询数据库(2进制)，成功返回一维数组（一条记录)的字段个数，失败返回 0
   Declare Function FindOnly(Table As Wstring, Cond As Wstring, Col As Wstring = "*", Orderby As Wstring = "") As String '查询数据库，成功返回一条记录的第一个字段，失败返回空字符，如果是字符返回是UTF8字符。
   Declare Function FindOnlyUtf(Table_Utf8 As String, Cond_Utf8 As String, Col_Utf8 As String = "*", Orderby_Utf8 As String = "") As String '查询数据库，成功返回一条记录的第一个字段，失败返回空字符，如果是字符返回是UTF8字符。
   Declare Function FindOnlyByte(Table As Wstring, Cond As Wstring, Col As Wstring = "*", Orderby As Wstring = "") As String '查询数据库，成功返回一条记录的第一个字段(2进制数据)，失败返回空字符。
   Declare Function FindOnlyByteUtf(Table_Utf8 As String, Cond_Utf8 As String, Col_Utf8 As String = "*", Orderby_Utf8 As String = "") As String '查询数据库，成功返回一条记录的第一个字段(2进制数据)，失败返回空字符
   Declare Function Insert(Table As Wstring, nList As Wstring) As LongInt '插入一条记录，成功返回插入的 ID，失败返回 FALSE。
   Declare Function InsertUtf(Table_Utf8 As String, nList_Utf8 As String) As LongInt        '插入一条记录(UTF8字符版)，成功返回插入的 ID，失败返回 FALSE。
   Declare Function AddItem(Table As Wstring, nList As Wstring)           As LongInt        '新增一条记录(与insert()相同)，成功返回插入的 ID，失败返回 FALSE。
   Declare Function AddItemUtf(Table_Utf8 As String, nList_Utf8 As String)       As LongInt '新增一条记录(UTF8字符版)，成功返回插入的 ID，失败返回 FALSE。
   Declare Function Update(Table As Wstring, Cond As Wstring, upList As Wstring) As Long '更新记录，成功返回受影响的行数，失败返回 -1。
   Declare Function UpdateUtf(Table_Utf8 As String, Cond_Utf8 As String, upList_Utf8 As String) As Long '更新记录(UTF8字符版)，成功返回受影响的行数，失败返回 -1。
   Declare Function UpdateText(Table As Wstring, Cond As Wstring, ColName As Wstring, Text_Utf8 As String) As Long '写入 大文本字符，成功返回受影响的行数，失败返回 -1。
   Declare Function UpdateTextUtf(Table_Utf8 As String, Cond_Utf8 As String, ColName_Utf8 As String, Text_Utf8 As String) As Long '写入 大文本字符，成功返回受影响的行数，失败返回 -1。
   Declare Function UpdateByte(Table As Wstring, Cond As Wstring, ColName As Wstring, nByte As Any Ptr, nLen As Long)     As Long '写入2进制数据，成功返回受影响的行数，失败返回 -1。
   Declare Function UpdateByteUtf(Table_Utf8 As String, Cond_Utf8 As String, ColName_Utf8 As String, nByte As Any Ptr, nLen As Long) As Long '写入2进制数据，成功返回受影响的行数，失败返回 -1。
   Declare Function DeleteItem(Table As Wstring, Cond As Wstring) As Long '删除记录，成功返回受影响的行数，失败返回 -1。
   Declare Function DeleteItemUtf(Table_Utf8 As String, Cond_Utf8 As String) As Long '删除记录，成功返回受影响的行数，失败返回 -1。
   Declare Function Count(Table As Wstring, Cond As Wstring = "") As Long '统计满足条件的行数，无条件返回全部行数，成功返回总行数，失败返回 0。
   Declare Function CountUtf(Table_Utf8 As String, Cond_Utf8 As String = "")   As Long    '统计满足条件的行数，无条件返回全部行数，成功返回总行数，失败返回 0。
   Declare Function Sum(Table As Wstring, Cond As Wstring, ColName As Wstring) As LongInt '获取ColName字段值的总和，ColName 需要是数值字段
   Declare Function SumUtf(Table_Utf8 As String, Cond_Utf8 As String, ColName_Utf8 As String) As LongInt '获取ColName字段值的总和，ColName 需要是数值字段
   Declare Function MaxID(Table As Wstring, nField As Wstring, Cond As Wstring = "") As Long '查找表中某列最大值，成功返回最大值，失败返回 0。
   Declare Function MaxIDUtf(Table_Utf8 As String, nField_Utf8 As String, Cond_Utf8 As String = "") As Long '查找表中某列最大值，成功返回最大值，失败返回 0。
   
   Declare Function INIgetKey(lSection As Wstring, lKeyName As Wstring, lDefault As Wstring = "") As StringW '读取配置，用数据库保存软件配置，类似INI文件读取配置值。
   Declare Function INIsetKey(lSection As Wstring, lKeyName As Wstring, nValue As Wstring)        As BOOLEAN '保存配置，用数据库保存软件配置，类似INI文件保存配置值，值为空时删除此记录，成功返回True，失败返回 FALSE。
   
   Declare Function Exec(Sql_Utf8 As String) As Long '执行一条 SQL，成功返回受影响的行数，失败返回 -1。
   
   Declare Function SqlFind(Sql_Utf8 As String, rs_Utf8() As String)    As Long '通过 SQL 的方式查询满足条件的记录，字符全是UTF8编码，成功返回rs_Utf8()（包含多条记录二维数组）的行数，失败返回 0 。rs()是utf8编码，rs(0,*)是列表名称 rs(1--*,*)是数据
   Declare Function SqlFindOne(Sql_Utf8 As String, rs_Utf8() As String) As Long '通过 SQL 的方式查询一行记录，字符全是UTF8编码，成功返回一维数组（一条记录)的字段个数，失败返回 0 。
   Declare Function CreateTable(Table As Wstring)        As Long '创建1张表（默认添加 ID 主键字段），失败返回 -1
   Declare Function CreateTableUtf(Table_Utf8 As String) As Long '创建1张表（默认添加 ID 主键字段），失败返回 -1
   Declare Function CreateIndex(Table As Wstring, IndexName As Wstring, FieldList As Wstring, Unique As Boolean = 0) As Long '创建索引，索引提高查询速度非常明显，同时降低了更新与插入数据速度。 失败返回 -1  {3.True.False}
   Declare Function CreateIndexUtf(Table_Utf8 As String, IndexName_Utf8 As String, FieldList_Utf8 As String, Unique As Boolean = 0) As Long '创建索引，索引提高查询速度非常明显，同时降低了更新与插入数据速度。 失败返回 -1  {4.True.False}
   Declare Function AddField(Table As Wstring, nField As Wstring, nType As Wstring, default As Wstring = "", nNull As Boolean = True )  As Long '新增字段，失败返回 -1 {3."INTEGER" 有符号整形，根据值的大小以1、2、3、4、6或8字节存放."REAL" 浮点型值，以8字节IEEE浮点数存放."TEXT" 字符串."BLOB" 二进制."NULL"}{5.True 允许值为空.False 必须有值}
   
   
   Declare Function Vacuum() As Long '对数据库文件重新整理，减少文件尺寸，避免数据臃肿，影响效率。失败返回 -1
   Declare Function GetSQLitePtr(Index As Long = 0) As sqlite3 Ptr '获取数据库指针，可以自己自己操作数据库。失败返回 0 ,Index=0 现在操作数据库 Index=1 文件数据库（当启用内存数据库时，1 对应文件，0 对应内存）
   
   
   Declare Sub TransactionBegin() '开始事务（用于批量执行SQL，提高SQL效率）
   Declare Function TransactionEnd() As Long             '执行并且结束事务，返回成功执行了多少条SQL（不包括事务SQL）
   Declare Function Version()        As String           'SQLite3 版本号，ANSI编码
   Declare Function ErrMsg()         As String           '输出错误信息，ANSI编码
   Declare Function SetKey(newkey As Wstring) As BOOLEAN '设置密码，无密码时清除密码 ，成功返回True 失败为False ，失败错误信息看 .ErrMsg {=.True.False}
   Declare Sub Close() '关闭数据库
   Declare Property UserData(idx As Long) As Integer '返回/设置用户数据，idx索引号，范围为0至99。就是1个控件可以存放100个数值。
   Declare Property UserData(idx As Long, bValue As Integer)
End Type

Function Class_SQLite3.GetFP() As FormControlsPro_TYPE Ptr '返回自己控件的指针
   Dim fp As FormControlsPro_TYPE ptr = vfb_Get_Control_Ptr(m_hWndForm)
   While fp
      If fp->IDC = m_IDC Then Return fp      
      fp = fp->VrControls
   Wend

End Function
Property Class_SQLite3.hWndForm() As .hWnd         '返回/设置控件所在的窗口句柄
      Return m_hWndForm
End Property
Property Class_SQLite3.hWndForm(ByVal hWndParent As .hWnd)
   m_hWndForm = hWndParent
End Property
Property Class_SQLite3.IDC() As Long                  '返回/设置两次调用 Timer 控件的 Timer 事件间隔的毫秒数。
   Return m_IDC
End Property
Property Class_SQLite3.IDC(ByVal NewIDC As Long)
   m_IDC  =NewIDC
End Property
Property Class_SQLite3.Tag() As StringW 
   Dim fp As FormControlsPro_TYPE ptr = GetFP()
   if fp then
      Return fp->Tag
   End If
End Property
Property Class_SQLite3.Tag(sText As WString )
   Dim fp As FormControlsPro_TYPE ptr = GetFP()
   if fp then
      fp->Tag = sText
   End If
End Property

Function Class_SQLite3.Open(sFileName As WString ,Password As WString = "") As BOOLEAN
   Dim fp As FormControlsPro_TYPE Ptr = GetFP()
   If fp = 0 Then ErrStr = "无初始化" : This.Event_Send(12 ,ErrStr) : Return False
   
   If fp->CtlData(0) Then sqlite3_close(Cast(Any Ptr ,fp->CtlData(0)))
   fp->CtlData(0) = 0
   If fp->CtlData(1) Then sqlite3_close(Cast(Any Ptr ,fp->CtlData(1)))
   fp->CtlData(1) = 0
   If Len(sFileName) = 0 Then
      ErrStr = "无文件" : This.Event_Send(12 ,ErrStr)
      Return False
   End If
   Dim r As Long ,sFileName_Utf8 As String = wStrToUtf8(sFileName)
   r = sqlite3_open(StrPtr(sFileName_Utf8) ,Cast(Any Ptr ,@fp->CtlData(0)))
   If r Then '出错
      ErrStr = *sqlite3_errmsg(Cast(Any Ptr ,fp->CtlData(0)))
      ErrStr = Utf8toStr(ErrStr) : This.Event_Send(12 ,ErrStr)
      sqlite3_close(Cast(Any Ptr ,fp->CtlData(0)))
      Return False
   End If
   If Len(Password) Then '有密码
      Dim Password_Utf8 As String = wStrToUtf8(Password)
      If sqlite3_key(Cast(Any Ptr ,fp->CtlData(0)) ,StrPtr(Password_Utf8) ,Len(Password_Utf8)) Then
         ErrStr =  *sqlite3_errmsg(Cast(Any Ptr ,fp->CtlData(0))) 
         ErrStr = Utf8toStr(ErrStr) : This.Event_Send(12 ,ErrStr)
         sqlite3_close(Cast(Any Ptr ,fp->CtlData(0)))
         Return False
      End If
   End If
   '检查密码是不是正确
   Dim rs() as String
   EventsEn = 1
   If SqlFind("PRAGMA database_list" ,rs()) Then
      if UBound(rs) = -1 or UBound(rs ,2) = -1 Then
         ErrStr = "密码出错或非数据库" : This.Event_Send(12 ,ErrStr)
         sqlite3_close(Cast(Any Ptr ,fp->CtlData(0)))
         Return False
      End If
   Else
      ErrStr =  *sqlite3_errmsg(Cast(Any Ptr ,fp->CtlData(0))) 
      ErrStr = Utf8toStr(ErrStr) : This.Event_Send(12 ,ErrStr)
      sqlite3_close(Cast(Any Ptr ,fp->CtlData(0)))
      Return False
   End If
   EventsEn = 0
   ErrStr   = "" ' 无错误
   
   Function = True
End Function
Function Class_SQLite3.MemOpen(sFileName As WString ,Password As WString = "" ,Synchronization As Boolean = 0) As Boolean
   Dim fp As FormControlsPro_TYPE ptr = GetFP()
   If fp = 0              Then ErrStr    = "无初始化" :This.Event_Send(12,ErrStr) : Return False

   If fp->CtlData(0) Then sqlite3_close(Cast(Any Ptr, fp->CtlData(0)) )
   fp->CtlData(0)= 0
   If fp->CtlData(1) Then sqlite3_close(Cast(Any Ptr, fp->CtlData(1)) )
   fp->CtlData(1)= 0
   fp->CtlData(2) = 0
   
   'If Len( sFileName) = 0 Then
   '   ErrStr = StrToUtf8("无文件")
   '   Return False
   'End If
   Dim r As Long ,sFileName_Utf8 As String = wStrToUtf8(sFileName)
   r = sqlite3_open(":memory:" ,Cast(Any Ptr, @fp->CtlData(0)))
   
   If r Then '出错
      ErrStr = *sqlite3_errmsg(Cast(Any Ptr ,fp->CtlData(0)))
      ErrStr = Utf8toStr(ErrStr) : This.Event_Send(12 ,ErrStr)
      sqlite3_close(Cast(Any Ptr, fp->CtlData(0)))
      Return False
   End If
   Dim pFile As sqlite3 Ptr
   if Len(sFileName_Utf8) Then
      r = sqlite3_open(StrPtr(sFileName_Utf8) ,Cast(Any Ptr, @fp->CtlData(1)))
      If r Then '出错
         ErrStr = *sqlite3_errmsg(Cast(Any Ptr ,fp->CtlData(1)))
         ErrStr = Utf8toStr(ErrStr) : This.Event_Send(12 ,ErrStr)
         sqlite3_close(Cast(Any Ptr, fp->CtlData(0)))
         sqlite3_close(Cast(Any Ptr, fp->CtlData(1)))
         Return False
      End If
      If Password Then '有密码
         Dim Password_Utf8 As String = wStrToUtf8(Password)
         If sqlite3_key(Cast(Any Ptr, fp->CtlData(1)) ,StrPtr(Password_Utf8) ,Len(Password_Utf8)) Then
            ErrStr = *sqlite3_errmsg(Cast(Any Ptr ,fp->CtlData(1)))
            ErrStr = Utf8toStr(ErrStr) : This.Event_Send(12 ,ErrStr)
            sqlite3_close(Cast(Any Ptr, fp->CtlData(0)))
            sqlite3_close(Cast(Any Ptr, fp->CtlData(1)))
            Return False
         End If
      End If
      '检查密码是不是正确
      Dim rs() as String
      EventsEn = 1
      If SqlFind("PRAGMA database_list" ,rs()) Then
         if UBound(rs) = -1 or UBound(rs ,2) = -1 Then
            ErrStr = "密码出错或非数据库":This.Event_Send(12,ErrStr) 
            sqlite3_close(Cast(Any Ptr, fp->CtlData(0)))
            sqlite3_close(Cast(Any Ptr, fp->CtlData(1)))
            Return False
         End if
      Else
         ErrStr = *sqlite3_errmsg(Cast(Any Ptr ,fp->CtlData(0)))
         ErrStr = Utf8toStr(ErrStr) : This.Event_Send(12 ,ErrStr)
         sqlite3_close(Cast(Any Ptr, fp->CtlData(0)))
         sqlite3_close(Cast(Any Ptr, fp->CtlData(1)))
         Return False
      End If
      EventsEn = 0
      Dim pBackup As sqlite3_backup Ptr = sqlite3_backup_init(Cast(Any Ptr, fp->CtlData(0)) ,"main" ,Cast(Any Ptr, fp->CtlData(1)) ,"main")
      If pBackup Then
         sqlite3_backup_step(pBackup , -1)
         sqlite3_backup_finish(pBackup)
      Else
         ErrStr = *sqlite3_errmsg(Cast(Any Ptr ,fp->CtlData(0))) 
         ErrStr = Utf8toStr(ErrStr) : This.Event_Send(12 ,ErrStr)
         sqlite3_close(Cast(Any Ptr, fp->CtlData(0)))
         sqlite3_close(Cast(Any Ptr, fp->CtlData(1)))
         Return False
      End If
      fp->CtlData(2) = Cast(Integer ,Synchronization)
   End If
   
   ErrStr   = "" ' 无错误
   Function = True
End Function

Function Class_SQLite3.MemSave() As Boolean
   Dim fp As FormControlsPro_TYPE ptr = GetFP()
   If fp = 0 Then ErrStr = "无初始化":This.Event_Send(12,ErrStr)  : Return False

   If fp->CtlData(0) = 0 Then ErrStr = "数据库未打开":This.Event_Send(12,ErrStr)  : Return False
   If fp->CtlData(1) = 0 Then ErrStr = "无内存数据库":This.Event_Send(12,ErrStr) : Return False
   
   Dim r As Long
   Dim pBackup As sqlite3_backup Ptr = sqlite3_backup_init(Cast(Any Ptr, fp->CtlData(1)), "main", Cast(Any Ptr, fp->CtlData(0)), "main")
   If pBackup Then
      sqlite3_backup_step(pBackup, -1)
      sqlite3_backup_finish(pBackup)
   Else
      ErrStr = *sqlite3_errmsg(Cast(Any Ptr ,fp->CtlData(1)))
      ErrStr = Utf8toStr(ErrStr) : This.Event_Send(12 ,ErrStr)
      Return False      
   End If
   ErrStr = "" ' 无错误
   Function = True
End Function
Sub Class_SQLite3.Close()
   Dim fp As FormControlsPro_TYPE ptr = GetFP()
   If fp = 0 Then ErrStr = "无初始化":This.Event_Send(12,ErrStr)  : Return
   ErrStr = "" ' 无错误"
   If fp->CtlData(0) Then
      sqlite3_close(Cast(Any Ptr, fp->CtlData(0)))
        fp->CtlData(0) = 0
   End If
   If fp->CtlData(1) Then
      sqlite3_close(Cast(Any Ptr, fp->CtlData(1)))
       fp->CtlData(1) = 0
   End If
End Sub
Function Class_SQLite3.GetSQLitePtr(Index As Long =0) As sqlite3 Ptr
   Dim fp As FormControlsPro_TYPE Ptr = GetFP()
   If fp = 0 Then ErrStr = "无初始化":This.Event_Send(12,ErrStr)  : Return 0
   ErrStr = "" ' 无错误"
   If Index<0 Or Index>1 Then  ErrStr = "索引错误":This.Event_Send(12,ErrStr)  : Return 0
   Function =Cast(Any Ptr, fp->CtlData(Index))
End Function
Function Class_SQLite3.ErrMsg() As String
        Function = ErrStr
End Function
Function Class_SQLite3.Version() As String                                             '版本号
  Function = *sqlite3_libversion()
End Function

Function Class_SQLite3.SetKey(newkey As WString) As Boolean   '设置密码，如果为空，取消密码
   Dim fp As FormControlsPro_TYPE ptr = GetFP()
   If fp = 0 Then ErrStr = "无初始化":This.Event_Send(12,ErrStr)  : Return False

   Dim m_DB As sqlite3 Ptr = Cast(Any Ptr, fp->CtlData(0))
   If m_DB = NULL Then ErrStr = "数据库未打开":This.Event_Send(12,ErrStr)  : Return False
   ErrStr = "" ' 无错误"
   If Len(newkey) = 0 Then
      If sqlite3_rekey(m_DB, NULL, 0) Then
         ErrStr = *sqlite3_errmsg(m_DB)
         ErrStr = Utf8toStr(ErrStr) : This.Event_Send(12 ,ErrStr)
         Return False
      Else
         If fp->CtlData(1) <> 0 And fp->CtlData(2) <> 0 Then sqlite3_rekey(Cast(Any Ptr, fp->CtlData(1)), NULL, 0)
         Return True
      End If
   Else
      Dim snewkey  As String = wStrToUtf8(newkey)
      If sqlite3_rekey(m_DB, StrPtr(snewkey), Len(snewkey)) Then
         ErrStr = *sqlite3_errmsg(m_DB)
         ErrStr = Utf8toStr(ErrStr) : This.Event_Send(12 ,ErrStr)
         Return False
      Else
         If fp->CtlData(1) <> 0 And fp->CtlData(2) <> 0 Then sqlite3_rekey(Cast(Any Ptr, fp->CtlData(1)), StrPtr(snewkey), Len(snewkey))
         Return True
      End If
   End If
   
End Function

Function Class_SQLite3.SqlFind(Sql_Utf8 As String, rs() As String) As Long
   Dim fp As FormControlsPro_TYPE Ptr = GetFP()
   If fp = 0 Then ErrStr = "无初始化":This.Event_Send(12,ErrStr)  : Return 0
   Dim m_DB As sqlite3 Ptr = Cast(Any Ptr, fp->CtlData(0))
   If m_DB = NULL Then ErrStr = "数据库未打开":This.Event_Send(12,ErrStr)  : Return 0
   If This.Event_Send(11 ,Sql_Utf8) <> 0 Then Return 0
   '获取字段类型---------------------------------------------------------------------------------
   Dim ppStmt As sqlite3_stmt Ptr, pzTail As ZString Ptr
   'PrintA "准备执行SQL=" & Sql_Utf8
   Dim rr As Long = sqlite3_prepare(m_DB, StrPtr(Sql_Utf8), -1, @ppStmt, @pzTail) ' 准备执行SQL
   'PrintA "rr=" & rr, "ppStmt=" & ppStmt
   Dim As Long u,i
   If ppStmt = 0 Then
      ErrStr = *sqlite3_errmsg(m_DB)
      ErrStr = Utf8toStr(ErrStr) : This.Event_Send(12 ,ErrStr)
      Return 0
   End If
   u = sqlite3_column_count(ppStmt) '根据select语句的对象，获取结果集中的字段数量，只有select才有，其它为0。
   If u = 0 Then ErrStr = "非查询语句":This.Event_Send(12,ErrStr)  : Return 0
   'PrintA "字段数=" & u
   
   '查询内容----------------------------------------------------------------------------------------------
   Dim lpTable As ZString Ptr Ptr ' 返回给定表的数组指针（从列名称）
   Dim nRows As long         ' 返回的记录集的行数
   Dim nColumns As long         ' 返回的记录集的列数
   Dim iFields As Integer         ' 返回表返回的字段数
   Dim iRow As Integer
   Dim iCol As Integer
   Dim lpErrorSz As ZString Ptr         ' 错误信息
   'Dim pp As Function(pi As Long, ci As Long, nData As ZString Ptr, siz As Long, Rows As Long, Columns As Long, ppStmt As sqlite3_stmt Ptr) As Long = m_FindRsProc
   If sqlite3_get_table(m_DB, StrPtr(Sql_Utf8), @lpTable, @nRows, @nColumns, @lpErrorSz) = 0 Then '成功
      'PrintA "nRows=" & nRows, "nColumns=" & nColumns, "lpTable=" & lpTable
      If nRows = 0  Or nColumns = 0 Then   ' 
         ErrStr = "无记录" : This.Event_Send(12, ErrStr) 
         'PrintA ErrStr 
      Else
         iFields = ((nRows + 1) * nColumns) -1
         ReDim rs(nRows, nColumns -1)
         'PrintA UBound(rs), UBound(rs, 2)
         If UBound(rs) > 0 Then
            Dim r As Long
            For i = 0 To iFields
               if iCol = 0 Then
                  'If m_FindRsProc<>0 And EventsEn = 0 Then
                  '   r = pp(iRow, iCol, lpTable[i], Len( *lpTable[i]), nRows, u, ppStmt)
                  'Else
                     r = 0
                  'End If
               End if
               if r = 2 Then Exit For
               if r <> 1 Then
                  rs(iRow, iCol) = *lpTable[i]  '因为文本是 UTF8 的
               End If
               iCol += 1 : If iCol = nColumns Then iCol = 0
               If (i + 1) Mod nColumns = 0 Then iRow += 1
            Next i
            ErrStr = ""
            If Transaction Then Transaction += 1
         Else
            nRows = 0
            ErrStr = "返回数组被锁，无法使用 ReDim":This.Event_Send(12,ErrStr)  ' "
         End If
         
      End If
   Else
      nRows = 0
      ErrStr = *sqlite3_errmsg(m_DB)
      ErrStr = Utf8toStr(ErrStr) : This.Event_Send(12 ,ErrStr)
   End If
   sqlite3_finalize(ppStmt) '释放
   'declare sub sqlite3_free_table(byval result as zstring ptr ptr)
   sqlite3_free_table lpTable '不论数据库查询是否成功，都释放 char** 查询结果
   Function = nRows
End Function
Function Class_SQLite3.SqlFindOne(Sql_Utf8 As String, rs() As String) As Long
   Dim fp As FormControlsPro_TYPE ptr = GetFP()
   If fp = 0 Then ErrStr = "无初始化":This.Event_Send(12,ErrStr)  : Return 0
   Dim m_DB As sqlite3 Ptr = Cast(Any Ptr, fp->CtlData(0))
   If m_DB = NULL Then ErrStr = "数据库未打开":This.Event_Send(12,ErrStr)  : Return 0
   If This.Event_Send(11 ,Sql_Utf8) <> 0 Then Return 0
   '获取字段类型---------------------------------------------------------------------------------
   Dim ppStmt As sqlite3_stmt Ptr, pzTail As ZString Ptr
   Dim rr As Long = sqlite3_prepare(m_DB, StrPtr(Sql_Utf8), -1, @ppStmt, @pzTail) ' 准备执行SQL
   Dim As Long i
   If ppStmt = 0 Then
      ErrStr = *sqlite3_errmsg(m_DB)
      ErrStr = Utf8toStr(ErrStr) : This.Event_Send(12 ,ErrStr)
      Return 0
   End If
 
   '查询内容----------------------------------------------------------------------------------------------
   Dim lpTable As ZString Ptr Ptr ' 返回给定表的数组指针（从列名称）
   Dim nRows As Long         ' 返回的记录集的行数
   Dim nColumns As Long         ' 返回的记录集的列数
   Dim iFields As Integer         ' 返回表返回的字段数
   Dim iRow As Integer
   Dim iCol As Integer
   Dim lpErrorSz As ZString Ptr         ' 错误信息
   'Dim pp As Function(pi As Long, ci As Long, nData As ZString Ptr, siz As Long, Rows As Long, Columns As Long, ppStmt As sqlite3_stmt Ptr) As Long = m_FindRsProc
   If sqlite3_get_table(m_DB, StrPtr(Sql_Utf8), @lpTable, @nRows, @nColumns, @lpErrorSz) = 0 Then '成功
      If nColumns = 0 Then
         ErrStr = "无记录" :This.Event_Send(12,ErrStr)  ' "
      Else
         iFields = ((nRows + 1) * nColumns) -1
         ReDim rs(nColumns -1)
         If UBound(rs) > -1 Then
            Dim r As Long
            For i = nColumns To iFields
               'if m_FindRsProc<>0 and EventsEn = 0  Then
               '   r = pp(1, iCol, lpTable[i], Len( *lpTable[i]), 1, nColumns, ppStmt)
               'Else
                  r = 0
               'End If
               if r = 2 Then Exit For
               if r <> 1 Then
                  rs(iCol) = *lpTable[i]
               End If
               iCol += 1 : If iCol = nColumns Then iCol = 0
               If (i + 1) Mod nColumns = 0 Then iRow += 1
            Next i
            ErrStr = ""
            If Transaction Then Transaction += 1
         Else
            nColumns = 0
            ErrStr = "返回数组被锁，无法使用 ReDim":This.Event_Send(12,ErrStr)   '
         End If
      End If
   Else
      nColumns = 0
      ErrStr = *sqlite3_errmsg(m_DB)
      ErrStr = Utf8toStr(ErrStr) : This.Event_Send(12 ,ErrStr)
   End If
   'declare sub sqlite3_free_table(byval result as zstring ptr ptr)
   sqlite3_finalize(ppStmt) '释放
   sqlite3_free_table lpTable  '不论数据库查询是否成功，都释放 char** 查询结果
   Function = nColumns
   
End Function
Function Class_SQLite3.Find(Table As WString ,Cond As WString ,rs() As String ,Col As WString = "*" ,Orderby As WString = "" ,Page As Long = 1 ,Pagesize As Long = 0) As Long
   Dim fp As FormControlsPro_TYPE ptr = GetFP()
   If fp = 0              Then ErrStr = "无初始化" :This.Event_Send(12,ErrStr)     : Return 0
   Dim m_DB As sqlite3 Ptr = Cast(Any Ptr, fp->CtlData(0))
   If m_DB = NULL    Then ErrStr = "数据库未打开":This.Event_Send(12,ErrStr)  : Return 0
   If Len(Table) = 0 Then ErrStr = "无表名" :This.Event_Send(12,ErrStr)       : Return 0 ' 无表名"
   Dim Col_Utf8 As String = wStrToUtf8(Col)
   Dim Sql_Utf8 As String = "SELECT " & Col_Utf8 & " FROM " & wStrToUtf8(Table)
   
   If Len(Cond)    Then Sql_Utf8 &= " WHERE "    & wStrToUtf8(Cond)
   If Len(Orderby) Then Sql_Utf8 &= " ORDER BY " & wStrToUtf8(Orderby)
   If Pagesize > 0 Then
      Dim n As Long = (Page -1) * Pagesize
      Sql_Utf8 &= " LIMIT " & n & "," & Pagesize
   End If
   '   Print "Find=" & Sql_Utf8
   
   Function = SqlFind(Sql_Utf8 ,rs())
End Function
Function Class_SQLite3.FindUtf(Table_Utf8 As String, Cond_Utf8 As String, rs_Utf8() As String, Col_Utf8 As String = "*", Orderby_Utf8 As String = "", Page As Long = 1, Pagesize As Long = 0) As Long
   Dim fp As FormControlsPro_TYPE ptr = GetFP()
   If fp = 0 Then ErrStr = "无初始化" : This.Event_Send(12, ErrStr) : Return 0
   Dim m_DB As sqlite3 Ptr = Cast(Any Ptr, fp->CtlData(0))
   If m_DB = NULL         Then ErrStr = "数据库未打开" : This.Event_Send(12, ErrStr) : Return 0
   If Len(Table_Utf8) = 0 Then ErrStr = "无表名"       : This.Event_Send(12, ErrStr) : Return 0 ' 无表名"
   Dim Sql_Utf8 As String = "SELECT " & Col_Utf8 & " FROM " & Table_Utf8
   
   If len(Cond_Utf8)    Then Sql_Utf8 &= " WHERE "    & Cond_Utf8
   If len(Orderby_Utf8) Then Sql_Utf8 &= " ORDER BY " & Orderby_Utf8
   If Pagesize > 0 Then
      Dim n As Long = (Page -1) * Pagesize
      Sql_Utf8 &= " LIMIT " & n & "," & Pagesize
   End If
   
   Function = SqlFind(Sql_Utf8, rs_Utf8())
End Function
Function Class_SQLite3.FindByte(Table As WString ,Cond As WString ,rs() As String ,Col As WString = "*" ,Orderby As WString = "" ,Page As Long = 1 ,Pagesize As Long = 0) As Long
   Function = This.FindByteUtf(wStrToUtf8(Table),wStrToUtf8(Cond),rs(),wStrToUtf8(Col),wStrToUtf8(Orderby),Page,Pagesize)
End Function
Function Class_SQLite3.FindByteUtf(Table_Utf8 As String ,Cond_Utf8 As String ,rs_Utf8() As String ,Col_Utf8 As String = "*" ,Orderby_Utf8 As String = "" ,Page As Long = 1 ,Pagesize As Long = 0) As Long
   Dim fp As FormControlsPro_TYPE ptr = GetFP()
   If fp = 0              Then ErrStr = "无初始化":This.Event_Send(12,ErrStr)      : Return 0
   Dim m_DB As sqlite3 Ptr = Cast(Any Ptr, fp->CtlData(0))
   If m_DB = NULL         Then ErrStr = "数据库未打开":This.Event_Send(12,ErrStr)  : Return 0
   If Len(Table_Utf8) = 0 Then ErrStr = "无表名":This.Event_Send(12,ErrStr)        : Return 0 ' 无表名"
   Dim Sql_Utf8 As String = "SELECT " & Col_Utf8 & " FROM " & Table_Utf8
   If Len(Cond_Utf8)    Then Sql_Utf8 &= " WHERE "    & Cond_Utf8
   If Len(Orderby_Utf8) Then Sql_Utf8 &= " ORDER BY " & Orderby_Utf8
   If Pagesize > 0 Then
      Dim n As Long = (Page -1) * Pagesize
      Sql_Utf8 &= " LIMIT " & n & "," & Pagesize
   End If
   '   Print "Find=" & Sql_Utf8,m_DB
   Dim ppStmt As sqlite3_stmt Ptr ,pzTail As ZString Ptr
   Dim rr     As Long = sqlite3_prepare(m_DB ,StrPtr(Sql_Utf8) , -1 ,@ppStmt ,@pzTail) ' 准备执行SQL
   
   Dim As Long u ,i ,yu ,yi
   If ppStmt = 0 Then
      ErrStr = *sqlite3_errmsg(m_DB)
      ErrStr = Utf8toStr(ErrStr) : This.Event_Send(12 ,ErrStr)
      Return 0
   End If
   
   u = sqlite3_column_count(ppStmt) '根据select语句的对象，获取结果集中的字段数量，只有select才有，其它为0。
   if u > 0 Then
      yu = This.CountUtf(Table_Utf8 ,Cond_Utf8)
      ReDim rs_Utf8(yu ,u -1)
      if UBound(rs_Utf8) = -1 Then
         ErrStr = "返回数组被锁，无法使用 ReDim":This.Event_Send(12,ErrStr)  ' "
         Return 0
      End if
      For i = 0 To u -1
         '返回值说明数据类型
         '1：SQLITE_INTEGER
         '2：SQLITE_FLOAT
         '3：SQLITE_TEXT
         '4：SQLITE_BLOB
         '5：SQLITE_NULL
         rs_Utf8(0 ,i) = *sqlite3_column_name(ppStmt ,i) '获取字段名称
         ''t=sqlite3_database_name( ppStmt, i )'获取数据库名称
         ''t=sqlite3_table_name( ppStmt, i )  '获取表的名称
      Next
      Dim value As Any Ptr
      Dim siz   As Long
      Dim r     As Long
      'Dim pp    As Function(pi As Long ,ci As Long ,nData As ZString Ptr ,siz As Long ,Rows As Long ,Columns As Long ,ppStmt As sqlite3_stmt Ptr) As Long = m_FindRsProc
      While (sqlite3_step(ppStmt) = SQLITE_ROW) '完成后退出
         yi += 1
         if yi > yu Then Exit While
         For i = 0 To u -1
            Select Case sqlite3_column_type(ppStmt ,i) '获取其声明时的类型。
                  'Case 1 '：SQLITE_INTEGER
                  'rs(yi, i) = Str(sqlite3_column_int(ppStmt, i))
                  'if m_FindRsProc<>0 and EventsEn = 0 Then
                  'r = pp(yi, i, yu, StrPtr(rs(yi, i)),Len(rs(yi, i)),yu,u,ppStmt)
                  'Else
                  'r = 0
                  'End if
                  'if r = 2 Then Exit While
                  'Case 2 '：SQLITE_FLOAT
               Case 1 ,2 ,3 '：SQLITE_TEXT
                  value = Cast(Any Ptr ,sqlite3_column_text(ppStmt ,i)) '数据指针
                  siz   = sqlite3_column_bytes(ppStmt ,i)               '数据长度
                  'if m_FindRsProc <> 0 and EventsEn = 0 Then
                  '   r = pp(yi ,i ,value ,siz ,yu ,u ,ppStmt)
                  'Else
                     r = 0
                  'End if
                  if r = 2 Then Exit While
                  if siz And r <> 1 Then
                     rs_Utf8(yi ,i) = String(siz ,0)
                     memcpy StrPtr(rs_Utf8(yi ,i)) ,value ,siz
                  End if
               Case 4 '：SQLITE_BLOB
                  value = Cast(Any Ptr ,sqlite3_column_blob(ppStmt ,i)) '数据指针
                  siz   = sqlite3_column_bytes(ppStmt ,i)               '数据长度
                  'if m_FindRsProc <> 0 and EventsEn = 0 Then
                  '   r = pp(yi ,i ,value ,siz ,yu ,u ,ppStmt)
                  'Else
                     r = 0
                  'End if
                  if r = 2 Then Exit While
                  if siz And r <> 1 Then
                     rs_Utf8(yi ,i) = String(siz ,0)
                     memcpy StrPtr(rs_Utf8(yi ,i)) ,value ,siz
                  End if
                  
               Case 5 '：SQLITE_NULL
            End Select
            
         Next
      Wend
      If Transaction Then Transaction += 1
   End if
   ErrStr = ""
   sqlite3_finalize(ppStmt) '释放
   Function = yu
End Function
Function Class_SQLite3.FindOneByte(Table As WString ,Cond As WString ,rs_Utf8() As String ,Col As WString = "*" ,Orderby As WString = "") As Long
   Function = This.FindOneByteUtf(wStrToUtf8(Table) ,wStrToUtf8(Cond) ,rs_Utf8() ,wStrToUtf8(Col) ,wStrToUtf8(Orderby))
End Function
Function Class_SQLite3.FindOneByteUtf(Table_Utf8 As String ,Cond_Utf8 As String ,rs_Utf8() As String ,Col_Utf8 As String = "*" ,Orderby_Utf8 As String = "") As Long
   Dim fp As FormControlsPro_TYPE ptr = GetFP()
   If fp = 0              Then ErrStr = "无初始化"  :This.Event_Send(12,ErrStr)    : Return 0
   Dim m_DB As sqlite3 Ptr = Cast(Any Ptr, fp->CtlData(0))
   If m_DB = NULL         Then ErrStr = "数据库未打开":This.Event_Send(12,ErrStr)  : Return 0
   If Len(Table_Utf8) = 0 Then ErrStr = "无表名"  :This.Event_Send(12,ErrStr)     : Return 0 ' 无表名"
   Dim Sql_Utf8 As String = "SELECT " & Col_Utf8 & " FROM " & Table_Utf8
   If Len(Cond_Utf8)    Then Sql_Utf8 &= " WHERE "    & Cond_Utf8
   If Len(Orderby_Utf8) Then Sql_Utf8 &= " ORDER BY " & Orderby_Utf8
   Sql_Utf8 &= " LIMIT 1"
   
   Dim ppStmt As sqlite3_stmt Ptr ,pzTail As ZString Ptr
   Dim rr     As Long = sqlite3_prepare(m_DB ,StrPtr(Sql_Utf8) , -1 ,@ppStmt ,@pzTail) ' 准备执行SQL
   Dim As Long u ,i
   If ppStmt = 0 Then
      ErrStr = *sqlite3_errmsg(m_DB)
      ErrStr = Utf8toStr(ErrStr) : This.Event_Send(12 ,ErrStr)
      Return 0
   End If
   
   u = sqlite3_column_count(ppStmt) '根据select语句的对象，获取结果集中的字段数量，只有select才有，其它为0。
   if u > 0 Then
      ReDim rs_Utf8(u -1)
      if UBound(rs_Utf8) = -1 Then
         ErrStr = "返回数组被锁，无法使用 ReDim":This.Event_Send(12,ErrStr)  ' "
         Return 0
      End If
      
      Dim value As Any Ptr
      Dim siz   As Long
      Dim r     As Long
      'Dim pp    As Function(pi As Long ,ci As Long ,nData As ZString Ptr ,siz As Long ,Rows As Long ,Columns As Long ,ppStmt As sqlite3_stmt Ptr) As Long = m_FindRsProc
      If (sqlite3_step(ppStmt) = SQLITE_ROW) Then '完成后退出
         For i = 0 To u -1
            'Print "Type=" & sqlite3_column_type(ppStmt, i)  , *CPtr(LongInt Ptr,sqlite3_column_value(ppStmt, i) )
            Select Case sqlite3_column_type(ppStmt ,i) '获取其声明时的类型。
                  'Case 1 '：SQLITE_INTEGER
                  'rs_Utf8(i) = Str(sqlite3_column_int(ppStmt, i))
                  'if m_FindRsProc <> 0 and EventsEn = 0 Then
                  'r = pp(1, i,StrPtr(rs_Utf8(i)), Len(rs_Utf8(i)), 1, u, ppStmt)
                  'Else
                  'r = 0
                  'End if
                  'if r = 2 Then Exit While
                  'Case 2 '：SQLITE_FLOAT
                  'rs_Utf8(i) = Str(sqlite3_column_double(ppStmt, i))
                  
               Case 1 ,2 ,3 '：SQLITE_TEXT
                  value = Cast(Any Ptr ,sqlite3_column_text(ppStmt ,i)) '数据指针
                  siz   = sqlite3_column_bytes(ppStmt ,i)               '数据长度
                  'if m_FindRsProc <> 0 and EventsEn = 0 Then
                  '   r = pp(1 ,i ,value ,siz ,1 ,u ,ppStmt)
                  'Else
                     r = 0
                  'End if
                  if r = 2 Then Exit For
                  if siz And r <> 1 Then
                     rs_Utf8(i) = String(siz ,0)
                     memcpy StrPtr(rs_Utf8(i)) ,value ,siz
                  End if
               Case 4 '：SQLITE_BLOB
                  value = Cast(Any Ptr ,sqlite3_column_blob(ppStmt ,i)) '数据指针
                  siz   = sqlite3_column_bytes(ppStmt ,i)               '数据长度
                  'if m_FindRsProc <> 0 and EventsEn = 0 Then
                  '   r = pp(1 ,i ,value ,siz ,1 ,u ,ppStmt)
                  'Else
                     r = 0
                  'End if
                  if r = 2 Then Exit For
                  if siz And r <> 1 Then
                     rs_Utf8(i) = String(siz ,0)
                     memcpy StrPtr(rs_Utf8(i)) ,value ,siz
                  End if
                  
               Case 5 '：SQLITE_NULL
            End Select
            
         Next
      Else
         u = 0
      end if
      If Transaction Then Transaction += 1
   End if
   ErrStr = ""
   sqlite3_finalize(ppStmt) '释放
   Function = u
End Function
Function Class_SQLite3.FindOnlyByte(Table As WString ,Cond As WString ,Col As WString = "*" ,Orderby As WString = "") As String
   Function = This.FindOnlyByteUtf(wStrToUtf8(Table) ,wStrToUtf8(Cond) ,wStrToUtf8(Col) ,wStrToUtf8(Orderby))
End Function
Function Class_SQLite3.FindOnlyByteUtf(Table_Utf8 As String ,Cond_Utf8 As String ,Col_Utf8 As String = "*" ,Orderby_Utf8 As String = "") As String
   Dim rs_Utf8() As String
   If This.FindOneByteUtf(Table_Utf8, Cond_Utf8, rs_Utf8(), Col_Utf8, Orderby_Utf8) then 
      Function = rs_Utf8(0)
   Else
      Function = ""
   End If 
End Function
Function Class_SQLite3.FindOne(Table As WString ,Cond As WString ,rs() As String ,Col As WString = "*" ,Orderby As WString = "") As Long
   Dim fp As FormControlsPro_TYPE ptr = GetFP()
   If fp = 0 Then ErrStr = "无初始化":This.Event_Send(12,ErrStr)  : Return 0
   If fp->CtlData(0) = 0 Then ErrStr = "数据库未打开":This.Event_Send(12,ErrStr)  : Return 0
   
   If Len(Table) = 0 Then ErrStr = "无表名":This.Event_Send(12,ErrStr)  : Return 0 ' 无表名"
   Dim Col_Utf8 As String = "*"
   If Len(Col) Then Col_Utf8 = wStrToUtf8(Col)
   Dim Sql_Utf8 As String = "SELECT " & Col_Utf8 & " FROM " & wStrToUtf8(Table)
   If Len(Cond) > 0 Then Sql_Utf8 &= " WHERE "    & wStrToUtf8(Cond)
   If Len(Orderby)  Then Sql_Utf8 &= " ORDER BY " & wStrToUtf8(Orderby)
   Sql_Utf8 &= " LIMIT 1"
      'Print Utf8toStringW(Sql_Utf8) ,Cond
   Function = SqlFindOne(Sql_Utf8 ,rs())
End Function
Function Class_SQLite3.FindOneUtf(Table_Utf8 As String ,Cond_Utf8 As String ,rs_Utf8() As String ,Col_Utf8 As String = "*" ,Orderby_Utf8 As String = "") As Long 
   Dim fp As FormControlsPro_TYPE Ptr = GetFP()
   If fp = 0              Then ErrStr = "无初始化" :This.Event_Send(12,ErrStr)     : Return 0
   If  fp->CtlData(0) = 0  Then ErrStr = "数据库未打开":This.Event_Send(12,ErrStr)  : Return 0
   
   If Len(Table_Utf8) = 0 Then ErrStr = "无表名" :This.Event_Send(12,ErrStr) : Return 0 ' 无表名"
   Dim Sql_Utf8 As String = "SELECT " & Col_Utf8 & " FROM " & Table_Utf8
   If Len(Cond_Utf8) > 0 Then Sql_Utf8 &= " WHERE "    & Cond_Utf8
   If len(Orderby_Utf8)  Then Sql_Utf8 &= " ORDER BY " & Orderby_Utf8
   Sql_Utf8 &= " LIMIT 1"
   Function = SqlFindOne(Sql_Utf8 ,rs_Utf8())
End Function
Function Class_SQLite3.FindOnly(Table As WString ,Cond As WString ,Col As WString = "*" ,Orderby As WString = "") As String
   Dim rs() As String
   if This.FindOne(Table ,Cond ,rs() ,Col ,Orderby) Then
      Return rs(0)
   end if
End Function
Function Class_SQLite3.FindOnlyUtf(Table_Utf8 As String ,Cond_Utf8 As String ,Col_Utf8 As String = "*" ,Orderby_Utf8 As String = "") As String 
   Dim rs() As String
   if This.FindOneUtf(Table_Utf8 ,Cond_Utf8 ,rs() ,Col_Utf8 ,Orderby_Utf8) Then
      Return rs(0)
   end if
End Function      
Function Class_SQLite3.Insert(Table As WString, nList As WString) As LongInt    '插入一条记录，成功返回插入的 ID，失败返回 FALSE。
   'nList   要新增的列表，字段名=值 ，如：  字段名1=1,字段名2= 'dd'  字符用单引号，2个单引号表示 1个单引号字符
   Dim Table_Utf8 As String = wStrToUtf8(Table)
   Dim nList_Utf8 As String = wStrToUtf8(nList)
   Function = This.InsertUtf(Table_Utf8,nList_Utf8)
End Function
Function Class_SQLite3.InsertUtf(Table_Utf8 As String ,nList_Utf8 As String)                                       As LongInt    '插入一条记录，成功返回插入的 ID，失败返回 FALSE。
   'nList   要新增的列表，字段名=值 ，如：  字段名1=1,字段名2= 'dd'  字符用单引号，2个单引号表示 1个单引号字符
   Dim fp As FormControlsPro_TYPE ptr = GetFP()
   If fp = 0 Then ErrStr = "无初始化":This.Event_Send(12,ErrStr)  : Return 0
   Dim m_DB As sqlite3 Ptr = Cast(Any Ptr, fp->CtlData(0))
   If m_DB = NULL Then ErrStr = "数据库未打开":This.Event_Send(12,ErrStr)  : Return 0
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
      ErrStr = "数据出错" :This.Event_Send(12,ErrStr) ' 数据出错"
      Return 0
   End If
   Function = sqlite3_last_insert_rowid(m_DB) ' 获取新插入数据自增长的ID值  ValInt(rs_Utf8(0))
   If Transaction Then Transaction += 1
End Function
Function Class_SQLite3.Exec(Sql_Utf8 As String) As Long
   Dim fp As FormControlsPro_TYPE ptr = GetFP()
   If fp = 0 Then ErrStr = "无初始化":This.Event_Send(12,ErrStr)  : Return -1

   Dim m_DB As sqlite3 Ptr = Cast(Any Ptr, fp->CtlData(0))
   If m_DB = NULL Then ErrStr = "数据库未打开":This.Event_Send(12,ErrStr)  : Return -1
   If Len(Sql_Utf8) = 0 Then ErrStr = "无Sql":This.Event_Send(12,ErrStr)  : Return -1   ' "
   If This.Event_Send(11 ,Sql_Utf8) <> 0 Then Return -1
   Dim r As Long = sqlite3_exec(m_DB, StrPtr(Sql_Utf8), 0, 0, 0)
   '对于更新、删除、插入等不需要回调函数的操作，sqlite3_exec的第三、第四个参数可以传入0或者Null。
   '通常情况下sqlite3_exec返回SQLITE_OK=0的结果，非0结果可以通过errmsg来获取对应的错误描述。
   If r <> 0 Then
      ErrStr = *sqlite3_errmsg(m_DB)
      ErrStr = Utf8toStr(ErrStr) : This.Event_Send(12 ,ErrStr)
      Return -1
   End If
   if fp->CtlData(2) <> 0 And fp->CtlData(1) <> 0 Then '当使用内存数据库时，修改文件进行同步修改。
      sqlite3_exec(Cast(Any Ptr, fp->CtlData(1)), StrPtr(Sql_Utf8), 0, 0, 0)
   End if     
   ErrStr = ""
   If Transaction = 0 Then
      'Dim rr As Long = 
      ''Print "影响行数=" & rr
      'Function = rr
   Else
      Transaction += 1
      
   End If
   Function = sqlite3_changes(m_DB)
End Function
Function Class_SQLite3.AddItem(Table As WString ,nList As WString) As LongInt   '新增一条记录(与insert()相同)，成功返回插入的 ID
   Function = This.Insert(Table ,nList)
End Function
Function Class_SQLite3.AddItemUtf(Table_Utf8 As String ,nList_Utf8 As String) As LongInt   '新增一条记录(与insert()相同)，成功返回插入的 ID
   Function = This.InsertUtf(Table_Utf8 ,nList_Utf8)
End Function
Function Class_SQLite3.Update(Table As WString ,Cond As WString ,upList As WString) As Long    '更新记录，成功返回受影响的行数，失败返回 -1。
   Dim Table_Utf8  As String = wStrToUtf8(Table)
   Dim Cond_Utf8   As String = wStrToUtf8(Cond)
   Dim upList_Utf8 As String = wStrToUtf8(upList)
   Function = This.UpdateUtf(Table_Utf8 ,Cond_Utf8 ,upList_Utf8)
End Function
Function Class_SQLite3.UpdateUtf(Table_Utf8 As String ,Cond_Utf8 As String ,upList_Utf8 As String) As Long '更新记录，成功返回受影响的行数，失败返回 -1。
   Dim fp As FormControlsPro_TYPE ptr = GetFP()
   If fp = 0               Then ErrStr = "无初始化" :This.Event_Send(12,ErrStr)     : Return -1
   If fp->CtlData(0) = 0   Then ErrStr = "数据库未打开":This.Event_Send(12,ErrStr)  : Return -1
   If Len(Table_Utf8) = 0  Then ErrStr = "无表名" :This.Event_Send(12,ErrStr)       : Return -1 ' 无表名"
   If Len(Cond_Utf8) = 0   Then ErrStr = "无条件" :This.Event_Send(12,ErrStr)       : Return -1 ' "
   If Len(upList_Utf8) = 0 Then ErrStr = "无内容" :This.Event_Send(12,ErrStr)       : Return -1 ' "
   Dim Sql_Utf8 As String = "UPDATE " & Table_Utf8 & " SET " & upList_Utf8 & " WHERE " & Cond_Utf8
   Function = This.Exec(Sql_Utf8)
End Function
Function Class_SQLite3.UpdateByte(Table As WString, Cond As WString, ColName As WString, nByte As Any Ptr, nLen As Long) As Long    '写入2进制数据，成功返回受影响的行数，失败返回 -1。
   Function = This.UpdateByteUtf(wStrToUtf8(Table),wStrToUtf8(Cond),wStrToUtf8(ColName),nByte,nLen)
End Function
Function Class_SQLite3.UpdateByteUtf(Table_Utf8 As String ,Cond_Utf8 As String ,ColName_Utf8 As String ,nByte As Any Ptr ,nLen As Long) As Long '写入2进制数据，成功返回受影响的行数，失败返回 -1。
   Dim fp As FormControlsPro_TYPE ptr = GetFP()
   If fp = 0              Then ErrStr = "无初始化" :This.Event_Send(12,ErrStr)     : Return -1
   Dim m_DB As sqlite3 Ptr = Cast(Any Ptr, fp->CtlData(0))
   If m_DB = NULL           Then ErrStr = "数据库未打开":This.Event_Send(12,ErrStr)  : Return -1
   If Len(Table_Utf8) = 0   Then ErrStr = "无表名"  :This.Event_Send(12,ErrStr)      : Return -1 ' 无表名"
   If Len(Cond_Utf8) = 0    Then ErrStr = "无条件"  :This.Event_Send(12,ErrStr)      : Return -1 ' "
   If Len(ColName_Utf8) = 0 Then ErrStr = "无字段名" :This.Event_Send(12,ErrStr)     : Return -1 ' 无字段名"
   Dim Sql_Utf8 As String = "UPDATE " & Table_Utf8 & " SET " & ColName_Utf8 & "=? WHERE " & Cond_Utf8
   Dim ppStmt As sqlite3_stmt Ptr ,pzTail As ZString Ptr
   Dim rr     As Long = sqlite3_prepare(m_DB ,StrPtr(Sql_Utf8) , -1 ,@ppStmt ,@pzTail) ' 准备执行SQL
   Dim As Long u ,i
   If ppStmt = 0 Then
      ErrStr = *sqlite3_errmsg(m_DB) 
      ErrStr = Utf8toStr(ErrStr) : This.Event_Send(12 ,ErrStr)
      Return -1
   End If
   If sqlite3_bind_blob(ppStmt ,1 ,nByte ,nLen ,Null) = 0 Then
      sqlite3_step(ppStmt) '执行
      ErrStr = ""
      if fp->CtlData(1) <> 0 And fp->CtlData(2) <> 0 Then
         sqlite3_finalize(ppStmt) '释放
         sqlite3_prepare(Cast(Any Ptr, fp->CtlData(1)) ,StrPtr(Sql_Utf8) , -1 ,@ppStmt ,@pzTail)
         if ppStmt Then
            If sqlite3_bind_blob(ppStmt ,1 ,nByte ,nLen ,NULL) = 0 Then sqlite3_step(ppStmt) '执行
         End if
      End if
      If Transaction = 0 Then
         Function = sqlite3_changes(m_DB)
      Else
         Transaction += 1
         Function    = 0
      End If
   Else
      ErrStr = *sqlite3_errmsg(m_DB) 
       ErrStr = Utf8toStr(ErrStr) : This.Event_Send(12 ,ErrStr)
      Function = -1
   End If
   sqlite3_finalize(ppStmt) '释放
End Function
Function Class_SQLite3.UpdateText(Table As WString ,Cond As WString ,ColName As WString ,Text_Utf8 As String) As Long
   Function = This.UpdateTextUtf(wStrToUtf8(Table) ,wStrToUtf8(Cond) ,wStrToUtf8(ColName) ,Text_Utf8)
End Function
Function Class_SQLite3.UpdateTextUtf(Table_Utf8 As String ,Cond_Utf8 As String ,ColName_Utf8 As String ,Text_Utf8 As String) As Long
   Dim fp As FormControlsPro_TYPE ptr = GetFP()
   If fp = 0              Then ErrStr = "无初始化"  :This.Event_Send(12,ErrStr)    : Return -1
   Dim m_DB As sqlite3 Ptr = Cast(Any Ptr, fp->CtlData(0))
   If m_DB = NULL           Then ErrStr = "数据库未打开" :This.Event_Send(12,ErrStr) : Return -1
   If Len(Table_Utf8) = 0   Then ErrStr = "无表名" :This.Event_Send(12,ErrStr)       : Return -1 ' 无表名"
   If Len(Cond_Utf8) = 0    Then ErrStr = "无条件"  :This.Event_Send(12,ErrStr)      : Return -1 ' "
   If Len(ColName_Utf8) = 0 Then ErrStr = "无字段名" :This.Event_Send(12,ErrStr)     : Return -1 ' 无字段名"
   Dim Sql_Utf8 As String = "UPDATE " & Table_Utf8 & " SET " & ColName_Utf8 & "=? WHERE " & Cond_Utf8
   Dim ppStmt As sqlite3_stmt Ptr ,pzTail As ZString Ptr
   Dim rr     As Long = sqlite3_prepare(m_DB ,StrPtr(Sql_Utf8) , -1 ,@ppStmt ,@pzTail) ' 准备执行SQL
   Dim As Long u ,i
   If ppStmt = 0 Then
      ErrStr = *sqlite3_errmsg(m_DB)
      ErrStr = Utf8toStr(ErrStr) : This.Event_Send(12 ,ErrStr) 
      Return -1
   End If
   If sqlite3_bind_text(ppStmt ,1 ,StrPtr(Text_Utf8) ,Len(Text_Utf8) ,Null) = 0 Then
      sqlite3_step(ppStmt) '执行
      ErrStr = ""
      if fp->CtlData(1) <> 0 And fp->CtlData(2) <> 0 Then
         sqlite3_finalize(ppStmt) '释放
         Sqlite3_prepare(Cast(Any Ptr, fp->CtlData(1)) ,StrPtr(Sql_Utf8) , -1 ,@ppStmt ,@pzTail)
         if ppStmt Then
            If sqlite3_bind_text(ppStmt ,1 ,StrPtr(Text_Utf8) ,Len(Text_Utf8) ,Null) = 0 Then sqlite3_step(ppStmt) '执行
         End if
      End if
      If Transaction = 0 Then
         Function = sqlite3_changes(m_DB)
      Else
         Transaction += 1
         Function    = 0
      End If
   Else
      ErrStr = *sqlite3_errmsg(m_DB) 
      ErrStr = Utf8toStr(ErrStr) : This.Event_Send(12 ,ErrStr)
      Function = -1
   End If
   sqlite3_finalize(ppStmt) '释放
End Function
Function Class_SQLite3.DeleteItem(Table As WString, Cond As WString) As Long    '删除记录，成功返回受影响的行数，失败返回 -1。
   Function = This.DeleteItemUtf(wStrToUtf8(Table),wStrToUtf8(Cond))
End Function
Function Class_SQLite3.DeleteItemUtf(Table_Utf8 As String ,Cond_Utf8 As String) As Long
   Dim fp As FormControlsPro_TYPE ptr = GetFP()
   If fp = 0              Then ErrStr = "无初始化" :This.Event_Send(12,ErrStr)     : Return -1
   If fp->CtlData(0) = 0  Then ErrStr = "数据库未打开" :This.Event_Send(12,ErrStr) : Return -1
   If Len(Table_Utf8) = 0 Then ErrStr = "无表名" :This.Event_Send(12,ErrStr)       : Return -1 ' 无表名"
   If Len(Cond_Utf8) = 0  Then ErrStr = "无条件" :This.Event_Send(12,ErrStr)       : Return -1 ' "
   Dim Sql_Utf8 As String = "DELETE FROM  " & Table_Utf8 & " WHERE " & Cond_Utf8
   Function = This.Exec(Sql_Utf8)
   '("DELETE FROM test WHERE name='Jerry'")
   '("DELETE FROM test WHERE id IN('003','005'")
End Function
Function Class_SQLite3.Count(Table As WString ,Cond As WString = "") As Long '
   Function = This.CountUtf(wStrToUtf8(Table),wStrToUtf8(Cond))
End Function
Function Class_SQLite3.CountUtf(Table_Utf8 As String ,Cond_Utf8 As String = "") As Long
   Dim fp As FormControlsPro_TYPE ptr = GetFP()
   If fp = 0              Then ErrStr = "无初始化"  :This.Event_Send(12,ErrStr)    : Return 0
   If fp->CtlData(0) = 0  Then ErrStr = "数据库未打开":This.Event_Send(12,ErrStr)  : Return 0
   If Len(Table_Utf8) = 0 Then ErrStr = "无表名"    :This.Event_Send(12,ErrStr)    : Return 0 ' 无表名"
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
Function Class_SQLite3.Sum(Table As WString ,Cond As WString ,ColName As WString) As LongInt
   Function = This.SumUtf(wStrToUtf8(Table) ,wStrToUtf8(Cond),wStrToUtf8(ColName))
End Function
Function Class_SQLite3.SumUtf(Table_Utf8 As String ,Cond_Utf8 As String ,ColName_Utf8 As String) As LongInt
   Dim fp As FormControlsPro_TYPE Ptr = GetFP()
   If fp = 0              Then ErrStr = "无初始化"   :This.Event_Send(12,ErrStr)   : Return 0
   If fp->CtlData(0) = 0  Then ErrStr = "数据库未打开" :This.Event_Send(12,ErrStr) : Return 0
   If Len(Table_Utf8) = 0 Then ErrStr = "无表名"    :This.Event_Send(12,ErrStr)    : Return 0 ' 无表名"
   Dim Sql_Utf8 As String = "SELECT sum(" & ColName_Utf8 & ") As mcount FROM " & Table_Utf8
   If Len(Cond_Utf8) > 0 Then Sql_Utf8 &= " WHERE " & Cond_Utf8
   Dim rs_Utf8() As String
   EventsEn = 1
   If This.SqlFindOne(Sql_Utf8 ,rs_Utf8()) = 0 Then
      Function = 0
   Else
      Function = ValLng (rs_Utf8(0))
   End If
   EventsEn = 0
End Function
Function Class_SQLite3.INIgetKey(lSection As WString ,lKeyName As WString ,lDefault As WString = "") As StringW '读取配置，用数据库保存软件配置，类似INI文件读取配置值。
   Dim fp As FormControlsPro_TYPE ptr = GetFP()
   If fp = 0             Then ErrStr = "无初始化"  :This.Event_Send(12,ErrStr)    : Return ""
   If fp->CtlData(0) = 0 Then ErrStr = "数据库未打开":This.Event_Send(12,ErrStr)  : Return ""
   Dim rs_Utf8() As String ,ot As StringW ,Sql_Utf8 As String
   If Len(lSection) = 0 Then Return lDefault
   If Len(lKeyName) = 0 Then Return lDefault
   Dim tlKeyName As String = YF_Replace(wStrToUtf8(lKeyName) ,"'" ,"''")
   Sql_Utf8 = StrToUtf8("SELECT [值] FROM [") & wStrToUtf8(lSection) & StrToUtf8("] WHERE [项目]='") & tlKeyName & "' LIMIT 1"
   EventsEn = 1
   If This.SqlFindOne(Sql_Utf8 ,rs_Utf8()) > 0 Then
      ot = Utf8toStringW(rs_Utf8(0))
   End If
   EventsEn = 0
   If LenW(ot) Then
      Return ot
   Else
      Return lDefault
   End If
   
End Function
Function Class_SQLite3.INIsetKey(lSection As WString ,lKeyName As WString ,nValue As WString) As Boolean '写配置，用数据库保存软件配置，类似INI文件保存配置值 成功返回非0 ，失败返回 FALSE。
   Dim fp As FormControlsPro_TYPE ptr = GetFP()
   If fp = 0             Then ErrStr = "无初始化"    :This.Event_Send(12,ErrStr)  : Return False
   If fp->CtlData(0) = 0 Then ErrStr = "数据库未打开" :This.Event_Send(12,ErrStr) : Return False
   Dim rs_Utf8() As String ,Sql_Utf8 As String
   If Len(lSection) = 0 Then Return False
   If len(lKeyName) = 0 Then Return FALSE
   Dim lSection_utf8 As String = wStrToUtf8(lSection)
   Dim tlKeyName As String     = YF_Replace(wStrToUtf8(lKeyName) ,"'" ,"''")
   Dim tnValue   As String
   If Len(nValue) Then tnValue = YF_Replace(wStrToUtf8(nValue) ,"'" ,"''")
   
   '判断的表名是不是存在 ---------
   'select * from sqlite_master where name='参数'
   Sql_Utf8 = "select * from sqlite_master where name='" & lSection_utf8 & "'"
   EventsEn = 1
   If This.SqlFindOne(Sql_Utf8 ,rs_Utf8()) <= 0 Then '表不存在，创造个表
      'CREATE TABLE [参数] (ID INTEGER PRIMARY KEY AUTOINCREMENT ,[项目] TEXT NOT NULL,[值] TEXT NOT NULL)
      Sql_Utf8 = "CREATE TABLE [" & lSection_utf8 & StrToUtf8("] (ID INTEGER PRIMARY KEY AUTOINCREMENT NOT NULL ,[项目] TEXT NOT NULL,[值] TEXT NOT NULL) ")
      This.Exec(Sql_Utf8)
   End If
   '判断的项目是不是存在 ---------
   Sql_Utf8 = "SELECT [ID] FROM [" & lSection_utf8 & StrToUtf8("] WHERE [项目]='") & tlKeyName & "' LIMIT 1"
   If This.SqlFindOne(Sql_Utf8 ,rs_Utf8()) <= 0 Then '不存在，
      'INSERT INTO [参数]([项目],[值]) VALUES('单位','为而人')
      Sql_Utf8 = "INSERT INTO [" & lSection_utf8 & StrToUtf8("]([项目],[值]) VALUES('") & tlKeyName & "','" & tnValue & "')"
   Else
      If tnValue = "" Then
         Sql_Utf8 = "DELETE FROM [" & lSection_utf8 & "] WHERE ID=" & rs_Utf8(0)
      Else
         'UPDATE [参数] SET [值]='"的物品' WHERE ID=1
         Sql_Utf8 = "UPDATE [" & lSection_utf8 & StrToUtf8("] SET [值]='") & tnValue & "' WHERE ID=" & rs_Utf8(0)
      End If
   End If
   EventsEn = 0
   Function = This.Exec(Sql_Utf8)
   
End Function
Function Class_SQLite3.MaxID(Table As WString ,nField As WString ,Cond As WString = "") As Long '查找表中某列最大值，成功返回最大值，失败返回 FALSE。
   Function = This.MaxIDUtf(wStrToUtf8(Table) ,wStrToUtf8(nField) ,wStrToUtf8(Cond))
End Function
Function Class_SQLite3.MaxIDUtf(Table_Utf8 As String ,nField_Utf8 As String ,Cond_Utf8 As String = "") As Long
   Dim fp As FormControlsPro_TYPE ptr = GetFP()
   If fp = 0             Then ErrStr = "无初始化" :This.Event_Send(12,ErrStr)     : Return False
   If fp->CtlData(0) = 0 Then ErrStr = "数据库未打开" :This.Event_Send(12,ErrStr) : Return False
   Dim rs_Utf8() As String
   If Len(Table_Utf8) = 0  Then ErrStr = "无表名":This.Event_Send(12,ErrStr)  : Return 0 ' 无表名"
   If Len(nField_Utf8) = 0 Then ErrStr = "无字段" :This.Event_Send(12,ErrStr) : Return 0 ' "
   Dim Sql_Utf8 As String = "SELECT MAX(" & nField_Utf8 & ") As mid FROM " & Table_Utf8
   If Len(Cond_Utf8) > 0 Then Sql_Utf8 &= " WHERE " & Cond_Utf8
   EventsEn = 1
   If This.SqlFindOne(Sql_Utf8 ,rs_Utf8()) = 0 Then Return 0
   EventsEn = 0
   Function = ValInt(rs_Utf8(0))
End Function

Sub Class_SQLite3.TransactionBegin() '事务开始（用于批量执行SQL，提高SQL效率）
   Dim fp As FormControlsPro_TYPE Ptr = GetFP()
   If fp = 0             Then ErrStr = "无初始化"  :This.Event_Send(12,ErrStr)    : Return
   If fp->CtlData(0) = 0 Then ErrStr = "数据库未打开" :This.Event_Send(12,ErrStr) : Return
   Transaction = 1
   This.Exec("BEGIN TRANSACTION")
End Sub
Function Class_SQLite3.TransactionEnd() As Long '事务执行并且结束
   Dim fp As FormControlsPro_TYPE ptr = GetFP()
   If fp = 0             Then ErrStr = "无初始化"   :This.Event_Send(12,ErrStr)   : Return 0
   If fp->CtlData(0) = 0 Then ErrStr = "数据库未打开" :This.Event_Send(12,ErrStr) : Return 0
   'This.Exec("COMMIT TRANSACTION") ' 执行事务
   This.Exec("END TRANSACTION")    ' 结束事务
   Function    = Transaction -3
   Transaction = 0
End Function
Function Class_SQLite3.CreateTable(Table As WString) As Long '创建1张表（默认添加 ID 主键字段）
  Function = This.CreateTableUtf(wStrToUtf8(Table)) 
End Function
Function Class_SQLite3.CreateTableUtf(Table_Utf8 As String) As Long
   Dim fp As FormControlsPro_TYPE ptr = GetFP()
   If fp = 0              Then ErrStr = "无初始化"  :This.Event_Send(12,ErrStr)    : Return -1
   If fp->CtlData(0) = 0  Then ErrStr = "数据库未打开":This.Event_Send(12,ErrStr)  : Return -1
   If Len(Table_Utf8) = 0 Then ErrStr = "无表名"   :This.Event_Send(12,ErrStr)     : Return -1 ' 无表名"
   Dim Sql_Utf8 As String = "CREATE TABLE " & Table_Utf8 & " (ID INTEGER PRIMARY KEY AUTOINCREMENT NOT NULL )"
   Function = This.Exec(Sql_Utf8)
End Function
Function Class_SQLite3.AddField(Table As WString ,nField As WString ,nType As WString ,default As WString = "" ,nNull As Boolean = True) As Long '新增字段
   Dim fp As FormControlsPro_TYPE ptr = GetFP()
   If fp = 0             Then ErrStr = "无初始化" :This.Event_Send(12,ErrStr)     : Return -1
   If fp->CtlData(0) = 0 Then ErrStr = "数据库未打开":This.Event_Send(12,ErrStr)  : Return -1
   If Len(Table) = 0     Then ErrStr = "无表名"  :This.Event_Send(12,ErrStr)      : Return -1 ' 无表名"
   If Len(nField) = 0    Then ErrStr = "无字段名" :This.Event_Send(12,ErrStr)     : Return -1 ' 无字段名"
   If Len(nType) = 0     Then ErrStr = "无类型名" :This.Event_Send(12,ErrStr)     : Return -1 ' "
   Dim Sql_Utf8 As String = "ALTER TABLE " & wStrToUtf8(Table) & " ADD " & wStrToUtf8(nField) & " " & wStrToUtf8(nType)
   Dim tdefault As String
   If Len(default) > 0 AndAlso Len(nType) > 0 Then tdefault = YF_Replace(wStrToUtf8(default) ,"'" ,"''")
   If Len(tdefault) > 0 Then Sql_Utf8                       &= " DEFAULT " & tdefault
   If nNull = 0 Then Sql_Utf8 &= " NOT NULL "
   'Print Sql_Utf8
   Function = This.Exec(Sql_Utf8)
End Function
Function Class_SQLite3.Vacuum() As Long   '对数据库文件重新整理，减少文件尺寸，避免数据臃肿，影响效率。失败返回 -1
   Function = This.Exec("VACUUM")
End Function
Function Class_SQLite3.CreateIndex(Table As WString ,IndexName As WString ,FieldList As WString ,Unique As Boolean = 0)As Long  '创建索引，索引提高查询速度非常明显，同时降低了更新与插入数据速度。 失败返回 -1
   Function = This.CreateIndexUtf(wStrToUtf8(Table),wStrToUtf8(IndexName),wStrToUtf8(FieldList),Unique)
End Function
Function Class_SQLite3.CreateIndexUtf(Table_Utf8 As String ,IndexName_Utf8 As String ,FieldList_Utf8 As String ,Unique As Boolean = 0) As Long '创建索引，索引提高查询速度非常明显，同时降低了更新与插入数据速度。 失败返回 -1
   Dim fp As FormControlsPro_TYPE ptr = GetFP()
   If fp = 0                  Then ErrStr = "无初始化"   :This.Event_Send(12,ErrStr)   : Return -1
   If fp->CtlData(0) = 0      Then ErrStr = "数据库未打开" :This.Event_Send(12,ErrStr) : Return -1
   If Len(Table_Utf8) = 0     Then ErrStr = "无表名"   :This.Event_Send(12,ErrStr)     : Return -1 ' 无表名"
   If Len(FieldList_Utf8) = 0 Then ErrStr = "无字段名" :This.Event_Send(12,ErrStr)     : Return -1 ' 无字段名"
   Dim Sql_Utf8 As String
   If Unique Then
      Sql_Utf8 = "CREATE UNIQUE INDEX "
   Else
      Sql_Utf8 = "CREATE INDEX "
   End If
   Sql_Utf8 &= IndexName_Utf8 & " ON " & Table_Utf8 & " (" & FieldList_Utf8 & ")"
   Function = This.Exec(Sql_Utf8)
End Function

Property Class_SQLite3.UserData(idx AS LONG) As Integer      '返回/设置用户数据，就是1个控件可以存放100个数值。
   If idx < 0 Or idx > 99 Then Return 0
   Dim fp As FormControlsPro_TYPE ptr = GetFP()
   If fp  Then
      Return fp->UserData(idx)
   End If   

End Property
Property Class_SQLite3.UserData(idx As Long, bValue As Integer)
   If idx < 0 Or idx > 99 Then Return 
   Dim fp As FormControlsPro_TYPE Ptr = GetFP()
   If fp  Then
      fp->UserData(idx) = bValue
   End If    
End Property
Function Class_SQLite3.Event_Send(code As Long ,Event_Data As String) As Long ' 发送事件
   If IsWindow(m_hWndForm) = 0 Then Return 0
   '产生事件 =================
   Dim nd As NMHDR
   nd.code     = code
   nd.hwndFrom = m_hWndForm
   nd.idFrom   = m_IDC
  Function = SendMessage(nd.hwndFrom ,WM_NOTIFY ,Cast(wParam ,@Event_Data) ,Cast(lParam ,@nd))
End Function







