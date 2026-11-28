# FreeBasic 语言语法要点（提炼自 FB-manual-1.10.1）

> 依据 FreeBASIC 1.10.1 官方语法手册（HTML 版）提炼。除特别说明外，语法以默认方言 `-lang fb` 为准；
> 涉及 `-lang qb` / `-lang fblite` 的差异以"注"标出。代码示例为仿手册风格自写，均按 `-lang fb` 语法编写。

---

## 1. 数据类型

### 1.1 整数类型

| 类型 | 宽度 | 范围 | 字面量后缀 |
|---|---|---|---|
| Byte / UByte | 8 位 | -128~127 / 0~255 | — |
| Short / UShort | 16 位 | -32768~32767 / 0~65535 | — |
| Long / ULong | 32 位 | -2147483648~2147483647 / 0~4294967295 | `&` `l` / `ul` |
| **Integer / UInteger** | **32 或 64 位**（随平台，等于 SizeOf(Any Ptr)） | 32 位同 Long；64 位同 LongInt | `%` / `u` |
| LongInt / ULongInt | 64 位 | -9223372036854775808~9223372036854775807 / 0~18446744073709551615 | `ll` / `ull` |

- **Integer 在 32 位平台为 32 位，在 64 位平台为 64 位**；`-lang qb` 方言下 Integer 恒为 16 位。
- 可显式指定位宽：`Integer<8|16|32|64>`，分别映射为 Byte/Short/Long/LongInt（UInteger 同理）。
- 整数字面量默认类型为 Integer；十六进制 `&H`、八进制 `&O`、二进制 `&B`。

### 1.2 浮点类型
- `Single`：32 位，约 6~7 位有效数字，范围约 ±1.401298E-45 ~ ±3.402823E+38。
- `Double`：64 位，约 15 位有效数字，范围约 ±4.940656458412465E-324 ~ ±1.797693134862316E+308。
- 带小数点的字面量默认为 Double；后缀 `!`/`f` 为 Single，`#`/`d` 为 Double。

### 1.3 Boolean
- 存放 True/False；内部是"1 bit 整数（存于一个 Byte）"，默认值 False。
- 整数隐式转 Boolean：0 为 False，非 0 均为 True（非 ±1 时有警告）；Boolean 转整数：False→0，True→**-1**。
- `Not` 是按位取反：`Not 0 = -1`（与 C 的 `!` 不同）。

### 1.4 字符串类型
- `String`：变长字符串（0~2GB），带隐藏描述符（指针+长度+分配量）；`VarPtr` 返回描述符地址，`StrPtr` 返回数据地址。
- `String * N`：定长字符串；**实际占 N+1 字节**（末尾多一个兼容 C 的 NULL），未用部分填 0；写文件/UDT 布局时注意与 QB 不兼容。
- `ZString`：C 风格以 NUL 结尾的字符串，无描述符；`Len` 返回内容长度，`SizeOf` 返回分配大小（定长时）。
- `WString`：宽字符 NUL 结尾字符串；Windows 下 UCS-2（每字符 2 字节），Linux 下 UCS-4（4 字节），DOS 不支持 Unicode。
- 源文件可为带 BOM 的 UTF-8/UTF-16/UTF-32，推荐无 BOM 的 ASCII/UTF-8。

### 1.5 指针与修饰符
- `T Ptr`（或 `T Pointer`）声明指针；`Const` 限定只读；`Unsigned` 指定无符号别名。
- `Object`：内建基类，提供 RTTI（vtable 指针），支持 `Is` 运算符与 Virtual/Abstract 方法。
- `SizeOf(x)` 返回类型/变量字节数（对定长串返回分配大小，对变长串返回描述符大小；对数组返回单元素大小）；`Len(x)` 返回字符串内容长度或数值类型宽度。

```basic
Dim i As Integer          '' 32 或 64 位
Dim d As Double
Dim b As Boolean = True
Dim s As String = "hi"
Dim z As ZString * 16     '' 定长 NUL 结尾
Dim p As Integer Ptr = @i
Print SizeOf(i), Len(s), *p
```

---

## 2. 变量、常量、作用域

### 2.1 Dim 声明
```basic
Dim [Shared] name As DataType [= expr | = Any]
Dim As DataType name1, name2          '' 同类型批量声明
Dim arr(0 To 9) As Integer            '' 定长数组（常量界）
Dim arr(1 To 2, 1 To 5) As Integer => {{1,2,3,4,5},{1,2,3,4,5}}  '' 带初始化
Dim dyn() As Integer                  '' 变长（动态）数组
Dim u As MyType = (1, 2)              '' UDT 初始化（括号列表）
```
- 变量声明后才能使用（`-lang fb`）；`qb/fblite` 方言允许隐式声明，默认类型可由 `DefInt`/`DefSng` 等按首字母指定。
- 初始化器 `= Any` 表示不初始化（内容为随机值），可省去默认清零开销。
- 所有变量（含数组、UDT）默认自动初始化为 0/False/空串。
- 模块级/定长/全局变量的初始化值必须是常量表达式。
- `qb/fblite` 方言支持类型后缀 `$ % # ! &`；`-lang fb` 禁止后缀。

### 2.2 Var / Const / Enum
- `Var name = expr`：类型由初始化表达式推断（仅 `-lang fb`）；`Var ByRef r = v` 声明引用。
- `Const name [As DataType] = value`：常量，类型可推断；常量字符串实为 `ZString`；不可指定 `String * n`。
- `Enum ... End Enum`：枚举，首个成员默认 0，后续 +1；用 `typename.member` 访问；`Explicit` 强制限定名访问；枚举实例大小为 Integer。

```basic
Var n = 123            '' Integer
Var s = "abc"          '' String
Var p = @n             '' Integer Ptr
Const PI As Double = 3.14159265358979
Enum Color : Red = 1 : Green : Blue : End Enum
Dim c As Color = Color.Green
```

### 2.3 作用域
- 四类作用域：**Local**（默认，块/过程内）、**Shared**（`Dim Shared`，模块级变量对过程可见）、**Common**（跨模块共享，需各模块同名声明）、**Common Shared**。
- `Static x As Integer`：静态变量，程序启动即分配、只初始化一次（仅限常量初值），在多次/递归调用间保留值；用于过程定义级则全部局部变量静态。
- `Scope ... End Scope`：显式作用域块（`-lang fb`），块内可重新 Dim 遮蔽外层同名变量。
- 在块内访问被遮蔽的全局符号：加一或两个点前缀 `.Sym` / `..Sym`（With 块内只能用 `..Sym`）。
- `Dim ByRef r As T = v`：命名引用（别名），创建时必须绑定变量；`@r = @v2` 可重绑；不支持引用数组和 UDT 非静态引用字段。

```basic
Dim Shared g As Integer = 10      '' 过程内可见
Sub f()
    Static cnt As Integer = 0     '' 跨调用保留
    cnt += 1 : Print g, cnt
End Sub
```

---

## 3. 运算符

### 3.1 算术
| 运算 | 符号 | 说明 |
|---|---|---|
| 加/减/乘 | `+` `-` `*` | 数值相加；字符串 `+` 亦可拼接（建议用 `&`） |
| 除 | `/` | 浮点除；除 0 得 Inf（不崩溃） |
| 整除 | `\` | **先把操作数四舍五入为整数**再整除；除 0 运行时错误 |
| 取模 | `Mod` | 余数；浮点操作数先四舍五入为整数 |
| 乘方 | `^` | 仅 Double 运算（其他类型先转 Double），结果有微小误差 |
| 取负 | `-` | 一元 |

### 3.2 位运算与逻辑
- 按位：`And` `Or` `Xor` `Eqv`(同或) `Imp`(蕴含) `Not`(取反) `Shl` `Shr`；操作数先转 Integer，无短路。
- 短路逻辑：`AndAlso`（左为假则不评估右）、`OrElse`（左为真则不评估右）；结果为 0/-1（双方均为 Boolean 时返回 Boolean）；**不能重载**。
- 比较：`= <> < <= >= >`；`Is` 用于 RTTI 类型检查（对象是否兼容某类型）。
- 字符串拼接：`&`（推荐，自动转换数值）、`&=`；字符串按字典序比较。
- 复合赋值：`+= -= *= /= \= ^= Mod= &=` `Shl= Shr= And= Or= Xor= Eqv= Imp=`。

### 3.3 优先级（高→低，摘自手册 OpPrecedence）
```
Cast/ProcPtr/StrPtr/VarPtr > []索引 > ()调用 > . 成员 > -> 指针成员
> @ / * / New / Delete（右结合） > ^ > -(负) > * / \ Mod > Shl Shr > + -
> & 拼接 > Is > = <> < <= >= > > Not > And > Or > Eqv > Imp > Xor
> AndAlso > OrElse > 赋值类（最后）
```
易错示例（手册原文）：`-2 ^ 2 = -4`（先乘方后取负）；`n And 1 <> 0` 等价 `n And (1<>0)`。

```basic
If y <> 0 AndAlso x \ y = 1 Then Print "ok"   '' 短路保护除零
Print 47 Mod 7        '' 5
Print 7 \ 2.6         '' 2（2.6→3，7\3）
Print Not 0           '' -1
```

---

## 4. 流程控制

### 4.1 If / Select Case
```basic
If cond Then stmt [Else stmt]           '' 单行
If cond Then
    ...
ElseIf cond2 Then
    ...
Else
    ...
End If                                  '' EndIf 亦可

Select Case expr
Case 1, 3, 5 To 9        '' 值列表 / 范围
    ...
Case Is > 100            '' Is 关系
    ...
Case Else
    ...
End Select
```
- `Select Case As Const int_expr`：仅整数常量/枚举，生成跳转表更快（范围跨度 ≤ 8191）；不支持 `Is`。
- Select Case 无 fall-through（等价每个 case 自带 break）；`Exit Select` 可提前跳出；Select 与首个 Case 之间不能有语句。

### 4.2 循环
```basic
While cond : ... : Wend                 '' While...Wend

Do While|Until cond : ... : Loop        '' 先判断
Do : ... : Loop While|Until cond        '' 后判断（至少执行一次）
Do : ... : Loop                         '' 无限循环，需 Exit Do

For i As Integer = 1 To 10 Step 2 : ... : Next
For i = 10 To 1 Step -1 : ... : Next i
```
- `For` 的 endvalue 与 stepvalue 在进入循环时**一次性求值并保存**，循环内修改原变量无效。
- 循环变量只能是标量（不能是数组元素/UDT 成员/ByRef 参数）；`For i As T = ...` 使 i 作用域限于循环。
- **对无符号类型计数到其最大值会死循环**（如 UByte 到 255 时 255+1 溢出回绕，永远无法超过终止值）。
- `Exit For|Do|While|Select` / `Continue For|Do|While`；嵌套时可用 `Exit For, For` / `Continue For, For` 跳出/继续外层同类型块。

### 4.3 Goto / Gosub / End
- `Goto label`：标签 `name:`；跨作用域跳转销毁局部变量（调用析构）；跳过变量定义会被编译器报错/警告。
- `Gosub label` + `Return`：仅 `-lang qb`/`fblite`（后者需 Option Gosub）；在 `-lang fb` 中 `Return` 一律是"过程返回"。
- `End [code]` 结束程序并返回码（不展开栈，仅全局对象析构）；`Stop` 暂停（当前实现等同 System）。
- `With obj ... End With`：块内用 `.field` 直接访问成员；可作用于对象、解引用指针、临时实例；可嵌套（内层优先）。

---

## 5. 过程

### 5.1 Sub / Function
```basic
[Public|Private] Sub name [cdecl|stdcall|pascal] [Overload] [Alias "ext"] _
        ( [ByRef|ByVal] p As T [= default] [, ...] ) [Static] [Export]
    ...                    '' 无返回值
End Sub

[Public|Private] Function name (...) [ByRef] As T [Static] [Export]
    Return value           '' 立即返回
    Function = value       '' 赋值式返回（不退出）
    name = value           '' 同上（QB 风格）
End Function
```
- 参数默认传递方式（`-lang fb`）：数值/指针等内建类型 **ByVal**；String、UDT、ZString/WString **ByRef**；**数组恒为 ByRef**且禁止写 ByRef/ByVal。
- `-lang qb/fblite`：默认 ByRef。
- 数组参数写法 `Sub f(a() As Integer)`，调用时也要带括号 `f(arr())`。
- 可选参数：给参数赋默认值即成为可选（`= default`）；默认值必须是常量表达式。
- 前向声明用 `Declare Sub|Function name(...)`（参数名可省略），通常放 .bi 头文件；Type 内成员必须先 Declare 再在类型外定义 `Sub T.name(...)`。
- 过程指针类型：`Sub(params)`、`Function(params) As T`；取址用 `@proc` 或 `ProcPtr(proc)`；调用必须带括号（无参也写 `()`）。

### 5.2 返回值
- `Return expr` 与 `Function = expr` / `name = expr` 三种方式；混合使用在返回带构造函数对象时受限。
- 返回值必须始终被定义，否则行为未定义。
- `Function f() ByRef As T`：按引用返回（不拷贝）；不得返回局部变量；赋值号左侧单参函数需加括号 `(f(x)) = v` 或改用 `=>`。

### 5.3 重载与变参
- `Declare Function f Overload(...)`：启用重载；后续同名声明可省 Overload；仅返回类型不同不能重载；变参过程不可重载；成员过程天然可重载。调用按参数类型匹配评分，歧义则报错。
- 变参：`Function f cdecl (ByVal n As Integer, ...) As T`——最后参数为 `...`，至少一个固定参数，**必须 cdecl**；只能传数值和指针（Byte/Short 提升为 Integer，Single 提升为 Double，字符串传为 ZString Ptr）。函数体内用 `Cva_List`/`Cva_Start`/`Cva_Arg`/`Cva_End`（推荐）或旧 `va_first/va_arg/va_next` 取参。

```basic
Function Sum Overload (a As Integer, b As Integer) As Integer
    Return a + b
End Function
Function Sum Overload (a As Double, b As Double) As Double
    Return a + b
End Function
Print Sum(1, 2), Sum(1.5, 2.5)

Sub show(ByVal n As Integer, Optional ByVal tag As String = "-") 
    Print n, tag
End Sub
show(5)        '' tag 默认 "-"
```

### 5.4 递归与调用约定
- 过程可直接/间接调用自身（递归）；注意栈深度（栈溢出）与按引用传参时在体内使用局部副本。
- 调用约定：`cdecl`（C 风格，调用方清栈，支持变参；Linux/DOS 默认）、`stdcall`（被调方清栈，Windows 默认，名称会被加 `@N` 装饰）、`pascal`。`Extern "C" / "Windows" / "C++" / "Windows-MS"` 块提供默认约定与名字修饰。
- `Public`/`Private` 修饰过程定义决定模块外链接性（默认 Public）；`Static` 修饰过程定义使所有局部变量静态。

---

## 6. 用户自定义类型（UDT）

### 6.1 Type / Union
```basic
Type Point
    x As Integer
    y As Integer = 0        '' 字段可带初始化（-lang fb）
    Declare Sub show()
End Type
Sub Point.show()
    Print x, y              '' 直接访问成员，或 This.x
End Sub

Union U
    i As UInteger           '' 所有成员共享同一内存
    b(0 To 3) As UByte
End Union
```
- `Type` 字段按声明顺序连续布局，遵循平台对齐规则（Windows 默认 8 字节对齐，Linux/DOS 4 字节）；`Type name Field = 1` 可压缩为 1 字节对齐（只能减小对齐），常用于文件/二进制格式。
- **位域**：`field : bits As IntegerType`，仅限整数类型，无地址，相邻位域打包；例 `d0 : 3 As UByte`。
- `Union` 成员共享内存，大小为最大成员；不能含变长字符串/数组、不能含有构造/析构的字段；成员全为 Public。
- Type/Union 可嵌套命名或匿名 Type/Union、Enum、Type 别名（fbc 1.10 起）。
- Type 内可含变长数组/字符串字段（存描述符而非数据），声明时必须用 `Dim a(Any)` 形式。
- 定长串字段 `String * N` 多占 1 字节 NULL，做文件 I/O 时建议改用 `UByte` 数组。

### 6.2 继承与多态
```basic
Type Animal Extends Object          '' Extends Object 启用 RTTI/虚函数
    Declare Virtual Sub speak()     '' 虚方法（须有实现）
    Declare Abstract Function name() As String  '' 抽象：无函数体，必须被覆盖
    Declare Virtual Destructor ()   '' 虚析构（通过基类指针 Delete 时必需）
End Type
Type Dog Extends Animal
    Declare Sub speak() Override    '' Override 供编译器校验
    Declare Function name() As String Override
End Type
```
- `Extends base`：单继承；基类位于派生类布局开头；同名成员遮蔽基类成员，用 `Base.member` 显式访问基类成员，构造器顶部 `Base(args)` 调用基类构造。
- **Virtual 仅能在 Extends Object 的类型中声明**（需要隐藏 vptr 字段）；虚方法属性不被派生类继承（继续可覆盖需再声明 Virtual）。
- 构造器不能是 Virtual/Abstract；Abstract 是"纯虚"（无函数体）；只有实现了全部抽象方法的类型才能创建实例。
- `Operator Is`：`If *p Is Dog Then ...` 运行时类型检查；向下转型用 `Cast(Dog Ptr, p)`。
- 访问控制：`Public:`（默认）`Private:`（仅本类型成员可见）`Protected:`（本类型+派生类可见）。
- `This`：非静态成员函数的隐藏 ByRef 参数，指代当前实例；`@This` 取地址。

### 6.3 构造 / 析构
```basic
Type Buf
    p As Integer Ptr
    Declare Constructor (ByVal n As Integer = 0)
    Declare Constructor (ByRef rhs As Buf)      '' 拷贝构造
    Declare Destructor ()
End Type
Constructor Buf (ByVal n As Integer)
    This.p = New Integer[n]
End Constructor
Constructor Buf (ByRef rhs As Buf)              '' 深拷贝
    This.p = New Integer[UBound(rhs.p)]
End Constructor
Destructor Buf ()
    Delete[] This.p
End Destructor
```
- 构造器可多个（按签名匹配）；对象离开作用域或 `Delete` 时调用析构器；`End` 不调用局部对象析构。
- 隐式拷贝构造/赋值为浅拷贝；管理动态资源时必须自定义拷贝构造与 `Operator Let`。
- 析构器仅一个；先执行对象析构器再依次析构各字段/基类。

### 6.4 运算符重载
```basic
Type Vec2
    x As Single : y As Single
    Declare Operator Cast() As String          '' 类型转换
    Declare Operator += (ByRef r As Vec2)
End Type
Operator Vec2.cast() As String
    Return "(" & Str(x) & "," & Str(y) & ")"
End Operator
Operator Vec2.+= (ByRef r As Vec2)
    This.x += r.x : This.y += r.y
End Operator
Declare Operator + (ByRef l As Vec2, ByRef r As Vec2) As Vec2   '' 全局二元运算符
Operator + (ByRef l As Vec2, ByRef r As Vec2) As Vec2
    Return Type<Vec2>(l.x + r.x, l.y + r.y)
End Operator
```
- 可重载：赋值类（Let、+= 等，必须是成员）、一元（Not、-、*、Abs、Sgn、Int 等）、二元（+、-、*、/、\、Mod、&、比较、And/Or/Xor 等，全局或成员）、`Cast`（只能成员，可多个不同目标类型）、`[]`（索引）、`->`、`New/Delete`（成员，自动静态）、`For/Next/Step`（使对象可用于 For 循环迭代）。
- `Type<T>(args)` 临时构造 UDT 值；`Operator Let` 定义赋值语义。

### 6.5 Property 与静态成员
```basic
Type Circle
    Private:
        r As Double
    Public:
        Declare Property radius() As Double            '' getter
        Declare Property radius(ByVal v As Double)     '' setter
        Declare Property radius(ByVal idx As Integer) As Double  '' 带索引
End Type
Property Circle.radius() As Double
    Return This.r
End Property
Property Circle.radius(ByVal v As Double)
    If v >= 0 Then This.r = v
End Property
```
- Property 读写像字段一样使用 `obj.radius = 5`；普通 get/set Property 不支持 `+=` 组合（ByRef get-Property 可以）；带索引 get-Property 只能用 `property=` 语法返回值。
- `Static member As T`：静态成员变量，全类共享；必须在类型外用 `Dim T.member As T [= init]` 定义一次。
- `Declare Static Sub|Function ...`：静态成员过程，无 This；可当普通函数指针用。
- `Declare Const Sub|Function ...`：const 成员，承诺不修改对象（不能与 Static 同用）。
- `Type aliasname As existingtype`：类型别名（类似 C typedef），用于前向声明/函数指针别名。

---

## 7. 指针与内存

### 7.1 指针基础
```basic
Dim i As Integer = 42
Dim p As Integer Ptr = @i          '' 取地址
Print *p, p[0]                     '' 解引用 / 指针索引（等价 *(p+0)）
Type T : f As Integer : End Type
Dim t As T : Dim pt As T Ptr = @t
Print pt->f                        '' 等价 (*pt).f
Dim ap As Any Ptr                  '' 无类型指针，可指向任何类型，按 1 字节做指针算术
```
- 指针算术按元素大小缩放（`p + 1` 前进 SizeOf(T) 字节）；`Any Ptr` 不可解引用，两指针相减得元素数。
- `VarPtr(x)` 变量地址；`StrPtr(s)` 字符串数据地址；`ProcPtr(proc)` 过程地址；`OffsetOf(T, field)` 字段偏移。
- `Peek([type,] addr)` / `Poke [type,] addr, value`：按类型读写内存，等价 `*CPtr(type Ptr, addr)`；Peek 返回引用可赋值。
- `Cast(T Ptr, p)` / `CPtr(T Ptr, p)`：指针类型转换。

### 7.2 动态内存
```basic
Dim p As Integer Ptr = Allocate(10 * SizeOf(Integer))   '' 不清零
Dim q As Integer Ptr = CAllocate(10, SizeOf(Integer))   '' 清零（元素数, 元素大小）
p = Reallocate(p, 20 * SizeOf(Integer))                 '' 调整大小，须接收返回值
Deallocate p                                            '' 只能配 Allocate/CAllocate
```
- `Allocate(count)`：原始内存（含随机数据），**不得直接用于 String/含 String 的 UDT**（描述符未清零会崩溃）；此时用 CAllocate 或 New。
- `CAllocate(n [, size])`：清零分配；`Reallocate(ptr, count)` 保留原数据（可能搬家，务必保存返回指针）；`Deallocate` 释放（对 NULL 无操作）。

### 7.3 New / Delete
```basic
Dim p As T Ptr = New T(3, 4)        '' 分配并构造（可带初始化/构造器）
Dim a As Integer Ptr = New Integer[100]  '' 数组版（调用默认构造）
Delete p                            '' 析构并释放（配 New）
Delete[] a                          '' 数组版（配 New[]）
```
- New 失败返回 NULL（不调用构造器）；`New T(Any)` 仅分配不初始化（仅无构造器类型）；New[] 若类型有析构器会额外存元素个数。
- New/Delete 与 Allocate/Deallocate **不可混用**。
- 过程指针：`Dim f As Function(x As String) As String = @ ConcatSelf`；回调（callback）是主要用途；静态成员过程也可作回调。

---

## 8. 数组

### 8.1 定长与变长
```basic
Dim fixed(9) As Integer            '' 定长：常量界，编译期分配（栈/.BSS/.DATA）
Dim v(Any) As Integer              '' 变长：无界，使用前必须 ReDim
Dim w(1 To n) As Integer           '' 变量上界 → 变长（堆分配）
ReDim v(0 To 99)                   '' 定义/调整大小（维数不可变）
ReDim Preserve v(0 To 199)         '' 调整并尽量保留数据
```
- 维数 1~8 维；下界默认 0（可用 `Option Base` 改，`-lang fb` 禁用 Option 语句）。
- 多维数组按**行主序**存储（最后一维下标连续变化），与 QB 的列主序相反。
- 定长数组可用初始化器 `=> {...}`（可嵌套）；上界可用省略号 `...` 由初始化器元素个数自动确定：`Dim a(0 To ...) As Integer => {1,2,3}`。
- 变长数组不能用初始化器；UBDT 内变长数组字段必须用 `(Any)` 声明维数。
- `ReDim Preserve` 注意：多维时只安全地支持**改第一维上界**；改下界相当于把数据平移到新下界处。
- ReDim 不能用于定长数组（含 UDT 内定长数组和传参的定长数组——运行时报错）。

### 8.2 数组函数
- `LBound(a [, dim])` / `UBound(a [, dim])`：下/上界；`UBound(a, 0)` 返回维数；空动态数组 `LBound=0, UBound=-1`。
- `Erase a [, b...]`：定长数组清零元素（对象析构再重建）；变长数组释放内存（数组仍声明，界变为 -1/0）。
- `ArrayLen(a())` / `ArraySize(a())`（fbc 1.09+，需 `#include once "fbc-int/array.bi"` + `Using FB`）：总元素数/总字节数。
- `Data 常量列表` + `Read 变量` + `Restore [label]`：编译期数据表，所有 Data 串成一条链，读越界未定义（会崩溃）。
- 数组参数：`Sub f(a() As T)`（恒 ByRef，维数需一致）；调用 `f(arr())`。

---

## 9. 字符串

### 9.1 常用操作
```basic
Dim s As String = "Hello, FreeBASIC"
Print Len(s)                       '' 17
Print Left(s, 5), Right(s, 9)      '' Hello / FreeBASIC
Print Mid(s, 8, 4)                 '' Free
Mid(s, 8, 4) = "FREE"              '' Mid 语句：就地覆盖子串
Print InStr(s, "Free")             '' 8（找不到返回 0）
Print InStrRev(s, "e")             '' 从右找
Print InStr(s, Any "io")           '' 找任一字符
Print UCase(s), LCase(s)           '' 大小写
Print Trim("  x  "), LTrim, RTrim  '' 去空白（可带 trimset / Any trimset）
Print Str(3.14), Val("2.5")        '' 数值↔字符串
Print Hex(255), Bin(5), Oct(8)     '' 255→FF / 101 / 10
Print String(3, "ab")              '' "ababab"；Space(5) 5 个空格
Print Asc("A"), Chr(65)            '' 65 / A；WChr 宽字符版
Print Format(Now, "yyyy/mm/dd")    '' 需 #include "vbcompat.bi"
s[i] = 65                          '' 索引读写第 i 个字符（0 基，UByte 语义）
Print s[0]                         '' 字符码
```

### 9.2 转义与字面量
- `!"text"`：转义字符串字面量：`\n` 换行、`\t` 制表、`\\`、`\"`、`\&hNN` 十六进制字符、`\nnn` 十进制字符、`\uNNNN` Unicode 等。
- 普通字符串 `"text"` 不做转义；`$"text"` 显式声明非转义。
- 数值→字符串：`Str`（含 Boolean→"true"/"false"）、`WStr`；字符串→数值：`Val`（Double）、`ValInt`/`ValLng`/`ValUInt`/`ValULng`。
- 序列化：`MKI/MKL/MKShort/MKLongInt/MKS/MKD` 把整数/浮点编为定长字符串，`CVI/CVL/CVShort/CVLongInt/CVS/CVD` 反向解码（用于二进制文件）。
- 变长串尾部隐含一个 NULL（内部函数忽略它）；拼接 `&`/`+`/`&=`；`Swap a, b` 可交换（含字符串）。
- `Print` 输出：`;` 紧跟、`,` 下一 14 列制表位；`Print Using "格式串"; 参数`——`#` 数字占位、`.` 小数点、`,` 千分位、`&` 整串、`!` 首字符、`\ \` 定宽字符串、`$$` 美元、`**` 星号填充、`^^^^` 科学计数；`_` 转义格式符。

---

## 10. 文件操作

### 10.1 打开与关闭
```basic
Dim f As Integer = FreeFile            '' 最小可用文件号（1~255）
If Open("data.txt" For Input As #f) <> 0 Then Print "打开失败"
'' 文本模式：
Open "out.txt" For Output Encoding "utf8" As #f   '' Output 清空；Append 追加
Open "in.txt"  For Input  As #f                   '' 只读
'' 二进制/随机：
Open "bin.dat" For Binary Access Read Write As #f '' 随机字节读写
Open "rec.dat" For Random As #f Len = 64          '' 定长记录
Close #f                                          '' Close 关全部
```
- 函数形式 `Open(...) As #n` 返回错误码（0 成功）而不触发错误处理，推荐用函数形式判断。
- 编码可指定 `Encoding "ascii"|"utf8"|"utf16"|"utf32"`（仅小端）。
- 特殊设备：`Open Cons`（控制台）、`Open Err`、`Open Pipe`、`Open Com "COM1:9600,N,8,1"`、`Open Scrn`、`Open Lpt`。

### 10.2 文本读写
```basic
Print #f, "hello"; tab; 42        '' 写行
Write #f, 1, "a,b", 3.5           '' 带引号逗号分隔（可被 Input # 读回）
Line Input #f, s                  '' 读一整行到字符串
Input #f, n, s, x                 '' 按分隔符读多值
Do Until Eof(f) : Line Input #f, s : Print s : Loop
```

### 10.3 二进制读写与定位
```basic
Put #f, position, buffer [, amount]   '' 写：数值变量/字符串/数组()/UDT(含 This)
Get  #f, position, buffer [, amount[, bytesread]]
Print LOF(f)                          '' 文件长度（字节）
Print Seek(f)                         '' 当前读写位置（1 基）；Seek f, 100 设置
Print Loc(f)                          '' 最近读写位置/记录号
```
- position 为 1 基（Random 按记录、Binary 按字节）；省略或 0 表示从当前位置继续。
- 传缓冲区要传**变量本身**（指针须解引用 `*p`），否则覆盖的是指针变量；数组传 `buffer()` 读/写全部元素。
- Get 到文件尾返回成功但可经 bytesread 检查实际字节数。

### 10.4 文件系统函数（多数需 `#include "file.bi"` 或 `"vbcompat.bi"`）
- `FreeFile`、`Kill "file"`（删除）、`Name "old" As "new"`（改名/移动）、`FileCopy src, dst`、`FileExists(f)`、`FileLen(f)`、`FileDateTime(f)`、`FileAttr(f)`、`FileFlush(f)`、`FileSetEOF(f)`、`Dir(path[, attrib])` 目录枚举、`CurDir`、`ChDir`、`MkDir`、`RmDir`、`SetEnviron`。

---

## 11. 预处理器

### 11.1 文件包含与库
```basic
#include once "mylib.bi"      '' once 防重复包含；.bi 为头文件
#inclib "mylib"               '' 链接 libmylib（等同 -l mylib）
#libpath "lib"                '' 增加库搜索路径（等同 -p）
```
- `$Include`、`$Dynamic`、`$Static`、`$lang: "qb"` 为 QB 兼容元命令（注释形式），仅 qb/fblite 方言；`-lang fb` 用 `#lang "fb"` 等。

### 11.2 宏定义
```basic
#define PI 3.14159
#define SQR(x) ((x) * (x))              '' 类函数宏：参数务必加括号
#undef PI

#macro SWAP2(a, b)                      '' 多行宏
    Dim tmp = a : a = b : b = tmp
#endmacro

#define LOG(fmt, args...) printf(fmt, args)   '' 变参宏（variadic_parameter...）
```
- `#define` 为文本替换（递归展开）；define 有作用域（在其定义所在块内可见），Namespace 不影响其可见性。
- `#`（Stringize 把参数转字符串字面量）、`##`（拼接记号）为预处理器运算符。
- 宏体内含表达式时，参数与整体都必须加括号防止优先级错误：`#define MUL(x,y) ((x)*(y))`。
- `-pp` 选项输出预处理结果便于调试宏。

### 11.3 条件编译
```basic
#define DEBUG
#ifdef DEBUG        '' 亦 #ifndef / #if 表达式 / #elseif / #else / #endif
    Print "debug"
#endif
#if defined(A) And (__FB_64BIT__ <> 0)
    ...
#endif
```
- `defined(sym)` 预处理函数；`#assert cond` 编译期断言；`#error text` 强制报错；`#print text` 编译期输出信息；`#line n "file"` 重设行号/文件名。

### 11.4 #pragma 与内建宏
- `#pragma once`、`#pragma msbitfields = true`（MSVC 兼容位域）、`#pragma push(opt)/pop(opt)`；`#Cmdline "..."` 在源码内注入编译选项（`-z nocmdline` 可禁用）。
- 常用内建 define：`__FB_64BIT__`、`__FB_WIN32__`、`__FB_LINUX__`、`__FB_DOS__`、`__FB_LANG__`、`__FB_DEBUG__`、`__FB_MT__`、`__FB_GUI__`、`__FB_VERSION__`、`__FB_MAIN__`、`__FILE__`、`__FUNCTION__`、`__LINE__`、`__DATE__`、`__TIME__`。

---

## 12. 模块化

### 12.1 多文件程序
- `fbc main.bas mod1.bas mod2.bas`：第一个 .bas 为入口（隐式 main），可用 `-m name` 指定主模块、`-x name` 指定输出名。
- 主模块外的模块只放过程与数据，各模块通过 `Declare`（放 .bi 头文件，`#include` 引入）互相调用。
- 模块级可执行语句构成隐式 main()，仅主模块可有。
- 静态库：`fbc -lib a.bas b.bas -x libfoo.a`；动态库：`fbc -dll mydll.bas`，导出过程加 `Export`；载入：`DyLibLoad("mydll")` + `DyLibSymbol`。

### 12.2 Namespace
```basic
Namespace Forms
    Type Point : x As Integer : y As Integer : End Type
    Declare Sub adjust(ByRef p As Point)
End Namespace
'' 使用：
Dim p As Forms.Point
Forms.adjust(p)
Using Forms          '' 之后可不写前缀（到当前作用域结束）
Dim q As Point
```
- Namespace 内变量隐式 static+shared（只能常量初始化）；不能直接含可执行代码；可分段扩展定义；可嵌套；`Namespace name Alias "ext"` 指定外部名（对接 C++ namespace）。

### 12.3 Extern 与链接
```basic
Extern "C"
    Declare Function strcpy Alias "strcpy" (ByVal d As ZString Ptr, ByVal s As ZString Ptr) As ZString Ptr
End Extern
Extern foo Alias "foo" As Integer   '' 声明外部变量（另一模块 Dim 定义）
Declare Function f Lib "mylib" Alias "realname" (...) As Integer
```
- `Extern "C"/"C++"/"Windows"/"Windows-MS"/"rtlib" ... End Extern` 块设定默认调用约定与名字修饰（"Windows" 在 Win 上加 @N）。
- `Extern var ... As T` 仅声明不定义（定义处用 Dim，只在一处）；`Common [Shared]` 声明跨模块共享变量（各模块同名声明、不可初始化、数组必须 `()`）。
- `Lib "name"` 指明声明所在库并自动链接；`Alias "ext"` 指定链接名（保留大小写）；`#inclib` 等价 `-l`。

---

## 13. 错误处理

### 13.1 默认行为
- 默认不开启错误检查：内建语句失败只是设置 `Err` 并继续；可立即检查 `Err`，或用函数形式直接取错误码：
```basic
If Open("nofile" For Input As #1) <> 0 Then Print "failed"
```

### 13.2 QB 风格处理（需 -e / -ex / -exx 编译）
```basic
#lang "fblite"
On Error Goto handler
Error 150                       '' 手动触发
Print "not reached"
handler:
Print "Err:"; Err; " line:"; Erl
Resume Next                     '' -ex 以上且非 -lang fb 方言才支持 Resume/Resume Next
```
- `On Error Goto label` 设置处理器，`On Error Goto 0` 关闭；`On Local Error` 过程内局部处理器（Local 子句目前被忽略）。
- `Err()` 读/`Err = n` 写错误号；`Error n` 触发；`Erl` 出错行号；`Erfn`/`Ermn` 出错函数名/模块名（需 -exx）。
- 使用函数形式返回码（如 `Open`、`Put #`、`Kill` 等）会**绕过** On Error 检查。
- `-lang fb` 不支持 Resume/Resume Next（编译错误）；推荐统一写法：函数形式错误码 + 必要时 On Error（配 `#if __FB_ERR__` 条件编译）。

### 13.3 运行时错误码（TblRuntimeErrors）
```
0 无错误  1 非法函数调用  2 文件未找到  3 文件 I/O 错误  4 内存不足
5 非法 Resume  6 数组越界  7 空指针访问  8 无权限  9 中断信号
10 非法指令  11 浮点错误  12 段违例  13 终止请求  14 异常终止
15 退出请求  16 无 Gosub 匹配的 Return  17 文件尾
```
- 自定义错误号建议取大值避免冲突。`Assert(expr)` 宏：表达式为假时中止（需 -g 或 -eassert）；`#assert` 为编译期断言。

---

## 14. 编译器选项（fbc）

### 14.1 基本用法
```
fbc [options] file1.bas [file2.bas ... | *.o *.a *.rc ...]
```
- 默认产出与首个 .bas 同名的可执行文件（Windows 为 .exe）。

### 14.2 常用开关
| 开关 | 说明 |
|---|---|
| `-s gui` / `-s console` | 子系统：GUI 无控制台窗口 / 控制台（默认），仅 Windows/Cygwin |
| `-x name` | 输出可执行/库文件名 |
| `-o name` | 目标文件名（配合 -c） |
| `-c` | 只编译+汇编不链接（生成 .o） |
| `-m name` | 指定主模块（入口） |
| `-lib` | 生成静态库 |
| `-dll` / `-dylib` | 生成动态库（Windows DLL / Linux .so / DOS DXE） |
| `-i path` | 头文件搜索路径 |
| `-p path` | 库搜索路径 |
| `-l name` | 链接库（libname.a / name.dll） |
| `-d NAME[=val]` | 预定义宏（等同 #define） |
| `-lang fb` | 方言：fb（默认）/ fblite / qb / deprecated；`-forcelang` 强制覆盖源内声明 |
| `-g` | 加调试信息（Assert 生效） |
| `-e` / `-ex` / `-exx` | QB 风格错误检查 / 加 Resume / 再加数组越界+空指针+位置报告检查 |
| `-mt` | 链接线程安全运行库（用了 ThreadCreate 会自动） |
| `-gen gas` | 后端：gas（x86）/ gcc / gas64（x86_64）/ llvm |
| `-target plat` | 交叉编译目标：dos、win32、win64、linux-x86_64 等 |
| `-arch type` | 目标体系结构（x86、x86_64、arm、aarch64…） |
| `-t n` | 栈大小 KB（默认 32 位 1024 / 64 位 2048） |
| `-w level` | 警告级别：none/all/param/escape/pedantic/…（默认 -w 1） |
| `-O n` | gcc 后端优化级别；`-vec n` 向量化 |
| `-v` | 详细输出；`-pp` 仅输出预处理结果；`-version` |
| `-nodeflibs` | 不链接默认库；`-static` 优先静态库 |
| `-include f` | 每个源文件自动包含头文件 |
| `@file` | 从文件读取额外命令行选项 |

示例：
```
fbc -s gui -x app.exe main.bas ui.bas
fbc -mt -exx -g thread_demo.bas
fbc -lib -x libfoo.a a.bas b.bas
fbc -c main.bas && fbc -x out.exe main.o util.o
```
- 加图标（Windows）：写 `appicon.rc`（内容 `FB_PROGRAM_ICON ICON "appicon.ico"`），把 .rc 加入命令行。

---

## 15. 其他：数学 / 日期 / 控制台 / 图形 / 线程

### 15.1 数学函数
- 三角：`Sin Cos Tan Asin Acos Atn Atan2(y,x)`（参数/返回弧度；`Atn(1)*4 = π`）。
- `Sqr` 平方根、`Exp` e^x、`Log` 自然对数、`Log10`?（用 Log(x)/Log(10)）、`Abs`、`Sgn`、`Int`（向下取整）、`Fix`（向零取整）、`Frac` 小数部分、`Sgn` 符号。
- 随机：`Rnd [(n)]` 返回 [0,1) 单精度；`Randomize [seed]` 播种；`Int(Rnd * n)` 生成 0..n-1。
- 位函数：`Bit(v,n)`、`BitSet/BitReset(v,n)`、`HiByte/LoByte/HiWord/LoWord`。

### 15.2 日期时间
- `Date`（"mm-dd-yyyy"）、`Time`（"hh:mm:ss"）、`SetDate/SetTime`、`Timer`（Double 秒，Windows 自开机起算）。
- `#include "vbcompat.bi"` 后：`Now`（日期序列 Double）、`DateSerial/TimeSerial/DateValue/TimeValue`、`Year/Month/Day/Hour/Minute/Second`、`Weekday/MonthName/WeekdayName`、`DateAdd/DateDiff/DatePart`、`Format(serial, "yyyy/mm/dd hh:mm:ss")`、`IsDate`。

### 15.3 控制台
- 输入：`Input "提示"; vars`（可多值，逗号分隔）、`Line Input "提示"; s`（整行）、`Inkey`（非阻塞取键，扩展键返回 2 字符串，首字符 Chr(255)）、`Getkey`（阻塞取码）。
- 输出：`Print`、`Print Using`、`?` 为 Print 别名、`Write`（带引号格式）、`LPrint` 打印机、`Spc(n)/Tab(n)`。
- 屏幕控制：`Cls`、`Locate row, col, cursor`、`Color fg[, bg]`、`Width cols, rows`、`Pos/Csrlin` 光标位置、`View Print` 文本视口。
- 进程/系统：`Sleep [ms[, flag]]`、`Beep`、`Shell "cmd"`、`Run`（替换执行）、`Exec (prog, args)`、`System [code]`、`End [code]`、`Chain`、`Command (n)` 命令行参数、`Environ("VAR")`、`ExePath`、`CurDir/ChDir/MkDir/RmDir`、`IsRedirected`。

### 15.4 图形（概要）
- `ScreenRes w, h [, depth[, pages[, flags]]]` 或 `Screen mode`（QB 兼容模式号）；`ScreenInfo/ScreenList` 查询。
- 绘图：`PSet/Preset (x,y), color`、`Line (x1,y1)-(x2,y2), color[, B|BF]`、`Circle (x,y), r, color[, start, end[, aspect]][, F]`、`Paint`、`Draw`、`Draw String (x,y), text`；`RGB/Rgba` 颜色、`Point(x,y)` 取色。
- 块操作：`Get (x1,y1)-(x2,y2), buffer` / `Put (x,y), buffer[, PSET|PRESET|AND|OR|XOR|TRANS|ADD|ALPHA...]`；`ImageCreate/ImageDestroy`；`Flip/Pcopy`、`ScreenLock/ScreenUnlock/ScreenSync` 防闪烁。
- 事件与输入：`Screenevent ev` 事件轮询、`Multikey(scancode)`、`Getmouse`、`Setmouse`、`Window` 坐标变换、`View` 视口、`Palette`。

### 15.5 线程（概要）
- `Dim h As Any Ptr = ThreadCreate(@proc [, param [, stacksize]])`；`ThreadWait h`、`ThreadDetach`、`ThreadSelf`；过程签名 `Sub proc(ByVal p As Any Ptr)`；`ThreadCall name(args)` 便利包装。
- 互斥：`MutexCreate/MutexLock/MutexUnlock/MutexDestroy`；条件变量：`CondCreate/CondSignal/CondBroadcast/CondWait/CondDestroy`。
- 使用线程会自动链接线程安全运行库（否则需 `-mt`）；共享数据必须自行加锁。

---

## 附：常用标准库函数速查表

### 字符串
| 函数 | 用途 |
|---|---|
| Len | 字符串长度（数值类型则为字节数） |
| Left / Right | 取左/右 n 个字符 |
| Mid (函数) | 取子串 |
| Mid (语句) | 覆盖子串 `Mid(s,p,n)=v` |
| InStr / InStrRev | 正/反向查找子串位置（支持 Any 字符集） |
| LTrim / RTrim / Trim | 去左/右/两端空白或指定集 |
| LCase / UCase | 转小写/大写 |
| Space / String | n 个空格 / n 个重复字符串 |
| Asc / Chr | 字符→码 / 码→字符串（WChr 宽字符版） |
| Str / WStr | 数值/Boolean→字符串 |
| Val / ValInt / ValLng / ValUInt / ValULng | 字符串→数值 |
| Hex / Oct / Bin | 整数→十六/八/二进制字符串（WHex/WOct/WBin 宽字符版） |
| Format | 按格式串格式化日期序列/数值（vbcompat.bi） |
| Instr 之 Any、Trim 之 Any | 按字符集合匹配 |
| MKI / MKL / MKShort / MKLongInt / MKS / MKD | 数值→定长串（序列化） |
| CVI / CVL / CVShort / CVLongInt / CVS / CVD | 定长串→数值（反序列化） |
| StrPtr / VarPtr / Sadd | 字符串数据地址 / 描述符地址 |
| WSpace / WString / WInput | 宽字符版 |

### 数学
| 函数 | 用途 |
|---|---|
| Abs / Sgn | 绝对值 / 符号 |
| Int / Fix / Frac | 向下取整 / 向零取整 / 小数部分 |
| Sqr / Exp / Log | 平方根 / e^x / 自然对数 |
| Sin / Cos / Tan / Asin / Acos / Atn / Atan2 | 三角函数（弧度） |
| Rnd / Randomize | 随机数 / 播种 |
| Bit / BitSet / BitReset | 读/置/清第 n 位 |
| HiByte / LoByte / HiWord / LoWord | 取高/低字节/字 |
| Iif(cond, t, f) | 三元取值 |

### 转换
| 函数 | 用途 |
|---|---|
| CBool CByte CUByte CShort CUShort CInt CUInt CLng CULng CLngInt CULngInt | 转各类整数/布尔（CInt 四舍五入到偶） |
| CSng / CDbl | 转 Single / Double |
| CPtr / Cast | 指针/类型强转 |
| Cvd / Cvi / Cvl / Cvs / Cvshort / Cvlongint | 字符串解为数值（二进制序列） |
| SizeOf / Len / OffsetOf / TypeOf | 大小 / 长度 / 字段偏移 / 类型 |

### 文件
| 函数 | 用途 |
|---|---|
| Open / Close | 打开（Input/Output/Append/Binary/Random）/ 关闭 |
| FreeFile | 取空闲文件号 |
| Print # / Write # / Input # / Line Input # | 文本读写 |
| Get # / Put # | 二进制/随机读写 |
| Eof / LOF / Loc / Seek | 文件尾 / 长度 / 位置 / 定位 |
| Kill / Name / FileCopy | 删除 / 改名 / 复制 |
| FileExists / FileLen / FileDateTime / FileAttr / FileFlush / FileSetEOF | 查询与维护（file.bi） |
| Dir | 目录枚举 |
| BLoad / BSave | 二进制快速存取文件 |
| Open Cons / Open Err / Open Pipe / Open Com / Open Scrn / Open Lpt | 特殊设备打开 |
| Lock / Unlock | 文件区间加解锁 |

### 内存
| 函数 | 用途 |
|---|---|
| Allocate / CAllocate | 原始分配 / 清零分配 |
| Reallocate | 调整已分配块 |
| Deallocate | 释放 |
| New / New[] / Delete / Delete[] | 对象分配释放（走构造/析构） |
| Peek / Poke | 按类型读/写内存 |
| Clear | 清零内存块 |
| FBMemCopy / FBMemCopyClear / FBMemmove | 内存拷贝（fbc-int/mem.bi） |
| VarPtr / StrPtr / ProcPtr / OffsetOf | 取各类地址 |

### 日期时间
| 函数 | 用途 |
|---|---|
| Date / Time / SetDate / SetTime | 系统日期/时间字符串读写 |
| Timer | 高精度秒数（Double） |
| Now / DateSerial / TimeSerial | 日期序列（vbcompat.bi） |
| Year / Month / Day / Hour / Minute / Second | 分解日期时间 |
| DateAdd / DateDiff / DatePart | 日期加减/差/提取部分 |
| Weekday / WeekdayName / MonthName | 星期 |
| DateValue / TimeValue / IsDate | 解析日期/时间字符串 |
| Format | 日期序列格式化输出 |

### 控制台 / 系统
| 函数 | 用途 |
|---|---|
| Print / Print Using / Write / LPrint | 输出 |
| Input / Line Input / Inkey / Getkey | 键盘输入 |
| Cls / Locate / Color / Width / View Print | 屏幕控制 |
| Sleep / Beep | 延时 / 蜂鸣 |
| Shell / Run / Exec / Chain / System / End | 进程控制 |
| Command / Environ / SetEnviron / ExePath / CurDir | 环境与路径 |
| ChDir / MkDir / RmDir | 目录操作 |

### 线程（ThreadCreate 等自动链 -mt）
| 函数 | 用途 |
|---|---|
| ThreadCreate / ThreadWait / ThreadDetach / ThreadSelf / ThreadCall | 线程生命周期 |
| MutexCreate / MutexLock / MutexUnlock / MutexDestroy | 互斥锁 |
| CondCreate / CondSignal / CondBroadcast / CondWait / CondDestroy | 条件变量 |

### 错误与调试
| 函数 | 用途 |
|---|---|
| Err / Error / Erl / Erfn / Ermn | 错误号 / 触发 / 行号 / 函数名 / 模块名 |
| On Error / Resume / Resume Next | QB 风格处理（-e/-ex/-exx） |
| Assert / AssertWarn / #assert | 运行时/编译期断言 |

---

*文档行数目标 600-900 行；提炼自 C:/Users/AZHUZHITAN/Desktop/vfbskill/FB-manual-1.10.1-html/ 官方手册。*
