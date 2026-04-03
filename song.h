#ifndef SONG_H
#define SONG_H

typedef struct SongNode{
    int id;
    char title[128];
    char artist[128];
    int duration;
    struct SongNode *next;
}SongNode;

extern SongNode *shead;

void songs_init(void);
int loadsongs(const char *filename);
void listsongs(void);
SongNode *findsong(int id);
int songexist(int id);

#endif
