#include once "window9.bi"

sub Set_File_Pointer(ByVal H As handle, ByVal Number As Integer, ByVal Method As Integer) Export
	SetFilePointer(H,Number,0,Method)
End Sub
