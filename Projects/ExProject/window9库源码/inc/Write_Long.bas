#include once "window9.bi"

Sub Write_Long (ByVal H As handle, ByVal lBuf As long) Export
	Dim iRetBytes As ulong
	WriteFile(H, @lBuf,4,@iRetBytes,0)
End Sub
