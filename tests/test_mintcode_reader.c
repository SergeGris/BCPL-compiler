#include <assert.h>
#include <stdio.h>
#include <string.h>

#include "../src/ir/mintcode/reader.h"

static FILE* make_tmp_with(const char* text) {
    FILE* f = tmpfile();
    assert(f);
    fwrite(text, 1, strlen(text), f);
    fflush(f);
    fseek(f, 0, SEEK_SET);
    return f;
}

int main(void) {
    const char* sample = "7\n8 9 10\n";
    FILE* f = make_tmp_with(sample);
    mintcode_reader* r = mintcode_reader_create(f);
    assert(r);
    mintcode_inst inst;
    int rc = mintcode_reader_next(r, &inst);
    assert(rc == 1 && inst.op == 7);
    rc = mintcode_reader_next(r, &inst);
    assert(rc == 1 && inst.op == 8 && inst.arg_count == 2); // at least 2 captured
    rc = mintcode_reader_next(r, &inst);
    assert(rc == 0);
    mintcode_reader_destroy(r);
    fclose(f);
    return 0;
}

