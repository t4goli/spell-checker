#define _GNU_SOURCE
#include "util.h"
#include "dict.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <unistd.h>
#include <ctype.h>
#include <fcntl.h>
#include <errno.h>

struct Dictionary {
    char **w;
    size_t ct;
    size_t c;
};

static int cp(const void *a, const void *b) {
    const char *x = *(const char * const *)a;
    const char *y = *(const char * const *)b;
    return strcasecmp(x, y);
}

/* Proper capitalization checker */
static bool cap_ok(const char *dict, const char *in) {
    size_t dl = strlen(dict);
    size_t il = strlen(in);
    if (dl != il)
        return false;
    for (size_t i = 0; i < dl; i++) {
        unsigned char d = dict[i];
        unsigned char x = in[i];
        if (isupper(d)) {
            if (x != d)
                return false;
        } else {
            if (tolower(x) != d)
                return false;
        }
    }
    return true;
}
Dictionary *dl(const char *p) {
    int f = open(p, O_RDONLY);
    if (f < 0) return NULL;
    Dictionary *d = calloc(1, sizeof(Dictionary));
    if (!d) { close(f); return NULL; }
    char buf[4096];
    ssize_t n;
    size_t cap = 256;
    size_t wl = 0;
    char *w = malloc(cap);
    if (!w) { close(f); free(d); return NULL; }
    while ((n = read(f, buf, sizeof(buf))) > 0) {
        for (ssize_t i = 0; i < n; i++) {
            unsigned char ch = buf[i];
            if (ch == '\n') {
                if (wl > 0) {
                    w[wl] = '\0';
                    if (d->ct == d->c) {
                        d->c = d->c ? d->c * 2 : 64;
                        d->w = realloc(d->w, d->c * sizeof(char *));
                    }
                    d->w[d->ct++] = strdup(w);
                    wl = 0;
                }
            }
            else if (ch == '\r') {
                continue;
            }
            else {
                if (wl + 1 >= cap) {
                    cap *= 2;
                    w = realloc(w, cap);
                }
                w[wl++] = ch;
            }
        }
    }
    if (wl > 0) {
        w[wl] = '\0';
        if (d->ct == d->c) {
            d->c = d->c ? d->c * 2 : 64;
            d->w = realloc(d->w, d->c * sizeof(char *));
        }
        d->w[d->ct++] = strdup(w);
    }
    free(w);
    close(f);
    qsort(d->w, d->ct, sizeof(char *), cp);
    return d;
}

bool dc(Dictionary *d, const char *w) {
    if (!d || !w || !*w) return false;
    char lw[256];
    nw(w, lw, sizeof(lw));
    size_t lo = 0, hi = d->ct;
    while (lo < hi) {
        size_t m = (lo + hi) / 2;
        int c = strcasecmp(d->w[m], lw);
        if (c == 0) {
            size_t left = m;
            while (left > 0 && strcasecmp(d->w[left - 1], lw) == 0)
                left--;
            size_t right = m;
            while (right + 1 < d->ct && strcasecmp(d->w[right + 1], lw) == 0)
                right++;
            for (size_t i = left; i <= right; i++) {
                if (cap_ok(d->w[i], w))
                    return true;
            }
            return false;
        }
        if (c < 0)
            lo = m + 1;
        else
            hi = m;
    }
    return false;
}

void df(Dictionary *d) {
    if (!d) return;
    for (size_t i = 0; i < d->ct; i++)
        free(d->w[i]);
    free(d->w);
    free(d);
}
