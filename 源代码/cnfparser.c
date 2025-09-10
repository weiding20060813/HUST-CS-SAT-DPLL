#include "SAT.h"

// 读取CNF文件，并构建CNF结构
status read_cnf(CNF cnf, char fileName[])
{
    FILE* fp = fopen(fileName, "r");
    if (fp == NULL) {
        printf(" File not found. Please enter a valid file name: ");
        scanf("%s", fileName);
        fp = fopen(fileName, "r");
        if (fp == NULL) {
            return ERROR;
        }
    }

    char buffer[256];
    int varCount = 0, clauseCount = 0;

    // 读取文件头信息
    while (fgets(buffer, sizeof(buffer), fp) != NULL)
    {
        // 去除前导空格
        char* line = buffer;
        while (isspace(*line)) line++;

        if (line[0] == 'c') {
            continue; // 跳过注释行
        }
        else if (line[0] == 'p') {
            // 解析"p cnf"行
            char* token = strtok(line, " \t\n");
            token = strtok(NULL, " \t\n"); // 跳过"p"
            if (token != NULL && strcmp(token, "cnf") == 0) {
                token = strtok(NULL, " \t\n");
                if (token != NULL) varCount = atoi(token);
                token = strtok(NULL, " \t\n");
                if (token != NULL) clauseCount = atoi(token);
            }
            break;
        }
    }

    if (varCount <= 0 || clauseCount <= 0) {
        fclose(fp);
        return ERROR;
    }

    cnf->varCount = varCount;
    cnf->clauseCount = clauseCount;
    cnf->clauses = NULL;
    ClauseList lastClause = NULL;

    // 读取每个子句
    for (int i = 0; i < clauseCount; i++)
    {
        ClauseList newClause = (ClauseList)malloc(sizeof(CNode));
        if (newClause == NULL) {
            fclose(fp);
            return ERROR;
        }
        newClause->literals = NULL;
        newClause->next = NULL;

        LiteralList lastLiteral = NULL;
        int literal;

        // 读取子句中的文字
        while (fscanf(fp, "%d", &literal) == 1 && literal != 0)
        {
            LiteralList newLiteral = (LiteralList)malloc(sizeof(LNode));
            if (newLiteral == NULL) {
                fclose(fp);
                DestroyClause(&newClause);
                return ERROR;
            }
            newLiteral->literal = literal;
            newLiteral->next = NULL;

            if (newClause->literals == NULL) {
                newClause->literals = newLiteral;
            }
            else {
                lastLiteral->next = newLiteral;
            }
            lastLiteral = newLiteral;
        }

        // 添加到CNF
        if (cnf->clauses == NULL) {
            cnf->clauses = newClause;
        }
        else {
            lastClause->next = newClause;
        }
        lastClause = newClause;
    }

    fclose(fp);
    return OK;
}

// 销毁CNF数据结构
status destroy_cnf(CNF cnf)
{
    if (cnf == NULL) return OK;

    ClauseList currentClause = cnf->clauses;
    while (currentClause != NULL) {
        ClauseList nextClause = currentClause->next;

        LiteralList currentLiteral = currentClause->literals;
        while (currentLiteral != NULL) {
            LiteralList nextLiteral = currentLiteral->next;
            free(currentLiteral);
            currentLiteral = nextLiteral;
        }

        free(currentClause);
        currentClause = nextClause;
    }

    cnf->clauses = NULL;
    return OK;
}

// 格式化打印CNF公式
status print_cnf(CNF cnf)
{
    if (cnf == NULL) return ERROR;

    printf("p cnf %d %d\n", cnf->varCount, cnf->clauseCount);

    ClauseList clause = cnf->clauses;
    while (clause != NULL) {
        LiteralList literal = clause->literals;
        while (literal != NULL) {
            printf("%d ", literal->literal);
            literal = literal->next;
        }
        printf("0\n");
        clause = clause->next;
    }

    return OK;
}