'控件类
'注意： hWnd 成员存在 Class_Control 类里，因此使用 API的类型 hWnd 需要前面加个点 .hWnd

Type Class_OpenGL Extends Class_Control
   Private : '私有区
   
   Public : '公共区
   
   Declare Sub a设置绘画在本控件() '当有多个OpenGL控件时，使用这个就会绘画在本控件上，不然绘画在最后设置的控件上，没有多控件，没必要使用本功能。
   Declare Sub z结束绘画并输出画面() '画完内容，然后把画面输出到控件中显示出来
   Declare Sub c清空屏幕(底色 As Long = GDIP_ARGB(255,255,255,255)  ) '绘画前，必须先清理屏幕，颜色值是 GDI+ 的颜色
   '2D描绘
   Declare Sub d描绘线条(x1 As Single ,y1 As Single ,x2 As Single ,y2 As Single ,线粗细 As Single =1,线颜色 As Long = GDIP_ARGB(255,0,0,0)  ) '颜色值是 GDI+ 的颜色 ,坐标已经自动响应系统DPI
   Declare Sub d描绘矩形(x As Single ,y As Single ,w As Single ,h As Single ,填充色 As Long =GDIP_ARGB(255,0,0,0) ,线粗细 As Single =0,线颜色 As Long = GDIP_ARGB(255,0,0,0) ,旋转角度 As Single =0 ) '颜色值是 GDI+ 的颜色 ,坐标已经自动响应系统DPI
   Declare Sub d描绘椭圆(圆心x As Single ,圆心y As Single ,半径w As Single ,半径h As Single ,填充色 As Long =GDIP_ARGB(255,0,0,0) ,线粗细 As Single =0,线颜色 As Long = GDIP_ARGB(255,0,0,0) ,精度 As Long =64 ,旋转角度 As Single =0) '颜色值是 GDI+ 的颜色 ,坐标已经自动响应系统DPI
   
   '{代码不提示}
   Declare Constructor '创建时
   '{代码可提示}
End Type
Constructor Class_OpenGL
   '注意：由于窗口类是永久的，全局变量，因此这里从开软件到关软件只执行1次。
End Constructor

Sub Class_OpenGL.a设置绘画在本控件() '
   If IsWindow(hWndControl) Then
      OpenGLGadgetMakeCurrent(ID_In_Number(hWndControl))
   End If    
End Sub
Sub Class_OpenGL.z结束绘画并输出画面() '
   If IsWindow(hWndControl) Then
      OpenGLGadgetSwapBuffers(ID_In_Number(hWndControl)) 
   End If    
End Sub
Sub Class_OpenGL.c清空屏幕(底色 As Long) '绘画前，必须先清理屏幕，颜色值是 GDI 的颜色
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
   Dim As UByte r = GDIP_GETRED(底色), g = GDIP_GETGREEN(底色), b = GDIP_GETBLUE(底色), a = GDIP_GETALPHA(底色)
   glClearColor(r / 255.0, g / 255.0, b / 255.0, a / 255.0)
   glClear(GL_COLOR_BUFFER_BIT Or GL_DEPTH_BUFFER_BIT)
End Sub
Sub Class_OpenGL.d描绘线条(x1 As Single ,y1 As Single ,x2 As Single ,y2 As Single ,线粗细 As Single =1,线颜色 As Long = GDIP_ARGB(255,0,0,0)  ) 
   glLineWidth(线粗细)
   Dim As UByte r=GDIP_GETRED(线颜色),g=GDIP_GETGREEN(线颜色),b=GDIP_GETBLUE(线颜色),a= GDIP_GETALPHA(线颜色)
   glColor4ub(r, g, b, a)
     glBegin(GL_LINES)
        glVertex2f(x1, y1)
        glVertex2f(x2, y2)
    glEnd()  
End Sub
Sub Class_OpenGL.d描绘矩形(x As Single, y As Single, w As Single, h As Single, 填充色 As Long = GDIP_ARGB(255, 0, 0, 0), 线粗细 As Single = 0, 线颜色 As Long = GDIP_ARGB(255, 0, 0, 0), 旋转角度 As Single = 0)
   If 旋转角度 <> 0 Then
      Dim px As Single = x + w / 2 ' 中心X
      Dim py As Single = y + h / 2 ' 中心Y
     
      glPushMatrix()               ' 保存当前矩阵
      glTranslatef(px, py, 0)      ' 移到中心点
      glRotatef(旋转角度, 0, 0, 1)    ' 绕Z轴旋转
      glTranslatef( - px, - py, 0) ' 画回左上角
      
   End If
   Dim As UByte r = GDIP_GETRED(填充色), g = GDIP_GETGREEN(填充色), b = GDIP_GETBLUE(填充色), a = GDIP_GETALPHA(填充色)
   If 填充色 <> -1 Then
      glColor4ub(r, g, b, a)
      glBegin(GL_QUADS)
      glVertex2f(x, y)
      glVertex2f(x + w, y)
      glVertex2f(x + w, y + h)
      glVertex2f(x, y + h)
      glEnd()
    
   End If
   If 线粗细 > 0 Then
      glLineWidth(线粗细)
      r = GDIP_GetRed(线颜色) : g = GDIP_GetGreen(线颜色) : b = GDIP_GetBlue(线颜色) : a = GDIP_GetAlpha(线颜色)
      glColor4ub(r, g, b, a)
      'glBegin(GL_LINE_LOOP)
      'glVertex2f(x, y)
      'glVertex2f(x + w, y)
      'glVertex2f(x + w, y + h)
      'glVertex2f(x, y + h)
      'glEnd()
      Dim x2 As Single = x + w
      Dim y2 As Single = y + h
      
      Dim iX1 As Single = x  + 线粗细
      Dim iY1 As Single = y  + 线粗细
      Dim iX2 As Single = x2 - 线粗细
      Dim iY2 As Single = y2 - 线粗细
      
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
   If 旋转角度 <> 0 Then
      glPopMatrix()                ' 恢复矩阵
      
   End If
End Sub
Sub Class_OpenGL.d描绘椭圆(圆心x As Single, 圆心y As Single, 半径w As Single, 半径h As Single, 填充色 As Long = GDIP_ARGB(255, 0, 0, 0), 线粗细 As Single = 0, 线颜色 As Long = GDIP_ARGB(255, 0, 0, 0), 精度 As Long = 64, 旋转角度 As Single = 0)
   If 旋转角度 <> 0 Then
      glPushMatrix()               ' 保存当前矩阵
      glTranslatef(圆心x, 圆心y, 0)      ' 移到中心点
      glRotatef(旋转角度, 0, 0, 1)    ' 绕Z轴旋转
      glTranslatef( - 圆心x, - 圆心y, 0) ' 画回左上角
      
   End If   

   Dim As UByte r = GDIP_GETRED(填充色), g = GDIP_GETGREEN(填充色), b = GDIP_GETBLUE(填充色), a = GDIP_GETALPHA(填充色)
   If 填充色 <> -1 Then
      glColor4ub(r, g, b, a)
      glBegin(GL_TRIANGLE_FAN)
      glVertex2f(圆心x, 圆心y)
      For i As Integer = 0 To 精度
         Dim a As Single = 2 * 3.1415926 * i / 精度
         glVertex2f(圆心x + Cos(a) * 半径w, 圆心y + Sin(a) * 半径h)
      Next
      glEnd()
   End If
   If 线粗细 > 0 Then
      glLineWidth(线粗细)
      r = GDIP_GetRed(线颜色) : g = GDIP_GetGreen(线颜色) : b = GDIP_GetBlue(线颜色) : a = GDIP_GetAlpha(线颜色)
      glColor4ub(r, g, b, a)
      glBegin(GL_LINE_LOOP)
      For i As Integer = 0 To 精度
         Dim a As Single = 2 * 3.1415926 * i / 精度
         glVertex2f(圆心x + Cos(a) * 半径w, 圆心y + Sin(a) * 半径h)
      Next
      glEnd()
   End If
   If 旋转角度 <> 0 Then
      glPopMatrix()                ' 恢复矩阵
      
   End If   
End Sub
