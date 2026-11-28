#include once "window9.bi"

Function Get_File_Pointer (ByVal h as Handle) As Integer Export
	Return SetFilePointer(h,0,0,1)
End Function
