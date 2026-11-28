#include once "window9.bi"

Sub Write_Word (ByVal H As handle, ByVal shBuf As Short) Export
	Dim iRetBytes As long
	WriteFile(H,@shBuf,2,@iRetBytes,0)
End Sub
