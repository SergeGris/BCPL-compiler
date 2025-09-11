#include <assert.h>
#include <stdio.h>
#include <string.h>

#include "../src/ir/ocode/reader.h"

static FILE* make_tmp_with(const char* text) {
    FILE* f = tmpfile();
    assert(f);
    fwrite(text, 1, strlen(text), f);
    fflush(f);
    fseek(f, 0, SEEK_SET);
    return f;
}

int main(void) {
    // Simple stream with two opcodes and a label
    const char* sample = "L10 4 14\n"; // label 10, S_TRUE=4, then S_PLUS=14
    FILE* f = make_tmp_with(sample);
    ocode_reader* r = ocode_reader_create(f);
    assert(r);

    ocode_inst inst;
    int rc = ocode_reader_next(r, &inst);
    assert(rc == 1);
    assert(inst.has_label && inst.label == 10);
    assert(inst.op == 4);

    rc = ocode_reader_next(r, &inst);
    assert(rc == 1);
    assert(!inst.has_label);
    assert(inst.op == 14);

    rc = ocode_reader_next(r, &inst);
    assert(rc == 0); // EOF

    ocode_reader_destroy(r);
    fclose(f);
    return 0;
}

