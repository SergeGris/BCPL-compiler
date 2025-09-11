#include <assert.h>
#include <stdio.h>
#include <string.h>

#include "../src/ir/intcode/reader.h"

static FILE* make_tmp_with(const char* text) {
    FILE* f = tmpfile();
    assert(f);
    fwrite(text, 1, strlen(text), f);
    fflush(f);
    fseek(f, 0, SEEK_SET);
    return f;
}

int main(void) {
    const char* sample = "100 1 2\n200 3\n"; // op 100 with two args, then op 200 with one arg
    FILE* f = make_tmp_with(sample);
    intcode_reader* r = intcode_reader_create(f);
    assert(r);
    intcode_inst inst;
    int rc = intcode_reader_next(r, &inst);
    assert(rc == 1 && inst.op == 100 && inst.arg_count == 2);
    rc = intcode_reader_next(r, &inst);
    assert(rc == 1 && inst.op == 200 && inst.arg_count == 1);
    rc = intcode_reader_next(r, &inst);
    assert(rc == 0);
    intcode_reader_destroy(r);
    fclose(f);
    return 0;
}

