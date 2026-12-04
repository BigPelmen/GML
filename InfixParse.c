#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <assert.h>
#include <ctype.h>

#define SYM_TERMINATOR '\0'

int GetG(const char **string);
int GetE(const char **str);
int GetT(const char **str);
int GetP(const char **str);
int GetN(const char **str);
int IsNum(int sym);

int main() {
    const char *string = "10*2+5*(20*4+100)+1";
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

#define SYM_SUMMATOR '+'
#define SYM_SUBTRACTOR '-'
#define SYM_MULTIPLIER '*'
#define SYM_DIVIDOR '/'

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
    else {
        return GetN(str);
    }
}

int GetN(const char **str) {
    assert(str);
    assert(*str);

    int val = 0;
    while (IsNum(**str)) {
        
        val = val * 10 + (*(*str)++) - '0';
        // printf("<%d: %c>\n", val, **str);
    }
    
    return val;
}

int IsNum(int sym) {
    return ('0' <= sym && sym <= '9') ? 1 : 0;
}