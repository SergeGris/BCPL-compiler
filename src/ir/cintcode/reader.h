#pragma once

#include <stdio.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct cintcode_reader cintcode_reader;

typedef struct {
    int op;
    int args[3];
    int arg_count;
} cintcode_inst;

cintcode_reader* cintcode_reader_create(FILE* in);
void cintcode_reader_destroy(cintcode_reader* r);
int cintcode_reader_next(cintcode_reader* r, cintcode_inst* out);

#ifdef __cplusplus
}
#endif

