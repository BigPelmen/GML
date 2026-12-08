#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <assert.h>
#include <ctype.h>
#include <string.h>

// #define CUMMING_DUMP

#ifdef CUMMING_DUMP
    #define CUM_ON(...) __VA_ARGS__
#else
    #define CUM_ON(...)
#endif

#define DEF_TREE_TYPE double

#ifdef DEF_TREE_TYPE
    typedef DEF_TREE_TYPE elem_tree_t;
#else
    #define DEFAULT_STACK_TYPE int
    typedef DEFAULT_STACK_TYPE elem_tree_t;
#endif // DEF_TREE_TYPE

#define VERBOSE_ERRORS

#ifdef VERBOSE_ERRORS
    #define V_ERRS(...) __VA_ARGS__
#else
    #define V_ERRS(...)
#endif

#define SYM_TERMINATOR '\0'
#define SYM_SUMMATOR '+'
#define SYM_SUBTRACTOR '-'
#define SYM_MULTIPLIER '*'
#define SYM_DIVIDOR '/'

typedef enum {
    ADD_NOTHING = 0,
    ADD_NAME = 1,
    ADD_FILE = 1 << 1,
} stat_tree_t;

typedef enum {
    ENODE_OK,
    ENODE_CALLOC,
    ENODE_BRANCH_FILE_R,
} bin_node_err_t;

#define MAX_STR_SIZE 1023
#define GET_STR(___x___) #___x___
#define FORMAT_STR(___size___) "%" GET_STR(___size___) "[^}]"
#ifndef DATA_FORMAT_OUT
    #define DATA_FORMAT_OUT "%lg"
#endif
#ifndef DATA_FORMAT_IN
    #define DATA_FORMAT_IN "%lg"
#endif
#define DATA_DEFAULT_VAL 0.0
#define LEFT_BRACE_SYM '{'
#define RIGHT_BRACE_SYM '}'
#define END_NODE_SYM '#'
#define POISON_BYTE 0xAA
#define CMD_EXTRA_SYMBOLS_AMOUNT 128
#define ORIENTATION_VER "TB"
#define ORIENTATION_HOR "LR"
#ifndef NODE_COLOR
    #define NODE_COLOR "#a70000"
#endif
#ifndef NODE_END_FILL_COLOR
    #define NODE_END_FILL_COLOR "#e860a9"
#endif
#ifndef NODE_FILL_COLOR
    #define NODE_FILL_COLOR "#ff5142"
#endif
#ifndef NODE_CONNECTION_COLOR_YES
    #define NODE_CONNECTION_COLOR_YES "#1e8c00"
#endif
#ifndef NODE_CONNECTION_COLOR_NO
    #define NODE_CONNECTION_COLOR_NO "#00538b"
#endif
#ifndef NODE_FONT_SIZE
    #define NODE_FONT_SIZE 25
#endif
#ifndef NODESEP_VAL
    #define NODESEP_VAL 0.6
#endif
#ifndef RANKSEP_VAL
    #define RANKSEP_VAL 0.75
#endif
#ifndef SPLINES_TYPE
    #define SPLINES_TYPE "spline"
#endif
#ifndef FONT_SIZE
    #define FONT_SIZE 20
#endif
#ifndef LABEL_FONT
    #define LABEL_FONT "Verdana"
#endif
#ifndef NODE_SHAPE
    #define NODE_SHAPE "Mrecord"
#endif

static const char DFLT_PNG_NAME[] = "MyPng.png";
static const char DFLT_TXT_NAME[] = "MyTxt.txt";

typedef enum {
    ADD_F,
    MULT_F,
    SUB_F,
    DIV_F,
    POW_F,
    // LOG_F,
    LN_F,
    EXP_F,
    SIN_F,
    COS_F,
    UNKOWN_F,
} funcs_t;

typedef enum {
    OPERATION,
    CONST,
    VARIABLE,
} node_type_t;

typedef union {
    size_t var_ind;
    funcs_t func_type;
    elem_tree_t const_val;
} node_data_t;

typedef struct tree_node_t {
    tree_node_t *parent;
    tree_node_t *left_node;
    tree_node_t *right_node;
    node_type_t type;
    node_data_t data;
} tree_node_t;

typedef struct {
    tree_node_t base_node;
    int err;
} expression_t;


typedef struct {
    funcs_t func_name;
    const char *form;
    size_t args_amount;
} op_struct_t;

static const op_struct_t FUNCS_LIST[] = {
    {.func_name = ADD_F, .form = "+", .args_amount = 2},
    {.func_name = SUB_F, .form = "-", .args_amount = 2},
    {.func_name = MULT_F, .form = "*", .args_amount = 2},
    {.func_name = DIV_F, .form = "/", .args_amount = 2},
    {.func_name = POW_F, .form = "^", .args_amount = 2},
    {.func_name = LN_F, .form = "ln", .args_amount = 1},
    {.func_name = EXP_F, .form = "exp", .args_amount = 1},
    {.func_name = SIN_F, .form = "sin", .args_amount = 1},
    {.func_name = COS_F, .form = "cos", .args_amount = 1}
};

static const size_t FUNCS_ARR_SIZE = sizeof(FUNCS_LIST) / sizeof(FUNCS_LIST[0]);

typedef struct {
    size_t arr_ind;
    double value;
    char symbol;
} variable_struct_t;

static variable_struct_t VARIABLES_BY_NUM[] = {
    {.arr_ind = 0, .value = DATA_DEFAULT_VAL, .symbol = '$'},
    {.arr_ind = 1, .value = DATA_DEFAULT_VAL, .symbol = 'x'},
    {.arr_ind = 2, .value = DATA_DEFAULT_VAL, .symbol = 'y'},    
};

static const size_t VARS_BY_NUM_ARR_SIZE = sizeof(VARIABLES_BY_NUM) / sizeof(VARIABLES_BY_NUM[0]);

#define DBL_EPS 1e-10
#define ROOT_NODE_NO_ASSERT_PTR (tree_node_t *)1

#define CLOSE_BRACE(fp) fprintf(fp, "%c\n", RIGHT_BRACE_SYM)

#define FREE(___ptr___, ___bytes_amount___) do { \
    if (___ptr___) { \
        memset(___ptr___, POISON_BYTE, ___bytes_amount___); \
        free(___ptr___), ___ptr___ = NULL; \
    } } while(0)

// TODO different files

tree_node_t *GetG(const char **string);
tree_node_t *GetE(const char **str);
tree_node_t *GetT(const char **str);
tree_node_t *GetS(const char **str);
tree_node_t *GetP(const char **str);
funcs_t GetFuncFromStr(const char *buf);
tree_node_t *GetF(const char **str);
size_t GetVariableNumBySym(int sym);
tree_node_t *GetV(const char **str);
tree_node_t *GetN(const char **str);
int IsNum(int sym);

tree_node_t *NewSingleArgNode(funcs_t op, tree_node_t *node_left);
tree_node_t *NewDoubleArgNode(funcs_t op, tree_node_t *node_left, tree_node_t *node_right);
int DestroyBranch(tree_node_t **node);
void ClearBranchNoUseIt(tree_node_t **node);
tree_node_t *NewNode(node_type_t type, node_data_t val, tree_node_t *parent, tree_node_t *left, tree_node_t *right);

void GraphBranch(FILE *fp, tree_node_t *node, const char *commentary);
void SetGlobalSettings(FILE *fp, const char *commentary);
void BranchPrint(FILE *fp, tree_node_t *node, size_t rank);
void AdjustPrintOneNode(FILE *fp, tree_node_t *node, size_t rank);
int StartGraphvizTxtCmd(const char *txt_path, const char *png_path);
const char *CrPngGraphLine(const char *txt_path, const char *png_path);
void GetGraphTree(tree_node_t *start_node, const char *txt_f_name, const char *png_f_name, const char *commentary);

#define _NUM(___val_) NewNode(CONST, (node_data_t){.const_val = ___val_}, NULL, NULL, NULL)
#define _VAR(___var_) NewNode(VARIABLE, (node_data_t){.var_ind = ___var_}, NULL, NULL, NULL)
#define _ADD(___node_left_, ___node_right_) NewDoubleArgNode(ADD_F, ___node_left_, ___node_right_)
#define _MULT(___node_left_, ___node_right_) NewDoubleArgNode(MULT_F, ___node_left_, ___node_right_)
#define _SUB(___node_left_, ___node_right_) NewDoubleArgNode(SUB_F, ___node_left_, ___node_right_)
#define _DIV(___node_left_, ___node_right_) NewDoubleArgNode(DIV_F, ___node_left_, ___node_right_)
#define _POW(___node_left_, ___node_right_) NewDoubleArgNode(POW_F, ___node_left_, ___node_right_)
#define _LN(___arg_node_)  NewSingleArgNode(LN_F, ___arg_node_)
#define _EXP(___arg_node_) NewSingleArgNode(EXP_F, ___arg_node_)
#define _SIN(___arg_node_) NewSingleArgNode(SIN_F, ___arg_node_)
#define _COS(___arg_node_) NewSingleArgNode(COS_F, ___arg_node_)

int main() {
    VARIABLES_BY_NUM[GetVariableNumBySym('x')].value = 10;
    const char *string = "ln(10*2+5*(20*4+100)+1+exp(exp(2)))+ln(x*x+50)*3^2^(4+1)";
    tree_node_t *new_node = GetG(&string);
    GetGraphTree(new_node, "TxtGraph.txt", "MyAnotherPng.png", "NO COM");
    // FILE *fp = fopen("TxtGraph.txt", "w");
    // GraphBranch(fp, new_node, "NO COM");
    // fclose(fp);
    // StartGraphvizTxtCmd("TxtGraph.txt", "MYPNG.png");
    DestroyBranch(&new_node);
    return 0;
}

void SyntaxError(void) {
    fprintf(stderr, "The expression does not end with the correct symbol\n");
    abort();
}

tree_node_t *GetG(const char **str) {
    assert(str);
    assert(*str);

    const char *reserve_ptr = *str;
    tree_node_t *val = GetE(&reserve_ptr);
    // printf("=%c=\n", *reserve_ptr);
    if (*reserve_ptr!= SYM_TERMINATOR) {
        SyntaxError();
    }
    reserve_ptr++;
    return val;
}

tree_node_t *GetE(const char **str) {
    assert(str);
    assert(*str);

    tree_node_t *val = GetT(str);
    while (**str == SYM_SUMMATOR || **str == SYM_SUBTRACTOR) {
        int oper = **str;
        (*str)++;
        tree_node_t *new_val = GetT(str);
        switch (oper) {
        case SYM_SUMMATOR:
            val = _ADD(val, new_val);
            break;
        case SYM_SUBTRACTOR:
            val = _SUB(val, new_val);
            break;
        };       
    }
    return val;
}

tree_node_t *GetT(const char **str) {
    assert(str);
    assert(*str);

    tree_node_t *val = GetS(str);
    // printf("%d\n", val);
    while (**str == SYM_MULTIPLIER || **str == SYM_DIVIDOR) {
        int oper = **str;
        (*str)++;
        tree_node_t *new_val = GetS(str);
        // printf("%d\n", new_val);
        switch (oper) {
        case SYM_MULTIPLIER:
            val = _MULT(val, new_val);
            break;
        case SYM_DIVIDOR:
            val = _DIV(val, new_val);
            break;
        };
    }
    return val;
}

#define SYM_POWER '^'

tree_node_t *GetS(const char **str) {
    assert(str);
    assert(*str);

    tree_node_t *base = GetP(str);
    while (**str == SYM_POWER) {
        (*str)++;
        tree_node_t *powery = GetP(str);
        base = _POW(base, powery);
    }
    return base;
}

tree_node_t *GetP(const char **str) {
    assert(str);
    assert(*str);

    if (**str == '(') {
        (*str)++;
        tree_node_t *val = GetE(str);
        assert(**str == ')');
        (*str)++;
        return val;
    }
    else if (IsNum(**str)) {
        return GetN(str);
    }
    else if (isalpha(**str)) {
        const char *tmp = *str;
        while (*tmp != '\0' && *tmp != SYM_TERMINATOR && isalnum(*tmp)) {
            tmp++;
        }
        if ((*tmp) == '(') {
            return GetF(str);
        }
        return GetV(str);
    }
    SyntaxError();
    return NULL;
}

const char *GetFuncNameByNum(funcs_t num) {
    for (size_t i = 0; i < FUNCS_ARR_SIZE; i++) {
        if (FUNCS_LIST[i].func_name == num) {
            return FUNCS_LIST[i].form;
        }
    }
    return GET_STR(UNKOWN_F);
}

funcs_t GetFuncFromStr(const char *buf) {
    assert(buf);

    size_t read_size = 0;
    for (size_t i = 0; i < FUNCS_ARR_SIZE; i++) {
        if ((read_size = strlen(FUNCS_LIST[i].form)) > strlen(buf)) {
            continue;
        }
        if (strncmp(buf, FUNCS_LIST[i].form, read_size) == 0) {
            const char *tmp = buf + read_size;
            while (*tmp != '\0' && *tmp != '(') {
                if (!isspace((unsigned char)(*tmp++))) {
                    
                    V_ERRS(fprintf(stderr, "Wrong function syntax\n");)
                    
                    return UNKOWN_F;
                }
            }
            
            return FUNCS_LIST[i].func_name;
        }
    }
    V_ERRS(fprintf(stderr, "Got unknown function\n");)
    return UNKOWN_F;
}

tree_node_t *GetF(const char **str) {
    assert(str);
    assert(*str);

    funcs_t funcy = GetFuncFromStr(*str);
    if (funcy != UNKOWN_F) {
        while (**str != '\0' && **str != SYM_TERMINATOR && isalnum(**str)) {
            (*str)++;
        }
        assert(**str == '(');
        (*str)++;
        tree_node_t *val = GetE(str);
        tree_node_t *res_node = NULL;
        switch (funcy) {
        case SIN_F:
            res_node = _SIN(val);
            break;
        case COS_F:
            res_node = _COS(val);
            break;
        case LN_F:
            res_node = _LN(val);
            break;
        case EXP_F:
            res_node = _EXP(val);
            break;
        default:
            SyntaxError();
            break;
        };
        assert(**str == ')');
        (*str)++;
        return res_node;
    }
    SyntaxError();
    return NULL;
}

size_t GetVariableNumBySym(int sym) {
    for (size_t i = 0; i < VARS_BY_NUM_ARR_SIZE; i++) {
        if (VARIABLES_BY_NUM[i].symbol == sym) {
            return VARIABLES_BY_NUM[i].arr_ind;
        }
    }
    return 0;
}

tree_node_t *GetV(const char **str) {
    assert(str);
    assert(*str);

    size_t var_index = GetVariableNumBySym(**str);
    if (var_index == 0) {
        SyntaxError();
        return NULL;
    }
    tree_node_t *res = _VAR(var_index);
    // double val = VARIABLES_BY_NUM[var_index].value;
    while (**str != '\0' && **str != SYM_TERMINATOR && (isalnum((unsigned char)**str) || **str == '_')) { // FIXME НАДО ДОДЕЛАТЬ ЧТЕНИЕ МНОГОБУКВЕННЫХ ПЕРЕМЕНННЫХ
        (*str)++;
    }
    return res;
}

tree_node_t *GetN(const char **str) {
    assert(str);
    assert(*str);

    double val = DATA_DEFAULT_VAL;
    int offset = 0;
    if (sscanf(*str, "%lg%n", &val, &offset) == 1) {
        *str += offset;
        return _NUM(val);
    }
    SyntaxError();
    *str += offset;
    // while (IsNum(**str)) {
    //     val = val * 10 + (*(*str)++) - '0';
    // }
    return NULL;
}

int IsNum(int sym) {
    return ('0' <= sym && sym <= '9') ? 1 : 0;
}

tree_node_t *NewSingleArgNode(funcs_t op, tree_node_t *node_left) {
    if (node_left == NULL) {
        return NULL;
    }
    tree_node_t *res = NewNode(OPERATION, (node_data_t){.func_type = op}, NULL, node_left, NULL);
    if (res == NULL) {
        DestroyBranch(&node_left);
    }
    return res;
}

tree_node_t *NewDoubleArgNode(funcs_t op, tree_node_t *node_left, tree_node_t *node_right) {
    if (node_left == NULL || node_right == NULL) {
        if (node_left != NULL) {
            DestroyBranch(&node_left);
        }
        if (node_right != NULL) {
            DestroyBranch(&node_right);
        }
        return NULL;
    }
    tree_node_t *res = NewNode(OPERATION, (node_data_t){.func_type = op}, NULL, node_left, node_right);
    if (res == NULL) {
        if (node_left != NULL) {
            DestroyBranch(&node_left);
        }
        if (node_right != NULL) {
            DestroyBranch(&node_right);
        }
    }
    return res;
}

// tree_node_t *CreateNode(elem_tree_t val, node_type_t type) {

//     tree_node_t *new_node = (tree_node_t *)calloc(1, sizeof(tree_node_t));
//     if (new_node == NULL) {
//         V_ERRS(fprintf(stderr, "FAILED memory allocation of a new node\n");)
//         return NULL;
//     }
//     new_node->parent = NULL;
//     new_node->type = type;
//     switch (type) {
//     case CONST:
//         new_node->data.const_val = val;
//         break;
//     case VARIABLE:
//         new_node->data.var_ind = (size_t)val;
//         break;
//     case OPERATION:
//         new_node->data.func_type = (funcs_t)val;
//         break;
//     };
//     new_node->left_node = NULL;
//     new_node->right_node = NULL;
//     return new_node;
// }

tree_node_t *NewNode(node_type_t type, node_data_t val, tree_node_t *parent, tree_node_t *left, tree_node_t *right) {
    tree_node_t *new_node = (tree_node_t *)calloc(1, sizeof(tree_node_t));
    if (new_node == NULL) {
        V_ERRS(fprintf(stderr, "FAILED memory allocation of a new node\n");)
        return NULL;
    }
    if (left != NULL) {
        left->parent = new_node;
    }
    if (right != NULL) {
        right->parent = new_node;
    }
    new_node->parent = parent;
    new_node->type = type;
    new_node->data = val;
    new_node->left_node = left;
    new_node->right_node = right;
    return new_node;
}

// bin_node_err_t NodeLinkLeft(tree_node_t *parent_node, tree_node_t *new_node) {
//     assert(parent_node);

//     if (new_node != NULL) {
//         new_node->parent = parent_node;
//         if (parent_node->left_node != NULL) {
//             DestroyBranch(&(parent_node->left_node));
//         }
//     }
//     parent_node->left_node = new_node;
//     return ENODE_OK;
// }

// bin_node_err_t NodeLinkRight(tree_node_t *parent_node, tree_node_t *new_node) {
//     assert(parent_node);

//     if (new_node != NULL) {
//         new_node->parent = parent_node;
//         if (parent_node->right_node != NULL) {
//             DestroyBranch(&(parent_node->right_node));
//         }
//     }
//     parent_node->right_node = new_node;
//     return ENODE_OK;
// }

// bin_node_err_t NodeChangeVal(tree_node_t *node, elem_tree_t new_val, node_type_t new_type) {
//     assert(node);

//     switch (new_type) {
//     case CONST:
//         node->data.const_val = new_val;
//         break;
//     case VARIABLE:
//         node->data.var_ind = (size_t)new_val;
//         break;
//     case OPERATION:
//         node->data.func_type = (funcs_t)new_val;
//         break;
//     };
//     return ENODE_OK;
// }

void ClearBranchNoUseIt(tree_node_t **node) {
    assert(node);
    assert(*node);

    
    if ((*node)->left_node) {
        ClearBranchNoUseIt(&((*node)->left_node));
    }
    if ((*node)->right_node) {
        ClearBranchNoUseIt(&((*node)->right_node));
    }
    
    FREE((*node), sizeof(tree_node_t));
}

int DestroyBranch(tree_node_t **node) {
    assert(node);
    assert(*node);

    tree_node_t *tmp_node = (*node);
    if (tmp_node->parent && tmp_node->parent != ROOT_NODE_NO_ASSERT_PTR) {
        if (tmp_node->parent->left_node == *node) {
            tmp_node->parent->left_node = NULL;
        }
        else {
            if (tmp_node->parent->right_node == *node) {
                tmp_node->parent->right_node = NULL;
            }
        }
    }
    
    ClearBranchNoUseIt(&tmp_node);
    (*node) = NULL;
    return errno;
}

// FILE *GetCheckedFile(const char *f_name, const char *f_mode) {
//     assert(f_name);
//     assert(f_mode);

//     FILE *fp = fopen(f_name, f_mode);
//     if (fp == NULL) {
//         V_ERRS(fprintf(stderr, "File %s in %s mode has not been opened or created\n", f_name, f_mode);
//         fprintf(stderr, "%d: %s\n", errno, strerror(errno));)
//         return NULL;
//     }
//     return fp;
// }

void GraphBranch(FILE *fp, tree_node_t *node, const char *commentary) {
    assert(fp);
    assert(node);

    SetGlobalSettings(fp, commentary);
    BranchPrint(fp, node, 1);
    CLOSE_BRACE(fp);
}

void SetGlobalSettings(FILE *fp, const char *commentary) {
    assert(fp);
    assert(commentary);

    fprintf(fp, "digraph G {\n");
    fprintf(fp, "nodesep=%lg;\n", NODESEP_VAL);
    fprintf(fp, "splines=" SPLINES_TYPE ";\n");
    fprintf(fp, "ranksep=%lg;\n", RANKSEP_VAL);
    if (strlen(commentary)) {
        fprintf(fp, "label=\"%s\"; labelloc=\"t\"; fontsize=%d; fontname=\""
            LABEL_FONT "\";\n", commentary, FONT_SIZE);
    }
    fprintf(fp, "rankdir=%s;\n", ORIENTATION_VER);
    fprintf(fp, "node [shape=" NODE_SHAPE ", color=\"" NODE_COLOR "\", penwidth=5.0, "
        "style=filled, fillcolor=\"" NODE_FILL_COLOR "\", fontsize=%d, fontname=\"Helvetica-Bold\"];\n", NODE_FONT_SIZE);
}

void BranchPrint(FILE *fp, tree_node_t *node, size_t rank) {
    assert(fp);
    assert(node);

    AdjustPrintOneNode(fp, node, rank);
    if (node->left_node) {
        fprintf(fp, "son%p:" CUM_ON("left:") "sw -> son%p:" CUM_ON("parent:") "n [weight=1, penwidth=2.5, color=\"" 
            NODE_CONNECTION_COLOR_YES "\"];\n", node, node->left_node);
        BranchPrint(fp, node->left_node, rank + 1);
    }
    if (node->right_node) {
        fprintf(fp, "son%p:" CUM_ON("right:") "se -> son%p:" CUM_ON("parent:") "n [weight=1, penwidth=2.5, color=\"" 
            NODE_CONNECTION_COLOR_NO "\"];\n", node, node->right_node);
        BranchPrint(fp, node->right_node, rank + 1);
    }
}

void AdjustPrintOneNode(FILE *fp, tree_node_t *node, size_t rank) {
    assert(fp);
    assert(node);

    switch (node->type) {
    case CONST:
        fprintf(fp, "son%p [label=\"{" CUM_ON("<parent> parent = %p | self = %p | {type = %d (" GET_STR(CONST) ") | data = ") "%lg" 
            CUM_ON("} | {<left> left = %p | <right> right = %p}") "}\", fillcolor=\"" NODE_END_FILL_COLOR "\"];\n", 
            node, CUM_ON(node->parent, node, (int)node->type, ) node->data.const_val CUM_ON(, node->left_node, node->right_node));
        break;
    case VARIABLE:
        fprintf(fp, "son%p [label=\"{" CUM_ON("<parent> parent = %p | self = %p | {type = %d (" GET_STR(VARIABLE) ") | data = ") "%c" 
            CUM_ON("} | {<left> left = %p | <right> right = %p}") "}\", fillcolor=\"" NODE_END_FILL_COLOR "\"];\n", 
            node, CUM_ON(node->parent, node, (int)node->type, ) VARIABLES_BY_NUM[node->data.var_ind].symbol CUM_ON(, node->left_node, node->right_node));
        break;
    case OPERATION:
        fprintf(fp, "son%p [label=\"{" CUM_ON("<parent> parent = %p | self = %p | {type = %d (" GET_STR(OPERATION) ") | data = ") "%s" 
            CUM_ON("} | {<left> left = %p | <right> right = %p}") "}\", fillcolor=\"" NODE_END_FILL_COLOR "\"];\n", 
            node, CUM_ON(node->parent, node, (int)node->type, ) GetFuncNameByNum(node->data.func_type) CUM_ON(, node->left_node, node->right_node));
        break;
    };
    fprintf(fp, "subgraph level_%llu { { rank=same; son%p; } }\n", rank, node);
}

const char *CrPngGraphLine(const char *txt_path, const char *png_path) {
    assert(txt_path);
    assert(png_path);

    size_t full_size = CMD_EXTRA_SYMBOLS_AMOUNT + strlen(txt_path) + strlen(png_path);
    char *cmd_line = (char *)calloc(full_size, sizeof(char));
    if (cmd_line == NULL) {
        return NULL;
    }
    snprintf(cmd_line, full_size, "dot \"%s\" -Tpng  -o \"%s\"", txt_path, png_path);
    return cmd_line;
}

int StartGraphvizTxtCmd(const char *txt_path, const char *png_path) {
    assert(txt_path);
    assert(png_path);

    char *tmp_ptr = (char *)CrPngGraphLine(txt_path, png_path);
    if (tmp_ptr == NULL) {
        V_ERRS(fprintf(stderr, "Did not manage to construct .dot file by %s and %s file-pathes\n", txt_path, png_path);)
        return errno;
    }
    int sys_status = 0;
    system(tmp_ptr);
    sys_status = errno;
    free(tmp_ptr);
    return sys_status;
}

void GetGraphTree(tree_node_t *start_node, const char *txt_f_name, const char *png_f_name, const char *commentary) {
    assert(start_node);

    if (txt_f_name == NULL) {
        txt_f_name = DFLT_TXT_NAME;
    }
    if (png_f_name == NULL) {
        png_f_name = DFLT_PNG_NAME;
    }
    if (commentary == NULL) {
        commentary = "";
    }
    FILE *fp = fopen(txt_f_name, "w");
    GraphBranch(fp, start_node, commentary);
    fclose(fp);
    StartGraphvizTxtCmd(txt_f_name, png_f_name);
}

// bin_node_err_t GetLeftBranchFile(const char *f_name, tree_node_t *parent_node) {
//     assert(f_name);
//     assert(parent_node);

//     if (parent_node->left_node != NULL) {
//         DestroyBranch(&(parent_node->left_node));
//     }
//     FILE *fp = GetCheckedFile(f_name, "r");
//     if (fp == NULL) {
//         V_ERRS(fprintf(stderr, "File %s was not opened in \"r\" mode\n", f_name);) 
//         return ENODE_BRANCH_FILE_R;
//     }
//     parent_node->left_node = GetNodesFromFile(fp, parent_node);
//     fclose(fp);
//     return ENODE_OK;
// }

// bin_node_err_t GetRightBranchFile(const char *f_name, tree_node_t *parent_node) {
//     assert(f_name);
//     assert(parent_node);

//     if (parent_node->right_node != NULL) {
//         DestroyBranch(&(parent_node->right_node));
//     }
//     FILE *fp = GetCheckedFile(f_name, "r");
//     if (fp == NULL) {
//         V_ERRS(fprintf(stderr, "File %s was not opened in \"r\" mode\n", f_name);) 
//         return ENODE_BRANCH_FILE_R;
//     }
//     parent_node->right_node = GetNodesFromFile(fp, parent_node);
//     fclose(fp);
//     return ENODE_OK;
// }
