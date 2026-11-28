'控件类
'注意： hWnd 成员存在 Class_Control 类里，因此使用 API的类型 hWnd 需要前面加个点 .hWnd

Type Class_TextGadget Extends Class_Control
   Private : '私有区

   Public : '公共区
    Declare Property Caption() As StringW                '返回/设置控件中的文本
    Declare Property Caption(sText As Wstring)
   Declare Property ForeColor() As Long                  '返回/设置标题颜色前景色：设置用：BGR(r, g, b)  
   Declare Property ForeColor(nColor As Long)
   Declare Property BackColor() As Long                  '返回/设置标题颜色背景色：设置用：BGR(r, g, b) 
   Declare Property BackColor(nColor As Long)
   Declare Property Font() As String          '返回/设置用于在控件中绘制文本的字体，格式为：字体,字号,加粗,斜体,下划线,删除线  中间用英文豆号分割，可以省略参数 默认为：宋体,9,0,0,0,0  自动响应系统DPI创建字体大小。
   Declare Property Font(nFont As String)     '
   '{代码不提示}

   '{代码可提示}    
End Type
Property Class_TextGadget.Caption() As StringW
   If IsWindow(hWndControl) Then
      Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(hWndControl)
      If fp Then
         Dim nfp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(fp->hWndParent)
         If nfp Then
            Return GetGadgetText(nfp->IDC + fp->IDC)
         End If
      End If
   End If
End Property
Property Class_TextGadget.Caption(sText As WString )
   If IsWindow(hWndControl) Then
      Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(hWndControl)
      If fp Then
         Dim nfp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(fp->hWndParent)
         If nfp Then
            SetGadgetText(nfp->IDC + fp->IDC,sText)
         End If
      End If
   End If      
End Property

Property Class_TextGadget.ForeColor() As Long                  '返回/设置前景色： RGB 颜色值(用 BGR(r, g, b) 获取)
   Dim fp As FormControlsPro_TYPE ptr = vfb_Get_Control_Ptr(hWndControl)
   if fp then
      Dim cc As Long = GetCodeColorGDI(fp->ForeColor)
      If cc = -1 Then cc = GetSysColor(COLOR_BTNTEXT)      
      Return cc
   end if
End Property
Property Class_TextGadget.ForeColor(nColor As Long)
   If IsWindow(hWndControl) Then
      Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(hWndControl)
      If fp Then
         fp->ForeColor = nColor
         Dim nfp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(fp->hWndParent)
         If nfp Then
            SetGadgetColor(nfp->IDC + fp->IDC,0,nColor,2)
         End If
      End If
   End If    
End Property
Property Class_TextGadget.BackColor() As Long                  '返回/设置背景色： RGB 颜色值(用 BGR(r, g, b) 获取)
   Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(hWndControl)
   If fp Then
      Dim cc As Long = GetCodeColorGDI(fp->BackColor)
      If cc = -1 Then cc = GetSysColor(COLOR_BTNFACE)
      Return cc
   End If
End Property
Property Class_TextGadget.BackColor(nColor As Long)
   If IsWindow(hWndControl) Then
      Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(hWndControl)
      If fp Then
         fp->BackColor = nColor
         Dim nfp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(fp->hWndParent)
         If nfp Then
            SetGadgetColor(nfp->IDC + fp->IDC,nColor,0,1)
         End If
      End If
   End If  
End Property
Property Class_TextGadget.Font() As String                   '返回/设置用于在控件中绘制文本的字体
   Dim fp As FormControlsPro_TYPE ptr = vfb_Get_Control_Ptr(hWndControl)
   if fp then
       Return fp->nFont 
   End If
End Property
Property Class_TextGadget.Font(nFont As String)

   If IsWindow(hWndControl) Then
      Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(hWndControl)
      If fp Then
         fp->nFont = nFont
         Dim nfp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(fp->hWndParent)
         If nfp Then
            Dim nn As Integer =Cast(Integer , gFLY_GetFontHandles(nFont) )
            Dim rr As Integer = SetGadgetFont(nfp->IDC + fp->IDC, nn)
            'If rr Then FreeFont rr 
         End If
      End If
   End If   
End Property
