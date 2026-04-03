#include"song.h"
#include"utils.h"
#include<stdio.h>
#include<stdlib.h>
#include<string.h>

#define LINE 500

SongNode *shead=NULL;

int parseline(char *line,int *id,char *title,int tcap,char *artist,int acap,int *dur){
    char *p1=strchr(line,'|'); 
    *p1='\0';
    char *p2=strchr(p1+1,'|'); 
    *p2='\0';
    char *p3=strchr(p2+1,'|'); 
    *p3='\0';

    *id=atoi(line);
    char *tstart=p1+1; 

    while(*tstart==' ') tstart++;

    char *tend=p2-1; 
    while(tend>tstart&&*tend==' '){ 
        *tend='\0'; 
        tend--; 
    }
    char *astart=p2+1; 

    while(*astart==' ') astart++;

    char *aend=p3-1; 
    while(aend>astart&&*aend==' '){ 
        *aend='\0'; 
        aend--; 
    }
    char *dstart=p3+1; 
    while(*dstart==' ') dstart++;

    strncpy(title,tstart,tcap-1); title[tcap-1]='\0';
    strncpy(artist,astart,acap-1); artist[acap-1]='\0';
    *dur=atoi(dstart);
    return 1;
}

void appendnode(SongNode *n){
    n->next=NULL;
    if(!shead) shead=n;
    else{
        SongNode *p=shead;
        while(p->next) p=p->next;
        p->next=n;
    }
}

void songs_init(void){ shead=NULL; }

int loadsongs(const char *filename){
    FILE *f=fopen(filename,"r");
    if(!f){ 
        printf("Could not open %s\n",filename); 
        return 0; 
    }
    char line[LINE];
    int loaded=0;
    while(fgets(line,sizeof(line),f)){
        chomp(line);

        if(line[0]=='\0') continue;

        int id=0,dur=0;
        char title[50]="",artist[50]="";

        if(!parseline(line,&id,title,sizeof(title),artist,sizeof(artist),&dur)) continue;

        SongNode *n=malloc(sizeof(SongNode));

        if(!n) break;

        n->id=id;
        strncpy(n->title,title,sizeof(n->title)-1); 
        n->title[sizeof(n->title)-1]='\0';
        strncpy(n->artist,artist,sizeof(n->artist)-1); 
        n->artist[sizeof(n->artist)-1]='\0';
        n->duration=dur;
        n->next=NULL;
        appendnode(n);
        loaded++;
    }
    fclose(f);
    if(loaded>0) printf("%d songs loaded\n",loaded);
    return loaded;
}

void listsongs(void){
    if(!shead){ 
        printf("No songs loaded\n"); 
        return; 
    }
    SongNode *p=shead;
    while(p){
        printf("%3d:%s-%s(%d:%02d)\n",p->id,p->title,p->artist,p->duration/60,p->duration%60);
        p=p->next;
    }
}

SongNode *findsong(int id){
    SongNode *p=shead;
    while(p){
        if(p->id==id) return p;
        p=p->next;
    }
    return NULL;
}

int songexist(int id){ 
    return findsong(id)!=NULL; 
}
