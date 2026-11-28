'控件类
#include Once "..\mCtrlPublic\imgview.bi"
Type Class_mCtrlImgView Extends Class_Control
    Declare Function LoadResource(ResourceName As Wstring ,HINSTANCE As HINSTANCE = NULL) As Long    '从资源加载图像  （BOOL）TRUE成功，FALSE否则。
    Declare Function LoadFile(FileName As Wstring ) As Long    '从文件加载图像  （BOOL）TRUE成功，FALSE否则。
    Declare Function ClearImg( ) As Long    '清除图像  （BOOL）TRUE成功，FALSE否则。

End Type

'----------------------------------------------------------------------------------------------------------------------------------------------------------------

Function Class_mCtrlImgView.LoadResource(ResourceName As WString, HINSTANCE As HINSTANCE = NULL) As Long 
  if hInstance =0 Then hInstance= App.hInstance 
  Return SendMessage(hWndControl, MC_IVM_LOADRESOURCEW,Cast(wParam, HINSTANCE)  ,Cast(lParam, @ResourceName))
End Function

Function Class_mCtrlImgView.LoadFile(FileName As WString) As Long 
   Dim pp As String =wStrToUtf8(FileName)  '发现不可以用 W字符，只能用A字符   Return SendMessage(hWndControl, MC_IVM_LOADFILEA,0 ,Cast(lParam, StrPtr(pp) ))
End Function

Function Class_mCtrlImgView.ClearImg( ) As Long 
  Return SendMessage(hWndControl, MC_IVM_LOADRESOURCEW,0  ,0)
End Function

