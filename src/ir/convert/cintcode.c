#include "cintcode.h"
#include "../bcir/bcir.h"
#include "../../ir/ocode/reader.h"
#include <stdlib.h>
#include <stdio.h>

int cintcode_emit_text(const struct bcir_prog* p, void* vout){
  if(!p || !vout) return -1;
  FILE* out = (FILE*)vout;
  // Convert BCIR -> OCODE textual stream, then map to CINTCODE mnemonics
  FILE* tmp = tmpfile();
  if(!tmp) return -1;
  if (bcir_to_ocode_stream(p, tmp) != 0) { fclose(tmp); return -1; }
  fseek(tmp, 0, SEEK_SET);
  ocode_reader* rdr = ocode_reader_create(tmp);
  if(!rdr) { fclose(tmp); return -1; }
  ocode_inst in;
  while (ocode_reader_next(rdr, &in) > 0) {
    switch (in.op) {
      case S_LP: fprintf(out, "LPn %d\n", (in.arg_count>0)?in.args[0]:0); break;
      case S_LG: fprintf(out, "LG %d\n", (in.arg_count>0)?in.args[0]:0); break;
      case S_LL: fprintf(out, "LL %d\n", (in.arg_count>0)?in.args[0]:0); break;
      case S_SP: fprintf(out, "SPn %d\n", (in.arg_count>0)?in.args[0]:0); break;
      case S_SG: fprintf(out, "SG %d\n", (in.arg_count>0)?in.args[0]:0); break;
      case S_SL: fprintf(out, "SL %d\n", (in.arg_count>0)?in.args[0]:0); break;
      case S_STIND: fprintf(out, "STIND\n"); break;
      case S_LN: fprintf(out, "LN %d\n", (in.arg_count>0)?in.args[0]:0); break;
      case S_TRUE: fprintf(out, "TRUE\n"); break;
      case S_FALSE: fprintf(out, "FALSE\n"); break;
      case S_PLUS: fprintf(out, "ADD\n"); break;
      case S_MINUS: fprintf(out, "SUB\n"); break;
      case S_MULT: fprintf(out, "MUL\n"); break;
      case S_EQ: fprintf(out, "EQ\n"); break;
      case S_NE: fprintf(out, "NE\n"); break;
      case S_LS: fprintf(out, "LT\n"); break;
      case S_LE: fprintf(out, "LE\n"); break;
      case S_GR: fprintf(out, "GT\n"); break;
      case S_GE: fprintf(out, "GE\n"); break;
      case S_LOGAND: fprintf(out, "LAND\n"); break;
      case S_LOGOR: fprintf(out, "LOR\n"); break;
      case S_LSHIFT: fprintf(out, "LSHIFT\n"); break;
      case S_RSHIFT: fprintf(out, "RSHIFT\n"); break;
      case S_NEG: fprintf(out, "NEG\n"); break;
      case S_NOT: fprintf(out, "NOT\n"); break;
      case S_GETBYTE: fprintf(out, "GETBYTE\n"); break;
      case S_PUTBYTE: fprintf(out, "PUTBYTE\n"); break;
      case S_JUMP: fprintf(out, "JUMP %d\n", (in.arg_count>0)?in.args[0]:0); break;
      case S_JT: fprintf(out, "JT %d\n", (in.arg_count>0)?in.args[0]:0); break;
      case S_JF: fprintf(out, "JF %d\n", (in.arg_count>0)?in.args[0]:0); break;
      case S_GOTO: fprintf(out, "GOTO\n"); break;
      case S_FNAP: fprintf(out, "CALL\n"); break;
      case S_RTRN: case S_RETURN: fprintf(out, "RETURN\n"); break;
      default:
        if (in.has_label) { fprintf(out, "LABEL %d\n", in.label); }
        else { fprintf(out, "# OCODE %d\n", in.op); }
    }
  }
  ocode_reader_destroy(rdr);
  fclose(tmp);
  return 0;
}
