#include Once "window9.bi"

Type TQUEUENODE
	
	As Any Ptr xValue
	
	As TQUEUENODE Ptr pNext =0
	
End Type

Type TQUEUE
	
	Declare Sub push(As Any Ptr)
	
	Declare Function pop(bFlagFreeMemoryStrings As Long = 0) As Any Ptr
	
	Declare Function front() As Any Ptr
	
	Declare Function back() As Any Ptr
	
	Declare Function size() As Long
	
	As Long iSize =0
	
	As TQUEUENODE Ptr pFirst =0
	
	As TQUEUENODE Ptr pEnd =0
	
End Type

Sub TQUEUE.push(xParam As Any Ptr)
	
	Dim As TQUEUENODE Ptr pTemp =New TQUEUENODE
	
	if pTemp then
		
		pTemp->xValue =xParam
		
		If pFirst =0 Then
			
			pFirst =pTemp
			
			pEnd =pTemp
			
			iSize =1
			
		Else
			
			pEnd->pNext =pTemp
			
			pEnd =pTemp
			
			iSize +=1
			
		Endif
		
	endif
	
End Sub

Function TQUEUE.pop(bFlagFreeMemoryStrings As Long = 0) As Any Ptr
	
	If iSize Andalso pFirst Then
		
		Dim As TQUEUENODE Ptr p =pFirst->pNext
		
		If bFlagFreeMemoryStrings Then
			
			If pFirst->xValue Then
				
				Deallocate(pFirst->xValue)
				
				Function = 0
				
			Endif
			
		Else
			
			Function =pFirst->xValue
			
		Endif
		
		Delete(pFirst)
		
		pFirst =p
		
		iSize -=1
		
	Endif
	
End Function

Function TQUEUE.front() As Any Ptr
	
	If iSize Then
		
		Return pFirst->xValue
		
	Endif
	
End Function

Function TQUEUE.back() As Any Ptr
	
	If iSize Then
		
		Return pEnd->xValue
		
	Endif
	
End Function

Function TQUEUE.size() As Long
	
	Return iSize
	
End Function

Function CreateQueue() As Any Ptr
	
	Return New TQUEUE
	
End Function

Function GetSizeQueue(p As Any Ptr) As Long
	
	If p Then
		
		Return Cast(TQUEUE Ptr , p)->iSize
		
	Endif
	
End Function

Function PopQueue(p As Any Ptr , bFlagFreeMemoryStrings As Long = 0) As Any Ptr
	
	If p Then
		
		Return Cast(TQUEUE Ptr , p)->pop(bFlagFreeMemoryStrings)
		
	Endif
	
End Function

Sub PushQueue(p As Any Ptr  , anyValue As Any Ptr)
	
	If p Then
		
		Cast(TQUEUE Ptr , p)->push(anyValue)
		
	Endif
	
End Sub

Sub PushStrQueue(p As Any Ptr  , anyValue As USTRING)
	
	If p Then
		
		#ifdef UNICODE
			Dim As Long iLen = Len(anyValue)
		#else
			Dim As Long iLen = Len(anyValue)
		#endif
		
		If iLen Then
			
			#ifdef UNICODE
				
				Dim As Wstring Ptr pws = Allocate(Sizeof(Wstring)*(iLen+1))
				
			#else
				
				Dim As Zstring Ptr pws = Allocate(iLen+1)
				
			#endif
			
			if pws then
				
				*pws = anyValue
				
				(*pws)[iLen] = 0
				
			endif
			
			Cast(TQUEUE Ptr , p)->push(pws)
			
		Else
			
			Cast(TQUEUE Ptr , p)->push(0)
			
		Endif
		
	Endif
	
End Sub

Function BackQueue(p As Any Ptr) As Any Ptr
	
	If p Then
		
		Return Cast(TQUEUE Ptr , p)->back()
		
	Endif
	
End Function

Function BackStrQueue(p As Any Ptr) As USTRING
	
	If p Then
		
		Dim As USTRING sRet
		
		#ifdef UNICODE
			Dim As Wstring Ptr pTemp = Cast(TQUEUE Ptr , p)->back()
		#else
			Dim As Zstring Ptr pTemp = Cast(TQUEUE Ptr , p)->back()
		#endif
		
		If pTemp Then
			
			sRet = *pTemp
			
		Endif
		
		Return sRet
		
	Endif
	
End Function

Function FrontQueue(p As Any Ptr) As Any Ptr
	
	If p Then
		
		Return Cast(TQUEUE Ptr , p)->front()
		
	Endif
	
End Function

Function FrontStrQueue(p As Any Ptr) As USTRING
	
	If p Then
		
		Dim As USTRING sRet
		
		#ifdef UNICODE
			Dim As Wstring Ptr pTemp = Cast(TQUEUE Ptr , p)->front()
		#else
			Dim As Zstring Ptr pTemp = Cast(TQUEUE Ptr , p)->front()
		#endif
		
		If pTemp Then
			
			sRet = *pTemp
			
		Endif
		
		Return sRet
		
	Endif
	
End Function

Sub FreeQueue(p As Any Ptr , bFlagFreeMemoryStrings As Long = 0)
	
	If p Then
		
		For i As Long = 1 To Cast(TQueue Ptr , p)->iSize
			
			Cast(TQueue Ptr , p)->pop(bFlagFreeMemoryStrings)
			
		Next
		
	Endif
	
End Sub

Sub DeleteQueue(p As Any Ptr , bFlagFreeMemoryStrings As Long = 0)
	
	If p Then
		
		For i As Long = 1 To Cast(TQueue Ptr , p)->iSize
			
			Cast(TQueue Ptr , p)->pop(bFlagFreeMemoryStrings)
			
		Next
		
		Delete Cast(TQueue Ptr , p)
		
	Endif
	
End Sub
