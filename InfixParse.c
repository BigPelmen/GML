#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <assert.h>
#include <ctype.h>
#include <string.h>

#define SYM_TERMINATOR '\0'
#define SYM_SUMMATOR '+'
#define SYM_SUBTRACTOR '-'
#define SYM_MULTIPLIER '*'
#define SYM_DIVIDOR '/'

#define VERBOSE_ERRORS

#ifdef VERBOSE_ERRORS
    #define V_ERRS(...) __VA_ARGS__
#else
    #define V_ERRS(...)
#endif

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

#define DATA_DEFAULT_VAL 0

static variable_struct_t VARIABLES_BY_NUM[] = {
    {.arr_ind = 0, .value = DATA_DEFAULT_VAL, .symbol = '$'},
    {.arr_ind = 1, .value = DATA_DEFAULT_VAL, .symbol = 'x'},
    {.arr_ind = 2, .value = DATA_DEFAULT_VAL, .symbol = 'y'},    
};

static const size_t VARS_BY_NUM_ARR_SIZE = sizeof(VARIABLES_BY_NUM) / sizeof(VARIABLES_BY_NUM[0]);

int GetG(const char **string);
int GetE(const char **str);
int GetT(const char **str);
int GetP(const char **str);
funcs_t GetFuncFromStr(const char *buf);
int GetF(const char **str);
size_t GetVariableNumBySym(int sym);
int GetV(const char **str);
int GetN(const char **str);
int IsNum(int sym);

int main() {
    VARIABLES_BY_NUM[GetVariableNumBySym('x')].value = 10;
    const char *string = "ln(10*2+5*(20*4+100)+1+exp(exp(2)))+ln(x*x+50)";
    printf("%d\n", GetG(&string));
    return 0;
}

void SyntaxError(void) {
    fprintf(stderr, "The expression does not end with the correct symbol\n");
    abort();
}

int GetG(const char **str) {
    assert(str);
    assert(*str);

    const char *reserve_ptr = *str;
    int val = GetE(&reserve_ptr);
    // printf("=%c=\n", *reserve_ptr);
    if (*reserve_ptr!= SYM_TERMINATOR) {
        SyntaxError();
    }
    reserve_ptr++;
    return val;
}

int GetE(const char **str) {
    assert(str);
    assert(*str);

    int val = GetT(str);
    while (**str == SYM_SUMMATOR || **str == SYM_SUBTRACTOR) {
        int oper = **str;
        (*str)++;
        int new_val = GetT(str);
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

int GetT(const char **str) {
    assert(str);
    assert(*str);

    int val = GetP(str);
    // printf("%d\n", val);
    while (**str == SYM_MULTIPLIER || **str == SYM_DIVIDOR) {
        int oper = **str;
        (*str)++;
        int new_val = GetP(str);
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

int GetP(const char **str) {
    assert(str);
    assert(*str);

    if (**str == '(') {
        (*str)++;
        int val = GetE(str);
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

#define GET_STR(___var_) #___var_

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

int GetF(const char **str) {
    assert(str);
    assert(*str);

    funcs_t funcy = GetFuncFromStr(*str);
    if (funcy != UNKOWN_F) {
        while (**str != '\0' && **str != SYM_TERMINATOR && isalnum(**str)) {
            (*str)++;
        }
        assert(**str == '(');
        (*str)++;
        int val = GetE(str);
        switch (funcy) {
        case SIN_F:
            val = (int)sin(val);
            break;
        case COS_F:
            val = (int)cos(val);
            break;
        case LN_F:
            val = (int)log(val);
            break;
        case EXP_F:
            val = (int)exp(val);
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

int GetV(const char **str) {
    assert(str);
    assert(*str);

    size_t var_ind = GetVariableNumBySym(**str);
    if (var_ind == 0) {
        SyntaxError();
        return DATA_DEFAULT_VAL;
    }
    int val = (int)VARIABLES_BY_NUM[var_ind].value;
    while (**str != '\0' && **str != SYM_TERMINATOR && isalnum(**str)) {
        (*str)++;
    }
    return val;
}

int GetN(const char **str) {
    assert(str);
    assert(*str);

    int val = 0;
    while (IsNum(**str)) {
        val = val * 10 + (*(*str)++) - '0';
    }
    return val;
}

int IsNum(int sym) {
    return ('0' <= sym && sym <= '9') ? 1 : 0;
}