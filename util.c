#include "util.h"
#include <string.h>
#include <ctype.h>
#include <stdbool.h>
#include <stddef.h>

void nw(const char *s,char *d,size_t m){
    size_t i;
    for(i=0; s[i] && i < m-1; i++)
        d[i] = tolower((unsigned char)s[i]);
    d[i]='\0';
}

bool hs(const char *f,const char *x){
    if(!f||!x)return false;
    size_t fl=strlen(f),xl=strlen(x);
    if(xl>fl)return false;
    return strcmp(f+fl-xl,x)==0;
}

bool scw(const char *w){
    if (!w || !*w) return false;
    bool has_alpha = false;
    for (const char *p = w; *p; p++) {
        unsigned char c = (unsigned char)*p;
        if (isalpha(c))
            has_alpha = true;
    }
    return has_alpha;
}



void tnw(const char *s, char *d, size_t m) {
    if (!s || !*s) { 
        *d = '\0'; 
        return; 
    }
    const char *st = s;
    const char *e = s + strlen(s) - 1;
    while (*st && strchr("([{\'\"", *st))
        st++;
    while (e >= st && !isalnum((unsigned char)*e))
        e--;
    size_t l = (e >= st ? (size_t)(e - st + 1) : 0);
    if (l >= m) l = m - 1;
    memcpy(d, st, l);
    d[l] = '\0';
}
