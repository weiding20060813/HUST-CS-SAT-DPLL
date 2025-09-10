#include "SAT.h"

// 主交互界面
void PrintMenu() {
    ClearScreen();
    SetConsoleColor(COLOR_BRIGHT_YELLOW, COLOR_BLACK);
    printf("\n  ============ SAT求解器菜单 ============\n\n");
    SetConsoleColor(COLOR_BRIGHT_WHITE, COLOR_BLACK);
    printf("  1. 输入文件名称\n");
    printf("  2. 遍历CNF文件\n");
    printf("  3. 求解CNF文件\n");
    printf("  4. 数独游戏\n");
    printf("  0. 退出\n\n");
}

void DisPlay()
{
    bool* value = NULL;
    CNF cnf = NULL;
    char fileName[100];
    int op = 1;

    while (op)
    {
        PrintMenu();
        printf("请选择操作: ");
        scanf("%d", &op);

        switch (op)
        {
        case 1:
            printf("请输入CNF文件名: ");
            scanf("%s", fileName);

            if (cnf != NULL) {
                destroy_cnf(cnf);
                cnf = NULL;
            }
            if (value != NULL) {
                free(value);
                value = NULL;
            }
            FreeDPLLCache();

            cnf = (CNF)calloc(1, sizeof(cnfNode));
            if (cnf == NULL) {
                printf("内存分配失败!\n");
                break;
            }

            // 增加大文件处理提示
            printf("正在读取文件，可能需要一些时间...\n");
            clock_t read_start = clock();

            if (read_cnf(cnf, fileName) == OK) {
                clock_t read_end = clock();
                double read_time = ((double)(read_end - read_start)) / CLOCKS_PER_SEC;

                printf("CNF文件读取成功! 耗时: %.2f秒\n", read_time);
                printf("变量数: %d, 子句数: %d\n", cnf->varCount, cnf->clauseCount);

                // 根据问题规模调整缓存大小
                int cache_size = (cnf->clauseCount < 10000) ? CACHE_SIZE : cnf->clauseCount / 10;
                InitDPLLCache(cache_size);

                value = (bool*)calloc(cnf->varCount + 1, sizeof(bool));
                if (value == NULL) {
                    printf("内存分配失败!\n");
                    destroy_cnf(cnf);
                    cnf = NULL;
                }
            }
            else {
                printf("CNF文件读取失败!\n");
                free(cnf);
                cnf = NULL;
            }
            break;

        case 2:
            if (cnf != NULL) {
                printf("CNF公式内容:\n");
                print_cnf(cnf);
            }
            else {
                printf("请先加载CNF文件!\n");
            }
            break;

        case 3:
            if (cnf != NULL && value != NULL) {
                int optimizeOp = 0;
                printf("\n请选择方案:\n");
                printf("1. 基础策略（选择第一个文字）\n");
                printf("2. 频率优化（选择出现次数最多的文字）\n");
                printf("3. 最短子句优化（选择最短子句中出现次数最多的文字）\n");
                printf("4. 比较所有优化方案\n");
                printf("请选择(1-4): ");
                scanf("%d", &optimizeOp);

                if (optimizeOp >= 1 && optimizeOp <= 3) {
                    const char* strategyName = "";
                    switch (optimizeOp) {
                    case 1: strategyName = "基础策略"; break;
                    case 2: strategyName = "频率优化"; break;
                    case 3: strategyName = "最短子句优化"; break;
                    }

                    printf("开始求解CNF公式(%s)...\n", strategyName);

                    CNF cnfCopy = CopyCnf(cnf);
                    if (cnfCopy == NULL) {
                        printf("CNF复制失败!\n");
                        break;
                    }

                    bool* valueCopy = (bool*)calloc(cnf->varCount + 1, sizeof(bool));
                    if (valueCopy == NULL) {
                        printf("内存分配失败!\n");
                        destroy_cnf(cnfCopy);
                        break;
                    }

                    clock_t start = clock();
                    int result = DPLL(cnfCopy, valueCopy, optimizeOp);
                    clock_t end = clock();
                    double time_used = ((double)(end - start)) / CLOCKS_PER_SEC;

                    printf("\n=== %s 求解结果 ===\n", strategyName);
                    printf("s %d\n", result);

                    if (result == TRUE) {
                        printf("v");
                        for (int i = 1; i <= cnf->varCount; i++) {
                            if (valueCopy[i]) {
                                printf(" %d", i);
                            }
                            else {
                                printf(" -%d", i);
                            }
                        }
                        printf("\n");
                    }

                    printf("t %.0lf\n", time_used * 1000);
                    printf("求解时间: %.0lf 毫秒\n", time_used * 1000);

                    if (SaveResult(result, time_used, 0, valueCopy, fileName, cnf->varCount) == OK) {
                        printf("结果已保存到文件!\n");
                    }

                    destroy_cnf(cnfCopy);
                    free(valueCopy);
                }
                else if (optimizeOp == 4) {
                    printf("开始比较所有优化方案...\n\n");

                    double times[3] = { 0 };
                    int results[3] = { 0 };
                    const char* strategyNames[] = { "基础策略", "频率优化", "最短子句优化" };

                    for (int strategy = 1; strategy <= 3; strategy++) {
                        printf("正在测试%s...\n", strategyNames[strategy - 1]);

                        CNF cnfCopy = CopyCnf(cnf);
                        if (cnfCopy == NULL) {
                            printf("CNF复制失败!\n");
                            continue;
                        }

                        bool* valueCopy = (bool*)calloc(cnf->varCount + 1, sizeof(bool));
                        if (valueCopy == NULL) {
                            printf("内存分配失败!\n");
                            destroy_cnf(cnfCopy);
                            continue;
                        }

                        clock_t start = clock();
                        results[strategy - 1] = DPLL(cnfCopy, valueCopy, strategy);
                        clock_t end = clock();
                        times[strategy - 1] = ((double)(end - start)) / CLOCKS_PER_SEC;

                        destroy_cnf(cnfCopy);
                        free(valueCopy);
                    }

                    printf("\n=== 优化方案比较结果 ===\n");
                    for (int i = 0; i < 3; i++) {
                        printf("%s: ", strategyNames[i]);
                        if (results[i] == TRUE) {
                            printf("可满足, 时间: %.6f 秒", times[i]);
                            if (i > 0 && times[0] > 0) {  // 只对优化策略计算优化率，且避免除以0
                                double optimization_rate = (times[0] - times[i]) / times[0] * 100;
                                printf(", 优化率: %.2f%%", optimization_rate);
                            }
                            printf("\n");
                        }
                        else {
                            printf("不可满足, 时间: %.6f 秒", times[i]);
                            if (i > 0 && times[0] > 0) {
                                double optimization_rate = (times[0] - times[i]) / times[0] * 100;
                                printf(", 优化率: %.2f%%", optimization_rate);
                            }
                            printf("\n");
                        }
                    }
                }
                else {
                    printf("无效的优化方案选择!\n");
                }
            }
            else {
                printf("请先加载CNF文件!\n");
            }
            break;

        case 4:
            Percent_Sudoku();
            break;

        case 0:
            printf("退出程序...\n");
            break;

        default:
            printf("无效的选择，请重新输入!\n");
            break;
        }

        if (op != 0) {
            printf("\n按回车键继续...");
            getchar();
            getchar();
            system("cls");
        }
    }

    if (cnf != NULL) {
        destroy_cnf(cnf);
    }
    if (value != NULL) {
        free(value);
    }
    FreeDPLLCache();
}

// 设置控制台颜色
void SetConsoleColor(int textColor, int bgColor) {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsole, (bgColor << 4) | textColor);
}

// 清屏
void ClearScreen() {
    system("cls");
}

// 设置控制台窗口大小
void SetConsoleWindowSize(int width, int height) {
    HWND console = GetConsoleWindow();
    RECT r;
    GetWindowRect(console, &r);
    MoveWindow(console, r.left, r.top, width, height, TRUE);
}

// 设置控制台标题
void SetConsoleWindowTitle(const char* title) {
    SetConsoleTitleA(title);
}

// 隐藏光标
void HideConsoleCursor() {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO cursorInfo;
    GetConsoleCursorInfo(hConsole, &cursorInfo);
    cursorInfo.bVisible = FALSE;
    SetConsoleCursorInfo(hConsole, &cursorInfo);
}

// 显示光标
void ShowConsoleCursor() {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO cursorInfo;
    GetConsoleCursorInfo(hConsole, &cursorInfo);
    cursorInfo.bVisible = TRUE;
    SetConsoleCursorInfo(hConsole, &cursorInfo);
}

// 移动光标位置
void GotoXY(int x, int y) {
    COORD coord;
    coord.X = x;
    coord.Y = y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}