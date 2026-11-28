#include once "window9.bi"

Function GetSystemDir() As USTRING Export
	#ifdef UNICODE
		Dim sRet As USTRING = WSpace(512)
		GetSystemDirectory(cast(any ptr , *sRet),512)  	
	#else
		Dim sRet As zString*512
		GetSystemDirectory(Cast(LPSTR,@sRet),512)  	
	#EndIf
	Return sRet
End Function
