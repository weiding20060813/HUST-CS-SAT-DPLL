#define _CRT_SECURE_NO_WARNINGS 1
#pragma once

// 头文件
#include <stdio.h>
#include <stdlib.h>
#include <malloc.h>
#include <math.h>
#include <string.h>
#include <stdbool.h>
#include <time.h>
#include <windows.h>
#include <winnt.h>
#include <limits.h>
#include <ctype.h>
#include <conio.h>

// 常量
#define OK 1
#define ERROR 0
#define TRUE 1
#define FALSE 0
#define SIZE 1000
#define CACHE_SIZE 1000
#define SUDOKU_SIZE 9
#define SUDOKU_VARS 729  // 9*9*9 = 729个变元

// 定义颜色变量
#define COLOR_BLACK 0
#define COLOR_BLUE 1
#define COLOR_GREEN 2
#define COLOR_CYAN 3
#define COLOR_RED 4
#define COLOR_MAGENTA 5
#define COLOR_YELLOW 6
#define COLOR_WHITE 7
#define COLOR_GRAY 8
#define COLOR_BRIGHT_BLUE 9
#define COLOR_BRIGHT_GREEN 10
#define COLOR_BRIGHT_CYAN 11
#define COLOR_BRIGHT_RED 12
#define COLOR_BRIGHT_MAGENTA 13
#define COLOR_BRIGHT_YELLOW 14
#define COLOR_BRIGHT_WHITE 15

// 状态码
typedef int status;

// 文字节点&链表
typedef struct LNode {
    int literal;
    struct LNode* next;
} LNode, * LiteralList;

// 子句节点&链表
typedef struct CNode {
    LiteralList literals;
    struct CNode* next;
} CNode, * ClauseList;

// CNF公式
typedef struct {
    ClauseList clauses;
    int varCount;
    int clauseCount;
} cnfNode, * CNF;

// DPLL缓存结构
typedef struct {
    ClauseList* clauses_cache;
    int* clause_counts;  // 记录每个缓存的子句数
    status* result_cache;
    int current_index;
    int cache_size;
} DPLL_Cache;

// 全局数据
extern DPLL_Cache dpll_cache;

// ==================== SAT求解器函数声明 ====================
void DisPlay();
void PrintMenu();
status read_cnf(CNF cnf, char fileName[]);
status destroy_cnf(CNF cnf);
status print_cnf(CNF cnf);
status DPLL(CNF cnf, bool value[], int flag);
status IsUnitClause(LiteralList literals);
int FindUnitClause(ClauseList clauses);
status DestroyClause(ClauseList* clause);
int ChooseLiteral_1(CNF cnf);
int ChooseLiteral_2(CNF cnf);
int ChooseLiteral_3(CNF cnf);
void Simplify(ClauseList* clause, int literal);
status Satisfy(ClauseList clauses);
status EmptyClause(ClauseList clauses);
ClauseList CopyClauseList(ClauseList clauses);
CNF CopyCnf(CNF original);
status SaveResult(int result, double time, double time_, bool value[], char fileName[], int varCount);
void AddUnitClause(CNF cnf, int literal);

// 缓存相关函数
void InitDPLLCache(int size);
void FreeDPLLCache();
status AddToCache(ClauseList clauses, status result);
status CheckCache(ClauseList clauses);
status ClauseListEqual(ClauseList a, ClauseList b);
status LiteralsEqual(LiteralList a, LiteralList b);

// ==================== 数独相关函数声明 ====================
void Percent_Sudoku();
void PrintMenu_Percent();
status Generate_Complete_Sudoku(int board[SUDOKU_SIZE + 1][SUDOKU_SIZE + 1]);
status Generate_Complete_Percent_Sudoku(int board[SUDOKU_SIZE + 1][SUDOKU_SIZE + 1]);
int Is_In_Anti_Diagonal(int num, int diag_numbers[], int size);
status Solve_Percent_Sudoku_Guaranteed(int board[SUDOKU_SIZE + 1][SUDOKU_SIZE + 1], int row, int col);
int Get_Candidates(int board[SUDOKU_SIZE + 1][SUDOKU_SIZE + 1], int row, int col, int candidates[]);   int Get_Candidates(int board[SUDOKU_SIZE + 1][SUDOKU_SIZE + 1], int row, int col, int candidates[]);
void Sort_Candidates_By_Frequency(int board[SUDOKU_SIZE + 1][SUDOKU_SIZE + 1], int candidates[], int count, int row, int col);
status Dig_Holes_With_Unique_Solution(int board[SUDOKU_SIZE + 1][SUDOKU_SIZE + 1],
    bool isFixed[SUDOKU_SIZE + 1][SUDOKU_SIZE + 1]);
status Is_Valid(int board[SUDOKU_SIZE + 1][SUDOKU_SIZE + 1], int row, int col, int v);
void Print_Sudoku(int board[SUDOKU_SIZE + 1][SUDOKU_SIZE + 1], bool isFixed[SUDOKU_SIZE + 1][SUDOKU_SIZE + 1]); void Play_Sudoku(int board[SUDOKU_SIZE + 1][SUDOKU_SIZE + 1],
    bool isFixed[SUDOKU_SIZE + 1][SUDOKU_SIZE + 1],
    int answer[SUDOKU_SIZE + 1][SUDOKU_SIZE + 1]); status WriteSudokuToFile(int board[SUDOKU_SIZE + 1][SUDOKU_SIZE + 1], char filename[]);
status Solve_Sudoku_DPLL(int board[SUDOKU_SIZE + 1][SUDOKU_SIZE + 1], bool value[SUDOKU_VARS + 1], int sudoku_type);
void Shuffle(int arr[], int n);
status Solve_Backtracking(int board[SUDOKU_SIZE + 1][SUDOKU_SIZE + 1], int row, int col);
status HasUniqueSolution(int board[SUDOKU_SIZE + 1][SUDOKU_SIZE + 1]);
void Generate_Batch_Sudoku(int count, int num_holes, int sudoku_type);
status Is_Percent_Sudoku_Valid(int board[SUDOKU_SIZE + 1][SUDOKU_SIZE + 1]);
status SudokuToCNF(int board[SUDOKU_SIZE + 1][SUDOKU_SIZE + 1], CNF cnf, int sudoku_type);
status Solve_Sudoku_DPLL(int board[SUDOKU_SIZE + 1][SUDOKU_SIZE + 1], int sudoku_type);

// 工具函数
int Get_Variable_Index(int row, int col, int value);
void Parse_Variable_Index(int index, int* row, int* col, int* value);

// 界面控制函数
void SetConsoleColor(int textColor, int bgColor);
void ClearScreen();
void SetConsoleWindowSize(int width, int height);
void SetConsoleWindowTitle(const char* title);
void HideConsoleCursor();
void ShowConsoleCursor();
void GotoXY(int x, int y);