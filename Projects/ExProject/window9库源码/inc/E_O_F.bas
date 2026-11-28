#include once "window9.bi"

Function E_O_F(ByVal H As HANDLE) As Long Export
	If SetFilePointer(H,0,0,1)=GetFileSize(H,0) Then Return 1
End Function
