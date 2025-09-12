#pragma once

#include <stdio.h>

#ifdef __cplusplus
extern "C" {
#endif

struct bcir_prog;

// Emit CINTCODE textual mnemonics from BCIR program
int cintcode_emit_text(const struct bcir_prog* p, void* out /* FILE* */);

#ifdef __cplusplus
}
#endif

