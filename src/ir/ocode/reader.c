#include "reader.h"

#include <ctype.h>
#include <stdlib.h>

struct ocode_reader {
    FILE* in;
    int ch;
    int have_ch;
};

static int next_ch(ocode_reader* r) {
    if (r->have_ch) {
        r->have_ch = 0;
        return r->ch;
    }
    return fgetc(r->in);
}

static void unread_ch(ocode_reader* r, int c) {
    r->ch = c;
    r->have_ch = 1;
}

static int read_number(ocode_reader* r, int* out) {
    int c;
    int n = 0;
    int neg = 0;

    do { c = next_ch(r); } while (c == ' ' || c == '\n' || c == '\t' || c == '\r');
    if (c == EOF) return 0;
    if (c == '-') { neg = 1; c = next_ch(r); }
    if (!isdigit(c)) { unread_ch(r, c); return -1; }
    while (isdigit(c)) { n = n*10 + (c - '0'); c = next_ch(r); }
    unread_ch(r, c);
    *out = neg ? -n : n;
    return 1;
}

ocode_reader* ocode_reader_create(FILE* in) {
    if (!in) return NULL;
    ocode_reader* r = (ocode_reader*)calloc(1, sizeof(*r));
    if (!r) return NULL;
    r->in = in;
    r->ch = 0;
    r->have_ch = 0;
    return r;
}

void ocode_reader_destroy(ocode_reader* r) {
    free(r);
}

int ocode_reader_next(ocode_reader* r, ocode_inst* out) {
    if (!r || !out) return -1;

    // Reset out
    out->op = 0;
    out->arg_count = 0;
    out->has_label = false;
    out->label = 0;

    // Optional label: format 'L<digits>' directly in stream
    int c;
    do { c = next_ch(r); } while (c == ' ' || c == '\n' || c == '\t' || c == '\r');
    if (c == EOF) return 0;

    if (c == 'L') {
        // read label number
        int lbl = 0;
        c = next_ch(r);
        if (!isdigit(c)) return -1;
        while (isdigit(c)) { lbl = lbl*10 + (c - '0'); c = next_ch(r); }
        unread_ch(r, c);
        out->has_label = true;
        out->label = lbl;
        // After a label, read next token as op code number
    } else {
        unread_ch(r, c);
    }

    int op;
    int rn = read_number(r, &op);
    if (rn == 0) return 0;        // EOF
    if (rn < 0) return -1;        // parse error
    out->op = op;

    // Try to read up to three numeric arguments if present on same line
    for (int i = 0; i < 3; ++i) {
        int val;
        long pos = ftell(r->in);
        int rc = read_number(r, &val);
        if (rc == 1) {
            out->args[out->arg_count++] = val;
        } else if (rc == 0) {
            return 1; // EOF after op; it's fine
        } else {
            // Not a number; restore stream and stop reading args
            if (pos != -1) fseek(r->in, pos, SEEK_SET);
            r->have_ch = 0; // invalidate peek char after fseek
            break;
        }
    }
    return 1;
}

