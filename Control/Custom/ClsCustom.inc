Type Class_Custom Extends Class_Control

   Declare Property Caption() As StringW                '返回/设置控件中的文本
   Declare Property Caption(sText As Wstring)
   
End Type

Property Class_Custom.Caption() As StringW
  Return GetWindowText(hWndControl)
End Property
Property Class_Custom.Caption(sText As WString)
      SetWindowText hWndControl, sText
      
End Property
