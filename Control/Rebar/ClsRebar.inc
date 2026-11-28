'控件类
'注意： hWnd 成员存在 Class_Control 类里，因此使用 API的类型 hWnd 需要前面加个点 .hWnd

Type Class_Rebar Extends Class_Control
   Private : '私有区
   Public : '公共区
   Declare Function AddTab(GadgetChild As Long, IDinNumber As Integer = 0, nText As Wstring = "", pos_ As Integer = -1, x As Integer = 100, MinX As Integer = 0, MinY As Integer = 20, Mask As Integer = RBBIM_STYLE Or RBBIM_CHILD Or RBBIM_CHILDSIZE Or RBBIM_SIZE Or RBBIM_TEXT Or RBBIM_ID,  Style As Integer = RBBS_CHILDEDGE Or RBBS_GRIPPERALWAYS) As Integer 
   Declare Sub DeleteTab(Index As Long)  '删除索引参数中指定的选项卡 
   Declare Function GetCountTab()As Integer ' 获取RebarGadget中的选项卡数
   Declare Function GetHeight()As Integer ' 获取高度
   Declare Function GetText(Index As Long)As StringW  ' 获取所需索引处的RebarGadget选项卡的文本
   Declare Function IDinIndex(IDC As Long)As Integer  ' 通过标签的ID获取标签的索引。 使用AddRebarGadget函数添加选项卡时，只有在IDinNumber参数中指定了ID的情况下，此功能才有效！
   Declare Function MoveTab(IndexMove As Integer, IndexNew As Integer)As Integer  ' 将indexMove选项卡移动到IndexNew的位置。 剩下的标签只是简单地移动了。IndexMove 已移动的标签的索引（从零开始计数）IndexNew 浮动标签的新索引 
   Declare Sub SetText(index As Integer, ntext As Wstring)  '选项卡中的文本

         
End Type

Function Class_Rebar.AddTab( GadgetChild As Long,  IDinNumber As Integer = 0,  nText As WString = "",  pos_ As Integer = -1,  x As Integer = 100,  MinX As Integer = 0,  MinY As Integer = 20,  Mask As Integer = RBBIM_STYLE Or RBBIM_CHILD Or RBBIM_CHILDSIZE Or RBBIM_SIZE Or RBBIM_TEXT Or RBBIM_ID,  Style As Integer = RBBS_CHILDEDGE Or RBBS_GRIPPERALWAYS) As Integer 
   If IsWindow(hWndControl) Then
      Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(hWndControl)
      If fp Then
         Dim nfp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(fp->hWndParent)
         If nfp Then
            Function = AddRebarTab(nfp->IDC + fp->IDC,GadgetChild , IDinNumber , nText, pos_ , x , MinX , MinY , Mask ,  Style)
         End If
      End If
   End If
End Function
Sub Class_Rebar.DeleteTab(Index As Long)
   If IsWindow(hWndControl) Then
      Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(hWndControl)
      If fp Then
         Dim nfp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(fp->hWndParent)
         If nfp Then
            DeleteTabRebarGadget(nfp->IDC + fp->IDC,Index)
         End If
      End If
   End If
End Sub
Function Class_Rebar.GetCountTab()As Integer
   If IsWindow(hWndControl) Then
      Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(hWndControl)
      If fp Then
         Dim nfp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(fp->hWndParent)
         If nfp Then
            Function = GetCountTabRebarGadget(nfp->IDC + fp->IDC)
         End If
      End If
   End If
End Function
Function Class_Rebar.GetHeight()As Integer
   If IsWindow(hWndControl) Then
      Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(hWndControl)
      If fp Then
         Dim nfp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(fp->hWndParent)
         If nfp Then
            Function = GetHeightRebarGadget(nfp->IDC + fp->IDC)
         End If
      End If
   End If
End Function
Function Class_Rebar.GetText(Index As Long)As StringW
   If IsWindow(hWndControl) Then
      Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(hWndControl)
      If fp Then
         Dim nfp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(fp->hWndParent)
         If nfp Then
            Function = GetTextRebarGadget(nfp->IDC + fp->IDC,Index)
         End If
      End If
   End If
End Function
Function Class_Rebar.IDinIndex(IDC As Long)As Integer
   If IsWindow(hWndControl) Then
      Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(hWndControl)
      If fp Then
         Dim nfp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(fp->hWndParent)
         If nfp Then
            Function = IDinIndexRebarGadget(nfp->IDC + fp->IDC,IDC)
         End If
      End If
   End If
End Function
Function Class_Rebar.MoveTab(IndexMove As Integer, IndexNew As Integer)As Integer
   If IsWindow(hWndControl) Then
      Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(hWndControl)
      If fp Then
         Dim nfp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(fp->hWndParent)
         If nfp Then
            Function = MoveTabRebarGadget(nfp->IDC + fp->IDC,IndexMove, IndexNew)
         End If
      End If
   End If
End Function
Sub Class_Rebar.SetText(index As Integer, ntext As WString)
   If IsWindow(hWndControl) Then
      Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(hWndControl)
      If fp Then
         Dim nfp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(fp->hWndParent)
         If nfp Then
            SetTextRebarGadget(nfp->IDC + fp->IDC,index,ntext)
         End If
      End If
   End If
End Sub
