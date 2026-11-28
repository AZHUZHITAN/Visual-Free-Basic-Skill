#include once "window9.bi"

Function GetPathPart(ByRef sPath As USTRING) As USTRING Export
	dim as USTRING sRet
	Var Pos_=InStrRev(sPath,"\")
	sRet = Left(sPath,Pos_-1)
	Return sRet   
End Function 
