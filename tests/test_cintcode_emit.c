#include <assert.h>
#include <stdio.h>
#include <string.h>

#include "../src/ir/ocode/reader.h"
#include "../src/ir/bcir/bcir.h"
#include "../src/ir/convert/cintcode.h"

static FILE* make_tmp_with(const char* text) {
    FILE* f = tmpfile();
    assert(f);
    fwrite(text, 1, strlen(text), f);
    fflush(f);
    fseek(f, 0, SEEK_SET);
    return f;
}

int main(void) {
    const char* sample = "42 2\n40\n80\n14\n"; // LN 2, LP, SP, ADD
    FILE* f = make_tmp_with(sample);
    ocode_reader* r = ocode_reader_create(f);
    assert(r);
    bcir_prog* p = bcir_create();
    assert(p);
    int rc = bcir_from_ocode_stream(p, r);
    assert(rc == 0);
    rc = cintcode_emit_text(p, stdout);
    assert(rc == 0);
    bcir_destroy(p);
    ocode_reader_destroy(r);
    fclose(f);
    return 0;
}

