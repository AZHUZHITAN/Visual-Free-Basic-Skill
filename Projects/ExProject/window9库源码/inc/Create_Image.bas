#include once "window9.bi"

Function Create_Image(ByVal width_ As long, ByVal Height_ As long) As HBITMAP export
	Return CreateBitmap(width_ ,Height_,1,32,0)
End Function

