#include once "window9.bi"

Sub Write_Longint(ByVal Handle As Handle, ByVal llBuf As longint) Export
	Dim iRetBytes As long
	WriteFile(Handle,@llBuf,8,@iRetBytes,0)
End Sub
