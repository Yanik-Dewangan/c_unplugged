#ifndef ALBUM_H
#define ALBUM_H

#define File "albums.txt"
#define Maxalbum 200
#define MaxAname 120
#define MaxAsong 1000

typedef struct{
    char name[MaxAname];
    int Scount;
    int Sid[MaxAsong];
}Album;

extern Album albums[Maxalbum];
extern int Acount;

int loadalbum(void);
int savealbum(void);
int createalbum(const char *name);
int albumaddsong(int Aid,int Sid);
int albumremovesong(int Aid,int pos);
void listalbums(void);
void showalbum(int Aid);

#endif
