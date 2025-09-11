#include <assert.h>
#include <stdio.h>
#include <string.h>

#include "../src/ir/ocode/reader.h"
#include "../src/ir/bcir/bcir.h"

static FILE* make_tmp_with(const char* text) {
    FILE* f = tmpfile();
    assert(f);
    fwrite(text, 1, strlen(text), f);
    fflush(f);
    fseek(f, 0, SEEK_SET);
    return f;
}

static size_t slurp(FILE* f, char* buf, size_t cap) {
    fseek(f, 0, SEEK_SET);
    return fread(buf, 1, cap, f);
}

int main(void) {
    // OCODE: LN 2, LN 3, PLUS, LN 5, MINUS, NE
    const char* sample = "42 2\n42 3\n14\n42 5\n15\n21\n";
    FILE* f = make_tmp_with(sample);
    ocode_reader* r = ocode_reader_create(f);
    assert(r);
    bcir_prog* p = bcir_create();
    assert(p);

    int rc = bcir_from_ocode_stream(p, r);
    assert(rc == 0);

    FILE* out = tmpfile();
    assert(out);
    rc = bcir_to_ocode_stream(p, out);
    assert(rc == 0);

    char buf[256] = {0};
    size_t n = slurp(out, buf, sizeof(buf)-1);
    assert(n > 0);
    // Expect some of the mapped opcodes to be present
    assert(strstr(buf, "14") != NULL); // add
    assert(strstr(buf, "15") != NULL); // sub
    assert(strstr(buf, "21") != NULL); // ne

    bcir_destroy(p);
    ocode_reader_destroy(r);
    fclose(f);
    fclose(out);
    return 0;
}
