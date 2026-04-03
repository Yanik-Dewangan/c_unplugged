#include"album.h"
#include"song.h"
#include"utils.h"
#include<stdio.h>
#include<string.h>

Album albums[Maxalbum];
int Acount=0;

int loadalbum(void){
    FILE *f=fopen(File,"r");
    if(!f) return 0;

    if(fscanf(f,"%d\n",&Acount)!=1){ 
        fclose(f); 
        Acount=0; 
        return 0; 
    }
    if((Acount<0)||(Acount>Maxalbum)){ 
        Acount=0; 
        fclose(f); 
        return 0; 
    }
    char line[500];
    for(int i=0;i<Acount;i++){
        if(!fgets(line,sizeof(line),f)){ 
            Acount=i; 
            break; 
        }
        chomp(line);
        strncpy(albums[i].name,line,MaxAname-1); 
        albums[i].name[MaxAname-1]='\0';

        int sc=0;
        if(fscanf(f,"%d\n",&sc)!=1) sc=0;

        if(sc<0) sc=0;
        albums[i].Scount=sc;

        for(int j=0;j<sc;j++){
            if(fscanf(f,"%d",&albums[i].Sid[j])!=1) albums[i].Sid[j]=0;
        }
        fgets(line,sizeof(line),f); 
    }
    fclose(f);
    return Acount;
}

int savealbum(void){
    FILE *f=fopen(File,"w");
    if(!f){ 
        printf("Failed to open %s for write\n",File); 
        return 0; 
    }
    fprintf(f,"%d\n",Acount);
    for(int i=0;i<Acount;i++){
        fprintf(f,"%s\n",albums[i].name);
        fprintf(f,"%d\n",albums[i].Scount);

        for(int j=0;j<albums[i].Scount;j++){
            if(j) fprintf(f," ");
            fprintf(f,"%d",albums[i].Sid[j]);
        }
        fprintf(f,"\n");
    }
    fclose(f);
    return 1;
}

int createalbum(const char *name){
    if(!name||name[0]=='\0') return 0;
    if(Acount>=Maxalbum) return 0;

    strncpy(albums[Acount].name,name,MaxAname-1); 
    albums[Acount].name[MaxAname-1]='\0';
    albums[Acount].Scount=0;

    Acount++;
    savealbum();
    return Acount;
}

int albumaddsong(int Aid,int Sid){
    if((Aid<=0)||(Aid>Acount)) return 0;
    if(!songexist(Sid)) return 0;

    Album *A=&albums[Aid-1];
    if(A->Scount>=MaxAsong) return 0;

    A->Sid[A->Scount++]=Sid;
    savealbum();
    return 1;
}

int albumremovesong(int Aid,int pos){
    if((Aid<=0)||(Aid>Acount)) return 0;

    Album *A=&albums[Aid-1];
    if((pos<=0)||(pos>A->Scount)) return 0;

    for(int i=pos-1;i+1<A->Scount;i++) 
    A->Sid[i]=A->Sid[i+1];
    
    A->Scount--;
    savealbum();
    return 1;
}

void listalbums(void){
    printf("\nAlbums\n");
    if(Acount==0){ 
        printf("No albums\n"); 
        return; 
    }
    for(int i=0;i<Acount;i++) 
    printf("%2d. %s (%d songs)\n",i+1,albums[i].name,albums[i].Scount);
}

void showalbum(int Aid){
    if((Aid<=0)||(Aid>Acount)){ 
        printf("Invalid album id.\n"); 
        return; 
    }
    Album *A=&albums[Aid-1];
    printf("\nAlbum: %s\n",A->name);
    if(A->Scount==0){ 
        printf("Empty)\n"); 
        return; 
    }
    for(int i=0;i<A->Scount;i++){
        int sid=A->Sid[i];
        SongNode *s=findsong(sid);
        printf("%3d. ",i+1);
        if(s) 
        printf("[%d] %s - %s (%d:%02d)\n",s->id,s->title,s->artist,s->duration/60,s->duration%60);
        else printf("<missing id %d>\n",sid);
    }
}
