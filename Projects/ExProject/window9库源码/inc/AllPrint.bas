#include once "window9.bi"

#ifndef CLRF
	#define CLRF  !"\n\r"
#EndIf

'打印通用结构体
Type All
	LenS As Integer '整个字符串的总长度
	lencurS As Integer '当前字符串长度
	count As Integer '打印区域内的行数
	find As Integer  '搜索变量
	curS As USTRING '当前字符串
	tempcurS As USTRING '临时字符串
	lpsize As SIZE '用于GetTextExtentPoint32函数的结构体
	FLX3 As Integer 'X轴无缩进打印区域尺寸
	FLY3 As Integer 'Y轴无缩进打印区域尺寸
	FLX4 As Integer 'X轴带缩进打印区域尺寸
	FLY4 As Integer 'Y轴带缩进打印区域尺寸
	frameL As Integer '左侧边距
	frameR As Integer '右侧边距
	frameT As Integer '顶部边距
	frameB As Integer '底部边距
	FLX1 As Single '逻辑坐标下桌面X轴尺寸
	FLY1 As Single '逻辑坐标下桌面Y轴尺寸
	FLX2 As Single '逻辑坐标下打印区域X轴尺寸
	FLY2 As Single '逻辑坐标下打印区域Y轴尺寸
	SCX As Single  'X轴桌面与打印区域的比例
	SCY As Single  'Y轴桌面与打印区域的比例
	hDesktopDC As HDC '桌面设备上下文
	hdc As HDC '临时设备上下文
	hdc1 As HDC '临时设备上下文
	brush As HBRUSH '绘图画刷
	hbmp As HBITMAP '临时位图
	size As BITMAP '用于获取位图尺寸的结构体
	hf As HFONT   '打印文本字体
	pd As PrintDlg  '打印对话框结构体
	psd As PAGESETUPDLG  '页面设置对话框结构体
	di As DOCINFO  '文档信息结构体
	R As RECT '打印区域坐标结构体
	countdoc As Integer '文档份数
	tempcount As Integer=1  '行计数器
End Type
Dim Shared obj As All

Namespace window9
	#if 0
		Type FontPrint
			Name_ As USTRING '字体名称
			size As Integer '字体大小
			BOLD As integer '加粗
			Italic As Integer '斜体
			Underline As Integer '下划线
			StrikeOut As Integer '删除线
		End Type
		Type SinglePoint
			x As Single 'X坐标
			y As Single 'Y坐标
		End Type
	#endif
	'初始化打印机，返回设备上下文
	function StartPrinter(ByRef Scale As SinglePoint Ptr, ByVal Flagstart As Integer) As HDC export
		'初始化打印对话框结构体
		obj.pd.lStructSize = SIZEOF(PrintDlg)
		obj.pd.Flags = PD_RETURNDC
		'弹出打印对话框
		IF PrintDlg(@obj.pd)=0 Then Exit function
		'获取桌面设备上下文及逻辑像素尺寸
		obj.hDesktopDC = GetDC( 0 )
		obj.FLX1 = GetDeviceCaps( obj.hDesktopDC, LOGPIXELSX)
		obj.FLY1 = GetDeviceCaps( obj.hDesktopDC, LOGPIXELSY)
		ReleaseDC( 0, obj.hDesktopDC)
		'获取打印区域逻辑像素尺寸
		obj.FLX2 = GetDeviceCaps(obj.pd.hDC, LOGPIXELSX)
		obj.FLY2 = GetDeviceCaps(obj.pd.hDC, LOGPIXELSY)
		'计算桌面与打印区域的比例
		if obj.FLX1 > obj.FLX2 then
			obj.SCX = obj.FLX1 / obj.FLX2
		else
			obj.SCX = obj.FLX2 / obj.FLX1
		EndIf
		if obj.FLY1 > obj.FLY2 then
			obj.SCY = obj.FLY1 / obj.FLY2
		else
			obj.SCY = obj.FLY2 / obj.FLY1
		EndIf
		obj.FLX3 = GetDeviceCaps( obj.pd.hDC, HORZRES)
		obj.FLY3 = GetDeviceCaps( obj.pd.hDC, VERTRES)
		If Scale<>0 Then
			Scale->x=obj.SCX:Scale->y=obj.SCY
		EndIf
		obj.countdoc=obj.pd.nCopies
		win9SetDCPrint(obj.pd.hDC)
		If Flagstart=1 Then StartDoc (obj.pd.hDC, @obj.di)
		Return obj.pd.hDC
	End Function
	'停止打印机，释放资源
	Sub StopPrinter() Export
		EndDoc obj.pd.hDC
		DeleteDC obj.pd.hDC
		DeleteObject(obj.hf)
	End Sub
	'开始打印文档
	Sub DocumentStart() Export
		StartDoc (obj.pd.hDC, @obj.di)
	End Sub
	'结束打印文档
	Sub DocumentEnd() Export
		EndDoc obj.pd.hDC
	End Sub
	'获取打印份数
	function GetCountDoc()As Integer Export
	Return obj.countdoc
	End function
	'设置页面边距（弹出页面设置对话框）
	Sub FramePage(ByRef Left_ As Integer,ByRef Right_ As Integer,ByRef Top As Integer,ByRef Bottom As Integer) Export
		'初始化页面设置对话框结构体
		obj.psd.Flags = PSD_MARGINS
		obj.psd.lStructSize=SizeOf(PAGESETUPDLG)
		obj.psd.rtMargin.left=Left_*100:obj.psd.rtMargin.right=Right_*100
		obj.psd.rtMargin.top=Top*100:obj.psd.rtMargin.bottom=Bottom*100
		'弹出页面设置对话框
		PageSetupDlg(@obj.psd)
		'获取页面文本边距
		obj.frameL=(obj.psd.rtMargin.left\100):obj.frameR=(obj.psd.rtMargin.right\100)
		obj.frameT=(obj.psd.rtMargin.top\100):obj.frameB=(obj.psd.rtMargin.bottom\100)
		Left_=obj.frameL:Right_=obj.frameR:Top=obj.frameT:Bottom=obj.frameB
	End Sub
	'打印文本
	Sub PrintText(ByRef text As USTRING, byval L As Integer, byval T As Integer, byval R As Integer, byval B As Integer, byval flag As Integer) Export
		If L=0 Then
			obj.r.left=obj.frameL*obj.SCX
		Else
			obj.r.left=L*obj.SCX
		EndIf
		If R=0 Then
			obj.r.right=obj.FLX3-obj.frameR*obj.SCX
		Else
			obj.r.right=R*obj.SCX
		EndIf
		If T=0 Then
			obj.r.top=obj.frameT*obj.SCY
		Else
			obj.r.top=T*obj.SCY
		EndIf
		If B=0 Then
			obj.r.bottom=obj.FLY3-obj.frameB*obj.SCY
		Else
			obj.r.bottom=B*obj.SCY
		EndIf
		#ifdef UNICODE
			DrawText (obj.pd.hDC,*text,Len(text) ,@obj.r,flag)
		#else	
			DrawText (obj.pd.hDC,text,Len(text) ,@obj.r,flag)
		#EndIf		
	End Sub
	'打印图片
	Sub PrintImage(ByVal bitmap_ As HBITMAP,ByVal x As Integer, ByVal y As Integer) Export
		obj.brush=CreatePatternBrush(bitmap_)
		obj.hdc1=GetDC(0)
		obj.hdc=CreateCompatibleDC(obj.hdc1)
		obj.hbmp=CreateCompatibleBitmap(obj.hdc1,2000,2000)
		SelectObject(obj.hDC,obj.hbmp)
		SetBrushOrgEx(obj.hdc,x,y,0)
		SelectObject(obj.hDC,obj.brush)
		getobject(bitmap_,sizeof(BITMAP),@obj.size)
		Rectangle(obj.hDC, x,y,x+obj.size.bmWidth ,y+obj.size.bmHeight)
		StretchBlt(obj.pd.hDC,x*obj.SCX,Y*obj.SCY,obj.size.bmWidth*obj.SCX,obj.size.bmHeight*obj.SCY,obj.hdc,X,Y,obj.size.bmWidth,obj.size.bmHeight,SRCCOPY)
		DeleteObject(obj.brush): deleteDC(obj.hdc):deleteDC(obj.hdc1):DeleteObject(obj.hbmp)
	End Sub
	'设置打印机颜色（文本色/背景色）
	Sub ColorPrinter(byval ColorText As Integer=0, byval colorBK As Integer=-1, byval Flag As Integer=1) Export
		'将颜色加载到设备上下文
		Select Case flag
			Case 1
				SetTextColor(obj.pd.hDC,colorText)
			Case 2
				SetBkColor(obj.pd.hDC,colorBK)
			Case 3
				SetBkColor(obj.pd.hDC,colorBK)
				SetTextColor(obj.pd.hDC,colorText)
		End Select
	End Sub
	'设置打印字体
	Sub FontPrinter(byval Font As FontPrint Ptr) Export
		'加载或指定字体
		Dim font_ As FontPrint Ptr=Font
		If Font=0 Then
			obj.hf=cast(HFONT,LoadFont("Arial",10*obj.SCX))
		Else
			#ifdef UNICODE
				obj.hf=cast(HFONT,LoadFont(*(font_->Name_),font_->size*obj.SCX,,font_->BOLD,font_->italic,font_->Underline,font_->StrikeOut))
			#else	
				obj.hf=cast(HFONT,LoadFont(font_->Name_,font_->size*obj.SCX,,font_->BOLD,font_->italic,font_->Underline,font_->StrikeOut))
			#EndIf			
		EndIf
		'将字体加载到设备上下文
		SelectObject(obj.pd.hDC,Cast(HGDIOBJ,obj.hf))
	End Sub
	'获取打印区域总尺寸
	Sub GetFullSize(ByRef X As Integer, ByRef Y As Integer) Export
		X=obj.FLX3:Y=obj.FLY3
	End Sub
	'获取打印区域可容纳的行数
	function GetCountLine() As Integer  Export
		GetTextExtentPoint32(obj.pd.hDC,"TEST",4,@obj.lpsize)
		obj.count=(obj.FLY3-obj.frameT*obj.SCY-obj.frameB*obj.SCY)\obj.lpsize.cy
		Return obj.count
	End Function
	'获取打印区域实际可用尺寸（扣除边距）
	Sub GetRealSize(ByRef X As Integer, ByRef Y As Integer)  Export
		obj.FLX4=obj.FLX3-obj.frameL*obj.SCX-obj.frameR*obj.SCX
		obj.FLY4=obj.FLY3-obj.frameT*obj.SCY-obj.frameB*obj.SCY
		X=obj.FLX4:Y=obj.FLY4
	End Sub
	'获取字符串的像素宽高
	sub GetLenString(ByRef sText As USTRING, ByRef X As Integer, ByRef Y As Integer)  Export
		#ifdef UNICODE
			GetTextExtentPoint32(obj.pd.hDC,*sText,len(sText),@obj.lpsize)
		#else	
			GetTextExtentPoint32(obj.pd.hDC,sText,len(sText),@obj.lpsize)
		#EndIf		
		X=obj.lpsize.cx : Y=obj.lpsize.cy
	End Sub
	'开始新的打印页
	Sub PageStart()  Export
		StartPage (obj.pd.hDC)
	End Sub
	'结束当前打印页
	Sub PageEnd()  Export
		EndPage (obj.pd.hDC)
	End Sub
End Namespace