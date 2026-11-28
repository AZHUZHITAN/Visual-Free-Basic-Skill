VERSION 5.00
Begin VB.UserControl TestControl 
   ClientHeight    =   1815
   ClientLeft      =   0
   ClientTop       =   0
   ClientWidth     =   2460
   ScaleHeight     =   1815
   ScaleWidth      =   2460
   Begin VB.CommandButton Command1 
      Caption         =   "vb°´Å¥"
      Height          =   855
      Left            =   360
      TabIndex        =   0
      Top             =   360
      Width           =   1335
   End
End
Attribute VB_Name = "TestControl"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = True
Attribute VB_PredeclaredId = False
Attribute VB_Exposed = True
Option Explicit
Public Event MyClickEvent()

Private Sub Command1_Click()
    RaiseEvent MyClickEvent
    
End Sub

Function add(ByVal a As Long, b As Long) As Long
    add = a + b
End Function
