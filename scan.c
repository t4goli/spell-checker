#include "scan.h"
#include "util.h"
#include "dict.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>

#define BS 4096

static void rp(const char *lb, int ln, int cl, const char *w) {
    if (lb) printf("%s:%d:%d %s\n", lb, ln, cl, w);
    else printf("%d:%d %s\n", ln, cl, w);
}

static bool scf(int f, const char *lb, Dictionary *d) {
    char b[BS];
    ssize_t n;
    int ln = 1, cl = 0, wc = 0;
    bool hu = false;
    size_t wcap = 256;
    char *w = malloc(wcap);
    size_t wl = 0;
    size_t ccap = 256;
    char *cln = malloc(ccap);
    if (!w || !cln) {
        free(w);
        free(cln);
        return false;
    }
    while ((n = read(f, b, sizeof(b))) > 0) {
        for (ssize_t i = 0; i < n; i++) {
            unsigned char c = b[i];
            cl++;
            if (isspace(c)) {
                if (wl > 0) {
                    w[wl] = '\0';
                    tnw(w, cln, ccap);
                    int adj = 0;
                    while (w[adj] && strchr("([{'\"", w[adj]))
                        adj++;
                    if (scw(cln) && !dc(d, cln)) {
                        rp(lb, ln, wc + adj, w);
                        hu = true;
                    }
                    wl = 0;
                }
                if (c == '\n') { ln++; cl = 0; }
            }
            else {
                if (wl == 0)
                    wc = cl;
                if (wl + 1 >= wcap) {
                    wcap *= 2;
                    w = realloc(w, wcap);
                }
                w[wl++] = c;
            }
        }
    }
    if (wl > 0) {
        w[wl] = '\0';
        tnw(w, cln, ccap);
        int adj = 0;
        while (w[adj] && strchr("([{'\"", w[adj]))
            adj++;
        if (scw(cln) && !dc(d, cln)) {
            rp(lb, ln, wc + adj, w);
            hu = true;
        }
    }
    free(w);
    free(cln);
    return hu;
}

bool sf(const char *p, Dictionary *d) {
    int f = open(p, O_RDONLY);
    if (f < 0) {
        fprintf(stderr, "Error: cannot open %s: %s\n", p, strerror(errno));
        return false;
    }
    bool r = scf(f, p, d);
    close(f);
    return r;
}

bool ss(int f, const char *lb, Dictionary *d) {
    return scf(f, lb, d);
}