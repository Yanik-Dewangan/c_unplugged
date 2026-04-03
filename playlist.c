#include"playlist.h"
#include"song.h"
#include"album.h"
#include<stdio.h>
#include<stdlib.h>

typedef struct PNode{
    int Sid;
    struct PNode *prev,*next;
}PNode;

PNode *Pcur=NULL;
int Psize=0;

int addsongtoP(int Sid){
    if(!songexist(Sid)) return 0;
    PNode *n=malloc(sizeof(PNode));
    if(!n) return 0;
    n->Sid=Sid;
    if(!Pcur){
        n->next=n;
        n->prev=n;
        Pcur=n;
    } 
    else{
        PNode *last=Pcur->prev;
        last->next=n;
        n->prev=last;
        n->next=Pcur;
        Pcur->prev=n;
    }
    Psize++;
    return 1;
}

int addalbumtoP(int Aid){
    if((Aid<=0)||(Aid>Acount)) return 0;
    Album *A=&albums[Aid-1];
    if(A->Scount==0) return 0;
    for(int i=0;i<A->Scount;i++) 
    addsongtoP(A->Sid[i]);
    return 1;
}

int Premovecur(void){
    if(!Pcur) return 0;
    PNode *node=Pcur;
    if(node->next==node){
        free(node);
        Pcur=NULL;
        Psize=0;
        return 1;
    }
    PNode *p=node->prev,*n=node->next;
    p->next=n;
    n->prev=p;
    Pcur=n;
    free(node);
    Psize--;
    return 1;
}

int Pnext(void){
    if(!Pcur) return 0;
    Pcur=Pcur->next;
    return 1;
}

int Pprev(void){
    if(!Pcur) return 0;
    Pcur=Pcur->prev;
    return 1;
}

void showP(void){
    printf("\nPlaylist!!\n");
    if(!Pcur){
        printf("Empty\n");
        return;
    }
    PNode *start=Pcur;
    PNode *cur=start;
    int i=1;
    do{
        SongNode *s=findsong(cur->Sid);
        printf("%3d. ",i++);
        if(s) printf("[%d] %s-%s(%d:%02d)\n",s->id,s->title,s->artist,s->duration/60,s->duration%60);
        else printf("Missing id %d\n",cur->Sid);
        cur=cur->next;
    }while(cur!=start);
}

void PlayP(void){
    if(!Pcur){
        printf("Playlist empty.\n");
        return;
    }
    SongNode *s=findsong(Pcur->Sid);
    if(!s){
        printf("Missing song id%d\n",Pcur->Sid);
        return;
    }
    printf("\nNow playing:[%d] %s-%s(%d:%02d)\n",s->id,s->title,s->artist,s->duration/60,s->duration%60);
}
