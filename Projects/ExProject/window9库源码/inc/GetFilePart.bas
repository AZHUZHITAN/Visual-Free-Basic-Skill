#include once "window9.bi"

Function GetFilePart(Byref sPath As USTRING) As USTRING Export
	Var Pos_=InStrRev(sPath,"\")
	Var len_=Len(sPath)
	Return Right(sPath,Len_-Pos_)   
End Function
