#pragma once

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
  BCIR_OP_CONST,
  BCIR_OP_ADD,
  BCIR_OP_SUB,
  BCIR_OP_MUL,
  BCIR_OP_EQ,
  BCIR_OP_NE,
  BCIR_OP_LT,
  BCIR_OP_GT,
  BCIR_OP_LE,
  BCIR_OP_GE,
  BCIR_OP_LAND,
  BCIR_OP_LOR,
  BCIR_OP_LOAD,   /* generic load (LP/LG/LL mapped by arg0 kind) */
  BCIR_OP_STORE,  /* generic store (SP/SG/SL mapped by arg0 kind) */
  BCIR_OP_CALL,   /* function application */
  BCIR_OP_RETURN, /* return */
  BCIR_OP_NEG,
  BCIR_OP_NOT,
  BCIR_OP_LSHIFT,
  BCIR_OP_RSHIFT,
  BCIR_OP_STIND,
  BCIR_OP_GETBYTE,
  BCIR_OP_PUTBYTE,
  BCIR_OP_ADDR_PARAM,
  BCIR_OP_ADDR_GLOBAL,
  BCIR_OP_ADDR_LOCAL,
  BCIR_OP_LOAD_AT,
  BCIR_OP_STORE_AT,
  BCIR_OP_LABEL,
  BCIR_OP_JUMP,
  BCIR_OP_JCOND
} bcir_opcode_t;

typedef struct {
  bcir_opcode_t op;
  int32_t args[2];
  int      argc;
} bcir_inst_t;

typedef struct bcir_prog bcir_prog;

bcir_prog* bcir_create(void);
void bcir_destroy(bcir_prog* p);
int  bcir_emit(bcir_prog* p, bcir_inst_t inst);
size_t bcir_count(const bcir_prog* p);
int bcir_get(const bcir_prog* p, size_t idx, bcir_inst_t* out);

// Converters for a small subset
int bcir_from_ocode_stream(bcir_prog* p, void* rdr /* ocode_reader* */);
int bcir_to_ocode_stream(const bcir_prog* p, void* out /* FILE* */);

// Debug/text dump
int bcir_dump_text(const bcir_prog* p, void* out /* FILE* */);

#ifdef __cplusplus
}
#endif
