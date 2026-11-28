#include once "window9.bi"

Sub Write_Single ( ByVal H As handle, ByVal fBuf As Single) Export
	Dim iRetBytes As long
	WriteFile(H,@fBuf,4,@iRetBytes,0)
End Sub
