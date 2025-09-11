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
    // Sequence: LP, LL, LG, SP, SL, SG, RETURN
    const char* sample = "40\n44\n41\n80\n82\n81\n67\n";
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
    char buf[512] = {0};
    size_t n = fread(buf, 1, sizeof(buf)-1, out);
    assert(n > 0);
    // Expect presence of opcodes we fed
    assert(strstr(buf, "40") != NULL);
    assert(strstr(buf, "44") != NULL);
    assert(strstr(buf, "41") != NULL);
    assert(strstr(buf, "80") != NULL);
    assert(strstr(buf, "82") != NULL);
    assert(strstr(buf, "81") != NULL);
    assert(strstr(buf, "67") != NULL);

    bcir_destroy(p);
    ocode_reader_destroy(r);
    fclose(f);
    fclose(out);
    return 0;
}

