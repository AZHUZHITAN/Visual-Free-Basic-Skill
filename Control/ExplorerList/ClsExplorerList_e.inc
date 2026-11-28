'控件类
'注意： hWnd 成员存在 Class_Control 类里，因此使用 API的类型 hWnd 需要前面加个点 .hWnd

Type Class_ExplorerList Extends Class_Control
   Private : '私有区

   Public : '公共区
   Declare Sub Flag(iFlag As Integer)  '使用某些类型（文件和/或文件夹）。  1-仅显示文件夹 2-仅显示文件 3-显示文件和文件夹 
   Declare Function GetCurentItem()As Integer '获取用户最近选择的项目。 
   Declare Function GetListViewHwnd() As .hWnd '获取ExplorerListGadget中的ListView窗口控件的句柄 
   Declare Function GetPath()As StringW  ' 获取当前目录的路径
   Declare Function SetPath(sPath As Wstring)As BOOL '设置当前目录的路径 
   Declare Function SetSort(Column As Integer)As Integer '设置那个列排序，Column=0 1 2 3
   Declare Function SetStyle(Style As Integer)As Integer '更改样式,{1.LVS_ICON 图标.LVS_SMALLICON 小图标.LVS_LIST 列表.LVS_REPORT 详细}     如果成功，该函数将返回TRUE

 
End Type

Function Class_ExplorerList.SetStyle(Style As Integer)As Integer '
   If IsWindow(hWndControl) Then
      Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(hWndControl)
      If fp Then
         Dim nfp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(fp->hWndParent)
         If nfp Then
            Function = SetExplorerListGadgetStyle(nfp->IDC + fp->IDC,Style)
         End If
      End If
   End If
End Function
Function Class_ExplorerList.SetSort(Column As Integer)As Integer '
   If IsWindow(hWndControl) Then
      Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(hWndControl)
      If fp Then
         Dim nfp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(fp->hWndParent)
         If nfp Then
            Function = SetExplorerListGadgetSort(nfp->IDC + fp->IDC,Column)
         End If
      End If
   End If
End Function
Function Class_ExplorerList.SetPath(sPath As WString)As BOOL '
   If IsWindow(hWndControl) Then
      Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(hWndControl)
      If fp Then
         Dim nfp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(fp->hWndParent)
         If nfp Then
            Function = SetExplorerListGadgetPath(nfp->IDC + fp->IDC,sPath)
         End If
      End If
   End If
End Function
Function Class_ExplorerList.GetPath() As StringW '
   If IsWindow(hWndControl) Then
      Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(hWndControl)
      If fp Then
         Dim nfp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(fp->hWndParent)
         If nfp Then
            Function = GetExplorerListGadgetPath(nfp->IDC + fp->IDC)
         End If
      End If
   End If
End Function

Sub Class_ExplorerList.Flag(iFlag As Integer) '
   If IsWindow(hWndControl) Then
      Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(hWndControl)
      If fp Then
         Dim nfp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(fp->hWndParent)
         If nfp Then
            FlagExplorerListGadget(nfp->IDC + fp->IDC, iFlag)
         End If
      End If
   End If
End Sub

Function Class_ExplorerList.GetCurentItem()As Integer '
   If IsWindow(hWndControl) Then
      Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(hWndControl)
      If fp Then
         Dim nfp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(fp->hWndParent)
         If nfp Then
           Function= GetExplorerListGadgetCurentItem(nfp->IDC + fp->IDC)
         End If
      End If
   End If
End Function

Function Class_ExplorerList.GetListViewHwnd() As .hWnd '
   If IsWindow(hWndControl) Then
      Dim fp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(hWndControl)
      If fp Then
         Dim nfp As FormControlsPro_TYPE Ptr = vfb_Get_Control_Ptr(fp->hWndParent)
         If nfp Then
           Function= GetExplorerListGadgetHwnd(nfp->IDC + fp->IDC)
         End If
      End If
   End If
End Function
