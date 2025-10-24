# PL/0编译器测试文件分类

## 📁 测试文件目录结构

```
tests/
├── basic/           # 基础功能测试
├── enhanced/        # 增强功能测试
├── syntax/          # 语法功能测试
└── comprehensive/   # 综合功能测试
```

## 🧪 测试文件分类说明

### 📂 basic/ - 基础功能测试
测试PL/0编译器的基本功能，确保核心功能正常工作。

| 文件名 | 功能描述 | 测试内容 |
|--------|----------|----------|
| `simple.pl0` | 基础算术运算 | 常量、变量、表达式计算 |
| `simple_test.pl0` | 简单程序测试 | 基本语法结构验证 |
| `simple_enhanced.pl0` | 增强功能基础测试 | 取余运算、浮点数处理 |

### 📂 enhanced/ - 增强功能测试
测试词法分析器的增强功能，包括现代编程语言特性。

| 文件名 | 功能描述 | 测试内容 |
|--------|----------|----------|
| `test_comments.pl0` | 注释功能测试 | 单行注释、多行注释处理 |
| `test_float.pl0` | 浮点数功能测试 | 浮点数识别和转换 |
| `test_modulo.pl0` | 取余运算测试 | 取余运算符功能验证 |
| `test_case.pl0` | 大小写转换测试 | 自动大小写转换功能 |
| `test_string.pl0` | 字符串功能测试 | 字符串常量和转义字符 |

### 📂 syntax/ - 语法功能测试
测试语法分析器的新增语法特性。

| 文件名 | 功能描述 | 测试内容 |
|--------|----------|----------|
| `test_else.pl0` | else分支测试 | if-else条件语句 |
| `test_for.pl0` | for循环测试 | for循环语法和语义 |
| `test_array.pl0` | 数组功能测试 | 数组声明和访问 |
| `simple_new_test.pl0` | 新语法基础测试 | 基本if-else结构 |

### 📂 comprehensive/ - 综合功能测试
测试多个功能的组合使用，验证编译器的整体能力。

| 文件名 | 功能描述 | 测试内容 |
|--------|----------|----------|
| `test_comprehensive.pl0` | 增强功能综合测试 | 注释、浮点数、取余、大小写转换 |
| `test_comprehensive_new.pl0` | 语法功能综合测试 | 数组、for循环、if-else组合 |

## 🚀 运行测试

### 单个测试文件运行
```bash
# 基础功能测试
echo "tests\basic\simple.pl0`nY`nY" | .\pl0text.exe

# 增强功能测试
echo "tests\enhanced\test_comments.pl0`nY`nY" | .\pl0text.exe

# 语法功能测试
echo "tests\syntax\test_else.pl0`nY`nY" | .\pl0text.exe

# 综合功能测试
echo "tests\comprehensive\test_comprehensive.pl0`nY`nY" | .\pl0text.exe
```

### 批量测试运行
```bash
# 运行所有基础测试
for %f in (tests\basic\*.pl0) do (echo "%f`nY`nY" | .\pl0text.exe)

# 运行所有增强功能测试
for %f in (tests\enhanced\*.pl0) do (echo "%f`nY`nY" | .\pl0text.exe)

# 运行所有语法功能测试
for %f in (tests\syntax\*.pl0) do (echo "%f`nY`nY" | .\pl0text.exe)

# 运行所有综合功能测试
for %f in (tests\comprehensive\*.pl0) do (echo "%f`nY`nY" | .\pl0text.exe)
```

## 📊 测试结果验证

### 成功标准
- ✅ 程序编译无错误
- ✅ 虚拟机代码生成正确
- ✅ 程序执行结果正确
- ✅ 符号表信息完整

### 错误处理
- ❌ 语法错误检测
- ❌ 语义错误检测
- ❌ 错误恢复机制
- ❌ 错误信息输出

## 🔧 测试维护

### 添加新测试
1. 根据功能类型选择合适目录
2. 创建测试文件，包含详细注释
3. 更新本README文档
4. 验证测试结果

### 测试文件命名规范
- 基础测试：`simple_*.pl0`
- 功能测试：`test_功能名.pl0`
- 综合测试：`test_comprehensive*.pl0`

### 测试内容要求
- 包含功能说明注释
- 测试用例覆盖全面
- 预期结果明确
- 错误情况考虑
