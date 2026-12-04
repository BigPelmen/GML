#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <assert.h>
#include <ctype.h>
#include <string.h>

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

double GetG(const char **string);
double GetE(const char **str);
double GetT(const char **str);
double GetP(const char **str);
funcs_t GetFuncFromStr(const char *buf);
double GetF(const char **str);
size_t GetVariableNumBySym(int sym);
double GetV(const char **str);
double GetN(const char **str);
int IsNum(int sym);

int main() {
    VARIABLES_BY_NUM[GetVariableNumBySym('x')].value = 10;
    const char *string = "ln(10*2+5*(20*4+100)+1+exp(exp(2)))+ln(x*x+50)";
    printf("%lg\n", GetG(&string));
    return 0;
}

void SyntaxError(void) {
    fprintf(stderr, "The expression does not end with the correct symbol\n");
    abort();
}

double GetG(const char **str) {
    assert(str);
    assert(*str);

    const char *reserve_ptr = *str;
    double val = GetE(&reserve_ptr);
    // printf("=%c=\n", *reserve_ptr);
    if (*reserve_ptr!= SYM_TERMINATOR) {
        SyntaxError();
    }
    reserve_ptr++;
    return val;
}

double GetE(const char **str) {
    assert(str);
    assert(*str);

    double val = GetT(str);
    while (**str == SYM_SUMMATOR || **str == SYM_SUBTRACTOR) {
        int oper = **str;
        (*str)++;
        double new_val = GetT(str);
        switch (oper) {
        case SYM_SUMMATOR:
            val += new_val;
            break;
        case SYM_SUBTRACTOR:
            val -= new_val;
            break;
        };       
    }
    return val;
}

double GetT(const char **str) {
    assert(str);
    assert(*str);

    double val = GetP(str);
    // printf("%d\n", val);
    while (**str == SYM_MULTIPLIER || **str == SYM_DIVIDOR) {
        int oper = **str;
        (*str)++;
        double new_val = GetP(str);
        // printf("%d\n", new_val);
        switch (oper) {
        case SYM_MULTIPLIER:
            val *= new_val;
            break;
        case SYM_DIVIDOR:
            val /= new_val;
            break;
        };
    }
    return val;
}

double GetP(const char **str) {
    assert(str);
    assert(*str);

    if (**str == '(') {
        (*str)++;
        double val = GetE(str);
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
    return DATA_DEFAULT_VAL;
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

double GetF(const char **str) {
    assert(str);
    assert(*str);

    funcs_t funcy = GetFuncFromStr(*str);
    if (funcy != UNKOWN_F) {
        while (**str != '\0' && **str != SYM_TERMINATOR && isalnum(**str)) {
            (*str)++;
        }
        assert(**str == '(');
        (*str)++;
        double val = GetE(str);
        switch (funcy) {
        case SIN_F:
            val = sin(val);
            break;
        case COS_F:
            val = cos(val);
            break;
        case LN_F:
            val = log(val);
            break;
        case EXP_F:
            val = exp(val);
            break;
        default:
            SyntaxError();
            break;
        };
        assert(**str == ')');
        (*str)++;
        return val;
    }
    SyntaxError();
    return 0;
}

size_t GetVariableNumBySym(int sym) {
    for (size_t i = 0; i < VARS_BY_NUM_ARR_SIZE; i++) {
        if (VARIABLES_BY_NUM[i].symbol == sym) {
            return VARIABLES_BY_NUM[i].arr_ind;
        }
    }
    return 0;
}

double GetV(const char **str) {
    assert(str);
    assert(*str);

    size_t var_ind = GetVariableNumBySym(**str);
    if (var_ind == 0) {
        SyntaxError();
        return DATA_DEFAULT_VAL;
    }
    double val = VARIABLES_BY_NUM[var_ind].value;
    while (**str != '\0' && **str != SYM_TERMINATOR && (isalnum((unsigned char)**str) || **str == '_')) { // FIXME НАДО ДОДЕЛАТЬ ЧТЕНИЕ МНОГОБУКВЕННЫХ ПЕРЕМЕНННЫХ
        (*str)++;
    }
    return val;
}

double GetN(const char **str) {
    assert(str);
    assert(*str);

    double val = DATA_DEFAULT_VAL;
    int offset = 0;
    if (sscanf(*str, "%lg%n", &val, &offset) == 1) {
        *str += offset;
        return val;
    }
    SyntaxError();
    *str += offset;
    // while (IsNum(**str)) {
    //     val = val * 10 + (*(*str)++) - '0';
    // }
    return val;
}

int IsNum(int sym) {
    return ('0' <= sym && sym <= '9') ? 1 : 0;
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

// tree_node_t *NewNode(node_type_t type, node_data_t val, tree_node_t *parent, tree_node_t *left, tree_node_t *right) {
//     tree_node_t *new_node = (tree_node_t *)calloc(1, sizeof(tree_node_t));
//     if (new_node == NULL) {
//         V_ERRS(fprintf(stderr, "FAILED memory allocation of a new node\n");)
//         return NULL;
//     }
//     if (left != NULL) {
//         left->parent = new_node;
//     }
//     if (right != NULL) {
//         right->parent = new_node;
//     }
//     new_node->parent = parent;
//     new_node->type = type;
//     new_node->data = val;
//     new_node->left_node = left;
//     new_node->right_node = right;
//     return new_node;
// }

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

// void ClearBranchNoUseIt(tree_node_t **node) {
//     assert(node);
//     assert(*node);

    
//     if ((*node)->left_node) {
//         ClearBranchNoUseIt(&((*node)->left_node));
//     }
//     if ((*node)->right_node) {
//         ClearBranchNoUseIt(&((*node)->right_node));
//     }
    
//     FREE((*node), sizeof(tree_node_t));
// }

// int DestroyBranch(tree_node_t **node) {
//     assert(node);
//     assert(*node);

//     tree_node_t *tmp_node = (*node);
//     if (tmp_node->parent && tmp_node->parent != ROOT_NODE_NO_ASSERT_PTR) {
//         if (tmp_node->parent->left_node == *node) {
//             tmp_node->parent->left_node = NULL;
//         }
//         else {
//             if (tmp_node->parent->right_node == *node) {
//                 tmp_node->parent->right_node = NULL;
//             }
//         }
//     }
    
//     ClearBranchNoUseIt(&tmp_node);
//     (*node) = NULL;
//     return errno;
// }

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

// void GraphBranch(FILE *fp, tree_node_t *node, const char *commentary) {
//     assert(fp);
//     assert(node);

//     SetGlobalSettings(fp, commentary);
//     BranchPrint(fp, node, 1);
//     CLOSE_BRACE(fp);
// }

// void SetGlobalSettings(FILE *fp, const char *commentary) {
//     assert(fp);
//     assert(commentary);

//     fprintf(fp, "digraph G {\n");
//     fprintf(fp, "nodesep=%lg;\n", NODESEP_VAL);
//     fprintf(fp, "splines=" SPLINES_TYPE ";\n");
//     fprintf(fp, "ranksep=%lg;\n", RANKSEP_VAL);
//     if (strlen(commentary)) {
//         fprintf(fp, "label=\"%s\"; labelloc=\"t\"; fontsize=%d; fontname=\""
//             LABEL_FONT "\";\n", commentary, FONT_SIZE);
//     }
//     fprintf(fp, "rankdir=%s;\n", ORIENTATION_VER);
//     fprintf(fp, "node [shape=" NODE_SHAPE ", color=\"" NODE_COLOR "\", penwidth=5.0, "
//         "style=filled, fillcolor=\"" NODE_FILL_COLOR "\", fontsize=%d, fontname=\"Helvetica-Bold\"];\n", NODE_FONT_SIZE);
// }

// void BranchPrint(FILE *fp, tree_node_t *node, size_t rank) {
//     assert(fp);
//     assert(node);

//     AdjustPrintOneNode(fp, node, rank);
//     if (node->left_node) {
//         fprintf(fp, "son%p:" CUM_ON("left:") "sw -> son%p:" CUM_ON("parent:") "n [weight=1, penwidth=2.5, color=\"" 
//             NODE_CONNECTION_COLOR_YES "\"];\n", node, node->left_node);
//         BranchPrint(fp, node->left_node, rank + 1);
//     }
//     if (node->right_node) {
//         fprintf(fp, "son%p:" CUM_ON("right:") "se -> son%p:" CUM_ON("parent:") "n [weight=1, penwidth=2.5, color=\"" 
//             NODE_CONNECTION_COLOR_NO "\"];\n", node, node->right_node);
//         BranchPrint(fp, node->right_node, rank + 1);
//     }
// }

// void AdjustPrintOneNode(FILE *fp, tree_node_t *node, size_t rank) {
//     assert(fp);
//     assert(node);

//     switch (node->type) {
//     case CONST:
//         fprintf(fp, "son%p [label=\"{" CUM_ON("<parent> parent = %p | self = %p | {type = %d (" GET_STR(CONST) ") | data = ") "%lg" 
//             CUM_ON("} | {<left> left = %p | <right> right = %p}") "}\", fillcolor=\"" NODE_END_FILL_COLOR "\"];\n", 
//             node, CUM_ON(node->parent, node, (int)node->type, ) node->data.const_val CUM_ON(, node->left_node, node->right_node));
//         break;
//     case VARIABLE:
//         fprintf(fp, "son%p [label=\"{" CUM_ON("<parent> parent = %p | self = %p | {type = %d (" GET_STR(VARIABLE) ") | data = ") "%c" 
//             CUM_ON("} | {<left> left = %p | <right> right = %p}") "}\", fillcolor=\"" NODE_END_FILL_COLOR "\"];\n", 
//             node, CUM_ON(node->parent, node, (int)node->type, ) VARIABLES_BY_NUM[node->data.var_ind].symbol CUM_ON(, node->left_node, node->right_node));
//         break;
//     case OPERATION:
//         fprintf(fp, "son%p [label=\"{" CUM_ON("<parent> parent = %p | self = %p | {type = %d (" GET_STR(OPERATION) ") | data = ") "%s" 
//             CUM_ON("} | {<left> left = %p | <right> right = %p}") "}\", fillcolor=\"" NODE_END_FILL_COLOR "\"];\n", 
//             node, CUM_ON(node->parent, node, (int)node->type, ) GetFuncNameByNum(node->data.func_type) CUM_ON(, node->left_node, node->right_node));
//         break;
//     };
//     fprintf(fp, "subgraph level_%llu { { rank=same; son%p; } }\n", rank, node);
// }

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
