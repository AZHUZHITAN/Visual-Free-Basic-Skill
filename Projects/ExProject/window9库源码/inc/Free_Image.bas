#include once "window9.bi"

Sub Free_Image(ByVal bmp as HBITMAP) Export
	DeleteObject(bmp) 
End sub
