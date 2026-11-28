#include once "window9.bi"
Function Read_Long (ByVal H As handle) As Long Export
	Dim iBuf As long
	Dim iRetBytes As ulong
	ReadFile(H, @iBuf, 4, @iRetBytes,0)
	Return iBuf
End Function
