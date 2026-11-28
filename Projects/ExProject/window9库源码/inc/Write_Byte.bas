#include once "window9.bi"

Sub Write_Byte (ByVal H As handle, ByVal bBuf As Byte) Export
	Dim iRetBytes As long
	WriteFile(H,@bBuf,1,@iRetBytes,0)
End Sub
