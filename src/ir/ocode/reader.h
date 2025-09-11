#pragma once

#include <stdio.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct ocode_reader ocode_reader;

typedef struct {
    int op;          /* OCODE operation code (matches values from oc.h) */
    int args[3];     /* optional numeric arguments (if present) */
    int arg_count;   /* number of valid args */
    bool has_label;  /* label seen immediately before op */
    int label;       /* label number if has_label */
} ocode_inst;

ocode_reader* ocode_reader_create(FILE* in);
void ocode_reader_destroy(ocode_reader* r);

/*
 * Read next instruction from stream.
 * Returns: 1 if an instruction is read, 0 on EOF, -1 on parse error.
 */
int ocode_reader_next(ocode_reader* r, ocode_inst* out);

#ifdef __cplusplus
}
#endif

