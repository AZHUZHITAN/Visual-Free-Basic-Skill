#include once "window9.bi"

Sub Close_File(Byref H As HANDLE) Export
	if h=cast(HANDLE,-1) then Exit Sub
	CloseHandle(H)
	H=cast(HANDLE,-1)
End Sub
