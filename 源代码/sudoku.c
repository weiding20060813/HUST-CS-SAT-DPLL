#include "SAT.h"
#include <math.h>
#include <string.h>

// ==================== 预定义百分号数独特殊区域 ====================
static const int ANTI_DIAGONAL[9][2] = {
    {1,9}, {2,8}, {3,7}, {4,6}, {5,5}, {6,4}, {7,3}, {8,2}, {9,1}
};

static const int TOP_WINDOW[9][2] = {
    {2,2}, {2,3}, {2,4}, {3,2}, {3,3}, {3,4}, {4,2}, {4,3}, {4,4}
};

static const int BOTTOM_WINDOW[9][2] = {
    {6,6}, {6,7}, {6,8}, {7,6}, {7,7}, {7,8}, {8,6}, {8,7}, {8,8}
};

// ==================== 工具函数 ====================
int Get_Variable_Index(int row, int col, int value) {
    return (row - 1) * 81 + (col - 1) * 9 + value;
}

void Parse_Variable_Index(int index, int* row, int* col, int* value) {
    *value = (index - 1) % 9 + 1;
    index = (index - 1) / 9;
    *col = index % 9 + 1;
    *row = index / 9 + 1;
}

void Shuffle(int arr[], int n) {
    srand(time(NULL));
    for (int i = n - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = arr[i];
        arr[i] = arr[j];
        arr[j] = temp;
    }
}

// ==================== 数独求解（回溯法） ====================
status Is_Valid(int board[SUDOKU_SIZE + 1][SUDOKU_SIZE + 1], int row, int col, int v) {
    // 检查行
    for (int j = 1; j <= SUDOKU_SIZE; j++) {
        if (board[row][j] == v) return FALSE;
    }

    // 检查列
    for (int i = 1; i <= SUDOKU_SIZE; i++) {
        if (board[i][col] == v) return FALSE;
    }

    // 检查3x3宫格
    int startRow = ((row - 1) / 3) * 3 + 1;
    int startCol = ((col - 1) / 3) * 3 + 1;

    for (int i = startRow; i < startRow + 3; i++) {
        for (int j = startCol; j < startCol + 3; j++) {
            if (board[i][j] == v) return FALSE;
        }
    }

    return TRUE;
}

// 专为百分号数独优化的验证函数
static status Is_Percent_Valid_At(int board[SUDOKU_SIZE + 1][SUDOKU_SIZE + 1],
    int row, int col, int value) {
    // 检查副对角线
    int anti_diag[10] = { 0 };
    for (int i = 0; i < 9; i++) {
        int row = ANTI_DIAGONAL[i][0];
        int col = ANTI_DIAGONAL[i][1];
        if (board[row][col] != 0) {
            if (anti_diag[board[row][col]] > 0) return FALSE;
            anti_diag[board[row][col]] = 1;
        }
    }

    // 检查上方窗口
    if (row >= 2 && row <= 4 && col >= 2 && col <= 4) {
        for (int i = 0; i < 9; i++) {
            int r = TOP_WINDOW[i][0];
            int c = TOP_WINDOW[i][1];
            if (!(r == row && c == col) && board[r][c] == value) {
                return FALSE;
            }
        }
    }

    // 检查下方窗口
    if (row >= 6 && row <= 8 && col >= 6 && col <= 8) {
        for (int i = 0; i < 9; i++) {
            int r = BOTTOM_WINDOW[i][0];
            int c = BOTTOM_WINDOW[i][1];
            if (!(r == row && c == col) && board[r][c] == value) {
                return FALSE;
            }
        }
    }

    return TRUE;
}

// 专为百分号数独优化的回溯求解
static status Solve_Percent_Sudoku(int board[SUDOKU_SIZE + 1][SUDOKU_SIZE + 1],
    int row, int col) {
    if (row > SUDOKU_SIZE) return OK;
    if (col > SUDOKU_SIZE) return Solve_Percent_Sudoku(board, row + 1, 1);
    if (board[row][col] != 0) return Solve_Percent_Sudoku(board, row, col + 1);

    int numbers[9] = { 1, 2, 3, 4, 5, 6, 7, 8, 9 };
    Shuffle(numbers, 9);

    for (int i = 0; i < 9; i++) {
        int num = numbers[i];
        if (Is_Valid(board, row, col, num) &&
            Is_Percent_Valid_At(board, row, col, num)) {
            board[row][col] = num;
            if (Solve_Percent_Sudoku(board, row, col + 1)) {
                return OK;
            }
            board[row][col] = 0;
        }
    }
    return ERROR;
}

status Solve_Backtracking(int board[SUDOKU_SIZE + 1][SUDOKU_SIZE + 1], int row, int col) {
    if (row > SUDOKU_SIZE) return OK;
    if (col > SUDOKU_SIZE) return Solve_Backtracking(board, row + 1, 1);
    if (board[row][col] != 0) return Solve_Backtracking(board, row, col + 1);

    for (int num = 1; num <= 9; num++) {
        if (Is_Valid(board, row, col, num)) {
            board[row][col] = num;
            if (Solve_Backtracking(board, row, col + 1)) return OK;
            board[row][col] = 0;
        }
    }
    return ERROR;
}

// ==================== 数独生成 ====================
status Generate_Complete_Sudoku(int board[SUDOKU_SIZE + 1][SUDOKU_SIZE + 1]) {
    // 初始化棋盘
    memset(board, 0, sizeof(int) * (SUDOKU_SIZE + 1) * (SUDOKU_SIZE + 1));

    // 填充对角线3个3x3宫格
    for (int box = 0; box < 3; box++) {
        int numbers[9] = { 1, 2, 3, 4, 5, 6, 7, 8, 9 };
        Shuffle(numbers, 9);

        int startRow = box * 3 + 1;
        int startCol = box * 3 + 1;
        int index = 0;

        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                board[startRow + i][startCol + j] = numbers[index++];
            }
        }
    }

    // 使用回溯法填充剩余格子
    return Solve_Backtracking(board, 1, 1);
}

status Generate_Complete_Percent_Sudoku(int board[SUDOKU_SIZE + 1][SUDOKU_SIZE + 1]) {
    // 初始化棋盘
    memset(board, 0, sizeof(int) * (SUDOKU_SIZE + 1) * (SUDOKU_SIZE + 1));

    // 1. 生成副对角线（确保不重复）
    int anti_diag_numbers[9] = { 1, 2, 3, 4, 5, 6, 7, 8, 9 };
    Shuffle(anti_diag_numbers, 9);
    for (int i = 0; i < 9; i++) {
        int row = ANTI_DIAGONAL[i][0];
        int col = ANTI_DIAGONAL[i][1];
        board[row][col] = anti_diag_numbers[i];
    }

    // 2. 生成上方窗口（确保不重复且不违反副对角线约束）
    int top_window[9] = { 1, 2, 3, 4, 5, 6, 7, 8, 9 };
    Shuffle(top_window, 9);
    int index = 0;
    for (int i = 2; i <= 4; i++) {
        for (int j = 2; j <= 4; j++) {
            // 跳过副对角线上的格子
            if (i + j == 10) continue;

            for (int k = 0; k < 9; k++) {
                int num = top_window[(index + k) % 9];
                if (Is_Valid(board, i, j, num) &&
                    !Is_In_Anti_Diagonal(num, anti_diag_numbers, 9)) {
                    board[i][j] = num;
                    index = (index + k + 1) % 9;
                    break;
                }
            }
        }
    }

    // 3. 生成下方窗口（同上）
    int bottom_window[9] = { 1, 2, 3, 4, 5, 6, 7, 8, 9 };
    Shuffle(bottom_window, 9);
    index = 0;
    for (int i = 6; i <= 8; i++) {
        for (int j = 6; j <= 8; j++) {
            if (i + j == 10) continue;

            for (int k = 0; k < 9; k++) {
                int num = bottom_window[(index + k) % 9];
                if (Is_Valid(board, i, j, num) &&
                    !Is_In_Anti_Diagonal(num, anti_diag_numbers, 9)) {
                    board[i][j] = num;
                    index = (index + k + 1) % 9;
                    break;
                }
            }
        }
    }

    // 4. 使用确定性回溯填充剩余格子
    return Solve_Percent_Sudoku_Guaranteed(board, 1, 1);
}

// 辅助函数：检查数字是否在副对角线
static int Is_In_Anti_Diagonal(int num, int anti_diag_numbers[], int size) {
    for (int i = 0; i < size; i++) {
        if (anti_diag_numbers[i] == num) {
            return TRUE;
        }
    }
    return FALSE;
}

// 保证成功的回溯求解（使用最少候选数策略）
static status Solve_Percent_Sudoku_Guaranteed(int board[SUDOKU_SIZE + 1][SUDOKU_SIZE + 1],
    int row, int col) {
    if (row > SUDOKU_SIZE) return OK;
    if (col > SUDOKU_SIZE) return Solve_Percent_Sudoku_Guaranteed(board, row + 1, 1);
    if (board[row][col] != 0) return Solve_Percent_Sudoku_Guaranteed(board, row, col + 1);

    // 获取当前格子的所有可能数字（按候选数排序）
    int candidates[9];
    int count = Get_Candidates(board, row, col, candidates);

    for (int i = 0; i < count; i++) {
        board[row][col] = candidates[i];
        if (Solve_Percent_Sudoku_Guaranteed(board, row, col + 1)) {
            return OK;
        }
        board[row][col] = 0;
    }

    return ERROR;
}

// 获取当前格子的所有合法数字（按候选数排序）
static int Get_Candidates(int board[SUDOKU_SIZE + 1][SUDOKU_SIZE + 1],
    int row, int col, int candidates[]) {
    int count = 0;
    for (int num = 1; num <= 9; num++) {
        if (Is_Valid(board, row, col, num) &&
            Is_Percent_Valid_At(board, row, col, num)) {
            candidates[count++] = num;
        }
    }

    // 按数字在剩余格子中的出现频率排序（提高成功率）
    Sort_Candidates_By_Frequency(board, candidates, count, row, col);
    return count;
}

// 按数字在剩余行/列/宫中的出现频率排序
static void Sort_Candidates_By_Frequency(int board[SUDOKU_SIZE + 1][SUDOKU_SIZE + 1],
    int candidates[], int count,
    int row, int col) {
    int freq[10] = { 0 };

    // 统计数字在相关区域的未使用频率
    for (int num = 1; num <= 9; num++) {
        for (int i = 1; i <= 9; i++) {
            if (board[row][i] == 0 && Is_Valid(board, row, i, num)) freq[num]++;
            if (board[i][col] == 0 && Is_Valid(board, i, col, num)) freq[num]++;
        }

        int boxRow = ((row - 1) / 3) * 3 + 1;
        int boxCol = ((col - 1) / 3) * 3 + 1;
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (board[boxRow + i][boxCol + j] == 0 &&
                    Is_Valid(board, boxRow + i, boxCol + j, num)) {
                    freq[num]++;
                }
            }
        }
    }

    // 按频率排序候选数字（频率高的优先尝试）
    for (int i = 0; i < count - 1; i++) {
        for (int j = i + 1; j < count; j++) {
            if (freq[candidates[i]] < freq[candidates[j]]) {
                int temp = candidates[i];
                candidates[i] = candidates[j];
                candidates[j] = temp;
            }
        }
    }
}

// ==================== 数独验证 ====================
int solution_count = 0;

void Count_Solutions(int board[SUDOKU_SIZE + 1][SUDOKU_SIZE + 1], int row, int col) {
    if (solution_count > 1) return;

    if (row > SUDOKU_SIZE) {
        solution_count++;
        return;
    }

    if (col > SUDOKU_SIZE) {
        Count_Solutions(board, row + 1, 1);
        return;
    }

    if (board[row][col] != 0) {
        Count_Solutions(board, row, col + 1);
        return;
    }

    for (int num = 1; num <= 9; num++) {
        if (Is_Valid(board, row, col, num)) {
            board[row][col] = num;
            Count_Solutions(board, row, col + 1);
            if (solution_count > 1) return;
            board[row][col] = 0;
        }
    }
}

status HasUniqueSolution(int board[SUDOKU_SIZE + 1][SUDOKU_SIZE + 1]) {
    int temp[SUDOKU_SIZE + 1][SUDOKU_SIZE + 1];
    memcpy(temp, board, sizeof(temp));

    solution_count = 0;
    Count_Solutions(temp, 1, 1);

    return (solution_count == 1) ? OK : ERROR;
}

status Is_Percent_Sudoku_Valid(int board[SUDOKU_SIZE + 1][SUDOKU_SIZE + 1]) {
    // 检查主对角线
    int main_diag[10] = { 0 };
    for (int i = 1; i <= 9; i++) {
        if (board[i][i] != 0) {
            if (main_diag[board[i][i]] > 0) return FALSE;
            main_diag[board[i][i]] = 1;
        }
    }

    // 检查上方窗口
    int window1[10] = { 0 };
    for (int i = 2; i <= 4; i++) {
        for (int j = 2; j <= 4; j++) {
            if (board[i][j] != 0) {
                if (window1[board[i][j]] > 0) return FALSE;
                window1[board[i][j]] = 1;
            }
        }
    }

    // 检查下方窗口
    int window2[10] = { 0 };
    for (int i = 6; i <= 8; i++) {
        for (int j = 6; j <= 8; j++) {
            if (board[i][j] != 0) {
                if (window2[board[i][j]] > 0) return FALSE;
                window2[board[i][j]] = 1;
            }
        }
    }

    return TRUE;
}

// ==================== 挖洞生成数独 ====================
status Dig_Holes_With_Unique_Solution(int board[SUDOKU_SIZE + 1][SUDOKU_SIZE + 1],
    bool isFixed[SUDOKU_SIZE + 1][SUDOKU_SIZE + 1]) {
    // 初始化固定标记
    for (int i = 1; i <= SUDOKU_SIZE; i++) {
        for (int j = 1; j <= SUDOKU_SIZE; j++) {
            isFixed[i][j] = TRUE;
        }
    }

    // 创建挖洞顺序
    int positions[81];
    for (int i = 0; i < 81; i++) positions[i] = i;
    Shuffle(positions, 81);

    int holes_dug = 0;
    int attempts = 0;
    int max_attempts = 200;

    while (holes_dug < 36 && attempts < max_attempts) {
        int pos = positions[attempts % 81];
        int row = pos / 9 + 1;
        int col = pos % 9 + 1;

        if (isFixed[row][col]) {
            int original = board[row][col];
            board[row][col] = 0;

            if (HasUniqueSolution(board)) {
                isFixed[row][col] = FALSE;
                holes_dug++;
            }
            else {
                board[row][col] = original;
            }
        }
        attempts++;
    }

    return (holes_dug == 36) ? OK : ERROR;
}

// ==================== 文件操作 ====================
status WriteSudokuToFile(int board[SUDOKU_SIZE + 1][SUDOKU_SIZE + 1], char filename[]) {
    FILE* fp = fopen(filename, "w");
    if (fp == NULL) {
        printf("无法创建文件 %s\n", filename);
        return ERROR;
    }

    for (int i = 1; i <= SUDOKU_SIZE; i++) {
        for (int j = 1; j <= SUDOKU_SIZE; j++) {
            fprintf(fp, "%d ", board[i][j]);
        }
        fprintf(fp, "\n");
    }

    fclose(fp);
    return OK;
}

// ==================== 数独显示 ====================
void Print_Sudoku(int board[SUDOKU_SIZE + 1][SUDOKU_SIZE + 1], bool isFixed[SUDOKU_SIZE + 1][SUDOKU_SIZE + 1]) {
    SetConsoleColor(COLOR_BRIGHT_WHITE, COLOR_BLACK);
    ClearScreen();

    // 绘制顶部边框
    printf("  ┌───────┬───────┬───────┐\n");

    for (int i = 1; i <= SUDOKU_SIZE; i++) {
        printf("  │ ");
        for (int j = 1; j <= SUDOKU_SIZE; j++) {
            if (board[i][j] == 0) {
                printf("  ");
            }
            else {
                if (isFixed[i][j]) {
                    SetConsoleColor(COLOR_BRIGHT_CYAN, COLOR_BLACK);
                }
                else {
                    SetConsoleColor(COLOR_BRIGHT_GREEN, COLOR_BLACK);
                }
                printf("%d ", board[i][j]);
                SetConsoleColor(COLOR_BRIGHT_WHITE, COLOR_BLACK);
            }

            if (j % 3 == 0) {
                printf("│ ");
            }
        }
        printf("\n");

        if (i % 3 == 0 && i != 9) {
            printf("  ├───────┼───────┼───────┤\n");
        }
    }

    printf("  └───────┴───────┴───────┘\n");
    SetConsoleColor(COLOR_BRIGHT_WHITE, COLOR_BLACK);
}

// ==================== 数独游戏 ====================
void Play_Sudoku(int board[SUDOKU_SIZE + 1][SUDOKU_SIZE + 1],
    bool isFixed[SUDOKU_SIZE + 1][SUDOKU_SIZE + 1],
    int answer[SUDOKU_SIZE + 1][SUDOKU_SIZE + 1],
    int sudoku_type) {

    int temp[SUDOKU_SIZE + 1][SUDOKU_SIZE + 1];
    memcpy(temp, board, sizeof(temp));

    // 设置控制台窗口
    SetConsoleWindowSize(800, 600);
    SetConsoleWindowTitle("数独游戏");
    HideConsoleCursor();

    while (1) {
        ClearScreen();

        // 显示游戏标题
        SetConsoleColor(COLOR_BRIGHT_YELLOW, COLOR_BLACK);
        printf("\n  ============ 数独游戏 ============\n\n");

        // 显示数独棋盘
        Print_Sudoku(temp, isFixed);

        // 显示操作菜单
        SetConsoleColor(COLOR_BRIGHT_WHITE, COLOR_BLACK);
        printf("\n  操作选项:\n");
        printf("  1. 填入数字\n");
        printf("  2. 检查答案\n");
        printf("  3. 显示答案\n");
        printf("  4. 使用DPLL求解\n");
        printf("  0. 返回主菜单\n\n");

        printf("  请选择操作: ");

        int choice;
        // 清除输入缓冲区并获取输入
        fflush(stdin);
        if (scanf("%d", &choice) != 1) {
            // 输入无效，清除缓冲区
            while (getchar() != '\n');
            continue;
        }

        // 处理退出
        if (choice == 0) {
            break;
        }

        // 处理各选项
        switch (choice) {
        case 1: { // 填入数字
            int row, col, value;
            int inputValid = 0;

            do {
                ClearScreen();
                Print_Sudoku(temp, isFixed);
                printf("\n  请输入行号(1-9): ");
                fflush(stdin);
                if (scanf("%d", &row) != 1 || row < 1 || row > 9) {
                    while (getchar() != '\n');
                    continue;
                }

                printf("  请输入列号(1-9): ");
                fflush(stdin);
                if (scanf("%d", &col) != 1 || col < 1 || col > 9) {
                    while (getchar() != '\n');
                    continue;
                }

                printf("  请输入数字(1-9): ");
                fflush(stdin);
                if (scanf("%d", &value) != 1 || value < 1 || value > 9) {
                    while (getchar() != '\n');
                    continue;
                }

                inputValid = 1;
            } while (!inputValid);

            if (isFixed[row][col]) {
                ClearScreen();
                Print_Sudoku(temp, isFixed);
                SetConsoleColor(COLOR_BRIGHT_RED, COLOR_BLACK);
                printf("\n  该位置是固定数字，不能修改!\n");
                SetConsoleColor(COLOR_BRIGHT_WHITE, COLOR_BLACK);
                printf("\n  按任意键继续...");
                _getch();
                break;
            }

            if (!Is_Valid(temp, row, col, value)) {
                ClearScreen();
                Print_Sudoku(temp, isFixed);
                SetConsoleColor(COLOR_BRIGHT_RED, COLOR_BLACK);
                printf("\n  该数字不符合数独规则!\n");
                SetConsoleColor(COLOR_BRIGHT_WHITE, COLOR_BLACK);
                printf("\n  按任意键继续...");
                _getch();
                break;
            }

            temp[row][col] = value;
            break;
        }

        case 2: { // 检查答案
            int complete = TRUE;
            for (int i = 1; i <= 9; i++) {
                for (int j = 1; j <= 9; j++) {
                    if (temp[i][j] == 0) {
                        complete = FALSE;
                        break;
                    }
                }
                if (!complete) break;
            }

            ClearScreen();
            Print_Sudoku(temp, isFixed);

            if (complete) {
                int correct = TRUE;
                for (int i = 1; i <= 9; i++) {
                    for (int j = 1; j <= 9; j++) {
                        if (temp[i][j] != answer[i][j]) {
                            correct = FALSE;
                            break;
                        }
                    }
                    if (!correct) break;
                }

                if (correct) {
                    SetConsoleColor(COLOR_BRIGHT_GREEN, COLOR_BLACK);
                    printf("\n  恭喜！数独已完成且正确！\n");
                }
                else {
                    SetConsoleColor(COLOR_BRIGHT_RED, COLOR_BLACK);
                    printf("\n  数独已完成，但有错误！\n");
                }
            }
            else {
                SetConsoleColor(COLOR_BRIGHT_YELLOW, COLOR_BLACK);
                printf("\n  数独尚未完成。\n");
            }

            SetConsoleColor(COLOR_BRIGHT_WHITE, COLOR_BLACK);
            printf("\n  按任意键继续...");
            _getch();
            break;
        }

        case 3: { // 显示答案
            ClearScreen();
            printf("\n  ============ 正确答案 ============\n\n");
            Print_Sudoku(answer, isFixed);
            printf("\n  按任意键继续...");
            _getch();
            break;
        }

        case 4: { // DPLL求解
            int temp_copy[SUDOKU_SIZE + 1][SUDOKU_SIZE + 1];
            memcpy(temp_copy, temp, sizeof(temp_copy));

            ClearScreen();
            printf("\n  正在使用DPLL求解，请稍候...\n");

            if (Solve_Sudoku_DPLL(temp_copy, sudoku_type) == OK) {
                ClearScreen();
                printf("\n  ============ DPLL求解结果 ============\n\n");
                Print_Sudoku(temp_copy, isFixed);

                printf("\n  是否接受这个解? (1=是, 0=否): ");
                int accept;
                fflush(stdin);
                scanf("%d", &accept);

                if (accept) {
                    memcpy(temp, temp_copy, sizeof(temp));
                }
            }
            else {
                ClearScreen();
                Print_Sudoku(temp, isFixed);
                SetConsoleColor(COLOR_BRIGHT_RED, COLOR_BLACK);
                printf("\n  求解失败!\n");
                SetConsoleColor(COLOR_BRIGHT_WHITE, COLOR_BLACK);
                printf("\n  按任意键继续...");
                _getch();
            }
            break;
        }

        default: { // 无效选择
            ClearScreen();
            Print_Sudoku(temp, isFixed);
            SetConsoleColor(COLOR_BRIGHT_RED, COLOR_BLACK);
            printf("\n  无效选择!\n");
            SetConsoleColor(COLOR_BRIGHT_WHITE, COLOR_BLACK);
            printf("\n  按任意键继续...");
            _getch();
            break;
        }
        }
    }

    ShowConsoleCursor();
}

// ==================== 数独菜单 ====================

void PrintMenu_Percent() {
    ClearScreen();
    SetConsoleColor(COLOR_BRIGHT_YELLOW, COLOR_BLACK);
    printf("\n  ============ 数独游戏菜单 ============\n\n");
    SetConsoleColor(COLOR_BRIGHT_WHITE, COLOR_BLACK);
    printf("  1. 普通数独\n");
    printf("  2. 百分号数独\n");
    printf("  0. 返回主菜单\n\n");
}

void Percent_Sudoku()
{
    int board[SUDOKU_SIZE + 1][SUDOKU_SIZE + 1] = { 0 };
    int answer[SUDOKU_SIZE + 1][SUDOKU_SIZE + 1] = { 0 };  // 保存完整答案
    bool isFixed[SUDOKU_SIZE + 1][SUDOKU_SIZE + 1] = { FALSE };
    int op = 1;

    while (op)
    {
        PrintMenu_Percent();
        printf("请选择操作: ");
        scanf("%d", &op);

        switch (op)
        {
        case 1: {
            // 生成完整答案
            if (Generate_Complete_Sudoku(answer) != OK) {
                printf("生成完整数独失败!\n");
                break;
            }

            // 复制答案到board
            memcpy(board, answer, sizeof(board));

            // 保存答案
            char answer_filename[] = "sudoku_answer.txt";
            WriteSudokuToFile(answer, answer_filename);

            // 挖洞
            if (Dig_Holes_With_Unique_Solution(board, isFixed) == OK) {
                printf("数独生成成功!\n");
                printf("答案已保存到: %s\n", answer_filename);

                // 保存题目
                char puzzle_filename[] = "sudoku_puzzle.txt";
                WriteSudokuToFile(board, puzzle_filename);
                printf("题目已保存到: %s\n", puzzle_filename);

                Print_Sudoku(board, isFixed);

                printf("\n按回车键继续...");
                getchar();
                getchar();

                Play_Sudoku(board, isFixed, answer, op);  // 传入完整答案
            }
            else {
                printf("数独生成失败!\n");
            }
            break;
        }

        case 2: {
            // 生成完整答案
            if (Generate_Complete_Percent_Sudoku(answer) != OK) {
                printf("生成完整数独失败!\n");
                break;
            }

            // 确保百分号数独的额外约束
            while (!Is_Percent_Sudoku_Valid(answer)) {
                if (Generate_Complete_Percent_Sudoku(answer) != OK) {
                    printf("生成百分号数独失败!\n");
                    break;
                }
            }

            // 复制答案到board
            memcpy(board, answer, sizeof(board));

            // 保存答案
            char answer_filename[] = "percent_sudoku_answer.txt";
            WriteSudokuToFile(answer, answer_filename);

            // 挖洞
            if (Dig_Holes_With_Unique_Solution(board, isFixed) == OK) {
                printf("百分号数独生成成功!\n");
                printf("答案已保存到: %s\n", answer_filename);

                // 保存题目
                char puzzle_filename[] = "percent_sudoku_puzzle.txt";
                WriteSudokuToFile(board, puzzle_filename);
                printf("题目已保存到: %s\n", puzzle_filename);

                Print_Sudoku(board, isFixed);

                printf("\n按回车键继续...");
                getchar();
                getchar();

                Play_Sudoku(board, isFixed, answer, op);  // 传入完整答案
            }
            else {
                printf("百分号数独生成失败!\n");
            }
            break;
        }

        case 0:
            printf("返回主菜单...\n");
            break;

        default:
            printf("无效的选择，请重新输入!\n");
            break;
        }

        if (op != 0) {
            printf("\n按回车键继续...");
            getchar();
            getchar();
        }
    }
}

// 将数独转换为CNF公式
status SudokuToCNF(int board[SUDOKU_SIZE + 1][SUDOKU_SIZE + 1], CNF cnf, int sudoku_type) {
    // 初始化CNF
    cnf->varCount = SUDOKU_VARS;
    cnf->clauseCount = 0;
    cnf->clauses = NULL;

    // 1. 每个格子至少有一个数字
    for (int row = 1; row <= SUDOKU_SIZE; row++) {
        for (int col = 1; col <= SUDOKU_SIZE; col++) {
            ClauseList newClause = (ClauseList)malloc(sizeof(CNode));
            newClause->literals = NULL;
            newClause->next = NULL;

            for (int value = 1; value <= SUDOKU_SIZE; value++) {
                LiteralList newLiteral = (LiteralList)malloc(sizeof(LNode));
                newLiteral->literal = Get_Variable_Index(row, col, value);
                newLiteral->next = newClause->literals;
                newClause->literals = newLiteral;
            }

            newClause->next = cnf->clauses;
            cnf->clauses = newClause;
            cnf->clauseCount++;
        }
    }

    // 2. 每个格子至多有一个数字
    for (int row = 1; row <= SUDOKU_SIZE; row++) {
        for (int col = 1; col <= SUDOKU_SIZE; col++) {
            for (int v1 = 1; v1 <= SUDOKU_SIZE; v1++) {
                for (int v2 = v1 + 1; v2 <= SUDOKU_SIZE; v2++) {
                    ClauseList newClause = (ClauseList)malloc(sizeof(CNode));
                    newClause->literals = NULL;
                    newClause->next = NULL;

                    LiteralList lit1 = (LiteralList)malloc(sizeof(LNode));
                    lit1->literal = -Get_Variable_Index(row, col, v1);
                    lit1->next = NULL;

                    LiteralList lit2 = (LiteralList)malloc(sizeof(LNode));
                    lit2->literal = -Get_Variable_Index(row, col, v2);
                    lit2->next = NULL;

                    newClause->literals = lit1;
                    lit1->next = lit2;
                    newClause->next = cnf->clauses;
                    cnf->clauses = newClause;
                    cnf->clauseCount++;
                }
            }
        }
    }

    // 3. 行约束
    for (int row = 1; row <= SUDOKU_SIZE; row++) {
        for (int value = 1; value <= SUDOKU_SIZE; value++) {
            for (int col1 = 1; col1 <= SUDOKU_SIZE; col1++) {
                for (int col2 = col1 + 1; col2 <= SUDOKU_SIZE; col2++) {
                    ClauseList newClause = (ClauseList)malloc(sizeof(CNode));
                    newClause->literals = NULL;
                    newClause->next = NULL;

                    LiteralList lit1 = (LiteralList)malloc(sizeof(LNode));
                    lit1->literal = -Get_Variable_Index(row, col1, value);
                    lit1->next = NULL;

                    LiteralList lit2 = (LiteralList)malloc(sizeof(LNode));
                    lit2->literal = -Get_Variable_Index(row, col2, value);
                    lit2->next = NULL;

                    newClause->literals = lit1;
                    lit1->next = lit2;
                    newClause->next = cnf->clauses;
                    cnf->clauses = newClause;
                    cnf->clauseCount++;
                }
            }
        }
    }

    // 4. 列约束
    for (int col = 1; col <= SUDOKU_SIZE; col++) {
        for (int value = 1; value <= SUDOKU_SIZE; value++) {
            for (int row1 = 1; row1 <= SUDOKU_SIZE; row1++) {
                for (int row2 = row1 + 1; row2 <= SUDOKU_SIZE; row2++) {
                    ClauseList newClause = (ClauseList)malloc(sizeof(CNode));
                    newClause->literals = NULL;
                    newClause->next = NULL;

                    LiteralList lit1 = (LiteralList)malloc(sizeof(LNode));
                    lit1->literal = -Get_Variable_Index(row1, col, value);
                    lit1->next = NULL;

                    LiteralList lit2 = (LiteralList)malloc(sizeof(LNode));
                    lit2->literal = -Get_Variable_Index(row2, col, value);
                    lit2->next = NULL;

                    newClause->literals = lit1;
                    lit1->next = lit2;
                    newClause->next = cnf->clauses;
                    cnf->clauses = newClause;
                    cnf->clauseCount++;
                }
            }
        }
    }

    // 5. 宫格约束
    for (int boxRow = 0; boxRow < 3; boxRow++) {
        for (int boxCol = 0; boxCol < 3; boxCol++) {
            for (int value = 1; value <= SUDOKU_SIZE; value++) {
                for (int pos1 = 0; pos1 < SUDOKU_SIZE; pos1++) {
                    for (int pos2 = pos1 + 1; pos2 < SUDOKU_SIZE; pos2++) {
                        int row1 = boxRow * 3 + pos1 / 3 + 1;
                        int col1 = boxCol * 3 + pos1 % 3 + 1;
                        int row2 = boxRow * 3 + pos2 / 3 + 1;
                        int col2 = boxCol * 3 + pos2 % 3 + 1;

                        ClauseList newClause = (ClauseList)malloc(sizeof(CNode));
                        newClause->literals = NULL;
                        newClause->next = NULL;

                        LiteralList lit1 = (LiteralList)malloc(sizeof(LNode));
                        lit1->literal = -Get_Variable_Index(row1, col1, value);
                        lit1->next = NULL;

                        LiteralList lit2 = (LiteralList)malloc(sizeof(LNode));
                        lit2->literal = -Get_Variable_Index(row2, col2, value);
                        lit2->next = NULL;

                        newClause->literals = lit1;
                        lit1->next = lit2;
                        newClause->next = cnf->clauses;
                        cnf->clauses = newClause;
                        cnf->clauseCount++;
                    }
                }
            }
        }
    }

    // 6. 百分号数独的特殊约束
    if (sudoku_type == 2) {
        // 副对角线约束
        for (int value = 1; value <= SUDOKU_SIZE; value++) {
            for (int i = 0; i < SUDOKU_SIZE; i++) {
                for (int j = i + 1; j < SUDOKU_SIZE; j++) {
                    int row1 = ANTI_DIAGONAL[i][0];
                    int col1 = ANTI_DIAGONAL[i][1];
                    int row2 = ANTI_DIAGONAL[j][0];
                    int col2 = ANTI_DIAGONAL[j][1];

                    ClauseList newClause = (ClauseList)malloc(sizeof(CNode));
                    newClause->literals = NULL;
                    newClause->next = NULL;

                    LiteralList lit1 = (LiteralList)malloc(sizeof(LNode));
                    lit1->literal = -Get_Variable_Index(row1, col1, value);
                    lit1->next = NULL;

                    LiteralList lit2 = (LiteralList)malloc(sizeof(LNode));
                    lit2->literal = -Get_Variable_Index(row2, col2, value);
                    lit2->next = NULL;

                    newClause->literals = lit1;
                    lit1->next = lit2;
                    newClause->next = cnf->clauses;
                    cnf->clauses = newClause;
                    cnf->clauseCount++;
                }
            }
        }

        // 上方窗口约束
        for (int value = 1; value <= SUDOKU_SIZE; value++) {
            for (int i = 0; i < 9; i++) {
                for (int j = i + 1; j < 9; j++) {
                    int row1 = TOP_WINDOW[i][0];
                    int col1 = TOP_WINDOW[i][1];
                    int row2 = TOP_WINDOW[j][0];
                    int col2 = TOP_WINDOW[j][1];

                    ClauseList newClause = (ClauseList)malloc(sizeof(CNode));
                    newClause->literals = NULL;
                    newClause->next = NULL;

                    LiteralList lit1 = (LiteralList)malloc(sizeof(LNode));
                    lit1->literal = -Get_Variable_Index(row1, col1, value);
                    lit1->next = NULL;

                    LiteralList lit2 = (LiteralList)malloc(sizeof(LNode));
                    lit2->literal = -Get_Variable_Index(row2, col2, value);
                    lit2->next = NULL;

                    newClause->literals = lit1;
                    lit1->next = lit2;
                    newClause->next = cnf->clauses;
                    cnf->clauses = newClause;
                    cnf->clauseCount++;
                }
            }
        }

        // 下方窗口约束
        for (int value = 1; value <= SUDOKU_SIZE; value++) {
            for (int i = 0; i < 9; i++) {
                for (int j = i + 1; j < 9; j++) {
                    int row1 = BOTTOM_WINDOW[i][0];
                    int col1 = BOTTOM_WINDOW[i][1];
                    int row2 = BOTTOM_WINDOW[j][0];
                    int col2 = BOTTOM_WINDOW[j][1];

                    ClauseList newClause = (ClauseList)malloc(sizeof(CNode));
                    newClause->literals = NULL;
                    newClause->next = NULL;

                    LiteralList lit1 = (LiteralList)malloc(sizeof(LNode));
                    lit1->literal = -Get_Variable_Index(row1, col1, value);
                    lit1->next = NULL;

                    LiteralList lit2 = (LiteralList)malloc(sizeof(LNode));
                    lit2->literal = -Get_Variable_Index(row2, col2, value);
                    lit2->next = NULL;

                    newClause->literals = lit1;
                    lit1->next = lit2;
                    newClause->next = cnf->clauses;
                    cnf->clauses = newClause;
                    cnf->clauseCount++;
                }
            }
        }
    }

    // 7. 添加已知数字的约束
    for (int row = 1; row <= SUDOKU_SIZE; row++) {
        for (int col = 1; col <= SUDOKU_SIZE; col++) {
            if (board[row][col] != 0) {
                ClauseList newClause = (ClauseList)malloc(sizeof(CNode));
                newClause->literals = NULL;
                newClause->next = NULL;

                LiteralList newLiteral = (LiteralList)malloc(sizeof(LNode));
                newLiteral->literal = Get_Variable_Index(row, col, board[row][col]);
                newLiteral->next = NULL;

                newClause->literals = newLiteral;
                newClause->next = cnf->clauses;
                cnf->clauses = newClause;
                cnf->clauseCount++;
            }
        }
    }

    return OK;
}

// 使用DPLL求解数独
status Solve_Sudoku_DPLL(int board[SUDOKU_SIZE + 1][SUDOKU_SIZE + 1], int sudoku_type) {
    // 创建CNF公式
    CNF cnf = (CNF)malloc(sizeof(cnfNode));
    if (cnf == NULL) return ERROR;

    // 将数独转换为CNF
    if (SudokuToCNF(board, cnf, sudoku_type) != OK) {
        destroy_cnf(cnf);
        return ERROR;
    }

    // 保存CNF到文件
    char cnf_filename[100];
    sprintf(cnf_filename, "sudoku_%s.cnf", sudoku_type == 1 ? "normal" : "percent");
    FILE* fp = fopen(cnf_filename, "w");
    if (fp != NULL) {
        print_cnf(cnf);
        fclose(fp);
        printf("CNF公式已保存到 %s\n", cnf_filename);
    }

    // 分配赋值数组
    bool* value = (bool*)calloc(SUDOKU_VARS + 1, sizeof(bool));
    if (value == NULL) {
        destroy_cnf(cnf);
        return ERROR;
    }

    // 使用DPLL求解
    clock_t start = clock();
    int result = DPLL(cnf, value, 3); // 使用最短子句优化
    clock_t end = clock();
    double time_used = ((double)(end - start)) / CLOCKS_PER_SEC;

    // 处理结果
    if (result == OK) {
        // 将赋值结果解析回数独
        for (int i = 1; i <= SUDOKU_VARS; i++) {
            if (value[i]) {
                int row, col, val;
                Parse_Variable_Index(i, &row, &col, &val);
                board[row][col] = val;
            }
        }

        printf("求解成功! 用时: %.0f 毫秒\n", time_used * 1000);

        // 保存结果
        char res_filename[100];
        sprintf(res_filename, "sudoku_%s.res", sudoku_type == 1 ? "normal" : "percent");
        SaveResult(result, time_used, 0, value, res_filename, SUDOKU_VARS);
    }
    else {
        printf("求解失败!\n");
    }

    // 释放资源
    free(value);
    destroy_cnf(cnf);

    return result;
}