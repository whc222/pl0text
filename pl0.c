/*
 * PL/0 complier program for win32 platform (implemented in C)
 *
 * The program has been test on Visual C++ 6.0, Visual C++.NET and
 * Visual C++.NET 2003, on Win98, WinNT, Win2000, WinXP and Win2003
 *
 * 使用方法：
 * 运行后输入PL/0源程序文件?
 * 回答是否输出虚拟机代码
 * 回答是否输出名字表
 * fa.tmp输出虚拟机代码
 * fa1.tmp输出源文件及其各行对应的首地址
 * fa2.tmp输出结?
 * fas.tmp输出名字表
 */

#include <stdio.h>
#include "pl0.h"

/* 解释执行时使用的栈 */
#define stacksize 500


int main()
{
	bool_t nxtlev[symnum];

	printf("Input pl/0 file?   ");
	scanf("%s", fname);     /* 输入文件名 */

	fin = fopen(fname, "r");

	if (fin)
	{
		printf("List object code?(Y/N)");   /* 是否输出虚拟机代码 */
		scanf("%s", fname);
		listswitch = (fname[0]=='y' || fname[0]=='Y');

		printf("List symbol table?(Y/N)");  /* 是否输出名字表 */
		scanf("%s", fname);
		tableswitch = (fname[0]=='y' || fname[0]=='Y');

		fa1 = fopen("fa1.tmp", "w");
		fprintf(fa1,"Input pl/0 file?   ");
		fprintf(fa1,"%s\n",fname);

		init();     /* 初始化 */

		err = 0;
		cc = cx = ll = 0;
		ch = ' ';

		if(-1 != getsym())
		{
			fa = fopen("fa.tmp", "w");
			fas = fopen("fas.tmp", "w");
			addset(nxtlev, declbegsys, statbegsys, symnum);
			nxtlev[period] = true_val;

			if(-1 == block(0, 0, nxtlev))   /* 调用编译程序 */
			{
				fclose(fa);
				fclose(fa1);
				fclose(fas);
				fclose(fin);
				printf("\n");
				return 0;
			}
			fclose(fa);
			fclose(fa1);
			fclose(fas);

			if (sym != period)
			{
				error(9);
			}

			if (err == 0)
			{
				fa2 = fopen("fa2.tmp", "w");
				interpret();    /* 调用解释执行程序 */
				fclose(fa2);
			}
			else
			{
				printf("Errors in pl/0 program");
			}
		}

		fclose(fin);
	}
	else
	{
		printf("Can't open file!\n");
	}

	printf("\n");
	return 0;
}

/*
* 初始化
*/
void init()
{
	int i;

	/* 设置单字符符号 */
	for (i=0; i<=255; i++)
	{
		ssym[i] = nul;
	}
	ssym['+'] = plus;
	ssym['-'] = minus;
	ssym['*'] = times;
	ssym['/'] = slash;
	ssym['%'] = mod;        /* 添加取余运算符 */
	ssym['('] = lparen;
	ssym[')'] = rparen;
	ssym['='] = eql;
	ssym[','] = comma;
	ssym['.'] = period;
	ssym['#'] = neq;
	ssym[';'] = semicolon;
	ssym['['] = lbra;        /* 左方括号 */
	ssym[']'] = rbra;        /* 右方括号 */

	/* 设置保留字名字,按照字母顺序，便于折半查找 */
	strcpy(&(word[0][0]), "array");
	strcpy(&(word[1][0]), "begin");
	strcpy(&(word[2][0]), "call");
	strcpy(&(word[3][0]), "const");
	strcpy(&(word[4][0]), "do");
	strcpy(&(word[5][0]), "else");
	strcpy(&(word[6][0]), "end");
	strcpy(&(word[7][0]), "for");
	strcpy(&(word[8][0]), "if");
	strcpy(&(word[9][0]), "odd");
	strcpy(&(word[10][0]), "of");
	strcpy(&(word[11][0]), "procedure");
	strcpy(&(word[12][0]), "read");
	strcpy(&(word[13][0]), "step");
	strcpy(&(word[14][0]), "then");
	strcpy(&(word[15][0]), "to");
	strcpy(&(word[16][0]), "var");
	strcpy(&(word[17][0]), "while");
	strcpy(&(word[18][0]), "write");

	/* 设置保留字符号 */
	wsym[0] = arraysym;
	wsym[1] = beginsym;
	wsym[2] = callsym;
	wsym[3] = constsym;
	wsym[4] = dosym;
	wsym[5] = elsesym;
	wsym[6] = endsym;
	wsym[7] = forsym;
	wsym[8] = ifsym;
	wsym[9] = oddsym;
	wsym[10] = ofsym;
	wsym[11] = procsym;
	wsym[12] = readsym;
	wsym[13] = stepsym;
	wsym[14] = thensym;
	wsym[15] = tosym;
	wsym[16] = varsym;
	wsym[17] = whilesym;
	wsym[18] = writesym;

	/* 设置指令名称 */
	strcpy(&(mnemonic[lit][0]), "lit");
	strcpy(&(mnemonic[opr][0]), "opr");
	strcpy(&(mnemonic[lod][0]), "lod");
	strcpy(&(mnemonic[sto][0]), "sto");
	strcpy(&(mnemonic[cal][0]), "cal");
	strcpy(&(mnemonic[inte][0]), "int");
	strcpy(&(mnemonic[jmp][0]), "jmp");
	strcpy(&(mnemonic[jpc][0]), "jpc");

	/* 设置符号集 */
	for (i=0; i<symnum; i++)
	{
		declbegsys[i] = false_val;
		statbegsys[i] = false_val;
		facbegsys[i] = false_val;
	}

	/* 设置声明开始符号集 */
	declbegsys[constsym] = true_val;
	declbegsys[varsym] = true_val;
	declbegsys[procsym] = true_val;

	/* 设置语句开始符号集 */
	statbegsys[beginsym] = true_val;
	statbegsys[callsym] = true_val;
	statbegsys[ifsym] = true_val;
	statbegsys[whilesym] = true_val;
	statbegsys[forsym] = true_val;      /* 添加for循环 */
	statbegsys[readsym] = true_val;
	statbegsys[writesym] = true_val;

	/* 设置因子开始符号集 */
	facbegsys[ident] = true_val;
	facbegsys[number] = true_val;
	facbegsys[floatnum] = true_val;  /* 添加浮点数支持 */
	facbegsys[string] = true_val;   /* 添加字符串支持 */
	facbegsys[lparen] = true_val;
	facbegsys[lbra] = true_val;      /* 添加数组访问支持 */
}

/*
* 用数组实现集合的集合运算
*/
int inset(int e, bool_t* s)
{
	return s[e];
}

int addset(bool_t* sr, bool_t* s1, bool_t* s2, int n)
{
	int i;
	for (i=0; i<n; i++)
	{
		sr[i] = s1[i]||s2[i];
	}
	return 0;
}

int subset(bool_t* sr, bool_t* s1, bool_t* s2, int n)
{
	int i;
	for (i=0; i<n; i++)
	{
		sr[i] = s1[i]&&(!s2[i]);
	}
	return 0;
}

int mulset(bool_t* sr, bool_t* s1, bool_t* s2, int n)
{
	int i;
	for (i=0; i<n; i++)
	{
		sr[i] = s1[i]&&s2[i];
	}
	return 0;
}

/*
*   出错处理，打印出错位置和错误编码
*/
void error(int n)
{
	char space[81];
	memset(space,32,81);

	space[cc-1]=0; //出错时当前符号已经读完，所以cc-1

	printf("****%s!%d\n", space, n);
	fprintf(fa1,"****%s!%d\n", space, n);

	err++;
}

/*
* 漏掉空格，读取一个字符。
*
* 每次读一行，存入line缓冲区，line被getsym取空后再读一行
*
* 被函数getsym调用。
*/
int getch()
{
	if (cc == ll)
	{
		if (feof(fin))
		{
			printf("program incomplete");
			return -1;
		}
		ll=0;
		cc=0;
		printf("%d ", cx);
		fprintf(fa1,"%d ", cx);
		ch = ' ';
		while (ch != 10)
		{
			//fscanf(fin,"%c", &ch)
			//richard
			if (EOF == fscanf(fin,"%c", &ch))
			{
				line[ll] = 0;
				break;
			}
			//end richard
			printf("%c", ch);
			fprintf(fa1, "%c", ch);
			line[ll] = ch;
			ll++;
		}
		printf("\n");
		fprintf(fa1, "\n");
	}
	ch = line[cc];
	cc++;
	return 0;
}

/*
* 增强的词法分析器，获取一个符号
* 支持功能：
* 1. 注释识别（单行注释// 和多行注释）
* 2. 浮点数支持
* 3. 字符串支持（用双引号包围）
* 4. 取余运算支持（%）
* 5. 自动将大写字母转换为小写
*/
int getsym()
{
	int i, j, k;
	int has_decimal = 0;  /* 标记是否遇到小数点 */
	
	/* 跳过空白字符：空格、换行、回车、TAB */
	while (ch == ' ' || ch == 10 || ch == 13 || ch == 9) {
		getchdo;
	}
	
	/* 处理注释 */
	if (ch == '/') {
		getchdo;
		if (ch == '/') {
			/* 单行注释：跳过到行尾 */
			while (ch != 10 && ch != 13 && ch != EOF) {
				getchdo;
			}
			return getsym(); /* 递归调用获取下一个符号 */
		}
		else if (ch == '*') {
			/* 多行注释：跳过到 */
			getchdo;
			while (1) {
				if (ch == '*') {
					getchdo;
					if (ch == '/') {
						getchdo;
						break;
					}
				}
				else if (ch == EOF) {
					error(40); /* 注释未闭合 */
					return -1;
				}
				else {
					getchdo;
				}
			}
			return getsym(); /* 递归调用获取下一个符号 */
		}
		else {
			/* 不是注释，是除法运算符 */
			sym = slash;
			return 0;
		}
	}
	
	/* 处理字符串（用双引号包围） */
	if (ch == '"') {
		k = 0;
		getchdo; /* 跳过开始的引号 */
		while (ch != '"' && ch != EOF && k < 255) {
			if (ch == '\\') {
				/* 处理转义字符 */
				getchdo;
				switch (ch) {
					case 'n': str[k++] = '\n'; break;
					case 't': str[k++] = '\t'; break;
					case 'r': str[k++] = '\r'; break;
					case '\\': str[k++] = '\\'; break;
					case '"': str[k++] = '"'; break;
					default: str[k++] = ch; break;
				}
			} else {
				str[k++] = ch;
			}
			getchdo;
		}
		if (ch != '"') {
			error(41); /* 字符串未闭合 */
			return -1;
		}
		str[k] = '\0';
		sym = string;
		getchdo; /* 跳过结束的引号 */
		return 0;
	}
	
	/* 处理标识符和保留字（支持大小写转换） */
	if ((ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z')) {
		k = 0;
		do {
			if (k < al) {
				/* 自动将大写字母转换为小写 */
				a[k] = (ch >= 'A' && ch <= 'Z') ? (ch + 32) : ch;
				k++;
			}
			getchdo;
		} while ((ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') || (ch >= '0' && ch <= '9'));
		a[k] = '\0';
		strcpy(id, a);
		
		/* 二分查找保留字 */
		i = 0;
		j = norw - 1;
		do {
			k = (i + j) / 2;
			if (strcmp(id, word[k]) <= 0) {
				j = k - 1;
			}
			if (strcmp(id, word[k]) >= 0) {
				i = k + 1;
			}
		} while (i <= j);
		
		if (i - 1 > j) {
			sym = wsym[k];
		} else {
			sym = ident; /* 不是保留字，是标识符 */
		}
	}
	else if (ch >= '0' && ch <= '9') {
		/* 处理数字（整数和浮点数） */
		k = 0;
		num = 0;
		fnum = 0.0;
		has_decimal = 0;
		
		/* 先按整数处理 */
		do {
			if (ch == '.') {
				if (has_decimal) {
					error(42); /* 多个小数点 */
					return -1;
				}
				has_decimal = 1;
				fnum = (float)num; /* 将整数部分转换为浮点数 */
			} else {
				if (has_decimal) {
					/* 处理小数部分 */
					fnum = fnum * 10.0 + (ch - '0');
				} else {
					/* 处理整数部分 */
					num = 10 * num + (ch - '0');
				}
			}
			k++;
			getchdo;
		} while ((ch >= '0' && ch <= '9') || ch == '.');
		
		if (has_decimal) {
			/* 计算小数位数并调整浮点数值 */
			int decimal_places = 0;
			float temp = fnum;
			while (temp != (int)temp) {
				temp *= 10;
				decimal_places++;
			}
			sym = floatnum;
		} else {
			sym = number;
		}
		
		if (k > nmax) {
			error(30); /* 数字太长 */
		}
	}
	else {
		/* 处理运算符和分隔符 */
		if (ch == ':') {
			/* 检测赋值符号 := */
			getchdo;
			if (ch == '=') {
				sym = becomes;
				getchdo;
			} else {
				sym = nul; /* 不能识别的符号 */
			}
		}
		else if (ch == '<') {
			/* 检测小于或小于等于符号 */
			getchdo;
			if (ch == '=') {
				sym = leq;
				getchdo;
			} else {
				sym = lss;
			}
		}
		else if (ch == '>') {
			/* 检测大于或大于等于符号 */
			getchdo;
			if (ch == '=') {
				sym = geq;
				getchdo;
			} else {
				sym = gtr;
			}
		}
		else {
			/* 处理单字符符号 */
			sym = ssym[(unsigned char)ch];
			if (sym != period) {
				getchdo;
			}
		}
	}
	
	return 0;
}

/*
* 生成虚拟机代码
*
* x: instruction.f;
* y: instruction.l;
* z: instruction.a;
*/
int gen(enum fct x, int y, int z )
{
	if (cx >= cxmax)
	{
		printf("Program too long"); /* 程序过长 */
		return -1;
	}
	code[cx].f = x;
	code[cx].l = y;
	code[cx].a = z;
	cx++;
	return 0;
}


/*
* 测试当前符号是否合法
*
* 在某一部分（如一条语句，一个表达式）将要结束时时我们希望下一个符号属于某集?
* （该部分的后跟符号），test负责这项检测，并且负责当检测不通过时的补救措施，
* 程序在需要检测时指定当前需要的符号集合和补救用的集合（如之前未完成部分的后跟
* 符号），以及检测不通过时的错误号。
*
* s1:   我们需要的符号
* s2:   如果不是我们需要的，则需要一个补救用的集?
* n:    错误号
*/
int test(bool_t* s1, bool_t* s2, int n)
{
	if (!inset(sym, s1))
	{
		error(n);
		/* 当检测不通过时，不停获取符号，直到它属于需要的集合或补救的集合 */
		while ((!inset(sym,s1)) && (!inset(sym,s2)))
		{
			getsymdo;
		}
	}
	return 0;
}

/*
* 编译程序主?
*
* lev:    当前分程序所在层
* tx:     名字表当前尾指针
* fsys:   当前模块后跟符号集?
*/
int block(int lev, int tx, bool_t* fsys)
{
	int i;

	int dx;                 /* 名字分配到的相对地址 */
	int tx0;                /* 保留初始tx */
	int cx0;                /* 保留初始cx */
	bool_t nxtlev[symnum];    /* 在下级函数的参数中，符号集合均为值参，但由于使用数组实现，
							传递进来的是指针，为防止下级函数改变上级函数的集合，开辟新的空?
							传递给下级函数*/

	dx = 3;
	tx0 = tx;               /* 记录本层名字的初始位置 */
	table[tx].adr = cx;

	gendo(jmp, 0, 0);

	if (lev > levmax)
	{
		error(32);
	}

	do {

		if (sym == constsym)    /* 收到常量声明符号，开始处理常量声明 */
		{
			getsymdo;

			/* the original do...while(sym == ident) is problematic, thanks to calculous */
			/* do { */
			constdeclarationdo(&tx, lev, &dx);  /* dx的值会被constdeclaration改变，使用指针 */
			while (sym == comma)
			{
				getsymdo;
				constdeclarationdo(&tx, lev, &dx);
			}
			if (sym == semicolon)
			{
				getsymdo;
			}
			else
			{
				error(5);   /*漏掉了逗号或者分号*/
			}
			/* } while (sym == ident); */
		}

		if (sym == varsym)      /* 收到变量声明符号，开始处理变量声明 */
		{
			getsymdo;

			/* the original do...while(sym == ident) is problematic, thanks to calculous */
			/* do {  */
			vardeclarationdo(&tx, lev, &dx);
			while (sym == comma)
			{
				getsymdo;
				vardeclarationdo(&tx, lev, &dx);
			}
			if (sym == semicolon)
			{
				getsymdo;
			}
			else
			{
				error(5);
			}
			/* } while (sym == ident);  */
		}

		if (sym == arraysym)    /* 收到数组声明符号，开始处理数组声明 */
		{
			getsymdo;
			arraydeclarationdo(&tx, lev, &dx);
			while (sym == comma)
			{
				getsymdo;
				arraydeclarationdo(&tx, lev, &dx);
			}
			if (sym == semicolon)
			{
				getsymdo;
			}
			else
			{
				error(5);
			}
		}

		while (sym == procsym) /* 收到过程声明符号，开始处理过程声明 */
		{
			getsymdo;

			if (sym == ident)
			{
				enter(procedur, &tx, lev, &dx); /* 记录过程名字 */
				getsymdo;
			}
			else
			{
				error(4);   /* procedure后应为标识符 */
			}

			if (sym == semicolon)
			{
				getsymdo;
			}
			else
			{
				error(5);   /* 漏掉了分号 */
			}

			memcpy(nxtlev, fsys, sizeof(bool_t)*symnum);
			nxtlev[semicolon] = true_val;
			if (-1 == block(lev+1, tx, nxtlev))
			{
				return -1;  /* 递归调用 */
			}

			if(sym == semicolon)
			{
				getsymdo;
				memcpy(nxtlev, statbegsys, sizeof(bool_t)*symnum);
				nxtlev[ident] = true_val;
				nxtlev[procsym] = true_val;
				testdo(nxtlev, fsys, 6);
			}
			else
			{
				error(5);   /* 漏掉了分号 */
			}
		}
		memcpy(nxtlev, statbegsys, sizeof(bool_t)*symnum);
		nxtlev[ident] = true_val;
		testdo(nxtlev, declbegsys, 7);
	} while (inset(sym, declbegsys));   /* 直到没有声明符号 */

	code[table[tx0].adr].a = cx;    /* 开始生成当前过程代码 */
	table[tx0].adr = cx;            /* 当前过程代码地址 */
	table[tx0].size = dx;           /* 声明部分中每增加一条声明都会给dx增加1，声明部分已经结束，dx就是当前过程数据的size */
	cx0 = cx;
	gendo(inte, 0, dx);             /* 生成分配内存代码 */

	if (tableswitch)        /* 输出名字表 */
	{
		printf("TABLE:\n");
		if (tx0+1 > tx)
		{
			printf("    NULL\n");
		}
		for (i=tx0+1; i<=tx; i++)
		{
			switch (table[i].kind)
			{
			case constant:
				printf("    %d const %s ", i, table[i].name);
				printf("val=%d\n", table[i].val);
				fprintf(fas, "    %d const %s ", i, table[i].name);
				fprintf(fas, "val=%d\n", table[i].val);
				break;
			case variable:
				printf("    %d var   %s ", i, table[i].name);
				printf("lev=%d addr=%d\n", table[i].level, table[i].adr);
				fprintf(fas, "    %d var   %s ", i, table[i].name);
				fprintf(fas, "lev=%d addr=%d\n", table[i].level, table[i].adr);
				break;
			case procedur:
				printf("    %d proc  %s ", i, table[i].name);
				printf("lev=%d addr=%d size=%d\n", table[i].level, table[i].adr, table[i].size);
				fprintf(fas,"    %d proc  %s ", i, table[i].name);
				fprintf(fas,"lev=%d addr=%d size=%d\n", table[i].level, table[i].adr, table[i].size);
				break;
			case array:
				printf("    %d array %s ", i, table[i].name);
				printf("lev=%d addr=%d size=%d\n", table[i].level, table[i].adr, table[i].size);
				fprintf(fas,"    %d array %s ", i, table[i].name);
				fprintf(fas,"lev=%d addr=%d size=%d\n", table[i].level, table[i].adr, table[i].size);
				break;
			}
		}
		printf("\n");
	}

	/* 语句后跟符号为分号或end */
	memcpy(nxtlev, fsys, sizeof(bool_t)*symnum);  /* 每个后跟符号集和都包含上层后跟符号集和，以便补救 */
	nxtlev[semicolon] = true_val;
	nxtlev[endsym] = true_val;
	statementdo(nxtlev, &tx, lev);
	gendo(opr, 0, 0);                       /* 每个过程出口都要使用的释放数据段指令 */
	memset(nxtlev, 0, sizeof(bool_t)*symnum); /*分程序没有补救集合 */
	testdo(fsys, nxtlev, 8);                /* 检测后跟符号正确性 */
	listcode(cx0);                          /* 输出代码 */
	return 0;
}

/*
* 在名字表中加入一项
*
* k:      名字种类const,var or procedure
* ptx:    名字表尾指针的指针，为了可以改变名字表尾指针的值
* lev:    名字所在的层次,，以后所有的lev都是这样
* pdx:    dx为当前应分配的变量的相对地址，分配后要增加1
*/
/*
* 在名字表中加入一项 - 增强语义分析支持
*
* k:      名字种类const,var or procedure
* ptx:    名字表尾指针的指针，为了可以改变名字表尾指针的值
* lev:    名字所在的层次,，以后所有的lev都是这样
* pdx:    dx为当前应分配的变量的相对地址，分配后要增加1
*/
void enter(enum object k, int* ptx, int lev, int* pdx)
{
	(*ptx)++;
	strcpy(table[(*ptx)].name, id); /* 全局变量id中已存有当前名字的名字 */
	table[(*ptx)].kind = k;
	table[(*ptx)].is_initialized = false_val;  /* 初始化状态 */
	table[(*ptx)].is_used = false_val;          /* 使用状态 */
	table[(*ptx)].line_number = cc;            /* 记录声明行号 */
	table[(*ptx)].scope_start = lev;           /* 作用域开始 */
	table[(*ptx)].scope_end = -1;             /* 作用域结束（待定） */
	
	switch (k)
	{
	case constant:  /* 常量名字 */
		if (num > amax)
		{
			error(31);  /* 数越界 */
			num = 0;
		}
		table[(*ptx)].val = num;
		table[(*ptx)].type = int_type;  /* 常量默认为整数类型 */
		table[(*ptx)].is_initialized = true_val;  /* 常量已初始化 */
		break;
	case variable:  /* 变量名字 */
		table[(*ptx)].level = lev;
		table[(*ptx)].adr = (*pdx);
		table[(*ptx)].type = int_type;  /* 变量默认为整数类型 */
		(*pdx)++;
		break;
	case procedur:  /*　过程名字　*/
		table[(*ptx)].level = lev;
		table[(*ptx)].type = void_type;  /* 过程返回类型 */
		break;
	case array:  /*　数组名字　*/
		table[(*ptx)].level = lev;
		table[(*ptx)].adr = (*pdx);
		table[(*ptx)].type = int_type;  /* 数组元素类型 */
		table[(*ptx)].array_size = 0;   /* 数组大小待定 */
		(*pdx)++;
		break;
	}
}

/*
* 查找名字的位置.
* 找到则返回在名字表中的位置,否则返回0.
*
* idt:    要查找的名字
* tx:     当前名字表尾指针
*/
int position(char* idt, int tx)
{
	int i;
	strcpy(table[0].name, idt);
	i = tx;
	while (strcmp(table[i].name, idt) != 0)
	{
		i--;
	}
	return i;
}

/*
* 常量声明处理
*/
int constdeclaration(int* ptx, int lev, int* pdx)
{
	if (sym == ident)
	{
		getsymdo;
		if (sym==eql || sym==becomes)
		{
			if (sym == becomes)
			{
				error(1);   /* 把=写成了:= */
			}
			getsymdo;
			if (sym == number)
			{
				enter(constant, ptx, lev, pdx);
				getsymdo;
			}
			else
			{
				error(2);   /* 常量说明=后应是数字 */
			}
		}
		else
		{
			error(3);   /* 常量说明标识后应是= */
		}
	}
	else
	{
		error(4);   /* const后应是标识 */
	}
	return 0;
}

/*
* 变量声明处理
*/
int vardeclaration(int* ptx,int lev,int* pdx)
{
	if (sym == ident)
	{
		enter(variable, ptx, lev, pdx); // 填写名字表
		getsymdo;
	}
	else
	{
		error(4);   /* var后应是标识 */
	}
	return 0;
}

/*
* 输出目标代码清单
*/
void listcode(int cx0)
{
	int i;
	if (listswitch)
	{
		for (i=cx0; i<cx; i++)
		{
			printf("%d %s %d %d\n", i, mnemonic[code[i].f], code[i].l, code[i].a);
			fprintf(fa,"%d %s %d %d\n", i, mnemonic[code[i].f], code[i].l, code[i].a);
		}
	}
}

/*
* 语句处理
*/
int statement(bool_t* fsys, int* ptx, int lev)
{
	int i, cx1, cx2;
	bool_t nxtlev[symnum];

	if (sym == ident)   /* 准备按照赋值语句处理 */
	{
		i = position(id, *ptx);
		if (i == 0)
		{
			error(11);  /* 变量未找到 */
		}
		else
		{
			if(table[i].kind != variable)
			{
				error(12);  /* 赋值语句格式错误 */
				i = 0;
			}
			else
			{
				getsymdo;
				if(sym == becomes)
				{
					getsymdo;
				}
				else
				{
					error(13);  /* 没有检测到赋值符号 */
				}
				memcpy(nxtlev, fsys, sizeof(bool_t)*symnum);
				expressiondo(nxtlev, ptx, lev); /* 处理赋值符号右侧表达式 */
				if(i != 0)
				{
					/* expression将执行一系列指令，但最终结果将会保存在栈顶，执行sto命令完成赋值 */
					gendo(sto, lev-table[i].level, table[i].adr);
				}
			}
		}//if (i == 0)
	}
	else
	{
		if (sym == readsym) /* 准备按照read语句处理 */
		{
			getsymdo;
			if (sym != lparen)
			{
				error(34);  /* 格式错误，应是左括号 */
			}
			else
			{
				do {
					getsymdo;
					if (sym == ident)
					{
						i = position(id, *ptx); /* 查找要读的变量 */
					}
					else
					{
						i=0;
					}

					if (i == 0)
					{
						error(35);  /* read()中应是声明过的变量名 */
					}
					else if (table[i].kind != variable)
					{
						error(32);	/* read()参数表的标识符不是变量, thanks to amd */
					}
					else
					{
						gendo(opr, 0, 16);  /* 生成输入指令，读取值到栈顶 */
						gendo(sto, lev-table[i].level, table[i].adr);   /* 储存到变量 */
					}
					getsymdo;

				} while (sym == comma); /* 一条read语句可读多个变量 */
			}
			if(sym != rparen)
			{
				error(33);  /* 格式错误，应是右括号 */
				while (!inset(sym, fsys))   /* 出错补救，直到收到上层函数的后跟符号 */
				{
					getsymdo;
				}
			}
			else
			{
				getsymdo;
			}
		}
		else
		{
			if (sym == writesym)    /* 准备按照write语句处理，与read类似 */
			{
				getsymdo;
				if (sym == lparen)
				{
					do {
						getsymdo;
						memcpy(nxtlev, fsys, sizeof(bool_t)*symnum);
						nxtlev[rparen] = true_val;
						nxtlev[comma] = true_val;       /* write的后跟符号为) or , */
						expressiondo(nxtlev, ptx, lev); /* 调用表达式处理，此处与read不同，read为给变量赋值 */
						gendo(opr, 0, 14);  /* 生成输出指令，输出栈顶的值 */
					} while (sym == comma);
					if (sym != rparen)
					{
						error(33);  /* write()中应为完整表达式 */
					}
					else
					{
						getsymdo;
					}
				}
				gendo(opr, 0, 15);  /* 输出换行 */
			}
			else
			{
				if (sym == callsym) /* 准备按照call语句处理 */
				{
					getsymdo;
					if (sym != ident)
					{
						error(14);  /* call后应为标识符 */
					}
					else
					{
						i = position(id, *ptx);
						if (i == 0)
						{
							error(11);  /* 过程未找到 */
						}
						else
						{
							if (table[i].kind == procedur)
							{
								gendo(cal, lev-table[i].level, table[i].adr);   /* 生成call指令 */
							}
							else
							{
								error(15);  /* call后标识符应为过程 */
							}
						}
						getsymdo;
					}
				}
				else
				{
					if (sym == ifsym)   /* 准备按照if语句处理 */
					{
						getsymdo;
						memcpy(nxtlev, fsys, sizeof(bool_t)*symnum);
						nxtlev[thensym] = true_val;
						nxtlev[dosym] = true_val;   /* 后跟符号为then或do */
						conditiondo(nxtlev, ptx, lev); /* 调用条件处理（逻辑运算）函数 */
						if (sym == thensym)
						{
							getsymdo;
						}
						else
						{
							error(16);  /* 缺少then */
						}
						cx1 = cx;   /* 保存当前指令地址 */
						gendo(jpc, 0, 0);   /* 生成条件跳转指令，跳转地址未知，暂时写0 */
						statementdo(fsys, ptx, lev);    /* 处理then后的语句 */
						
						/* 检查是否有else分支 */
						if (sym == elsesym)
						{
							getsymdo;
							cx2 = cx;   /* 保存else语句开始地址 */
							gendo(jmp, 0, 0);   /* 生成跳转到if语句结束的指令 */
							code[cx1].a = cx;   /* 反填if条件为假时的跳转地址 */
							statementdo(fsys, ptx, lev);    /* 处理else后的语句 */
							code[cx2].a = cx;   /* 反填跳转到if语句结束的地址 */
						}
						else
						{
							code[cx1].a = cx;   /* 反填if条件为假时的跳转地址 */
						}
					}
					else
					{
						if (sym == beginsym)    /* 准备按照复合语句处理 */
						{
							getsymdo;
							memcpy(nxtlev, fsys, sizeof(bool_t)*symnum);
							nxtlev[semicolon] = true_val;
							nxtlev[endsym] = true_val;  /* 后跟符号为分号或end */
							/* 循环调用语句处理函数，直到下一个符号不是语句开始符号或收到end */
							statementdo(nxtlev, ptx, lev);

							while (inset(sym, statbegsys) || sym==semicolon)
							{
								if (sym == semicolon)
								{
									getsymdo;
								}
								else
								{
									error(10);  /* 缺少分号 */
								}
								statementdo(nxtlev, ptx, lev);
							}
							if(sym == endsym)
							{
								getsymdo;
							}
							else
							{
								error(17);  /* 缺少end或分号 */
							}
						}
						else
						{
							if (sym == whilesym)    /* 准备按照while语句处理 */
							{
								cx1 = cx;   /* 保存判断条件操作的位置 */
								getsymdo;
								memcpy(nxtlev, fsys, sizeof(bool_t)*symnum);
								nxtlev[dosym] = true_val;   /* 后跟符号为do */
								conditiondo(nxtlev, ptx, lev);  /* 调用条件处理 */
								cx2 = cx;   /* 保存循环体的结束的下一个位置 */
								gendo(jpc, 0, 0);   /* 生成条件跳转，但跳出循环的地址未知 */
								if (sym == dosym)
								{
									getsymdo;
								}
								else
								{
									error(18);  /* 缺少do */
								}
								statementdo(fsys, ptx, lev);    /* 循环体 */
								gendo(jmp, 0, cx1); /* 回头重新判断条件 */
								code[cx2].a = cx;   /* 反填跳出循环的地址，与if类似 */
							}
							else if (sym == forsym)    /* 准备按照for语句处理 */
							{
								getsymdo;
								/* for循环语法：for 变量 := 初值 to 终值 do 语句 */
								if (sym == ident)
								{
									i = position(id, *ptx);
									if (i == 0)
									{
										error(11);  /* 变量未找到 */
									}
									else if (table[i].kind != variable)
									{
										error(12);  /* 不是变量 */
									}
									else
									{
										getsymdo;
										if (sym == becomes)
										{
											getsymdo;
											/* 处理初值表达式 */
											memcpy(nxtlev, fsys, sizeof(bool_t)*symnum);
											nxtlev[tosym] = true_val;
											expressiondo(nxtlev, ptx, lev);
											gendo(sto, lev-table[i].level, table[i].adr);  /* 存储初值 */
											
											if (sym == tosym)
											{
												getsymdo;
												cx1 = cx;   /* 保存循环开始地址 */
												/* 生成循环条件检查 */
												gendo(lod, lev-table[i].level, table[i].adr);  /* 加载循环变量 */
												memcpy(nxtlev, fsys, sizeof(bool_t)*symnum);
												nxtlev[dosym] = true_val;
												expressiondo(nxtlev, ptx, lev);  /* 处理终值表达式 */
												gendo(opr, 0, 10);  /* 生成小于等于比较 */
												cx2 = cx;   /* 保存条件跳转地址 */
												gendo(jpc, 0, 0);   /* 生成条件跳转 */
												
												if (sym == dosym)
												{
													getsymdo;
													/* 处理循环体 */
													statementdo(fsys, ptx, lev);
													
													/* 生成循环变量递增 */
													gendo(lod, lev-table[i].level, table[i].adr);  /* 加载循环变量 */
													gendo(lit, 0, 1);  /* 加载1 */
													gendo(opr, 0, 2);  /* 加法 */
													gendo(sto, lev-table[i].level, table[i].adr);  /* 存储递增后的值 */
													gendo(jmp, 0, cx1);  /* 跳回循环开始 */
													code[cx2].a = cx;   /* 反填跳出循环的地址 */
												}
												else
												{
													error(18);  /* 缺少do */
												}
											}
											else
											{
												error(43);  /* 缺少to */
											}
										}
										else
										{
											error(13);  /* 缺少赋值符号 */
										}
									}
								}
								else
								{
									error(4);   /* for后应为标识符 */
								}
							}
							else
							{
								memset(nxtlev, 0, sizeof(bool_t)*symnum); /* 语句结束无补救集合 */
								testdo(fsys, nxtlev, 19);   /* 检测语句结束的正确性 */
							}
						}
					}
				}
			}
		}
	}
	return 0;
}

/*
* 表达式处理
*/
int expression(bool_t* fsys, int* ptx, int lev)
{
	enum symbol addop;  /* 用于保存正负号 */
	bool_t nxtlev[symnum];

	if(sym==plus || sym==minus) /* 开头的正负号，此时当前表达式被看作一个正的或负的项 */
	{
		addop = sym;    /* 保存开头的正负号 */
		getsymdo;
		memcpy(nxtlev, fsys, sizeof(bool_t)*symnum);
		nxtlev[plus] = true_val;
		nxtlev[minus] = true_val;
		termdo(nxtlev, ptx, lev);   /* 处理项 */
		if (addop == minus)
		{
			gendo(opr,0,1); /* 如果开头为负号生成取负指令 */
		}
	}
	else    /* 此时表达式被看作项的加减 */
	{
		memcpy(nxtlev, fsys, sizeof(bool_t)*symnum);
		nxtlev[plus] = true_val;
		nxtlev[minus] = true_val;
		termdo(nxtlev, ptx, lev);   /* 处理项 */
	}
	while (sym==plus || sym==minus)
	{
		addop = sym;
		getsymdo;
		memcpy(nxtlev, fsys, sizeof(bool_t)*symnum);
		nxtlev[plus] = true_val;
		nxtlev[minus] = true_val;
		termdo(nxtlev, ptx, lev);   /* 处理项 */
		if (addop == plus)
		{
			gendo(opr, 0, 2);   /* 生成加法指令 */
		}
		else
		{
			gendo(opr, 0, 3);   /* 生成减法指令 */
		}
	}
	return 0;
}

/*
* 项处理
*/
int term(bool_t* fsys, int* ptx, int lev)
{
	enum symbol mulop;  /* 用于保存乘除法符号 */
	bool_t nxtlev[symnum];

	memcpy(nxtlev, fsys, sizeof(bool_t)*symnum);
	nxtlev[times] = true_val;
	nxtlev[slash] = true_val;
	nxtlev[mod] = true_val;     /* 添加取余运算符支持 */
	factordo(nxtlev, ptx, lev); /* 处理因子 */
	while(sym==times || sym==slash || sym==mod)
	{
		mulop = sym;
		getsymdo;
		factordo(nxtlev, ptx, lev);
		if(mulop == times)
		{
			gendo(opr, 0, 4);   /* 生成乘法指令 */
		}
		else if(mulop == slash)
		{
			gendo(opr, 0, 5);   /* 生成除法指令 */
		}
		else if(mulop == mod)
		{
			gendo(opr, 0, 7);   /* 生成取余指令 */
		}
	}
	return 0;
}

/*
* 因子处理
*/
int factor(bool_t* fsys, int* ptx, int lev)
{
	int i;
	bool_t nxtlev[symnum];
	testdo(facbegsys, fsys, 24);    /* 检测因子的开始符号 */
	/* while(inset(sym, facbegsys)) */  /* 循环直到不是因子开始符号 */
	if(inset(sym,facbegsys))    /* BUG: 原来的方法var1(var2+var3)会被错误识别为因子 */
	{
		if(sym == ident)    /* 因子为常量或变量或数组 */
		{
			i = position(id, *ptx); /* 查找名字 */
			if (i == 0)
			{
				error(11);  /* 标识符未声明 */
			}
			else
			{
				switch (table[i].kind)
				{
				case constant:  /* 名字为常量 */
					gendo(lit, 0, table[i].val);    /* 直接把常量的值入栈 */
					break;
				case variable:  /* 名字为变量 */
					gendo(lod, lev-table[i].level, table[i].adr);   /* 找到变量地址并将其值入栈 */
					break;
				case array:  /* 名字为数组 */
					getsymdo;  /* 跳过数组名 */
					if (sym == lbra)  /* 检查是否有数组访问 */
					{
						getsymdo;  /* 跳过左方括号 */
						/* 处理数组索引表达式 */
						memcpy(nxtlev, fsys, sizeof(bool_t)*symnum);
						nxtlev[rbra] = true_val;
						expressiondo(nxtlev, ptx, lev);
						if (sym == rbra)
						{
							getsymdo;  /* 跳过右方括号 */
							/* 生成数组访问指令：基地址 + 索引 */
							gendo(lit, 0, table[i].adr);  /* 加载数组基地址 */
							gendo(opr, 0, 2);  /* 加法：基地址 + 索引 */
							gendo(lod, lev-table[i].level, 0);  /* 加载数组元素值 */
						}
						else
						{
							error(22);  /* 缺少右方括号 */
						}
					}
					else
					{
						error(44);  /* 数组名后应有方括号 */
					}
					break;
				case procedur:  /* 名字为过程 */
					error(21);  /* 不能为过程 */
					break;
				}
			}
			if (table[i].kind != array)  /* 数组已经在上面处理了getsymdo */
			{
				getsymdo;
			}
		}
		else
		{
			if(sym == number)   /* 因子为整数 */
			{
				if (num > amax)
				{
					error(31);
					num = 0;
				}
				gendo(lit, 0, num);
				getsymdo;
			}
			else if(sym == floatnum)   /* 因子为浮点数 */
			{
				/* 注意：这里简化处理，将浮点数转换为整数 */
				/* 在实际实现中，虚拟机需要支持浮点运算 */
				int int_val = (int)fnum;
				if (int_val > amax)
				{
					error(31);
					int_val = 0;
				}
				gendo(lit, 0, int_val);
				getsymdo;
			}
			else if(sym == string)   /* 因子为字符串 */
			{
				/* 字符串处理：输出字符串内容 */
				/* 这里简化处理，实际应用中需要更复杂的字符串处理 */
				printf("String: %s\n", str);
				getsymdo;
			}
			else
			{
				if (sym == lparen)  /* 因子为表达式 */
				{
					getsymdo;
					memcpy(nxtlev, fsys, sizeof(bool_t)*symnum);
					nxtlev[rparen] = true_val;
					expressiondo(nxtlev, ptx, lev);
					if (sym == rparen)
					{
						getsymdo;
					}
					else
					{
						error(22);  /* 缺少右括号 */
					}
				}
				testdo(fsys, facbegsys, 23);    /* 因子后有非法符号 */
			}
		}
	}
	return 0;
}

/*
* 条件处理
*/
int condition(bool_t* fsys, int* ptx, int lev)
{
	enum symbol relop;
	bool_t nxtlev[symnum];

	if(sym == oddsym)   /* 准备按照odd运算处理 */
	{
		getsymdo;
		expressiondo(fsys, ptx, lev);
		gendo(opr, 0, 6);   /* 生成odd指令 */
	}
	else
	{
		/* 逻辑表达式处理 */
		memcpy(nxtlev, fsys, sizeof(bool_t)*symnum);
		nxtlev[eql] = true_val;
		nxtlev[neq] = true_val;
		nxtlev[lss] = true_val;
		nxtlev[leq] = true_val;
		nxtlev[gtr] = true_val;
		nxtlev[geq] = true_val;
		expressiondo(nxtlev, ptx, lev);
		if (sym!=eql && sym!=neq && sym!=lss && sym!=leq && sym!=gtr && sym!=geq)
		{
			error(20);
		}
		else
		{
			relop = sym;
			getsymdo;
			expressiondo(fsys, ptx, lev);
			switch (relop)
			{
			case eql:
				gendo(opr, 0, 8);
				break;
			case neq:
				gendo(opr, 0, 9);
				break;
			case lss:
				gendo(opr, 0, 10);
				break;
			case geq:
				gendo(opr, 0, 11);
				break;
			case gtr:
				gendo(opr, 0, 12);
				break;
			case leq:
				gendo(opr, 0, 13);
				break;
			default:
				error(20);  /* 无效的关系运算符 */
				break;
			}
		}
	}
	return 0;
}

/*
* 解释程序
*/
void interpret()
{
	int p, b, t;    /* 指令指针，指令基址，栈顶指针 */
	struct instruction i;   /* 存放当前指令 */
	int s[stacksize];   /* 栈 */

	printf("start pl0\n");
	t = 0;
	b = 0;
	p = 0;
	s[0] = s[1] = s[2] = 0;
	do {
		i = code[p];    /* 读当前指令 */
		p++;
		switch (i.f)
		{
		case lit:   /* 将a的值取到栈顶 */
			s[t] = i.a;
			t++;
			break;
		case opr:   /* 数学、逻辑运算 */
			switch (i.a)
			{
			case 0:
				t = b;
				p = s[t+2];
				b = s[t+1];
				break;
			case 1:
				s[t-1] = -s[t-1];
				break;
			case 2:
				t--;
				s[t-1] = s[t-1]+s[t];
				break;
			case 3:
				t--;
				s[t-1] = s[t-1]-s[t];
				break;
			case 4:
				t--;
				s[t-1] = s[t-1]*s[t];
				break;
			case 5:
				t--;
				s[t-1] = s[t-1]/s[t];
				break;
			case 6:
				s[t-1] = s[t-1]%2;
				break;
			case 7:
				t--;
				s[t-1] = s[t-1]%s[t];  /* 取余运算 */
				break;
			case 8:
				t--;
				s[t-1] = (s[t-1] == s[t]);
				break;
			case 9:
				t--;
				s[t-1] = (s[t-1] != s[t]);
				break;
			case 10:
				t--;
				s[t-1] = (s[t-1] < s[t]);
				break;
			case 11:
				t--;
				s[t-1] = (s[t-1] >= s[t]);
				break;
			case 12:
				t--;
				s[t-1] = (s[t-1] > s[t]);
				break;
			case 13:
				t--;
				s[t-1] = (s[t-1] <= s[t]);
				break;
			case 14:
				printf("%d", s[t-1]);
				fprintf(fa2, "%d", s[t-1]);
				t--;
				break;
			case 15:
				printf("\n");
				fprintf(fa2,"\n");
				break;
			case 16:
				printf("?");
				fprintf(fa2, "?");
				scanf("%d", &(s[t]));
				fprintf(fa2, "%d\n", s[t]);
				t++;
				break;
			}
			break;
		case lod:   /* 取相对当前过程的数据基地址为a的内存的值到栈顶 */
			s[t] = s[base(i.l,s,b)+i.a];
			t++;
			break;
		case sto:   /* 栈顶的值存到相对当前过程的数据基地址为a的内存 */
			t--;
			s[base(i.l, s, b) + i.a] = s[t];
			break;
		case cal:   /* 调用子过程 */
			s[t] = base(i.l, s, b); /* 将父过程基地址入栈 */
			s[t+1] = b; /* 将本过程基地址入栈，此两项用于base函数 */
			s[t+2] = p; /* 将当前指令指针入栈 */
			b = t;  /* 改变基地址指针值为新过程的基地址 */
			p = i.a;    /* 跳转 */
			break;
		case inte:  /* 分配内存 */
			t += i.a;
			break;
		case jmp:   /* 直接跳转 */
			p = i.a;
			break;
		case jpc:   /* 条件跳转 */
			t--;
			if (s[t] == 0)
			{
				p = i.a;
			}
			break;
		}
	} while (p != 0);
}

/* 通过过程基址求上l层过程的基址 */
int base(int l, int* s, int b)
{
	int b1;
	b1 = b;
	while (l > 0)
	{
		b1 = s[b1];
		l--;
	}
	return b1;
}

/*
* 数组声明处理
* 语法：array 数组名[大小] of 类型;
*/
int arraydeclaration(int* ptx, int lev, int* pdx)
{
	int size;
	if (sym == ident)
	{
		/* 处理数组名 */
		enter(array, ptx, lev, pdx);
		getsymdo;
		
		if (sym == lbra)  /* 检查数组大小 */
		{
			getsymdo;
			if (sym == number)
			{
				size = num;
				if (size <= 0)
				{
					error(45);  /* 数组大小必须大于0 */
				}
				else
				{
					/* 更新数组大小信息 */
					table[*ptx].array_size = size;
					/* 为数组分配内存空间 */
					*pdx += size;
				}
				getsymdo;
			}
			else
			{
				error(46);  /* 数组大小应为数字 */
			}
			
			if (sym == rbra)
			{
				getsymdo;
			}
			else
			{
				error(22);  /* 缺少右方括号 */
			}
			
			if (sym == ofsym)  /* 检查of关键字 */
			{
				getsymdo;
				/* 这里简化处理，假设所有数组都是整数类型 */
				/* 在实际实现中，可以支持不同类型的数组 */
			}
			else
			{
				error(47);  /* 缺少of关键字 */
			}
		}
		else
		{
			error(22);  /* 缺少左方括号 */
		}
	}
	else
	{
		error(4);   /* array后应是标识符 */
	}
	return 0;
}

/* ==================== 语义分析增强函数实现 ==================== */

/*
* 获取表达式类型
* 分析表达式的数据类型，用于类型检查
*/
enum datatype get_expression_type(bool_t* fsys, int* ptx, int lev)
{
	enum datatype expr_type = int_type;  /* 默认为整数类型 */
	
	/* 这里简化实现，实际中需要递归分析表达式 */
	if (sym == ident)
	{
		int i = position(id, *ptx);
		if (i > 0)
		{
			expr_type = table[i].type;
		}
	}
	else if (sym == number)
	{
		expr_type = int_type;
	}
	else if (sym == floatnum)
	{
		expr_type = float_type;
	}
	else if (sym == string)
	{
		expr_type = string_type;
	}
	
	return expr_type;
}

/*
* 类型兼容性检查
* 检查两种数据类型是否兼容
*/
bool_t type_compatible(enum datatype t1, enum datatype t2)
{
	/* 相同类型总是兼容 */
	if (t1 == t2)
		return true_val;
	
	/* 整数和浮点数可以相互转换 */
	if ((t1 == int_type && t2 == float_type) || 
		(t1 == float_type && t2 == int_type))
		return true_val;
	
	/* 其他情况不兼容 */
	return false_val;
}

/*
* 语义错误处理
* 输出详细的语义错误信息
*/
void semantic_error(int error_code, char* message)
{
	printf("**** Semantic Error %d: %s at line %d\n", error_code, message, cc);
	err++;
}

/*
* 检查变量使用情况
* 检查未使用的变量和未初始化的变量
*/
void check_variable_usage(int tx)
{
	int i;
	
	for (i = 1; i <= tx; i++)
	{
		/* 检查未使用的变量 */
		if (table[i].kind == variable && !table[i].is_used)
		{
			printf("**** Warning: Variable '%s' declared but never used\n", table[i].name);
		}
		
		/* 检查未初始化的变量 */
		if (table[i].kind == variable && !table[i].is_initialized)
		{
			printf("**** Warning: Variable '%s' may be used before initialization\n", table[i].name);
		}
	}
}

/*
* 检查作用域规则
* 检查变量作用域的正确性
*/
void check_scope_rules(int tx, int lev)
{
	int i;
	
	for (i = 1; i <= tx; i++)
	{
		/* 检查作用域嵌套 */
		if (table[i].level > lev)
		{
			semantic_error(50, "Variable declared in inner scope");
		}
		
		/* 检查作用域结束 */
		if (table[i].scope_end != -1 && table[i].scope_end < lev)
		{
			semantic_error(51, "Variable used after scope end");
		}
	}
}

/*
* 符号表优化
* 优化符号表，移除未使用的符号
*/
void optimize_symbol_table(int* ptx)
{
	int i, j;
	
	/* 移除未使用的变量 */
	for (i = 1; i <= *ptx; i++)
	{
		if (table[i].kind == variable && !table[i].is_used)
		{
			/* 移除未使用的变量 */
			for (j = i; j < *ptx; j++)
			{
				table[j] = table[j + 1];
			}
			(*ptx)--;
			i--;  /* 重新检查当前位置 */
		}
	}
}

