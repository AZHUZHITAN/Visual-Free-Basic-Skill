#include once "window9.bi"

Function GetTrackBarPos(ByVal gadget As long) As Integer Export
	Return SendMessage(GadgetID(gadget) , TBM_GETPOS, 0, 0 )
End Function
