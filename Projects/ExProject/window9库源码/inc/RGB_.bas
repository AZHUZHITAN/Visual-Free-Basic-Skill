#include once "window9.bi"

Function RGB_(ByVal R As Ubyte, ByVal G As UByte,ByVal B As UByte) As Integer Export
	Return BGR(R,G,B)
End Function
