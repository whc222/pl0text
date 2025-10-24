@echo off
echo ========================================
echo PL/0编译器测试运行脚本
echo ========================================
echo.

echo 运行基础功能测试...
echo --------------------------------
echo 测试文件: tests\basic\simple.pl0
echo "tests\basic\simple.pl0`nY`nY" | .\pl0text.exe
echo.

echo 测试文件: tests\basic\simple_test.pl0
echo "tests\basic\simple_test.pl0`nY`nY" | .\pl0text.exe
echo.

echo 测试文件: tests\basic\simple_enhanced.pl0
echo "tests\basic\simple_enhanced.pl0`nY`nY" | .\pl0text.exe
echo.

echo 运行增强功能测试...
echo --------------------------------
echo 测试文件: tests\enhanced\test_comments.pl0
echo "tests\enhanced\test_comments.pl0`nY`nY" | .\pl0text.exe
echo.

echo 测试文件: tests\enhanced\test_float.pl0
echo "tests\enhanced\test_float.pl0`nY`nY" | .\pl0text.exe
echo.

echo 测试文件: tests\enhanced\test_modulo.pl0
echo "tests\enhanced\test_modulo.pl0`nY`nY" | .\pl0text.exe
echo.

echo 运行语法功能测试...
echo --------------------------------
echo 测试文件: tests\syntax\test_else.pl0
echo "tests\syntax\test_else.pl0`nY`nY" | .\pl0text.exe
echo.

echo 测试文件: tests\syntax\test_for.pl0
echo "tests\syntax\test_for.pl0`nY`nY" | .\pl0text.exe
echo.

echo 测试文件: tests\syntax\test_array.pl0
echo "tests\syntax\test_array.pl0`nY`nY" | .\pl0text.exe
echo.

echo 运行综合功能测试...
echo --------------------------------
echo 测试文件: tests\comprehensive\test_comprehensive.pl0
echo "tests\comprehensive\test_comprehensive.pl0`nY`nY" | .\pl0text.exe
echo.

echo 测试文件: tests\comprehensive\test_comprehensive_new.pl0
echo "tests\comprehensive\test_comprehensive_new.pl0`nY`nY" | .\pl0text.exe
echo.

echo ========================================
echo 所有测试完成！
echo ========================================
pause

