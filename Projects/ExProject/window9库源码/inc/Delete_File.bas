#include once "window9.bi"

Sub Delete_File (ByRef sFile As USTRING)  Export
	
	kill(sFile)
	
End Sub