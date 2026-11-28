#include Once "system\Afx\AfxSapi.bi"
Type Class_SpVoice
Private : 
   m_hWndForm As HWnd '控件句柄
   m_IDC As Long '控件IDC
   Notify As NMHDR
   Declare Function GetFP() As FormControlsPro_TYPE Ptr '返回控件保存数据的指针（一般是类自己用）
   Public : 
   pSpVoice As Afx_ISpVoice Ptr
   Declare Property hWndForm() As.hWnd         '返回/设置控件所在的窗口句柄，主要用于多开同一个窗口后，要使用控件前，必须先指定控件所在的窗口句柄，才能正常使用控件。
   Declare Property hWndForm(ByVal hWndParent As.hWnd) '获取控件所在的窗口句柄（父窗口）
   Declare Property Rate() As Long                 '返回/设置语速,取值范围 -10 ~ 10，整数类型，数值越大语速越快
   Declare Property Rate( bValue As Long)
   Declare Property Volume() As Long                  '返回/设置音量,取值范围 0 ~ 100，整数类型，对应音量百分比
   Declare Property Volume(bValue As Long)
   Declare Sub Speak(nText As Wstring ,dwFlags As ULong =SPF_ASYNC)  '播放文本 {2.SPF_ASYNC 不阻塞主线程.SPF_DEFAULT 阻塞主线程}
   Declare Function Pause() As Long   '暂停，暂停当前正在播放的所有语音流，暂停后可通过 Resume 恢复。返回 0 表示暂停成功
   Declare Function Resume() As Long   '恢复被 Pause 方法暂停的语音播放，继续从暂停位置播放。返回 0 表示成功
   Declare Sub Stop()  '停止播放语音


   
    
   Declare Property IDC() As Long             '返回/设置控件IDC，控件标识符，1个窗口里每个控件IDC都是唯一的，包括控件数组。（不可随意修改，系统自动处理）
   Declare Property IDC(NewIDC As Long)
   Declare Property Tag() As StringW                        '存储程序所需的附加数据。
   Declare Property Tag(sText As Wstring )
   Declare Property UserData(idx AS LONG) As Integer      '返回/设置用户数据，idx索引号，范围为0至99。就是1个控件可以存放100个数值。
   Declare Property UserData(idx As Long ,bValue As Integer)   
   '{代码不提示}
   Declare Constructor
   Declare Sub UnLoadControl() ' 当窗口被销毁时，最后需要清理的工作，由控件内部调用。
End Type
Constructor Class_SpVoice
   '注意：由于窗口类是永久的，全局变量，因此这里从开软件到关软件只执行1次。
End Constructor
Sub Class_SpVoice.UnLoadControl() ' 当窗口被销毁时，最后需要清理的工作，由控件内部调用。
   Dim fp As FormControlsPro_TYPE Ptr = GetFP()
   If fp Then
      If pSpVoice Then AfxSafeRelease(pSpVoice)
   End If
End Sub

Function Class_SpVoice.GetFP() As FormControlsPro_TYPE Ptr '返回自己控件的指针
   Dim fp As FormControlsPro_TYPE ptr = GetPropW(m_hWndForm, "FCP_TYPE_PTR")
   if fp=0 Then fp = vfb_Get_Control_Ptr(m_hWndForm)
   While fp
      if fp->IDC = m_IDC Then Return fp      
      fp = fp->VrControls
   Wend

End Function
Property Class_SpVoice.hWndForm() As .hWnd         '返回/设置控件所在的窗口句柄
      Return m_hWndForm
End Property
Property Class_SpVoice.hWndForm(ByVal hWndParent As .hWnd)
   m_hWndForm = hWndParent
End Property
Property Class_SpVoice.Rate() As Long
   Dim fp As FormControlsPro_TYPE ptr = GetFP()
   If fp Then ' 虚拟控件通用样式 样式结构：&H01020304  04 选项 &H1=允许 &H2=显示
      Dim RateAdjust As Long   
      If pSpVoice Then  pSpVoice->GetRate(@RateAdjust)
      Return RateAdjust   
   End If
End Property
Property Class_SpVoice.Rate(bValue As Long)
   Dim fp As FormControlsPro_TYPE ptr = GetFP()
   If fp Then
      Dim v As Long = bValue
      If v < -10  Then v = -10
      If v > 10   Then v = 10
      If pSpVoice Then pSpVoice->SetRate(v)
   End If
End Property

Property Class_SpVoice.Volume() As Long                 '返回/设置两次调用 Timer 控件的 Timer 事件间隔的毫秒数。
   Dim fp As FormControlsPro_TYPE ptr = GetFP()
   If fp Then
      Dim sVolume As UShort 
      If pSpVoice Then  pSpVoice->GetVolume(@sVolume)
      Return sVolume
   End If   
End Property
Property Class_SpVoice.Volume(bValue As Long)
   Dim fp As FormControlsPro_TYPE ptr = GetFP()
   If fp Then
      Dim v As UShort = bValue
      If v>100 Then v=100
      If pSpVoice Then pSpVoice->SetVolume(v)
   End If
End Property
Property Class_SpVoice.IDC() As Long                  '返回/设置两次调用 Timer 控件的 Timer 事件间隔的毫秒数。
   Return m_IDC
End Property
Property Class_SpVoice.IDC(ByVal NewIDC As Long)
   m_IDC = NewIDC
   If pSpVoice = 0 Then
      pSpVoice = AfxNewCom("SAPI.SpVoice")
      If pSpVoice Then
         ' 对象设置为单词边界
         pSpVoice->SetInterest(SPFEI(SPEI_WORD_BOUNDARY), SPFEI(SPEI_WORD_BOUNDARY))
         Notify.idFrom   = NewIDC
         Notify.code     = NewIDC
         Notify.hwndFrom = m_hWndForm
         pSpVoice->SetNotifyWindowMessage(m_hWndForm, WM_NOTIFY, Cast(wParam, pSpVoice), Cast(lParam, @Notify))
         
         'pSpVoice->Speak("我是中国人当前控件的句柄(也是窗口句柄，如果多开本窗口", SPF_ASYNC, NULL) '
         'DoEventsEX 10000
         
      End If
      
   End If
End Property
Property Class_SpVoice.Tag() As StringW 
   Dim fp As FormControlsPro_TYPE ptr = GetFP()
   if fp then
      Return fp->Tag
   End If
End Property
Property Class_SpVoice.Tag( sText As WString  )
   Dim fp As FormControlsPro_TYPE ptr = GetFP()
   If fp Then
      fp->Tag = sText
   End If
End Property
Property Class_SpVoice.UserData(idx AS LONG) As Integer      '返回/设置用户数据，就是1个控件可以存放100个数值。
   If idx < 0 Or idx > 99 Then Return 0
   Dim fp As FormControlsPro_TYPE ptr = GetFP()
   If fp  Then
      Return fp->UserData(idx)
   End If   

End Property
Property Class_SpVoice.UserData(idx AS LONG, bValue As Integer)
   If idx < 0 Or idx > 99 Then Return 
   Dim fp As FormControlsPro_TYPE ptr = GetFP()
   If fp  Then
      fp->UserData(idx) = bValue
   End If    
End Property
Sub Class_SpVoice.Speak(nText As WString ,dwFlags As ULong =SPF_ASYNC) '
   If pSpVoice Then 
      pSpVoice->Speak(nText,dwFlags , NULL) 
   End If 
End Sub
Function Class_SpVoice.Resume() As Long '
    If pSpVoice Then  Return pSpVoice->Resume
End Function

Function Class_SpVoice.Pause() As Long '
    If pSpVoice Then  Return pSpVoice->Pause
End Function
Sub Class_SpVoice.Stop() '
    This.Speak("",SVSFPurgeBeforeSpeak)
End Sub
