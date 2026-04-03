#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include"utils.h"
#include"song.h"
#include"album.h"
#include"playlist.h"

#define Hfile "history.txt"
FILE *hist=NULL;

void openhist(void){
    if(!hist) hist=fopen(Hfile,"a");
}

void recordhist(const char *s){
    if(!hist) openhist();
    if(hist){
        fprintf(hist,"%s\n",s);
        fflush(hist);
    }
}

void showhist(void){
    if(hist) fflush(hist);
    FILE *f=fopen(Hfile,"r");
    if(!f){
        printf("No history\n");
        return;
    }
    char line[500];
    printf("\nCommand History!!\n");
    int i=1;
    while(fgets(line,sizeof(line),f)){
        chomp(line);
        printf("%3d. %s\n",i++,line);
    }
    fclose(f);
}

void closehist(void){
    if(hist){
        fclose(hist);
        hist=NULL;
    }
}

int main(void){
    loadsongs("songs.txt");
    loadalbum();

    printf("Welcome to C-Unplugged .\n");

    while(1){
        printf("1  List songs\n");
        printf("2  List albums\n");
        printf("3  Create album\n");
        printf("4  View album contents\n");
        printf("5  Add song to album\n");
        printf("6  Remove song from album\n");
        printf("7  Show playlist\n");
        printf("8  Add song to playlist\n");
        printf("9  Add album to playlist\n");
        printf("10 Play current\n");
        printf("11 Next\n");
        printf("12 Previous\n");
        printf("13 Remove current song from playlist\n");
        printf("14 Show history\n");
        printf("0  Exit\n");

        int opt=ask_int("Choose option: ");

        if(opt==0){
            recordhist("exit_application");
            savealbum();
            closehist();
            printf("Saved and exiting.\n");
            break;
        }

        switch(opt){

            case 1:
                recordhist("list songs");
                listsongs();
                break;

            case 2:
                recordhist("list albums");
                listalbums();
                break;

            case 3:{
                char name[100];
                printf("Enter album name: ");
                read_line(name,sizeof(name));
                if(name[0]){
                    int aid=createalbum(name);
                    printf("Album created (id %d)\n",aid);
                    recordhist("create album");
                }
                break;
            }

            case 4:{
                recordhist("view album");
                listalbums();
                int a=ask_int("Enter album number to view:");
                showalbum(a);
                break;
            }

            case 5:{
                recordhist("album add song");
                listalbums();
                int a=ask_int("Enter album number: ");
                int sid=ask_int("Enter song ID to add: ");
                if(albumaddsong(a,sid)) 
                printf("Added song id %d to album %d\n",sid,a);

                else printf("Failed to add.\n");
                break;
            }

            case 6:{
                recordhist("album removesong");
                listalbums();
                int a=ask_int("Enter album number: ");
                showalbum(a);
                int pos=ask_int("Enter position in album to remove: ");
                if(albumremovesong(a,pos)) 
                printf("Removed position %d from album %d\n",pos,a);

                else printf("Failed to remove.\n");
                break;
            }

            case 7:
                recordhist("show playlist");
                showP();
                break;

            case 8:{
                recordhist("playlist add song");
                int sid=ask_int("Enter song ID to add to playlist: ");
                if(addsongtoP(sid)) 
                printf("Added song id %d to playlist\n",sid);

                else printf("Failed to add.\n");
                break;
            }

            case 9:{
                recordhist("playlist add album");
                listalbums();
                int a=ask_int("Enter album number to add to playlist: ");
                if(addalbumtoP(a)) 
                printf("Album %d appended to playlist\n",a);

                else printf("Failed.\n");
                break;
            }

            case 10:
                recordhist("playlist play");
                PlayP();
                break;

            case 11:
                recordhist("playlist next");
                if(Pnext()) PlayP();
                else printf("Playlist empty.\n");
                break;

            case 12:
                recordhist("playlist prev");
                if(Pprev()) PlayP();
                else printf("Playlist empty.\n");
                break;

            case 13:
                recordhist("playlist remove current");
                if(Premovecur()) 
                printf("Removed current from playlist.\n");
                
                else printf("Playlist empty.\n");
                break;

            case 14:
                recordhist("show history");
                showhist();
                break;

            default:
                printf("Choose valid option(0-14).\n");
                break;
        }
    }

    return 0;
}
