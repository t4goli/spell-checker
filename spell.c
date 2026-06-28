#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <stdbool.h>
#include "dict.h"
#include "walker.h"
#include "scan.h"
#include "util.h"


int main(int ac,char *av[]){
    if(ac<2){fprintf(stderr,"Usage: %s [-s suffix] dict [file|dir]...\n",av[0]);return EXIT_FAILURE;}
    char *sx=".txt",*dp=NULL;int ai=1;
    if(strcmp(av[ai],"-s")==0){
        if(ac<ai+3){fprintf(stderr,"Error: -s needs suffix and dict\n");return EXIT_FAILURE;}
        sx=av[ai+1];dp=av[ai+2];ai+=3;
    }else{dp=av[ai];ai++;}
    Dictionary *d=dl(dp);
    if(!d){fprintf(stderr,"Error: load fail %s\n",dp);return EXIT_FAILURE;}
    bool he=false,hu=false;
    if(ai==ac)hu|=ss(STDIN_FILENO,NULL,d);
    else for(int i=ai;i<ac;i++)wp(av[i],sx,d,&hu,&he);
    df(d);
    return(!he&&!hu)?EXIT_SUCCESS:EXIT_FAILURE;
}
