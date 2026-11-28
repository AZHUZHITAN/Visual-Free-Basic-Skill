#include once "window9.bi"

Sub Write_Double (ByVal H As handle, ByVal fBuf As Double) Export
	Dim iRetBytes As long
	WriteFile(H,@fBuf,8,@iRetBytes,0)
End Sub
