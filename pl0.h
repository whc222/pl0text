/*
 * PL/0编译器头文件
 * 定义了编译器所需的所有数据结构、常量和函数声明
 * 
 * 功能特性：
 * 1. 词法分析：支持注释、浮点数、字符串、取余运算、大小写转换
 * 2. 语法分析：支持if-else、for循环、数组等现代语言特性
 * 3. 语义分析：符号表管理、类型检查、作用域管理
 * 4. 代码生成：虚拟机指令生成
 * 5. 解释执行：栈式虚拟机执行
 */

#ifndef PL0_H
#define PL0_H

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

/* 布尔类型定义 */
typedef enum {
    false_val,  /* 假值 */
    true_val    /* 真值 */
} bool_t;


/* ==================== 编译器常量定义 ==================== */

#define norw 18     /* 关键字个数：array, begin, call, const, do, else, end, for, if, odd, of, procedure, read, step, then, to, var, while, write */
#define txmax 100   /* 符号表最大容量：最多可存储100个符号 */
#define nmax 14     /* 数字最大位数：支持最多14位数字 */
#define al 10       /* 标识符最大长度：标识符最多10个字符 */
#define amax 2047   /* 地址上界：最大地址为2047 */
#define levmax 3    /* 最大嵌套层数：支持最多3层过程嵌套 [0, levmax] */
#define cxmax 500   /* 虚拟机代码最大数量：最多生成500条指令 */

/* ==================== 词法分析符号定义 ==================== */

/* 词法分析器识别的所有符号类型 */
enum symbol {
    /* 基础符号 */
    nul,         /* 空符号/未知符号 */
    ident,       /* 标识符：变量名、过程名等 */
    number,      /* 整数常量 */
    floatnum,    /* 浮点数常量 */
    string,      /* 字符串常量 */
    
    /* 算术运算符 */
    plus,        /* 加法运算符 + */
    minus,       /* 减法运算符 - */
    times,       /* 乘法运算符 * */
    slash,       /* 除法运算符 / */
    mod,         /* 取余运算符 % */
    
    /* 关系运算符 */
    oddsym,      /* odd运算符：判断奇数 */
    eql,         /* 等于运算符 = */
    neq,         /* 不等于运算符 # */
    lss,         /* 小于运算符 < */
    leq,         /* 小于等于运算符 <= */
    gtr,         /* 大于运算符 > */
    geq,         /* 大于等于运算符 >= */
    
    /* 分隔符 */
    lparen,      /* 左圆括号 ( */
    rparen,      /* 右圆括号 ) */
    lbra,        /* 左方括号 [ */
    rbra,        /* 右方括号 ] */
    comma,       /* 逗号 , */
    semicolon,   /* 分号 ; */
    period,      /* 句号 . */
    becomes,     /* 赋值运算符 := */
    
    /* 关键字 */
    beginsym,    /* begin关键字 */
    endsym,      /* end关键字 */
    ifsym,       /* if关键字 */
    thensym,     /* then关键字 */
    elsesym,     /* else关键字 */
    whilesym,    /* while关键字 */
    dosym,       /* do关键字 */
    forsym,      /* for关键字 */
    tosym,       /* to关键字 */
    stepsym,     /* step关键字 */
    callsym,     /* call关键字 */
    constsym,    /* const关键字 */
    varsym,      /* var关键字 */
    arraysym,    /* array关键字 */
    ofsym,       /* of关键字 */
    procsym,     /* procedure关键字 */
    readsym,     /* read关键字 */
    writesym,    /* write关键字 */
};
#define symnum 40  /* 符号总数 */

/* ==================== 语义分析数据结构 ==================== */

/* 符号表中的对象类型 */
enum object {
    constant,   /* 常量：编译时确定值 */
    variable,   /* 变量：运行时分配内存 */
    procedur,   /* 过程：可调用的子程序 */
    array       /* 数组：连续内存的数据结构 */
};

/* 数据类型定义 */
enum datatype {
    int_type,      /* 整数类型 */
    float_type,    /* 浮点数类型 */
    string_type,   /* 字符串类型 */
    bool_type,     /* 布尔类型 */
    void_type      /* 空类型 */
};

/* ==================== 虚拟机指令定义 ==================== */

/* 虚拟机支持的所有指令类型 */
enum fct {
    lit,        /* LIT: 将常量压入栈顶 */
    opr,        /* OPR: 运算操作（算术、逻辑、比较等） */
    lod,        /* LOD: 加载变量值到栈顶 */
    sto,        /* STO: 将栈顶值存储到变量 */
    cal,        /* CAL: 调用过程 */
    inte,       /* INT: 分配内存空间 */
    jmp,        /* JMP: 无条件跳转 */
    jpc,        /* JPC: 条件跳转（栈顶为0时跳转） */
};
#define fctnum 8  /* 虚拟机指令总数 */

/* 虚拟机代码结构 */
struct instruction
{
    enum fct f; /* 虚拟机代码指令 */
    int l;      /* 引用层与声明层的层次差 */
    int a;      /* 根据f的不同而不同 */
};

/* ==================== 全局变量定义 ==================== */

/* 文件指针 */
FILE* fas;          /* 输出符号表到文件 */
FILE* fa;           /* 输出虚拟机代码到文件 */
FILE* fa1;          /* 输出源文件及行号对应到文件 */
FILE* fa2;          /* 输出程序执行结果到文件 */

/* 编译器控制开关 */
bool_t listswitch;  /* 是否显示虚拟机代码 */
bool_t tableswitch; /* 是否显示符号表 */

/* 词法分析器状态变量 */
char ch;            /* 当前读取的字符 */
enum symbol sym;     /* 当前识别的符号类型 */
char id[al+1];      /* 当前标识符名称 */
int num;            /* 当前整数常量值 */
float fnum;         /* 当前浮点数常量值 */
char str[256];      /* 当前字符串常量值 */

/* 词法分析器位置信息 */
int cc, ll;         /* 字符位置计数器：cc=当前字符位置，ll=行长度 */
int cx;             /* 虚拟机代码生成位置 [0, cxmax-1] */
char line[81];      /* 当前读取的源代码行 */
char a[al+1];       /* 临时标识符缓冲区 */

/* 编译器核心数据结构 */
struct instruction code[cxmax]; /* 虚拟机指令数组 */
char word[norw][al];            /* 关键字字符串表 */
enum symbol wsym[norw];         /* 关键字对应的符号值 */
enum symbol ssym[256];          /* 单字符对应的符号值 */
char mnemonic[fctnum][5];       /* 虚拟机指令助记符 */

/* 语法分析符号集合 */
bool_t declbegsys[symnum];  /* 声明开始符号集合：const, var, array, procedure */
bool_t statbegsys[symnum];  /* 语句开始符号集合：begin, call, if, while, for, read, write */
bool_t facbegsys[symnum];   /* 因子开始符号集合：ident, number, floatnum, string, (, [ */

/* 名字表结构 - 增强语义分析支持 */
struct tablestruct
{
    char name[al];           /* 名字 */
    enum object kind;        /* 对象类型：const, var, array or procedure */
    enum datatype type;      /* 数据类型：int, float, string, bool, void */
    int val;                 /* 数值，仅const使用 */
    int level;               /* 所处层，仅const不使用 */
    int adr;                 /* 地址，仅const不使用 */
    int size;                /* 需要分配的数据区空间, 仅procedure使用 */
    int array_size;          /* 数组大小，仅array使用 */
    bool_t is_initialized;   /* 是否已初始化 */
    bool_t is_used;          /* 是否被使用 */
    int line_number;         /* 声明行号 */
    int scope_start;         /* 作用域开始位置 */
    int scope_end;           /* 作用域结束位置 */
};

struct tablestruct table[txmax]; /* 名字表 */

FILE* fin;
FILE* fout;
char fname[al];
int err; /* 错误计数器 */

/* 当函数中会发生fatal error时，返回-1告知调用它的函数，最终退出程序 */
#define getsymdo                      if(-1 == getsym()) return -1
#define getchdo                       if(-1 == getch()) return -1
#define testdo(a, b, c)               if(-1 == test(a, b, c)) return -1
#define gendo(a, b, c)                if(-1 == gen(a, b, c)) return -1
#define expressiondo(a, b, c)         if(-1 == expression(a, b, c)) return -1
#define factordo(a, b, c)             if(-1 == factor(a, b, c)) return -1
#define termdo(a, b, c)               if(-1 == term(a, b, c)) return -1
#define conditiondo(a, b, c)          if(-1 == condition(a, b, c)) return -1
#define statementdo(a, b, c)          if(-1 == statement(a, b, c)) return -1
#define constdeclarationdo(a, b, c)   if(-1 == constdeclaration(a, b, c)) return -1
#define vardeclarationdo(a, b, c)     if(-1 == vardeclaration(a, b, c)) return -1
#define arraydeclarationdo(a, b, c)   if(-1 == arraydeclaration(a, b, c)) return -1

/* ==================== 函数声明 ==================== */

/* 错误处理函数 */
void error(int n);                    /* 错误处理：输出错误信息并增加错误计数 */

/* 词法分析器函数 */
int getsym();                        /* 词法分析：获取下一个符号 */
int getch();                         /* 字符读取：从源文件读取一个字符 */

/* 编译器初始化函数 */
void init();                         /* 初始化：设置关键字表、符号集等 */

/* 代码生成函数 */
int gen(enum fct x, int y, int z);   /* 生成虚拟机指令 */

/* 集合运算函数 */
int test(bool_t* s1, bool_t* s2, int n);     /* 测试当前符号是否在指定集合中 */
int inset(int e, bool_t* s);                 /* 检查元素是否在集合中 */
int addset(bool_t* sr, bool_t* s1, bool_t* s2, int n);  /* 集合并运算 */
int subset(bool_t* sr, bool_t* s1, bool_t* s2, int n);  /* 集合差运算 */
int mulset(bool_t* sr, bool_t* s1, bool_t* s2, int n);  /* 集合交运算 */

/* 语法分析器函数 */
int block(int lev, int tx, bool_t* fsys);           /* 分程序处理：声明+语句 */
int statement(bool_t* fsys, int* ptx, int lev);      /* 语句处理：赋值、if、while、for等 */
int expression(bool_t* fsys, int* ptx, int lev);     /* 表达式处理：项的组合 */
int term(bool_t* fsys, int* ptx, int lev);          /* 项处理：因子的组合 */
int factor(bool_t* fsys, int* ptx, int lev);        /* 因子处理：基本元素 */
int condition(bool_t* fsys, int* ptx, int lev);      /* 条件处理：关系表达式 */

/* 声明处理函数 */
int constdeclaration(int* ptx, int lev, int* pdx);  /* 常量声明处理 */
int vardeclaration(int* ptx, int lev, int* pdx);     /* 变量声明处理 */
int arraydeclaration(int* ptx, int lev, int* pdx);   /* 数组声明处理 */

/* 符号表管理函数 */
int position(char* idt, int tx);                    /* 查找标识符在符号表中的位置 */
void enter(enum object k, int* ptx, int lev, int* pdx);  /* 在符号表中添加新项 */

/* 语义分析增强函数 */
enum datatype get_expression_type(bool_t* fsys, int* ptx, int lev);  /* 获取表达式类型 */
bool_t type_compatible(enum datatype t1, enum datatype t2);         /* 类型兼容性检查 */
void semantic_error(int error_code, char* message);                 /* 语义错误处理 */
void check_variable_usage(int tx);                                  /* 检查变量使用情况 */
void check_scope_rules(int tx, int lev);                           /* 检查作用域规则 */
void optimize_symbol_table(int* ptx);                             /* 符号表优化 */

/* 虚拟机执行函数 */
void interpret();                    /* 虚拟机解释执行 */
int base(int l, int* s, int b);     /* 计算过程基址 */

/* 辅助函数 */
void listcode(int cx0);             /* 输出虚拟机代码清单 */

#endif /* PL0_H */
