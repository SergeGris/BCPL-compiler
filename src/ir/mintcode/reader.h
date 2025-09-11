#pragma once

#include <stdio.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct mintcode_reader mintcode_reader;

typedef struct {
    int op;
    int args[3];
    int arg_count;
} mintcode_inst;

mintcode_reader* mintcode_reader_create(FILE* in);
void mintcode_reader_destroy(mintcode_reader* r);
int mintcode_reader_next(mintcode_reader* r, mintcode_inst* out);

#ifdef __cplusplus
}
#endif

