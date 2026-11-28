'-----------------------------------------------------------------------------
' 由 VisualFreeBasic 6.0.5 生成的源代码
' 生成时间：2026年07月25日 16时54分22秒
' 更多信息请访问 www.yfvb.com 
'-----------------------------------------------------------------------------

#libpath "K:\VISUAL~1.0(\Libs\System\window9\Lib\32"' 这里是全局定义源码，所有type、全局变量、函数定义 都在此处。
#include Once "system\window9\window9.bi"
Declare Function gFLY_GetFontHandles(mFont As String) As HFONT
Declare Function GetCodeColorGDI(coColor As Long,defaultColor As Long =-1) As Long
Declare Function GetCodeColorGDIplue(coColor As Long,defaultColor As Long =0) As Long
Declare Function FF_AddTooltip(hWndForm AS HWND, strTooltipText AS wString, bBalloon AS Long, X as Long = 0, Y As Long = 0, W As Long = 0, H As Long = 0) As HWND
Declare Sub FLY_VFB_Layout_hWndForm(hWndForm As HWND) 
Declare Sub FLY_VFB_Layout_Handle(fp As FormControlsPro_TYPE ptr, pWidth AS LONG, pHeight AS LONG, nWidth AS LONG, nHeight AS LONG, ByRef x AS LONG, ByRef y AS LONG, ByRef xWidth AS LONG, ByRef yHeight AS LONG)
#include Once "win/winsock2.bi" '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\forms\Form1.frm|1]
#include Once "public\graphics\yGDIResourcePool .bi" '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|402]
#include Once "win/winsock2.bi" '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|2348]
#Include Once "vbcompat.bi" '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|2376]

Type yGDI '勇芳GDI类 '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|403]
Private : '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|404]
m_ps        As PAINTSTRUCT      '绘画范围，就是排除被遮挡部分，系统处理，我们只要这么写就可以了。 '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|405]
m_hBmp2     As HBITMAP          ' 内存DC的位图句柄 '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|406]
tFont       As HFONT            '字体句柄，已经使用GDI资源池，千万不要 用 DeleteObject tFont '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|407]
nPen        As HPEN             'GDI 画笔句柄，已经使用GDI资源池，千万不要 用 DeleteObject nPen 销毁 '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|408]
nBrush      As HBRUSH           'GDI 刷子句柄，已经使用GDI资源池，千万不要 用 DeleteObject nBrush '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|409]
matrix      As GpMatrix Ptr     'GDI+ 矩阵，为了实现 缩放+平移+旋转 '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|410]
nfontFamily As GpFontFamily Ptr 'GDI+ 字体句柄 '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|411]
nfontSize   As Single           'GDI+ 字体大小 '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|412]
nFontStyle  As Long             'GDI+ 字体 加粗，斜体等 '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|413]
 '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|414]
Declare Function IconFileToBitmap(IconFile As Wstring, ByVal Background As ULong, ImgType As Integer = IMAGE_ICON) As HBITMAP '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|415]
 '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|416]
Public : '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|417]
nGpPen    As GpPen Ptr   'GDI+ 笔 '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|418]
nGpBrush  As GpBrush Ptr 'GDI+ 刷 '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|419]
nGpimage  As GpImage Ptr 'GDI+ 位图，用来画图，加载图片存在这里 '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|420]
nPath     As GpPath Ptr  'GDI+ 路径 '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|421]
m_Bmp     As HBITMAP     ' yGDI的位图句柄 '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|422]
m_Dc      As HDC         ' yGDI的主DC '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|423]
m_bDc     As HDC         ' 辅助DC 加载文件或资源里的图像画到这DC，用于拷贝到主DC '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|424]
m_nDC     As HDC         ' 目标DC，与控件或窗口关联的DC，一般不使用 '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|425]
m_GpDC    As GpGraphics Ptr ' 主DC 的 GDI+句柄 '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|426]
m_WndForm As hWnd ' 目标控件或窗口的句柄 '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|427]
m_Width   As Long ' 目标控件或窗口的客户区画画矩形的大小 '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|428]
m_Height  As Long ' 目标控件或窗口的客户区画画矩形的大小 '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|429]
m_X       As Long ' 目标控件或窗口的开始画画位置 '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|430]
m_Y       As Long ' 目标控件或窗口的开始画画位置 '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|431]
m_YN      As Long ' 是绘图消息还是普通的画画 '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|432]
'{代码不提示} '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|433]
m_DpiX      As Single ' DPI比率，DpiScaleF(1)，默认支持高DPI，画画时按100%写，自动转换支持高DPI，设置 =1 不支持 '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|434]
m_DpiY      As Single ' DPI比率，DpiScaleF(1)， '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|435]
m_ImgWidth  As Long   ' 加载GDI图像后，图像的尺寸 '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|436]
m_ImgHeight As Long   ' 加载GDI图像后，图像的尺寸 '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|437]
'{代码可提示} '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|438]
Declare Constructor(ByVal hWndForm As hWnd = 0, clrBkg As Long = -1, ByVal YN_WM_PAINT As Long = False, x As Long = 0, y As Long = 0, w As Long = 0, h As Long = 0, win As Long = 0) '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|439]
Declare Constructor(nDC As HDC, nDpi As Long = 0, x As Long = 0, y As Long = 0, w As Long = 0, h As Long = 0) '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|440]
Declare Destructor '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|441]
Declare Property Dpi() As Single '返回/设置 DPI比率 ,设置少于或等于零，就设置为当前系统屏幕的DPI。 '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|442]
Declare Property Dpi(ByVal nDpi As Single) '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|443]
Declare Sub MemDC(w As Long, h As Long, nDpi As Long = 0) ' 创建内存DC，并不画画输出 可以使用 gg.m_Dc 来使用这个DC ,注意：全局变量时，不要创建，否则类结束执行 GdipDeleteGraphics(m_GpDC)  就奔溃 '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|444]
Declare Function SaveBitmap(ByRef wszFileName As Wstring, ByRef wszMimeType As Wstring = "image/bmp") As Long ' {2."image/bmp" Bitmap图像格式(bmp)."image/gif" = GIF图像格式(gif)."image/jpeg" = JPEG图像格式(jpg)."image/png" = PNG图像格式(png)."image/tiff" = TIFF图像格式(tiff)} '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|445]
 '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|446]
Declare Sub Redraw() '立即刷新显示画面，不然要等销毁本类时才显示 '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|447]
Declare Sub Cls(ByVal clrBkg As Long = -1) '清除屏幕 '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|448]
'GDI 画图 '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|449]
Declare Sub Pen(ByVal cWidth As Long, ByVal crColor As Long, ByVal iStyle As Long = PS_SOLID) '设置笔，画框线用 {3.PS_NULL 无线.PS_SOLID 实线.PS_DASH 虚线.PS_DOT 点线.PS_DASHDOT 点划线.PS_DASHDOTDOT 点-点划线.PS_INSIDEFRAME 由椭圆、矩形、圆角矩形、饼图以及弦等生成的封闭对象框时，画线宽度向内扩展。如指定的准确RGB颜色不存在，就进行抖动处理} '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|450]
Declare Sub Brush(ByVal crColor As Long = -1) '设置刷子，用于填充颜色 -1为空刷子 '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|451]
Declare Sub BrushHatch(fnStyle As Long, crColor As Long = 0) '设置 样式 刷子，用于填充 {1.HS_BDIAGONAL 从右到左45度 斜纹.HS_CROSS 十字线.HS_DIAGCROSS 45度十字线.HS_FDIAGONAL 从左到右45度 斜纹.HS_HORIZONTAL 水平纹.HS_VERTICAL 垂直纹} '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|452]
Declare Sub DrawLine(ByVal X1 As Long, ByVal Y1 As Long, ByVal X2 As Long, ByVal Y2 As Long) '画线条，位置1到位置2 '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|453]
Declare Sub DrawArc(ByVal X As Long, ByVal Y As Long, ByVal W As Long, ByVal H As Long, ByVal StartAngle As Single, ByVal EndAngle As Single) '画圆弧，x y w h 一个假想的圆，位置和宽度高度 , StartAngle 相对于x轴的起始角度（以度为单位）。0度为原的右边中部 , EndAngle 顺时针转了多少角度 '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|454]
Declare Sub DrawFrame(ByVal X As Long, ByVal Y As Long, ByVal W As Long = 0, ByVal H As Long = 0) '画框 位置和宽度高度 '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|455]
Declare Sub DrawCircleFrame(ByVal X As Long, ByVal Y As Long, ByVal W As Long, ByVal H As Long, ByVal wC As Long, ByVal hC As Long) '描绘一个圆角矩形，位置和宽度高度、宽圆和高度圆 '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|456]
Declare Sub DrawEllipse(ByVal X As Long, ByVal Y As Long, ByVal W As Long, ByVal H As Long) '描绘一个椭圆，位置和宽度高度 '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|457]
Declare Sub DrawPolygon(POINTS() As Point) '描绘多边形 顶点数必须大于或等于2。 '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|458]
'GDI 文字 '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|459]
Declare Sub Font(fName As Wstring = "Microsoft YaHei", ByVal fSize As Long = 9, ByVal Bold As UByte = False, Italic As UByte = False, ByVal Underline As UByte = False, ByVal StrikeOut As UByte = False) '设置字体{3.True.False}{4.True.False}{5.True.False}{6.True.False} {1."Arial"."SimSun" 宋体."SimHei" 黑体."FangSong" 仿宋."KaiTi" 楷体."Consolas"."Tahoma"} '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|460]
Declare Sub FontEx(fName As Wstring = "Microsoft YaHei", fSizeH As Long = 9, fSizeW As Long = 0, Angle As Single = 0, ByVal Bold As Long = FW_NORMAL, Italic As UByte = False, ByVal Underline As UByte = False, ByVal StrikeOut As UByte = False) '设置字体扩展，带宽度和旋转角度。{3.True.False}{4.True.False}{5.True.False}{6.True.False}{1."Arial"."SimSun" 宋体."SimHei" 黑体."FangSong" 仿宋."KaiTi" 楷体."Consolas"."Tahoma"} '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|461]
Declare Sub SetColor(ByVal tColor As Long, ByVal bColor As Long = -1)      '设置文本颜色，字色和字的背景色，背景值-1为透明背景。 '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|462]
Declare Sub DrawString(ByVal X As Long, ByVal Y As Long, nText As Wstring) '描绘制指定的文本字符串 '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|463]
Declare Sub DrawStringFC(ByVal X As Long, ByVal Y As Long, nText As Wstring, tColor As Long, nName As Wstring = "Microsoft YaHei", ByVal fSize As Long = 9, ByVal Bold As UByte = False) '描绘制指定的文本字符串，带字体和颜色 '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|464]
Declare Function DrawTextS(X As Long, Y As Long, W As Long, H As Long, nText As Wstring, uFormat As ULong = 0) As Long '指定的矩形中绘制格式化的文本，样式为组合，见VFB帮助。 '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|465]
Declare Function DrawTextFC(X As Long, Y As Long, W As Long, H As Long, nText As Wstring, uFormat As ULong = 0, tColor As Long, nName As Wstring = "Microsoft YaHei", ByVal fSize As Long = 9, ByVal Bold As UByte = False) As Long '指定的矩形中绘制格式化的文本，带字体和颜色，样式为组合，见VFB帮助。 '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|466]
Declare Sub DrawFrameStr(ByVal X As Long, ByVal Y As Long, nText As Wstring) '描绘描边字，轮廓字，轮廓先设置笔，字为正常字 '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|467]
Declare Sub DrawFrameStrR(ByVal X As Long, ByVal Y As Long, nText As Wstring, bColor As Long) '绕写方式的轮廓字 '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|468]
Declare Sub DrawFrameText(X As Long, Y As Long, W As Long, H As Long, nText As Wstring, uFormat As ULong = 0) '描绘描边字，轮廓字，轮廓先设置笔，字为正常字 '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|469]
Declare Sub DrawFrameTextR(X As Long, Y As Long, W As Long, H As Long, nText As Wstring, bColor As Long, uFormat As ULong = 0) '绕写方式的轮廓字 '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|470]
Declare Function GetTextWidth(nText As Wstring)  As Long '获取文本显示宽度，自动支持DPI感知，为 100% DPI 时的数字。假如 DPI比率=1 则是实际像素值 '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|471]
Declare Function GetTextHeight(nText As Wstring) As Long '获取文本显示高度，自动支持DPI感知，为 100% DPI 时的数字。假如 DPI比率=1 则是实际像素值 '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|472]
'GDI 位图 '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|473]
Declare Sub InvertPixels(X As Long, Y As Long, W As Long, H As Long) '将指定的矩形中像素颜色翻转 '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|474]
Declare Function GetPixel(ByVal x As Long, ByVal y As Long) As Long '获取像素点颜色 '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|475]
Declare Function SetPixel(ByVal x As Long, ByVal y As Long, ByVal crColor As Long) As Long '设置像素点颜色 '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|476]
 '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|477]
Declare Sub DrawImgRes(hInst As HINSTANCE, ResName As String, X As Long, Y As Long, W As Long = 0, H As Long = 0, dimPercent As Long = 0, bGrayScale As Long = False) '直接画资源里的图片或ICO，必须是格式为.png，.jpg，.gif，.tiff，.ani, .ico, .cur 的图 {8.True 转换成灰度.False}{7.0 调高亮度百分比.50 从1到99.99 最高99} '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|478]
Declare Sub DrawImgFile(FileName As Wstring, X As Long, Y As Long, W As Long = 0, H As Long = 0, dimPercent As Long = 0, bGrayScale As Long = False) '直接画文件的图片 {7.True 转换成灰度.False}{6.0 调高亮度百分比.50 从1到99.99 最高99} '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|479]
Declare Sub DrawImgBuffer(Buffer As Any Ptr, BufferSize As ULong, X As Long, Y As Long, W As Long = 0, H As Long = 0, dimPercent As Long = 0, bGrayScale As Long = False) '直接内存中文件数据的图片 {7.True 转换成灰度.False}{6.0 调高亮度百分比.50 从1到99.99 最高99} '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|480]
Declare Sub LoadImgFile(FileName As Wstring, dimPercent As Long = 0, bGrayScale As Long = False, clrBackground As Long = 0) '加载文件图像到 m_bDc ，便于后面重复使用，再次加载将消耗前面加载的。 {3.True 转换成灰度.False}{2.0 调高亮度百分比.50 从1到99.99 最高99} '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|481]
Declare Function LoadImgRes(hInst As HINSTANCE, ResName As Wstring, dimPercent As Long = 0, bGrayScale As Long = False, clrBackground As Long = 0) As HANDLE '加载资源图像到 m_bDc ，便于后面重复使用，成功返回图像句柄，失败返回0(再次加载将消耗前面加载的句柄)  {4.True 转换成灰度.False}{3.0 调高亮度百分比.50 从1到99.99 最高99} '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|482]
Declare Sub LoadBmpRes(hInst As HINSTANCE, ResName As Wstring, dimPercent As Long = 0, bGrayScale As Long = False) '加载资源中BMP图像到 m_bDc ，便于后面重复使用，再次加载将消耗前面加载的。 {4.True 转换成灰度.False}{3.0 调高亮度百分比.50 从1到99.99 最高99} '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|483]
Declare Sub DrawCopyImg(xDest As Long, yDest As Long, wDest As Long, hDest As Long, xSrc As Long, ySrc As Long, wSrc As Long, hSrc As Long, rop As DWORD = SRCCOPY) '描绘由LoadImg加载来的图,主要用来像画工具栏里的小按钮{9.SRCAND AND合并(光栅操作代码).SRCCOPY 直接拷贝.SRCERASE 目标取反合并.SRCINVERT Xor合并.SRCPAINT Or合并.WHITENESS 调色板1索引.BLACKNESS 调色板0索引.DSTINVERT 目标取反.MERGECOPY And源模式组合.MERGEPAINT Or反向源.NOTSRCCOPY 源取反拷贝 .NOTSRCERASE Or组合源，合成后取反.PATCOPY 模式拷贝.PATPAINT Or源取反与模式并.PATINVERT Xor源合并} '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|484]
Declare Sub DrawCopyImgAlpha(xDest As Long, yDest As Long, wDest As Long, hDest As Long, xSrc As Long, ySrc As Long, wSrc As Long, hSrc As Long, TeMeDu As Long)    '半透明 描绘由LoadImg加载来的图，TeMeDu为透明度 '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|485]
Declare Sub DrawCopyImgColor(xDest As Long, yDest As Long, wDest As Long, hDest As Long, xSrc As Long, ySrc As Long, wSrc As Long, hSrc As Long, tColor As Long)    '扣色 描绘由LoadImg加载来的图 '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|486]
Declare Sub DrawCopyImgRotate(xDest As Long, yDest As Long, wDest As Long, hDest As Long, xSrc As Long, ySrc As Long, wSrc As Long, hSrc As Long, angle As Long)    '旋转描绘由LoadImg加载来的图,angle=角度0--360 '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|487]
Declare Sub DrawCopyImgPlgBlt(tlX As Long, tlY As Long, rlX As Long, rlY As Long, lbX As Long, lbY As Long, xSrc As Long, ySrc As Long, wSrc As Long, hSrc As Long) '异形描绘由LoadImg加载来的图,就是将正常四边形的三个角画到下面坐标产生异形： tlX,tlY=左上角, rlX,rlY=右上角, lbX,lbY=左下角 '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|488]
Declare Sub LoadImgBuffer(Buffer As Any Ptr, BufferSize As ULong, dimPercent As Long = 0, bGrayScale As Long = False, clrBackground As Long = 0) '从内存中文件数据加载图片到像到 m_bDc ，便于后面重复使用，再次加载将销毁前面加载的。 {4.True 转换成灰度.False}{3.0 调高亮度百分比.50 从1到99.99 最高99} '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|489]
'GDI+ 画图  ------------------------- '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|490]
'坐标体系 '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|491]
Declare Sub GpRotate(angle As Single, centerX As Single, centerY As Single) '旋转画布，此代码后，所有绘画都被旋转，之前的绘画不会。centerX,centerY 是旋转中心点 ，问了AI说，频繁旋转，性能消耗很大，一个绘画中只使用几次就好。 '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|492]
'轮廓、外框 '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|493]
Declare Sub GpPen(nWidth As REAL, nColor As ARGB = &HFF000000, endW As REAL = 0, endH As REAL = 0, isFilled As BOOL = 0, startW As REAL = 0, startH As REAL = 0, startCap As GpLineCap = 0, endCap As GpLineCap = 0) 'GDI+ 设置笔，画框线用,参数1：宽度=0（不画线）,参数2：颜色，带透明度 A 用RGBA (r, g, b, a),参数34：终点箭头宽高，参数5：{5.True 填充箭头.False 不填充箭头}，参数67：起点箭头宽高，参数89：起点和终点键帽，设置了箭头，键帽就不生效{8.LineCapFlat 平的.LineCapSquare 正方.LineCapRound 圆形.LineCapTriangle 三角.LineCapNoAnchor}{9.LineCapFlat 平的.LineCapSquare 正方.LineCapRound 圆形.LineCapTriangle 三角.LineCapNoAnchor} '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|494]
Declare Sub GpArrowCap(W As REAL, H As REAL, isFilled As BOOL, W2 As REAL = 0, H2 As REAL = 0) 'GDI+ 给笔设置箭头 终点(w h) 起点(w2 h2) 的箭头键帽，和填充， 先设置笔后才能设置键帽 '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|495]
Declare Sub GpCap(startCap As GpLineCap, endCap As GpLineCap) 'GDI+ 给笔设置键帽 起点和终点{1.LineCapFlat 平的.LineCapSquare 正方.LineCapRound 圆形.LineCapTriangle 三角.LineCapNoAnchor}{2.LineCapFlat 平的.LineCapSquare 正方.LineCapRound 圆形.LineCapTriangle 三角.LineCapNoAnchor} '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|496]
'填充 '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|497]
Declare Sub GpBrush(GDIplue_Color As ARGB = 0) 'GDI+ 设置纯色刷子，用于填充颜色 0为空刷子  GDIplue（GDI+）颜色，带透明度 A ，用：RGBA (r, g, b, a) '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|498]
Declare Sub GpBrushGradient(X1 As Long, Y1 As Long, X2 As Long, Y2 As Long, Color1 As ARGB, Color2 As ARGB, WrapMode As Long) 'GDI+ 渐变刷子 {7.WrapModeTile =0 平铺而不翻转.WrapModeTileFlipX =1 平铺水平翻转.WrapModeTileFlipY =2 平铺垂直翻转.WrapModeTileFlipXY =3 平铺垂直翻转，平铺水平翻转.WrapModeClamp =4 不进行平铺} '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|499]
'描绘 '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|500]
Declare Sub GpDrawLine(X1 As Single, Y1 As Single, X2 As Single, Y2 As Single) 'GDI+ 画线 '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|501]
Declare Sub GpDrawArc(X As Single, Y As Single, W As Single, H As Single, StartAngle As Single, sweepAngle As Single) 'GDI+ 画圆弧，x y w h 一个假想的圆，位置和宽度高度 , StartAngle 相对于x轴的起始角度。0度为原的右边中部 , EndAngle 顺时针转了多少角度 '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|502]
Declare Sub GpDrawFrame(X As Single, Y As Single, W As Single, H As Single) 'GDI+ 画框 '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|503]
Declare Sub GpDrawCircleFrame(X As Single, Y As Single, W As Single, H As Single, wC As Single, hC As Single, yu As ULong = 1 Or 2 Or 4 Or 8) 'GDI+ 描绘一个圆角矩形，位置和宽度高度、宽圆和高度圆{7.1 左上角.2 左下角.4 右上角.8 右下角} '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|504]
Declare Sub GpDrawEllipse(X As Single, Y As Single, W As Single, H As Single) 'GDI+ 描绘一个椭圆 '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|505]
Declare Sub GpDrawPolygon(POINTS() As GpPointF, FillMode As Long = 0)         'GDI+ 描绘一个多边形 顶点数必须大于或等于2。封闭区域填充模式 {2.0 指定根据偶数奇偶校验规则填充区域.1 指定根据非零绕组规则填充区域} {3.0 折线拐角：尖角} '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|506]
'路径 '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|507]
Declare Sub GpPathNew(brushMode As Long = FillModeAlternate) 'GDI+ 开始新的路径，如果有上次的路径将会被销毁，然后可以添加各种路径 {1.FillModeAlternate 奇偶校验规则填充区域.FillModeWinding 非零绕组规则填充区域} '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|508]
Declare Sub GpPathDraw() 'GDI+ 描绘路径，新路径需要先添加路径 '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|509]
Declare Sub GpPathLine(X1 As Single, Y1 As Single, X2 As Single, Y2 As Single) 'GDI+ 路径上添加一个直线 '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|510]
Declare Sub GpPathArc(X As Single, Y As Single, W As Single, H As Single, StartAngle As Single, sweepAngle As Single) 'GDI+ 路径上添加一个圆弧，x y w h 一个假想的圆，位置和宽度高度 , StartAngle 相对于x轴的起始角度。0度为原的右边中部 , EndAngle 顺时针转了多少角度 '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|511]
Declare Sub GpPathBezier(X1 As Single, Y1 As Single, X2 As Single, Y2 As Single, X3 As Single, Y3 As Single, X4 As Single, Y4 As Single) 'GDI+ 路径上添加一个贝塞尔曲线，x1y1=起点 x4y4=终点 x2y2=第一个控制点 x3y3=第二个控制点 '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|512]
Declare Sub GpDrawTextPath(X As Single, Y As Single, W As Single, H As Single, nText As Wstring) 'GDI+ 路径方式绘制文本(xywh显示超过范围会被切割不显示，宽度不够会自动换行显示)用GpBrush设置文字颜色，GpPen设置文字轮廓 '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|513]
'文字 '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|514]
Declare Sub GpFont(fName As Wstring = "Microsoft YaHei", fSize As Single = 9, Bold As UByte = False, Italic As UByte = False, Underline As UByte = False, StrikeOut As UByte = False) '设置 GDI+ 字体（不支持符号字体）  fSize是GDI的字号{3.True.False}{4.True.False}{5.True.False}{6.True.False} {1."Arial"."SimSun" 宋体."SimHei" 黑体."FangSong" 仿宋."KaiTi" 楷体."Consolas"."Tahoma"} '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|515]
Declare Sub GpDrawFrameStr(X As Single, Y As Single, nText As Wstring, HFONT As Wstring = "Microsoft YaHei", hSize As Long = 9) '描绘描边字，轮廓字，轮廓先设置笔，字为正常字，默认9号字 '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|516]
'图像 '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|517]
Declare Function GpLoadImgFile(FileName As Wstring) As HANDLE '加载文件图像到 nGpimage ，便于后面重复使用，成功返回图像句柄，失败返回0(再次加载将销毁前面加载的句柄）。 '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|518]
Declare Function GpLoadImgRes(hInst As HINSTANCE, ResName As Wstring)    As HANDLE '加载资源图像到 nGpimage ，便于后面重复使用，成功返回图像句柄，失败返回0(再次加载将销毁前面加载的句柄）。 '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|519]
Declare Function GpLoadImgBuffer(Buffer As Any Ptr, BufferSize As ULong) As HANDLE '从内存中图像到 nGpimage ，成功返回图像句柄，失败返回0(再次加载将销毁前面加载的句柄）。 '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|520]
Declare Sub GpDrawCopyImg(xDest As Single, yDest As Single, wDest As Single, hDest As Single, xSrc As Single, ySrc As Single, wSrc As Single, hSrc As Single) '描绘由LoadImg加载来的图,主要用来像画工具栏里的小按钮 '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|521]
'矢量图标 '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|522]
Declare Sub GpDrawVectorIcon(x As Single, y As Single, w As Single, h As Single, VIco As String, VColor As String = "") 'GDI+ 描绘矢量图标，VIco=绘画描述字符串。VColor=颜色列表，替换VIco里的颜色,Name是图标名称，VIco里可能很多图标，用Name识别，没名就画第一个。 '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|523]
 '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|524]
 '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|525]
 '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|526]
End Type '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|527]
Declare Function DpiScaleI(xy As Long) As Long '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|351]
Declare Function DpiUnScaleI(xy As Long) As Long '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|362]
Declare Function FF_GetRegistryString(ByVal hLocation As HANDLE, sSubKeys As CWSTR , sValueName As CWSTR ,  sDefault As CWSTR ) As CWSTR '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|2251]
Declare Function vbSplit(SourceStr as String, delimeter as String, StrArray() as String) as Long '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|2274]
Declare Sub URL_FenLiYuMinLuJing(URL as String, domain as String, path as String, ByRef port as UShort) '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|2304]
Declare Function resolveHost(ByRef hostname as String) as Long '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|2349]
Declare Function NowString(ByVal aa as Long = 0) as String '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|2377]
Declare Function FF_Control_GetCheck( ByVal hWndControl As HWND ) As Long '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|2390]
Declare Function FF_SetRegistryString(ByVal hLocation as HKEY, sSubKeys as CWSTR, sValueName as CWSTR, sData as CWSTR) as Long '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|2416]
Declare Function FF_DeleteRegistryKey(ByVal hLocation as HANDLE, sSubKeys as CWSTR, sValueName as CWSTR) as Long '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|2446]
Declare Function LenW(wszStr As StringW) As Integer '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|2465]
Declare Sub FF_Redraw(HWND_F as HWnd ) '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|2470]
Declare Sub DrawLine(ByVal hDC as hDC, ByVal X1 as Integer, ByVal Y1 as Integer, ByVal X2 as Integer, ByVal Y2 as Integer, _ '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|2489]
ByVal nPenStyle as Integer, ByVal nWidth as Integer, ByVal crColor as Long) '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|2490]
Declare Sub DrawFrame(DC as hDC, X1 as Long, Y1 as Long, X2 as Long, Y2 as Long, C as Long, L as Long = PS_NULL, cL as Long = 0, wL as Long = 1) '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|2520]
Declare Sub DrawCircleFrame(ByVal sDC as hDC, ByVal X as Long, ByVal Y as Long, ByVal hWidth as Long, ByVal hHeight as Long, ByVal xCircle as Long, ByVal yCircle as Long, _ '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|2561]
ByVal LineWidth as Long, ByVal LineType as Long , ByVal bColor as Long, ByVal tColor as Long) '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|2562]
Declare Sub DrawEllipse(ByVal hDC as hDC, ByVal X as Integer, ByVal Y as Integer, ByVal hWidth as Integer, ByVal hHeight as Integer, _ '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|2614]
ByVal LineType as Integer ,ByVal LineWidth as Integer, ByVal bColor as  Integer , ByVal tColor as  Integer ) '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|2615]
Declare Function GetTextWidth(ByVal DC as hDC, nText as String) as Long '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|2658]
Declare Function GetTextHeight(ByVal DC as hDC, nText as String) as Long '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\release\CODEGEN_07e63zv8_UTILITY.inc|2665]

#include once "Form\ClsForm_e.inc"
#include once "ClsControl.inc"
#include once "ClsVirtualCl.inc"

#include once "Label\ClsLabel_e.inc"

#include once "CheckBox\ClsCheckBox_e.inc"

#include once "Button\ClsButton_e.inc"

#include once "Timer\ClsTimer_e.inc"

#include once "Picture\ClsPicture_e.inc"


Type Form1_Class_Form Extends Class_Form
    Label1 As Class_Label
    Label2 As Class_Label
    Check1 As Class_CheckBox
    Command1 As Class_Button
    Timer1 As Class_Timer
    Picture1(1) As Class_Picture
   Declare Function Show(hWndParent As .hWnd =HWND_DESKTOP,Modal As Boolean = False ,UserData As Integer = 0) As .hWnd '加载窗口并且显示, 模态显示用True {2.True.False} UserData 是传递给创建事件的参数，不保存数值
End Type
#define pi 3.1415926 '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\forms\Form1.frm|203]
Dim Shared Form1 As Form1_Class_Form


Dim Shared IntTime As Double, ca As Double '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\forms\Form1.frm|2]
Declare Function FF_PUMPHOOK( uMsg As Msg ) As Long '[FILE:#FF_PumpHook#|0]
Declare Function FF_WINMAIN(ByVal hInstance As HINSTANCE) As Long '[FILE:#FF_WinMain#|0]
Declare Sub FF_WINEND(ByVal hInstance As HINSTANCE) '[FILE:#FF_WinMain#|26]
Declare Function Form1_FORMPROCEDURE(ByVal hWndForm As hWnd, ByVal wMsg As UInteger, ByVal wParam As wParam, ByVal lParam As lParam) As LResult '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\forms\Form1.frm|-309]
Declare Function Form1_CODEPROCEDURE(ByVal hWndControl As HWND, ByVal wMsg As UInteger, ByVal wParam As WPARAM, ByVal lParam As LPARAM) As LRESULT '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\forms\Form1.frm|-80]
Declare Sub Form1_WM_Create(hWndForm As hWnd,UserData As Integer) '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\forms\Form1.frm|4]
Declare Sub CH_E58AA0E8BDBD_(aa As Long) '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\forms\Form1.frm|11]
Declare Function GetInternetTime() As Double '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\forms\Form1.frm|27]
Declare Function GetSocket(www As String) As String '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\forms\Form1.frm|64]
Declare Sub Form1_Command1_BN_Clicked(hWndForm As hWnd, hWndControl As hWnd) '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\forms\Form1.frm|152]
Declare Sub Form1_Timer1_WM_Timer(hWndForm As hWnd, wTimerID As Long) '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\forms\Form1.frm|164]
Declare Sub Form1_Check1_BN_Clicked(hWndForm As hWnd, hWndControl As hWnd) '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\forms\Form1.frm|179]
Declare Function Form1_Picture1_WM_Paint(ControlIndex as Long , hWndForm As hWnd, hWndControl As hWnd) As LResult '[FILE:K:\VisualFreeBasic6.0(发行版)\Projects\ExProject\综合例题\自动校时\forms\Form1.frm|206]
