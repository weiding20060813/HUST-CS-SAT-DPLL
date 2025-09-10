#include "SAT.h"

// 全局数据定义
DPLL_Cache dpll_cache = { NULL, 0, NULL, 0 };

// ==================== 辅助函数实现 ====================

status IsUnitClause(LiteralList literals)
{
    int count = 0;
    LiteralList current = literals;
    while (current != NULL) {
        count++;
        current = current->next;
    }
    return (count == 1) ? TRUE : FALSE;
}

int FindUnitClause(ClauseList clauses)
{
    ClauseList current = clauses;
    while (current != NULL) {
        if (IsUnitClause(current->literals)) {
            return current->literals->literal;
        }
        current = current->next;
    }
    return 0;
}

status DestroyClause(ClauseList* clause)
{
    if (clause == NULL || *clause == NULL) return OK;

    LiteralList current = (*clause)->literals;
    while (current != NULL) {
        LiteralList next = current->next;
        free(current);
        current = next;
    }

    free(*clause);
    *clause = NULL;
    return OK;
}

status Satisfy(ClauseList clauses)
{
    return (clauses == NULL) ? OK : ERROR;
}

status EmptyClause(ClauseList clauses)
{
    ClauseList current = clauses;
    while (current != NULL) {
        if (current->literals == NULL) {
            return TRUE;
        }
        current = current->next;
    }
    return FALSE;
}

void AddUnitClause(CNF cnf, int literal)
{
    if (cnf == NULL) return;

    ClauseList newClause = (ClauseList)malloc(sizeof(CNode));
    if (newClause == NULL) return;

    LiteralList newLiteral = (LiteralList)malloc(sizeof(LNode));
    if (newLiteral == NULL) {
        free(newClause);
        return;
    }

    newLiteral->literal = literal;
    newLiteral->next = NULL;
    newClause->literals = newLiteral;
    newClause->next = cnf->clauses;
    cnf->clauses = newClause;
    cnf->clauseCount++;
}

// ==================== Simplify函数 ====================

void Simplify(ClauseList* clause_ptr, int literal)
{
    if (clause_ptr == NULL || *clause_ptr == NULL) return;

    ClauseList prev = NULL;
    ClauseList current = *clause_ptr;
    int target_var = abs(literal);

    while (current != NULL) {
        bool delete_clause = false;
        LiteralList lit_prev = NULL;
        LiteralList lit_current = current->literals;

        // 检查子句中的每个文字
        while (lit_current != NULL) {
            if (lit_current->literal == literal) {
                // 包含正文字，删除整个子句
                delete_clause = true;
                break;
            }
            else if (lit_current->literal == -literal) {
                // 包含负文字，删除该文字
                LiteralList to_delete = lit_current;
                if (lit_prev == NULL) {
                    current->literals = lit_current->next;
                }
                else {
                    lit_prev->next = lit_current->next;
                }
                lit_current = lit_current->next;
                free(to_delete);
                continue;
            }
            lit_prev = lit_current;
            lit_current = lit_current->next;
        }

        ClauseList next = current->next;
        if (delete_clause) {
            if (prev == NULL) {
                *clause_ptr = next;
            }
            else {
                prev->next = next;
            }
            DestroyClause(&current);
        }
        else {
            prev = current;
        }
        current = next;
    }
}

// ==================== 文字选择函数 ====================

int ChooseLiteral_1(CNF cnf)
{
    if (cnf == NULL || cnf->clauses == NULL) return 0;
    return cnf->clauses->literals->literal;
}

int ChooseLiteral_2(CNF cnf)
{
    if (cnf == NULL || cnf->clauses == NULL) return 0;

    int count[SIZE * 2 + 1] = { 0 };
    int max_count = 0;
    int best_literal = 0;

    ClauseList clause = cnf->clauses;
    while (clause != NULL) {
        LiteralList literal = clause->literals;
        while (literal != NULL) {
            int index = literal->literal + SIZE;
            count[index]++;
            if (count[index] > max_count) {
                max_count = count[index];
                best_literal = literal->literal;
            }
            literal = literal->next;
        }
        clause = clause->next;
    }

    return (best_literal != 0) ? best_literal : ChooseLiteral_1(cnf);
}

int ChooseLiteral_3(CNF cnf) {
    if (cnf == NULL || cnf->clauses == NULL) return 0;

    // 1. 找到最短子句
    ClauseList shortest = NULL;
    int min_length = INT_MAX;
    ClauseList current = cnf->clauses;

    while (current != NULL) {
        int length = 0;
        LiteralList lit = current->literals;
        while (lit != NULL) {
            length++;
            lit = lit->next;
        }

        if (length > 0 && length < min_length) {
            min_length = length;
            shortest = current;
            if (min_length == 1) break;  // 找到单位子句立即返回
        }
        current = current->next;
    }

    if (shortest == NULL) return 0;

    // 2. 在最短子句中选择出现次数最多的文字（使用更高效的统计方法）
    int* lit_counts = (int*)calloc((cnf->varCount + 1) * 2, sizeof(int));
    current = cnf->clauses;
    while (current != NULL) {
        LiteralList lit = current->literals;
        while (lit != NULL) {
            int index = lit->literal > 0 ? lit->literal : -lit->literal + cnf->varCount;
            lit_counts[index]++;
            lit = lit->next;
        }
        current = current->next;
    }

    int best_literal = 0;
    int max_count = -1;
    LiteralList lit = shortest->literals;
    while (lit != NULL) {
        int index = lit->literal > 0 ? lit->literal : -lit->literal + cnf->varCount;
        if (lit_counts[index] > max_count) {
            max_count = lit_counts[index];
            best_literal = lit->literal;
        }
        lit = lit->next;
    }

    free(lit_counts);
    return (best_literal != 0) ? best_literal : shortest->literals->literal;
}

// ==================== 缓存相关函数 ====================

status LiteralsEqual(LiteralList a, LiteralList b)
{
    while (a != NULL && b != NULL) {
        if (a->literal != b->literal) return FALSE;
        a = a->next;
        b = b->next;
    }
    return (a == NULL && b == NULL);
}

status ClauseListEqual(ClauseList a, ClauseList b)
{
    while (a != NULL && b != NULL) {
        if (!LiteralsEqual(a->literals, b->literals)) return FALSE;
        a = a->next;
        b = b->next;
    }
    return (a == NULL && b == NULL);
}

void InitDPLLCache(int size)
{
    FreeDPLLCache();
    dpll_cache.clauses_cache = (ClauseList*)malloc(size * sizeof(ClauseList));
    dpll_cache.result_cache = (status*)malloc(size * sizeof(status));
    dpll_cache.cache_size = size;
    dpll_cache.current_index = 0;

    for (int i = 0; i < size; i++) {
        dpll_cache.clauses_cache[i] = NULL;
        dpll_cache.result_cache[i] = -1;
    }
}

void FreeDPLLCache()
{
    if (dpll_cache.clauses_cache != NULL) {
        for (int i = 0; i < dpll_cache.cache_size; i++) {
            DestroyClause(&dpll_cache.clauses_cache[i]);
        }
        free(dpll_cache.clauses_cache);
    }
    if (dpll_cache.result_cache != NULL) {
        free(dpll_cache.result_cache);
    }
    dpll_cache.clauses_cache = NULL;
    dpll_cache.result_cache = NULL;
    dpll_cache.cache_size = 0;
    dpll_cache.current_index = 0;
}

status CheckCache(ClauseList clauses)
{
    if (dpll_cache.clauses_cache == NULL) return -1;

    for (int i = 0; i < dpll_cache.cache_size; i++) {
        if (dpll_cache.clauses_cache[i] != NULL &&
            ClauseListEqual(clauses, dpll_cache.clauses_cache[i])) {
            return dpll_cache.result_cache[i];
        }
    }
    return -1;
}

status AddToCache(ClauseList clauses, status result)
{
    if (dpll_cache.clauses_cache == NULL) return ERROR;

    if (dpll_cache.clauses_cache[dpll_cache.current_index] != NULL) {
        DestroyClause(&dpll_cache.clauses_cache[dpll_cache.current_index]);
    }

    dpll_cache.clauses_cache[dpll_cache.current_index] = CopyClauseList(clauses);
    dpll_cache.result_cache[dpll_cache.current_index] = result;
    dpll_cache.current_index = (dpll_cache.current_index + 1) % dpll_cache.cache_size;

    return OK;
}

// ==================== CNF复制函数 ====================

ClauseList CopyClauseList(ClauseList original) {
    if (original == NULL) return NULL;

    ClauseList new_head = NULL;
    ClauseList* last_ptr = &new_head;
    ClauseList current = original;

    while (current != NULL) {
        // 先分配内存，如果失败则立即清理
        ClauseList new_clause = (ClauseList)malloc(sizeof(CNode));
        if (new_clause == NULL) {
            ClauseList temp = new_head;
            while (temp != NULL) {
                ClauseList next = temp->next;
                DestroyClause(&temp);
                temp = next;
            }
            return NULL;
        }

        new_clause->next = NULL;
        new_clause->literals = NULL;
        LiteralList* last_lit_ptr = &(new_clause->literals);
        LiteralList current_lit = current->literals;

        while (current_lit != NULL) {
            LiteralList new_lit = (LiteralList)malloc(sizeof(LNode));
            if (new_lit == NULL) {
                DestroyClause(&new_clause);
                ClauseList temp = new_head;
                while (temp != NULL) {
                    ClauseList next = temp->next;
                    DestroyClause(&temp);
                    temp = next;
                }
                return NULL;
            }

            new_lit->literal = current_lit->literal;
            new_lit->next = NULL;
            *last_lit_ptr = new_lit;
            last_lit_ptr = &(new_lit->next);

            current_lit = current_lit->next;
        }

        *last_ptr = new_clause;
        last_ptr = &(new_clause->next);
        current = current->next;
    }

    return new_head;
}

CNF CopyCnf(CNF original)
{
    if (original == NULL) return NULL;

    CNF new_cnf = (CNF)malloc(sizeof(cnfNode));
    if (new_cnf == NULL) return NULL;

    new_cnf->varCount = original->varCount;
    new_cnf->clauseCount = original->clauseCount;
    new_cnf->clauses = CopyClauseList(original->clauses);

    if (new_cnf->clauses == NULL && original->clauses != NULL) {
        free(new_cnf);
        return NULL;
    }

    return new_cnf;
}

// ==================== DPLL算法 ====================

status DPLL(CNF cnf, bool value[], int flag) {
    // 1. 单位子句传播（更高效的实现）
    int unitLiteral;
    while ((unitLiteral = FindUnitClause(cnf->clauses)) != 0) {
        int var = abs(unitLiteral);
        value[var] = (unitLiteral > 0);

        // 使用更高效的简化方法
        ClauseList* prev_ptr = &cnf->clauses;
        ClauseList current = *prev_ptr;

        while (current != NULL) {
            bool deleteClause = false;
            LiteralList lit_prev = NULL;
            LiteralList lit_current = current->literals;
            bool hasPos = false, hasNeg = false;

            // 检查子句中的文字
            while (lit_current != NULL) {
                if (lit_current->literal == unitLiteral) {
                    deleteClause = true;
                    break;
                }
                if (lit_current->literal == -unitLiteral) {
                    // 标记要删除的文字
                    if (lit_prev == NULL) {
                        current->literals = lit_current->next;
                    }
                    else {
                        lit_prev->next = lit_current->next;
                    }
                    LiteralList toDelete = lit_current;
                    lit_current = lit_current->next;
                    free(toDelete);
                    continue;
                }
                lit_prev = lit_current;
                lit_current = lit_current->next;
            }

            ClauseList next = current->next;
            if (deleteClause) {
                *prev_ptr = next;
                DestroyClause(&current);
                cnf->clauseCount--;
            }
            else {
                prev_ptr = &current->next;
            }
            current = next;
        }

        if (cnf->clauses == NULL) return OK;  // 所有子句满足
    }

    // 2. 纯文字消除（新增优化）
    int* pureLiterals = (int*)calloc((cnf->varCount + 1) * 2, sizeof(int));
    ClauseList clause = cnf->clauses;
    while (clause != NULL) {
        LiteralList literal = clause->literals;
        while (literal != NULL) {
            int lit = literal->literal;
            int var = abs(lit);
            pureLiterals[var] |= (lit > 0) ? 1 : 2;
            literal = literal->next;
        }
        clause = clause->next;
    }

    for (int var = 1; var <= cnf->varCount; var++) {
        if (pureLiterals[var] == 1) {  // 只出现正文字
            value[var] = TRUE;
            Simplify(&cnf->clauses, var);
        }
        else if (pureLiterals[var] == 2) {  // 只出现负文字
            value[var] = FALSE;
            Simplify(&cnf->clauses, -var);
        }
    }
    free(pureLiterals);

    // 3. 检查空子句和满足条件
    if (EmptyClause(cnf->clauses)) return ERROR;
    if (Satisfy(cnf->clauses)) return OK;

    // 4. 选择文字（优化选择策略）
    int literal;
    switch (flag) {
    case 1: literal = ChooseLiteral_1(cnf); break;
    case 2: literal = ChooseLiteral_2(cnf); break;
    case 3: literal = ChooseLiteral_3(cnf); break;
    default: literal = ChooseLiteral_3(cnf); break;  // 默认使用策略3
    }

    if (literal == 0) return ERROR;

    // 5. 递归求解（带缓存优化）
    CNF newCnfTrue = CopyCnf(cnf);
    AddUnitClause(newCnfTrue, literal);
    status result_true = DPLL(newCnfTrue, value, flag);
    destroy_cnf(newCnfTrue);

    if (result_true == OK) return OK;

    CNF newCnfFalse = CopyCnf(cnf);
    AddUnitClause(newCnfFalse, -literal);
    status result_false = DPLL(newCnfFalse, value, flag);
    destroy_cnf(newCnfFalse);

    return result_false;
}

// ==================== 文件操作函数 ====================

status SaveResult(int result, double time, double time_, bool value[], char fileName[], int varCount)
{
    char name[100];
    strcpy(name, fileName);

    // 替换扩展名为.res
    char* dot = strrchr(name, '.');
    if (dot != NULL) {
        strcpy(dot, ".res");
    }
    else {
        strcat(name, ".res");
    }

    FILE* fp = fopen(name, "w");
    if (fp == NULL) {
        printf("Fail to open file %s!\n", name);
        return ERROR;
    }

    // 输出求解结果
    fprintf(fp, "s %d\n", result);

    // 如果可满足，输出变元赋值序列
    if (result == 1) {
        fprintf(fp, "v");
        for (int i = 1; i <= varCount; i++) {
            if (value[i]) {
                fprintf(fp, " %d", i);
            }
            else {
                fprintf(fp, " -%d", i);
            }
        }
        fprintf(fp, "\n");
    }

    // 输出求解时间(毫秒)
    fprintf(fp, "t %.0lf\n", time * 1000);

    fclose(fp);
    return OK;
}