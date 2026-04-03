#include"utils.h"
#include<stdio.h>
#include<string.h>
#include<stdlib.h>

//Used ChatGPT for this file

void chomp(char *s){
    if(!s) return;
    size_t n=strlen(s);
    while(n>0&&(s[n-1]=='\n'||s[n-1]=='\r')){ s[n-1]='\0'; --n; }
}

void read_line(char *mix,int size){
    if(fgets(mix,size,stdin)==0){ 
        mix[0]='\0'; 
        return; 
    }
    chomp(mix);
}

int ask_int(const char *prompt){
    char tmp[64];
    if(prompt) printf("%s",prompt);
    if(!fgets(tmp,sizeof(tmp),stdin)) return 0;
    chomp(tmp);
    return atoi(tmp);
}
