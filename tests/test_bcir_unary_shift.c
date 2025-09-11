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

int main(void) {
    const char* sample = "42 4\n42 1\n31\n30\n17\n"; // LN 4, LN 1, LSHIFT, NOT, NEG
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
    fseek(out, 0, SEEK_SET);
    char buf[256] = {0};
    size_t n = fread(buf, 1, sizeof(buf)-1, out);
    assert(n > 0);
    assert(strstr(buf, "31") != NULL);
    assert(strstr(buf, "30") != NULL);
    assert(strstr(buf, "17") != NULL);
    bcir_destroy(p);
    ocode_reader_destroy(r);
    fclose(f);
    fclose(out);
    return 0;
}

