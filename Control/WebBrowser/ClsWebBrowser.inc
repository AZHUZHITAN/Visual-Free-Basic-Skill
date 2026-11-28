'#define UNICODE

'USING Afx
Type Class_WebBrowser  Extends Class_Control
   Declare Function GetBodyInnerHtml()   As StringW                          '返回开始标签和结束标签之间的文本和html标签的字符串。
   Declare Sub  GoBack()                             '后退浏览历史列表中的一个项目。
   Declare Sub  GoForward()                                 '前进，浏览在历史列表中向前的一个项目
   Declare Property LocationURL() As StringW '检索Microsoft Internet Explorer当前显示的资源的URL
   Declare Property LocationURL(bValue As Wstring) '
   Declare Sub  Refresh()                              '刷新，重新加载在对象中显示的当前文件
   Declare Sub WriteHtml(Html As Wstring)  ' 
   Declare Function pIWebBrowser()As IWebBrowser2 Ptr '返回IE指针 


End Type

Function Class_WebBrowser.pIWebBrowser()As  IWebBrowser2 Ptr '
   Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(hWndControl)
   If fp  Then
      Return Cast(Any Ptr, fp->CtlData(0))
   End If
   Function=0
End Function
Function Class_WebBrowser.GetBodyInnerHtml() As StringW
   Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(hWndControl)
   Dim n As StringW 
   If fp  Then
      Dim bra As Any Ptr = Cast(Any Ptr, fp->CtlData(0))
      If bra Then n = WebGadgetGetBody(bra, 1)
   End If
   Function=n
End Function

Sub  Class_WebBrowser.GoBack() 
   Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(hWndControl)
   If fp  Then
      Dim bra As Any Ptr = Cast(Any Ptr, fp->CtlData(0))
      If bra Then WebGadgetGoBack(bra)
   End If
End Sub

Sub  Class_WebBrowser.GoForward() 
   Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(hWndControl)
   If fp  Then
      Dim bra As Any Ptr = Cast(Any Ptr, fp->CtlData(0))
      If bra Then WebGadgetGoForward(bra)
   End If
End Sub 

Property Class_WebBrowser.LocationURL () As StringW
   Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(hWndControl)
   Dim n As StringW 
   If fp  Then
      Dim bra As Any Ptr = Cast(Any Ptr, fp->CtlData(0))
      If bra Then n = WebGadgetGetURL(bra)
   End If
   Property=n
End PROPERTY
Property Class_WebBrowser.LocationURL(bValue As WString)
   Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(hWndControl)
   Dim n As StringW 
   If fp  Then
      Dim bra As Any Ptr = Cast(Any Ptr, fp->CtlData(0))
      If bra Then  WebGadgetNavigate(bra,bValue)
   End If

End Property

Sub  Class_WebBrowser.Refresh () 
   Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(hWndControl)
   If fp  Then
      Dim bra As Any Ptr = Cast(Any Ptr, fp->CtlData(0))
      If bra Then WebGadgetRefresh(bra)
   End If
End Sub 

Sub Class_WebBrowser.WriteHtml (Html As WString ) 
   Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(hWndControl)
   If fp  Then
      Dim bra As Any Ptr = Cast(Any Ptr, fp->CtlData(0))
      If bra Then WebGadgetSetBody(bra,Html)
   End If
End Sub





















