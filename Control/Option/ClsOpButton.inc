Type Class_Option Extends Class_Control

    Declare Property Value() As Boolean                 '返回/设置选中状态。{=.True.False}
    Declare Property Value(ByVal nCheckState As Boolean)
    Declare Property Caption() As StringW                '返回/设置控件中的文本
    Declare Property Caption(sText As Wstring)
    Declare Property Style() As Long      '返回/设置控件边界的外观和行为。{=.0 - 标准.1 - 按钮}
    Declare Property Style(bValue As Long)    
    Declare Property TextAlign() As Long      '返回/设置将在控件上显示的文本的对齐方式。{=.0 - 左对齐.1 - 居中.2 - 右对齐.3 - 中左对齐.4 - 置中.5 - 中右对齐.6 - 下左对齐.7 - 下居中.8 - 下右对齐}
    Declare Property TextAlign(bValue As Long)    
    Declare Property Alignment() As Long      '返回/设置文本在控件的左边或右边{=.0 - 文本在左边.1 - 文本在右边}
    Declare Property Alignment(bValue As Long)    
    Declare Property Multiline() As Boolean                 '返回/设置控件是否可以多行显示文本。{=.True.False}
    Declare Property Multiline(ByVal bValue As Boolean)        
End Type

'----------------------------------------------------------------------------------------------------------------------------------------------------------------

Property Class_Option.Caption() As StringW
  Return GetWindowText(hWndControl)
End Property
Property Class_Option.Caption(sText As WString)
  SetWindowText  hWndControl, sText
End Property
Property Class_Option.Value() As Boolean               '
  If SendMessage(hWndControl, BM_GETCHECK, 0, 0) = BST_CHECKED Then
      Return True
  Else
      Return False
  End If
End Property
Property Class_Option.Value(ByVal nCheckState As Boolean)
  If nCheckState Then
      SendMessage hWndControl, BM_SETCHECK, BST_CHECKED, 0
  Else
      SendMessage hWndControl, BM_SETCHECK, BST_UNCHECKED, 0
  End If
End Property
Property Class_Option.Style() As Long
   Return  IIf((W9GetWindowStyle(hWndControl) And BS_PUSHLIKE) <>0,1,0)
End Property
Property Class_Option.Style(bValue As Long)
   Select Case bValue
      Case 0  '
         W9RemoveWindowStyle hWndControl, BS_PUSHLIKE
      Case 1  '
         W9AddWindowStyle hWndControl, BS_PUSHLIKE
   End Select
End Property
Property Class_Option.TextAlign() As Long
   Dim nBS_LEFT As Long = W9GetWindowStyle(hWndControl) And BS_LEFT
   Dim nBS_CENTER As Long = W9GetWindowStyle(hWndControl) And BS_CENTER
   Dim nBS_RIGHT As Long = W9GetWindowStyle(hWndControl) And BS_RIGHT
   Dim nBS_TOP As Long = W9GetWindowStyle(hWndControl) And BS_TOP
   Dim nBS_VCENTER As Long = W9GetWindowStyle(hWndControl) And BS_VCENTER
   Dim nBS_BOTTOM As Long = W9GetWindowStyle(hWndControl) And BS_BOTTOM
   if nBS_LEFT <> 0 and nBS_TOP <> 0 then Return 0
   if nBS_CENTER <> 0 and nBS_TOP <> 0 then Return 1
   if nBS_RIGHT <> 0 and nBS_TOP <> 0 then Return 2
   if nBS_LEFT <> 0 and nBS_VCENTER <> 0 then Return 3
   if nBS_CENTER <> 0 and nBS_VCENTER <> 0 then Return 4
   if nBS_RIGHT <> 0 and nBS_VCENTER <> 0 then Return 5
   if nBS_LEFT <> 0 and nBS_BOTTOM <> 0 then Return 6
   if nBS_CENTER <> 0 and nBS_BOTTOM <> 0 then Return 7
   if nBS_RIGHT <> 0 and nBS_BOTTOM <> 0 then Return 8
   
   
End Property
Property Class_Option.TextAlign(bValue As Long)
   Select Case bValue
      Case 0
         W9RemoveWindowStyle hWndControl, BS_CENTER
         W9RemoveWindowStyle hWndControl, BS_RIGHT
         W9RemoveWindowStyle hWndControl, BS_VCENTER
         W9RemoveWindowStyle hWndControl, BS_BOTTOM
         W9AddWindowStyle hWndControl, BS_LEFT
         W9AddWindowStyle hWndControl, BS_TOP
      Case 1
         W9RemoveWindowStyle hWndControl, BS_LEFT
         W9RemoveWindowStyle hWndControl, BS_RIGHT
         W9RemoveWindowStyle hWndControl, BS_VCENTER
         W9RemoveWindowStyle hWndControl, BS_BOTTOM
         W9AddWindowStyle hWndControl, BS_CENTER
         W9AddWindowStyle hWndControl, BS_TOP
      Case 2
         W9RemoveWindowStyle hWndControl, BS_LEFT
         W9RemoveWindowStyle hWndControl, BS_CENTER
         W9RemoveWindowStyle hWndControl, BS_VCENTER
         W9RemoveWindowStyle hWndControl, BS_BOTTOM
         W9AddWindowStyle hWndControl, BS_TOP
         W9AddWindowStyle hWndControl, BS_RIGHT
      Case 3
         W9RemoveWindowStyle hWndControl, BS_CENTER
         W9RemoveWindowStyle hWndControl, BS_RIGHT
         W9RemoveWindowStyle hWndControl, BS_TOP
         W9RemoveWindowStyle hWndControl, BS_BOTTOM
         W9AddWindowStyle hWndControl, BS_LEFT
         W9AddWindowStyle hWndControl, BS_VCENTER
      Case 4
         W9RemoveWindowStyle hWndControl, BS_LEFT
         W9RemoveWindowStyle hWndControl, BS_RIGHT
         W9RemoveWindowStyle hWndControl, BS_TOP
         W9RemoveWindowStyle hWndControl, BS_BOTTOM
         W9AddWindowStyle hWndControl, BS_CENTER
         W9AddWindowStyle hWndControl, BS_VCENTER
      Case 5
         W9RemoveWindowStyle hWndControl, BS_LEFT
         W9RemoveWindowStyle hWndControl, BS_CENTER
         W9RemoveWindowStyle hWndControl, BS_TOP
         W9RemoveWindowStyle hWndControl, BS_BOTTOM
         W9AddWindowStyle hWndControl, BS_RIGHT
         W9AddWindowStyle hWndControl, BS_VCENTER
      Case 6
         W9RemoveWindowStyle hWndControl, BS_CENTER
         W9RemoveWindowStyle hWndControl, BS_RIGHT
         W9RemoveWindowStyle hWndControl, BS_TOP
         W9RemoveWindowStyle hWndControl, BS_VCENTER
         W9AddWindowStyle hWndControl, BS_LEFT
         W9AddWindowStyle hWndControl, BS_BOTTOM
      Case 7
         W9RemoveWindowStyle hWndControl, BS_LEFT
         W9RemoveWindowStyle hWndControl, BS_RIGHT
         W9RemoveWindowStyle hWndControl, BS_TOP
         W9RemoveWindowStyle hWndControl, BS_VCENTER
         W9AddWindowStyle hWndControl, BS_CENTER
         W9AddWindowStyle hWndControl, BS_BOTTOM
      Case 8
         W9RemoveWindowStyle hWndControl, BS_LEFT
         W9RemoveWindowStyle hWndControl, BS_CENTER
         W9RemoveWindowStyle hWndControl, BS_TOP
         W9RemoveWindowStyle hWndControl, BS_VCENTER
         W9AddWindowStyle hWndControl, BS_RIGHT
         W9AddWindowStyle hWndControl, BS_BOTTOM
   End Select
End Property
Property Class_Option.Alignment() As Long
   Return  IIf((W9GetWindowStyle(hWndControl) And BS_LEFTTEXT) <>0,1,0)
End Property
Property Class_Option.Alignment(bValue As Long)
   Select Case bValue
      Case 0  '
         W9RemoveWindowStyle hWndControl, BS_LEFTTEXT
      Case 1  '
         W9AddWindowStyle hWndControl, BS_LEFTTEXT
   End Select
End Property
Property Class_Option.Multiline() As Boolean
   Return  (W9GetWindowStyle(hWndControl) And BS_MULTILINE) <>0
End Property
Property Class_Option.Multiline(bValue As Boolean)
   if bValue then 
       W9AddWindowStyle hWndControl, BS_MULTILINE
   Else
       W9RemoveWindowStyle hWndControl, BS_MULTILINE
   end if 
End Property