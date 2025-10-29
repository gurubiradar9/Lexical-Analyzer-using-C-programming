#include<stdio.h>
#include<ctype.h>
#include<string.h>
#include"lexical.h"
int main(int argc ,char*argv[])
 {
    FILE *fp;
    char ch, words[1000];
    int i=0;
    if(argc<2)
    {
        printf("please enter the file\n");
        return 0;
    }
    char * dot=strstr(argv[1],".c");
    if(!(dot!=NULL && strcmp(dot,".c")==0))
    {
        printf("please enter .c files\n");
        return 0;
    }

  printf("..................................Tokens are.................................\n");
    lexical_analyzer(argv[1]);
 }
   