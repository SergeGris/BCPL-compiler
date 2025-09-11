#pragma once

#include <stdio.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct intcode_reader intcode_reader;

typedef struct {
    int op;
    int args[3];
    int arg_count;
} intcode_inst;

intcode_reader* intcode_reader_create(FILE* in);
void intcode_reader_destroy(intcode_reader* r);
int intcode_reader_next(intcode_reader* r, intcode_inst* out);

#ifdef __cplusplus
}
#endif

