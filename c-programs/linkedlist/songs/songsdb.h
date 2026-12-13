//
// Created by Quinn Helfand on 12/2/26.
//

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

// type-safe MAX/MIN according to David Titarenco at https://stackoverflow.com/a/3437484
 #define MAX(a,b) \
   ({ __typeof__ (a) _a = (a); \
       __typeof__ (b) _b = (b); \
     _a > _b ? _a : _b; })


#define MIN(a,b) \
    ({ __typeof__ (a) _a = (a); \
    __typeof__ (b) _b = (b); \
    _a < _b ? _a : _b; })

#define NULLSTR = "NULL"
#define NULLINT = -1
#define BUFFER 1024
#define FILENAME "musicsampleCSV.csv"
#define NO_RESULTS_MSG "No entries match your query.\n"

#define PRINTFORMAT "%-32s\t%-20s\t%-50s\t%-4s\t%-20s\t%-6s\t%-8s\n"

struct Song
{
    char *title;
    char *artist;
    int duration;
    char *album;
    int startFade;
    int tempo;
    char *tags;
    int year;
    struct Song *next;
};


struct Song *readSongs(FILE *fp);
struct Song *parseLine(char buf[]);
void printSong(struct Song *song);
void printSongList(struct Song *head);
void printSummary();
int freeSongs(struct Song *curr);

int startSearch(struct Song *head);
void searchByYear(struct Song *head);
void searchByTitle(struct Song *head);
void searchByArtist(struct Song *head);
void searchByGenre(struct Song *head);

