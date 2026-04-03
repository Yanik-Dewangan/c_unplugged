#ifndef PLAYLIST_H
#define PLAYLIST_H

void playlist_init(void);
int addsongtoP(int Sid);
int addalbumtoP(int Aid);
int Premovecur(void);
int Pnext(void);
int Pprev(void);
void showP(void);
void PlayP(void);
void playlist_clear(void);

#endif
