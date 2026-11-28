'控件类
#include Once "..\mCtrlPublic\html.bi"
Type Class_mCtrlHtml Extends Class_Control
    Declare Function GotoUrl(Url As Wstring) As Long  '显示网址 （BOOL）TRUE成功，FALSE否则。
    Declare Function SetTagContents(ID As Wstring , CodeHtml As Wstring) As Long  '使用给定属性"id"（Unicode变体）设置HTML标记的内容。 （BOOL）TRUE成功，FALSE否则。
    Declare Function GoBack() As Long  '后退网页（BOOL）TRUE成功，FALSE否则。
    Declare Function GoForward() As Long  '前进网页（BOOL）TRUE成功，FALSE否则。
    Declare Function IsBack() As Long  '是否可以后退网页 （BOOL）TRUE成功，FALSE否则。
    Declare Function IsForward() As Long  '是否可以前进网页（BOOL）TRUE成功，FALSE否则。
    Declare Function CallScriptFunc(FunName As Wstring,p1 As Wstring="",p2 As Wstring="",p3 As Wstring="",p4 As Wstring="" ) As StringW  '在HTML页面中调用脚本函数。p1--p4为参数（BOOL）TRUE成功，FALSE否则。
    Declare Function CallScriptFuncEX(f As MC_HMCALLSCRIPTFUNCEX) As HRESULT  '更多功能的在HTML页面中调用脚本函数。（S_OK如果调用成功），否则返回HRESULT错误代码。

End Type

'----------------------------------------------------------------------------------------------------------------------------------------------------------------

Function Class_mCtrlHtml.GotoUrl(Url As WString) As Long  
  Function = SendMessage( hWndControl , MC_HM_GOTOURLW , 0 ,Cast(lParam, @Url)  ) 
End Function

Function Class_mCtrlHtml.SetTagContents(ID As WString , CodeHtml As WString) As Long 
  Function = SendMessage( hWndControl , MC_HM_SETTAGCONTENTSW , Cast(wParam, @ID)  ,Cast(lParam, @CodeHtml)  ) 
End Function

Function Class_mCtrlHtml.GoBack() As Long  
  Function = SendMessage( hWndControl , MC_HM_GOBACK , True ,0  ) 
End Function
Function Class_mCtrlHtml.GoForward() As Long  
  Function = SendMessage( hWndControl , MC_HM_GOBACK , False ,0  ) 
End Function

Function Class_mCtrlHtml.IsBack() As Long  
  Function = SendMessage( hWndControl , MC_HM_CANBACK , True ,0  ) 
End Function
Function Class_mCtrlHtml.IsForward() As Long  
  Function = SendMessage( hWndControl , MC_HM_CANBACK , False ,0  ) 
End Function
Function Class_mCtrlHtml.CallScriptFunc(FunName As WString, p1 As WString = "", p2 As WString = "", p3 As WString = "", p4 As WString = "") As StringW
   Dim pp As MC_HMCALLSCRIPTFUNCW
   pp.cbSize = SizeOf(MC_HMCALLSCRIPTFUNCW)
   Dim by(10244) As UByte 
   pp.pszRet = Cast(WString Ptr,@by(0))
   pp.iRet = 10240
   if Len(p1) Then 
      pp.cArgs =1
      pp.pszArg1 = @p1 
      If Len(p2) Then 
         pp.cArgs =2
         pp.pszArg2 = @p2 
         If Len(p3) Then 
            pp.cArgs = 3
            pp.pszArg3 = @p3 
            if Len(p4) Then 
               pp.cArgs =4
               pp.pszArg4 = @p4 
            End If 
         end if 
      end if 
   end if 
   If SendMessage(hWndControl, MC_HM_CALLSCRIPTFUNCW,Cast(wParam, @FunName), 0) Then
       Return  *Cptr(WString Ptr,@by(0))
   End if
End Function
Function Class_mCtrlHtml.CallScriptFuncEX(f As MC_HMCALLSCRIPTFUNCEX) As HRESULT  
  Function = SendMessage( hWndControl , MC_HM_CALLSCRIPTFUNCEX , 0 , Cast(lParam, @f)  ) 
End Function






