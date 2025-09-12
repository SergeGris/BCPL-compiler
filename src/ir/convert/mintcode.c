#include "mintcode.h"
#include "../bcir/bcir.h"
#include <stdio.h>

int mintcode_emit_text(const struct bcir_prog* p, void* vout){
  if(!p || !vout) return -1;
  FILE* out = (FILE*)vout;
  extern int bcir_dump_text(const struct bcir_prog*, void*);
  return bcir_dump_text(p, out);
}

