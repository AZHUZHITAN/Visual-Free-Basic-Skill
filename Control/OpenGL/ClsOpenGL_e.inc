'控件类
'注意： hWnd 成员存在 Class_Control 类里，因此使用 API的类型 hWnd 需要前面加个点 .hWnd

Type Class_OpenGL Extends Class_Control
   Private : '私有区
   
   Public : '公共区
   
   Declare Sub aCH_E8AEBEE7BDAEE7BB98E794BBE59CA8E69CACE68EA7E4BBB6_() '当有多个OpenGL控件时，使用这个就会绘画在本控件上，不然绘画在最后设置的控件上，没有多控件，没必要使用本功能。
   Declare Sub zCH_E7BB93E69D9FE7BB98E794BBE5B9B6E8BE93E587BAE794BBE99DA2_() '画完内容，然后把画面输出到控件中显示出来
   Declare Sub cCH_E6B885E7A9BAE5B18FE5B995_(CH_E5BA95E889B2_ As Long = GDIP_ARGB(255,255,255,255)  ) '绘画前，必须先清理屏幕，颜色值是 GDI+ 的颜色
   '2D描绘
   Declare Sub dCH_E68F8FE7BB98E7BABFE69DA1_(x1 As Single ,y1 As Single ,x2 As Single ,y2 As Single ,CH_E7BABFE7B297E7BB86_ As Single =1,CH_E7BABFE9A29CE889B2_ As Long = GDIP_ARGB(255,0,0,0)  ) '颜色值是 GDI+ 的颜色 ,坐标已经自动响应系统DPI
   Declare Sub dCH_E68F8FE7BB98E79FA9E5BDA2_(x As Single ,y As Single ,w As Single ,h As Single ,CH_E5A1ABE58585E889B2_ As Long =GDIP_ARGB(255,0,0,0) ,CH_E7BABFE7B297E7BB86_ As Single =0,CH_E7BABFE9A29CE889B2_ As Long = GDIP_ARGB(255,0,0,0) ,CH_E6978BE8BDACE8A792E5BAA6_ As Single =0 ) '颜色值是 GDI+ 的颜色 ,坐标已经自动响应系统DPI
   Declare Sub dCH_E68F8FE7BB98E6A4ADE59C86_(CH_E59C86E5BF83_x As Single ,CH_E59C86E5BF83_y As Single ,CH_E58D8AE5BE84_w As Single ,CH_E58D8AE5BE84_h As Single ,CH_E5A1ABE58585E889B2_ As Long =GDIP_ARGB(255,0,0,0) ,CH_E7BABFE7B297E7BB86_ As Single =0,CH_E7BABFE9A29CE889B2_ As Long = GDIP_ARGB(255,0,0,0) ,CH_E7B2BEE5BAA6_ As Long =64 ,CH_E6978BE8BDACE8A792E5BAA6_ As Single =0) '颜色值是 GDI+ 的颜色 ,坐标已经自动响应系统DPI
   
   '{代码不提示}
   Declare Constructor '创建时
   '{代码可提示}
End Type
Constructor Class_OpenGL
   '注意：由于窗口类是永久的，全局变量，因此这里从开软件到关软件只执行1次。
End Constructor

Sub Class_OpenGL.aCH_E8AEBEE7BDAEE7BB98E794BBE59CA8E69CACE68EA7E4BBB6_() '
   If IsWindow(hWndControl) Then
      OpenGLGadgetMakeCurrent(ID_In_Number(hWndControl))
   End If    
End Sub
Sub Class_OpenGL.zCH_E7BB93E69D9FE7BB98E794BBE5B9B6E8BE93E587BAE794BBE99DA2_() '
   If IsWindow(hWndControl) Then
      OpenGLGadgetSwapBuffers(ID_In_Number(hWndControl)) 
   End If    
End Sub
Sub Class_OpenGL.cCH_E6B885E7A9BAE5B18FE5B995_(CH_E5BA95E889B2_ As Long) '绘画前，必须先清理屏幕，颜色值是 GDI 的颜色
   '先设正交投影（屏幕大小）
   glMatrixMode(GL_PROJECTION)
   glLoadIdentity()
   Dim idc As Long   = ID_In_Number(hWndControl)
   Dim dpi As Single = DpiScaleF(1)
   glOrtho(0, GadgetWidth(idc) / dpi, GadgetHeight(idc) / dpi, 0, -1, 1)
   glMatrixMode(GL_MODELVIEW)
   glLoadIdentity()
   DimS c As Long
   If c = 0 Then
      ' 开启线条抗锯齿（去毛刺）
      glEnable(GL_LINE_SMOOTH)
      glEnable(GL_BLEND)
      ' 标准平滑混合模式（必须这样写）
      glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA)
      glHint(GL_LINE_SMOOTH_HINT, GL_NICEST) ' 最高质量线条
      glEnable(GL_POLYGON_OFFSET_FILL)
      glEnable(GL_POLYGON_SMOOTH)
      c = 1
   End If
   Dim As UByte r = GDIP_GETRED(CH_E5BA95E889B2_), g = GDIP_GETGREEN(CH_E5BA95E889B2_), b = GDIP_GETBLUE(CH_E5BA95E889B2_), a = GDIP_GETALPHA(CH_E5BA95E889B2_)
   glClearColor(r / 255.0, g / 255.0, b / 255.0, a / 255.0)
   glClear(GL_COLOR_BUFFER_BIT Or GL_DEPTH_BUFFER_BIT)
End Sub
Sub Class_OpenGL.dCH_E68F8FE7BB98E7BABFE69DA1_(x1 As Single ,y1 As Single ,x2 As Single ,y2 As Single ,CH_E7BABFE7B297E7BB86_ As Single =1,CH_E7BABFE9A29CE889B2_ As Long = GDIP_ARGB(255,0,0,0)  ) 
   glLineWidth(CH_E7BABFE7B297E7BB86_)
   Dim As UByte r=GDIP_GETRED(CH_E7BABFE9A29CE889B2_),g=GDIP_GETGREEN(CH_E7BABFE9A29CE889B2_),b=GDIP_GETBLUE(CH_E7BABFE9A29CE889B2_),a= GDIP_GETALPHA(CH_E7BABFE9A29CE889B2_)
   glColor4ub(r, g, b, a)
     glBegin(GL_LINES)
        glVertex2f(x1, y1)
        glVertex2f(x2, y2)
    glEnd()  
End Sub
Sub Class_OpenGL.dCH_E68F8FE7BB98E79FA9E5BDA2_(x As Single, y As Single, w As Single, h As Single, CH_E5A1ABE58585E889B2_ As Long = GDIP_ARGB(255, 0, 0, 0), CH_E7BABFE7B297E7BB86_ As Single = 0, CH_E7BABFE9A29CE889B2_ As Long = GDIP_ARGB(255, 0, 0, 0), CH_E6978BE8BDACE8A792E5BAA6_ As Single = 0)
   If CH_E6978BE8BDACE8A792E5BAA6_ <> 0 Then
      Dim px As Single = x + w / 2 ' 中心X
      Dim py As Single = y + h / 2 ' 中心Y
     
      glPushMatrix()               ' 保存当前矩阵
      glTranslatef(px, py, 0)      ' 移到中心点
      glRotatef(CH_E6978BE8BDACE8A792E5BAA6_, 0, 0, 1)    ' 绕Z轴旋转
      glTranslatef( - px, - py, 0) ' 画回左上角
      
   End If
   Dim As UByte r = GDIP_GETRED(CH_E5A1ABE58585E889B2_), g = GDIP_GETGREEN(CH_E5A1ABE58585E889B2_), b = GDIP_GETBLUE(CH_E5A1ABE58585E889B2_), a = GDIP_GETALPHA(CH_E5A1ABE58585E889B2_)
   If CH_E5A1ABE58585E889B2_ <> -1 Then
      glColor4ub(r, g, b, a)
      glBegin(GL_QUADS)
      glVertex2f(x, y)
      glVertex2f(x + w, y)
      glVertex2f(x + w, y + h)
      glVertex2f(x, y + h)
      glEnd()
    
   End If
   If CH_E7BABFE7B297E7BB86_ > 0 Then
      glLineWidth(CH_E7BABFE7B297E7BB86_)
      r = GDIP_GetRed(CH_E7BABFE9A29CE889B2_) : g = GDIP_GetGreen(CH_E7BABFE9A29CE889B2_) : b = GDIP_GetBlue(CH_E7BABFE9A29CE889B2_) : a = GDIP_GetAlpha(CH_E7BABFE9A29CE889B2_)
      glColor4ub(r, g, b, a)
      'glBegin(GL_LINE_LOOP)
      'glVertex2f(x, y)
      'glVertex2f(x + w, y)
      'glVertex2f(x + w, y + h)
      'glVertex2f(x, y + h)
      'glEnd()
      Dim x2 As Single = x + w
      Dim y2 As Single = y + h
      
      Dim iX1 As Single = x  + CH_E7BABFE7B297E7BB86_
      Dim iY1 As Single = y  + CH_E7BABFE7B297E7BB86_
      Dim iX2 As Single = x2 - CH_E7BABFE7B297E7BB86_
      Dim iY2 As Single = y2 - CH_E7BABFE7B297E7BB86_
      
      glBegin(GL_TRIANGLE_STRIP)
      ' 左上角
      glVertex2f(x, y)     ' 外
      glVertex2f(iX1, iY1) ' 内
      
      ' 右上角
      glVertex2f(x2, y)    ' 外
      glVertex2f(iX2, iY1) ' 内
      
      ' 右下角
      glVertex2f(x2, y2)   ' 外
      glVertex2f(iX2, iY2) ' 内
      
      ' 左下角
      glVertex2f(x, y2)    ' 外
      glVertex2f(iX1, iY2) ' 内
      
      ' 回到左上角（闭合）
      glVertex2f(x, y)     ' 外
      glVertex2f(iX1, iY1) ' 内
      glEnd()
   End If
   If CH_E6978BE8BDACE8A792E5BAA6_ <> 0 Then
      glPopMatrix()                ' 恢复矩阵
      
   End If
End Sub
Sub Class_OpenGL.dCH_E68F8FE7BB98E6A4ADE59C86_(CH_E59C86E5BF83_x As Single, CH_E59C86E5BF83_y As Single, CH_E58D8AE5BE84_w As Single, CH_E58D8AE5BE84_h As Single, CH_E5A1ABE58585E889B2_ As Long = GDIP_ARGB(255, 0, 0, 0), CH_E7BABFE7B297E7BB86_ As Single = 0, CH_E7BABFE9A29CE889B2_ As Long = GDIP_ARGB(255, 0, 0, 0), CH_E7B2BEE5BAA6_ As Long = 64, CH_E6978BE8BDACE8A792E5BAA6_ As Single = 0)
   If CH_E6978BE8BDACE8A792E5BAA6_ <> 0 Then
      glPushMatrix()               ' 保存当前矩阵
      glTranslatef(CH_E59C86E5BF83_x, CH_E59C86E5BF83_y, 0)      ' 移到中心点
      glRotatef(CH_E6978BE8BDACE8A792E5BAA6_, 0, 0, 1)    ' 绕Z轴旋转
      glTranslatef( - CH_E59C86E5BF83_x, - CH_E59C86E5BF83_y, 0) ' 画回左上角
      
   End If   

   Dim As UByte r = GDIP_GETRED(CH_E5A1ABE58585E889B2_), g = GDIP_GETGREEN(CH_E5A1ABE58585E889B2_), b = GDIP_GETBLUE(CH_E5A1ABE58585E889B2_), a = GDIP_GETALPHA(CH_E5A1ABE58585E889B2_)
   If CH_E5A1ABE58585E889B2_ <> -1 Then
      glColor4ub(r, g, b, a)
      glBegin(GL_TRIANGLE_FAN)
      glVertex2f(CH_E59C86E5BF83_x, CH_E59C86E5BF83_y)
      For i As Integer = 0 To CH_E7B2BEE5BAA6_
         Dim a As Single = 2 * 3.1415926 * i / CH_E7B2BEE5BAA6_
         glVertex2f(CH_E59C86E5BF83_x + Cos(a) * CH_E58D8AE5BE84_w, CH_E59C86E5BF83_y + Sin(a) * CH_E58D8AE5BE84_h)
      Next
      glEnd()
   End If
   If CH_E7BABFE7B297E7BB86_ > 0 Then
      glLineWidth(CH_E7BABFE7B297E7BB86_)
      r = GDIP_GetRed(CH_E7BABFE9A29CE889B2_) : g = GDIP_GetGreen(CH_E7BABFE9A29CE889B2_) : b = GDIP_GetBlue(CH_E7BABFE9A29CE889B2_) : a = GDIP_GetAlpha(CH_E7BABFE9A29CE889B2_)
      glColor4ub(r, g, b, a)
      glBegin(GL_LINE_LOOP)
      For i As Integer = 0 To CH_E7B2BEE5BAA6_
         Dim a As Single = 2 * 3.1415926 * i / CH_E7B2BEE5BAA6_
         glVertex2f(CH_E59C86E5BF83_x + Cos(a) * CH_E58D8AE5BE84_w, CH_E59C86E5BF83_y + Sin(a) * CH_E58D8AE5BE84_h)
      Next
      glEnd()
   End If
   If CH_E6978BE8BDACE8A792E5BAA6_ <> 0 Then
      glPopMatrix()                ' 恢复矩阵
      
   End If   
End Sub
