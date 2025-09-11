#include "reader.h"
#include <ctype.h>
#include <stdlib.h>

struct mintcode_reader { FILE* in; int ch; int have_ch; };

static int next_ch(struct mintcode_reader* r){ if(r->have_ch){ r->have_ch=0; return r->ch; } return fgetc(r->in); }
static void unread_ch(struct mintcode_reader* r, int c){ r->ch=c; r->have_ch=1; }

static int read_number(struct mintcode_reader* r, int* out){
  int c, n=0, neg=0; do{ c=next_ch(r);}while(c==' '||c=='\n'||c=='\t'||c=='\r');
  if(c==EOF) return 0; if(c=='-'){ neg=1; c=next_ch(r);} if(!isdigit(c)){ unread_ch(r,c); return -1; }
  while(isdigit(c)){ n=n*10+(c-'0'); c=next_ch(r);} unread_ch(r,c); *out=neg?-n:n; return 1;
}

mintcode_reader* mintcode_reader_create(FILE* in){ if(!in) return NULL; struct mintcode_reader* r=calloc(1,sizeof(*r)); if(!r) return NULL; r->in=in; return r; }
void mintcode_reader_destroy(mintcode_reader* r){ free(r); }

int mintcode_reader_next(mintcode_reader* r, mintcode_inst* out){ if(!r||!out) return -1; out->op=0; out->arg_count=0; int op; int rc=read_number(r,&op); if(rc<=0) return rc; out->op=op; for(int i=0;i<3;i++){ int v; long pos=ftell(r->in); rc=read_number(r,&v); if(rc==1){ out->args[out->arg_count++]=v; } else { if(pos!=-1) fseek(r->in,pos,SEEK_SET); r->have_ch=0; break; } } return 1; }

