#include "bcir.h"
#include "../ocode/reader.h"

#include <stdio.h>
#include <stdlib.h>

struct bcir_prog {
  bcir_inst_t* code;
  size_t count;
  size_t cap;
};

bcir_prog* bcir_create(void){ bcir_prog* p = (bcir_prog*)calloc(1,sizeof(*p)); return p; }
void bcir_destroy(bcir_prog* p){ if(!p) return; free(p->code); free(p); }

static int grow(bcir_prog* p){ size_t ncap = p->cap? p->cap*2 : 64; void* n = realloc(p->code, ncap*sizeof(p->code[0])); if(!n) return -1; p->code=(bcir_inst_t*)n; p->cap=ncap; return 0; }

int bcir_emit(bcir_prog* p, bcir_inst_t inst){ if(p->count==p->cap){ if(grow(p)<0) return -1; } p->code[p->count++]=inst; return 0; }

size_t bcir_count(const bcir_prog* p){ return p ? p->count : 0; }
int bcir_get(const bcir_prog* p, size_t idx, bcir_inst_t* out){ if(!p||!out||idx>=p->count) return -1; *out = p->code[idx]; return 0; }

int bcir_from_ocode_stream(bcir_prog* p, void* vrdr){ if(!p||!vrdr) return -1; ocode_reader* rdr = (ocode_reader*)vrdr; ocode_inst in; while(ocode_reader_next(rdr,&in)>0){ bcir_inst_t b={0}; switch(in.op){ case 4: b.op=BCIR_OP_CONST; b.args[0]=1; b.argc=1; break; case 5: b.op=BCIR_OP_CONST; b.args[0]=0; b.argc=1; break; case 42: b.op=BCIR_OP_CONST; b.args[0]=(in.arg_count>0)?in.args[0]:0; b.argc=1; break; case 14: b.op=BCIR_OP_ADD; break; case 15: b.op=BCIR_OP_SUB; break; case 11: b.op=BCIR_OP_MUL; break; case 20: b.op=BCIR_OP_EQ; break; case 21: b.op=BCIR_OP_NE; break; case 22: b.op=BCIR_OP_LT; break; case 23: b.op=BCIR_OP_GT; break; case 24: b.op=BCIR_OP_LE; break; case 25: b.op=BCIR_OP_GE; break; case 33: b.op=BCIR_OP_LAND; break; case 34: b.op=BCIR_OP_LOR; break; case 31: b.op=BCIR_OP_LSHIFT; break; case 32: b.op=BCIR_OP_RSHIFT; break; case 17: b.op=BCIR_OP_NEG; break; case 30: b.op=BCIR_OP_NOT; break; case 40: b.op=BCIR_OP_LOAD; b.args[0]=40; b.argc=1; break; case 41: b.op=BCIR_OP_LOAD; b.args[0]=41; b.argc=1; break; case 44: b.op=BCIR_OP_LOAD; b.args[0]=44; b.argc=1; break; case 80: b.op=BCIR_OP_STORE; b.args[0]=80; b.argc=1; break; case 81: b.op=BCIR_OP_STORE; b.args[0]=81; b.argc=1; break; case 82: b.op=BCIR_OP_STORE; b.args[0]=82; b.argc=1; break; case 83: b.op=BCIR_OP_STORE_AT; break; case 120: b.op=BCIR_OP_GETBYTE; break; case 121: b.op=BCIR_OP_PUTBYTE; break; case 120: b.op=BCIR_OP_GETBYTE; break; case 121: b.op=BCIR_OP_PUTBYTE; break; case 45: b.op=BCIR_OP_ADDR_PARAM; break; case 46: b.op=BCIR_OP_ADDR_GLOBAL; break; case 47: b.op=BCIR_OP_ADDR_LOCAL; break; case 8: b.op=BCIR_OP_LOAD_AT; break; case 10: b.op=BCIR_OP_CALL; break; case 67: case 97: b.op=BCIR_OP_RETURN; break; case 85: b.op=BCIR_OP_JUMP; b.args[0]=(in.arg_count>0)?in.args[0]:-1; b.argc=1; break; case 86: b.op=BCIR_OP_JCOND; b.args[0]=1; b.args[1]=(in.arg_count>0)?in.args[0]:-1; b.argc=2; break; case 87: b.op=BCIR_OP_JCOND; b.args[0]=0; b.args[1]=(in.arg_count>0)?in.args[0]:-1; b.argc=2; break; default: if(in.has_label){ b.op=BCIR_OP_LABEL; b.args[0]=in.label; b.argc=1; } else { continue; } }
    if(bcir_emit(p,b)<0) return -1; }
  return 0; }

int bcir_to_ocode_stream(const bcir_prog* p, void* vout){ if(!p||!vout) return -1; FILE* out=(FILE*)vout; for(size_t i=0;i<p->count;i++){ const bcir_inst_t* b=&p->code[i]; switch(b->op){ case BCIR_OP_CONST: fprintf(out, "%d\n", 42); if(b->argc>0) fprintf(out, "%d\n", b->args[0]); break; case BCIR_OP_ADD: fprintf(out, "%d\n", 14); break; case BCIR_OP_SUB: fprintf(out, "%d\n", 15); break; case BCIR_OP_MUL: fprintf(out, "%d\n", 11); break; case BCIR_OP_EQ: fprintf(out, "%d\n", 20); break; case BCIR_OP_NE: fprintf(out, "%d\n", 21); break; case BCIR_OP_LT: fprintf(out, "%d\n", 22); break; case BCIR_OP_GT: fprintf(out, "%d\n", 23); break; case BCIR_OP_LE: fprintf(out, "%d\n", 24); break; case BCIR_OP_GE: fprintf(out, "%d\n", 25); break; case BCIR_OP_LAND: fprintf(out, "%d\n", 33); break; case BCIR_OP_LOR: fprintf(out, "%d\n", 34); break; case BCIR_OP_LSHIFT: fprintf(out, "%d\n", 31); break; case BCIR_OP_RSHIFT: fprintf(out, "%d\n", 32); break; case BCIR_OP_NEG: fprintf(out, "%d\n", 17); break; case BCIR_OP_NOT: fprintf(out, "%d\n", 30); break; case BCIR_OP_LOAD: { int k=b->args[0]; fprintf(out, "%d\n", k); break; } case BCIR_OP_STORE: { int k=b->args[0]; fprintf(out, "%d\n", k); break; } case BCIR_OP_CALL: fprintf(out, "%d\n", 10); break; case BCIR_OP_RETURN: fprintf(out, "%d\n", 67); break; case BCIR_OP_LABEL: fprintf(out, "L%d\\n", b->args[0]); break; case BCIR_OP_STIND: fprintf(out, "83\\n"); break; case BCIR_OP_ADDR_PARAM: fprintf(out, "45\\n"); break; case BCIR_OP_ADDR_GLOBAL: fprintf(out, "46\\n"); break; case BCIR_OP_ADDR_LOCAL: fprintf(out, "47\\n"); break; case BCIR_OP_LOAD_AT: fprintf(out, "8\\n"); break; case BCIR_OP_GETBYTE: fprintf(out, "120\\n"); break; case BCIR_OP_PUTBYTE: fprintf(out, "121\\n"); break; case BCIR_OP_JUMP: fprintf(out, "%d %d\n", 85, b->args[0]); break; case BCIR_OP_JCOND: fprintf(out, "%d %d\n", b->args[0]?86:87, b->args[1]); break; default: break; } }
  return 0; }
int bcir_dump_text(const bcir_prog* p, void* vout){ if(!p||!vout) return -1; FILE* out=(FILE*)vout; for(size_t i=0;i<p->count;i++){ const bcir_inst_t* b=&p->code[i];
  const char* name = "?";
  switch(b->op){
    case BCIR_OP_CONST: name="CONST"; break; case BCIR_OP_ADD: name="ADD"; break; case BCIR_OP_SUB: name="SUB"; break; case BCIR_OP_MUL: name="MUL"; break; case BCIR_OP_EQ: name="EQ"; break; case BCIR_OP_NE: name="NE"; break; case BCIR_OP_LT: name="LT"; break; case BCIR_OP_GT: name="GT"; break; case BCIR_OP_LE: name="LE"; break; case BCIR_OP_GE: name="GE"; break; case BCIR_OP_LAND: name="LAND"; break; case BCIR_OP_LOR: name="LOR"; break; case BCIR_OP_LSHIFT: name="LSHIFT"; break; case BCIR_OP_RSHIFT: name="RSHIFT"; break; case BCIR_OP_NEG: name="NEG"; break; case BCIR_OP_NOT: name="NOT"; break; case BCIR_OP_LOAD: name="LOAD"; break; case BCIR_OP_STORE: name="STORE"; break; case BCIR_OP_STORE_AT: name="STORE_AT"; break; case BCIR_OP_GETBYTE: name="GETBYTE"; break; case BCIR_OP_PUTBYTE: name="PUTBYTE"; break; case BCIR_OP_ADDR_PARAM: name="ADDR_PARAM"; break; case BCIR_OP_ADDR_GLOBAL: name="ADDR_GLOBAL"; break; case BCIR_OP_ADDR_LOCAL: name="ADDR_LOCAL"; break; case BCIR_OP_LOAD_AT: name="LOAD_AT"; break; case BCIR_OP_CALL: name="CALL"; break; case BCIR_OP_RETURN: name="RETURN"; break; case BCIR_OP_LABEL: name="LABEL"; break; case BCIR_OP_JUMP: name="JUMP"; break; case BCIR_OP_JCOND: name="JCOND"; break; default: name="?"; }
  fprintf(out, "%s", name);
  for(int a=0;a<b->argc;a++){ fprintf(out, " %d", b->args[a]); }
  fputc('\n', out);
}
return 0; }









