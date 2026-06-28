#define _XOPEN_SOURCE 700
#include "walker.h"
#include "scan.h"
#include "util.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include <limits.h>
#include <errno.h>

static void pc(const char *p,const char *sx,Dictionary *d,bool *hu,bool *he){
    struct stat st;
    if(lstat(p,&st)<0){fprintf(stderr,"Error: cannot access %s: %s\n",p,strerror(errno));*he=true;return;}
    if(S_ISDIR(st.st_mode)){
        DIR *dr=opendir(p);if(!dr){fprintf(stderr,"Error: cannot open dir %s: %s\n",p,strerror(errno));*he=true;return;}
        struct dirent *e;
        while((e=readdir(dr))!=NULL){
            const char *n=e->d_name;
            if(n[0]=='.')continue;
            char fp[PATH_MAX];
            snprintf(fp,sizeof(fp),"%s/%s",p,n);
            struct stat cs;
            if(lstat(fp,&cs)<0){fprintf(stderr,"Error: cannot access %s: %s\n",fp,strerror(errno));*he=true;continue;}
            if(S_ISDIR(cs.st_mode))pc(fp,sx,d,hu,he);
            else if(S_ISREG(cs.st_mode)&&hs(n,sx))*hu|=sf(fp,d);
        }
        closedir(dr);
    }else if(S_ISREG(st.st_mode))*hu|=sf(p,d);
}

void wp(const char *p,const char *sx,Dictionary *d,bool *hu,bool *he){pc(p,sx,d,hu,he);}
