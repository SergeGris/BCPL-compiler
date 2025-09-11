#include <assert.h>
#include <stdio.h>
#include <string.h>

#include "../src/ir/cintcode/reader.h"

static FILE* make_tmp_with(const char* text) {
    FILE* f = tmpfile();
    assert(f);
    fwrite(text, 1, strlen(text), f);
    fflush(f);
    fseek(f, 0, SEEK_SET);
    return f;
}

int main(void) {
    const char* sample = "10 42\n11\n";
    FILE* f = make_tmp_with(sample);
    cintcode_reader* r = cintcode_reader_create(f);
    assert(r);
    cintcode_inst inst;
    int rc = cintcode_reader_next(r, &inst);
    assert(rc == 1 && inst.op == 10 && inst.arg_count == 1 && inst.args[0] == 42);
    rc = cintcode_reader_next(r, &inst);
    assert(rc == 1 && inst.op == 11);
    rc = cintcode_reader_next(r, &inst);
    assert(rc == 0);
    cintcode_reader_destroy(r);
    fclose(f);
    return 0;
}

