VERSION 5.00
Begin VB.Form Form1 
   Caption         =   "Form1"
   ClientHeight    =   3030
   ClientLeft      =   120
   ClientTop       =   450
   ClientWidth     =   4560
   LinkTopic       =   "Form1"
   ScaleHeight     =   3030
   ScaleWidth      =   4560
   StartUpPosition =   3  '窗口缺省
   Begin VB.CommandButton Command1 
      Caption         =   "Command1"
      Height          =   1215
      Left            =   240
      TabIndex        =   0
      Top             =   240
      Width           =   1575
   End
End
Attribute VB_Name = "Form1"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit
Dim WithEvents o As VBControlExtender
Attribute o.VB_VarHelpID = -1
Private Declare Function AtlAxWinInit Lib "Atl.dll" () As Long

Private Declare Sub AtlAxGetControl Lib "Atl.dll" (ByVal h As Long, p As Object)
Private Declare Function CreateWindowEx Lib "user32" Alias "CreateWindowExA" (ByVal dwExStyle As Long, ByVal lpClassName As String, ByVal lpWindowName As String, ByVal dwStyle As Long, ByVal x As Long, ByVal y As Long, ByVal nWidth As Long, ByVal nHeight As Long, ByVal hWndParent As Long, ByVal hMenu As Long, ByVal hInstance As Long, lpParam As Any) As Long
Private Const WS_CHILD = &H40000000
Private Const WS_VISIBLE = &H10000000








Private Sub Command1_Click()
Dim o As Object
MsgBox AtlAxWinInit
h = CreateWindowEx(0, "AtlAxWin", "{D27CDB6E-AE6D-11cf-96B8-444553540000}", WS_CHILD Or WS_VISIBLE, 0, 0, 400, 400, hWnd, 0, App.hInstance, 0)
    AtlAxGetControl h, o
    'Dim o As Object
    'Set o = CreateObject("comtest")
    'MsgBox o.Add(1, 1)
End Sub

Private Sub o_ObjectEvent(Info As EventInfo)
MsgBox "事件"
End Sub
