#include "songsdb.h"

int longestSong;
int shortestSong;
int oldestSong;
int newestSong;
int numSongs;


int main(void) {
    FILE *fp = fopen(FILENAME, "r");
    if (fp == NULL)
    {
        printf("Unable to open file\n");
        return 1;
    }

    // parse file
    struct Song *head = readSongs(fp);
    //printSongList(head);
    printf("Read in %d songs.\n\n", numSongs);

    // print superlatives
    printf("Longest Song: %d\n", longestSong);
    printf("Shortest Song: %d\n", shortestSong);
    printf("Oldest Song: %d\n", oldestSong);
    printf("Newest Song: %d\n", newestSong);

    // start searching
    return startSearch(head);
}

void printSong(struct Song *song)
{
    // a little funky because of #define
    char year[20];
    char duration[20];
    char tempo[20];
    sprintf(year, "%d", song->year);
    sprintf(duration, "%d", song->duration);
    sprintf(tempo, "%d", song->tempo);
    printf(PRINTFORMAT, song->title, song->artist, song->album, year, song->tags, tempo, duration);
}

void printHeader()
{
    printf(PRINTFORMAT, "Title", "Artist", "Album", "Year", "Tags", "Tempo", "Duration");
    printf(PRINTFORMAT, "-----", "------", "-----", "----", "----", "-----", "--------");
}

void printSongList(struct Song *head)
{
    while (head != NULL)
    {
        printSong(head);
        head = head->next;
    }
}

struct Song *readSongs(FILE *fp)
{
    longestSong = 0; // not the best way to do this, i'm aware
    shortestSong = 99999999;
    oldestSong = 3000;
    newestSong = 0;
    numSongs = 0;

    char line[BUFFER];

    struct Song *head = malloc(sizeof(struct Song));
    head->next = malloc(sizeof(struct Song));

    while (NULL != fgets(line, BUFFER, fp))
    {
        struct Song *curr = malloc(sizeof(struct Song));

        // title
        char *tempstring = strtok(line, ",");
        curr->title = malloc(strlen(tempstring) + 1);
        strcpy(curr->title, tempstring);

        // artist
        tempstring = strtok(NULL, ",");
        curr->artist = malloc(strlen(tempstring) + 1);
        strcpy(curr->artist, tempstring);

        // duration
        tempstring = strtok(NULL, ",");
        curr->duration = atof(tempstring);

        // album
        tempstring = strtok(NULL, ",");
        curr->album = malloc(strlen(tempstring) + 1);
        strcpy(curr->album, tempstring);

        // fade
        tempstring = strtok(NULL, ",");
        curr->startFade = atof(tempstring);

        // tempo
        tempstring = strtok(NULL, ",");
        curr->tempo = atof(tempstring);

        // tags
        tempstring = strtok(NULL, ",");
        curr->tags = malloc(strlen(tempstring) + 1);
        strcpy(curr->tags, tempstring);

        // year
        tempstring = strtok(NULL, ",");
        curr->year = atoi(tempstring);

        // add curr to head of linked list
        curr->next = malloc(sizeof(struct Song));
        curr->next = head;

        // check superlative values
        longestSong = MAX(longestSong, curr->duration);
        newestSong = MAX(newestSong, curr->year);

        // make sure no zero values
        if (curr->duration > 0)
        {
            shortestSong = MIN(shortestSong, curr->duration);
        }
        if (curr->year > 0)
        {
            oldestSong = MIN(oldestSong, curr->year);
        }

        numSongs++;
        head = curr;
    }

    return head;
}

int startSearch(struct Song *head)
{
    printf("\nEnter 1 to search on year, 2 to search on title, 3 to search on artist, 4 to search on genre, and 0 to stop: ");
    int searchField;
    scanf("%d", &searchField);

    switch (searchField)
    {
    case 1:
        searchByYear(head);
        break;
    case 2:
        searchByTitle(head);
        break;
    case 3:
        searchByArtist(head);
        break;
    case 4:
        searchByGenre(head);
        break;
    case 0:
        printf("\nGoodbye!\n");
        break;
    default:
        printf("\nInvalid entry. Please try again.\n");
        return 1;
    }
    return 0;
}

void searchByYear(struct Song *head)
{
    struct Song *curr = head;

    int oldestSearch;
    int newestSearch;
    printf("\nYou chose to search by year. The dates range from %d to %d.\n", oldestSong, newestSong);

    printf("Enter the oldest year you would like to search: ");
    scanf("%d", &oldestSearch);

    printf("Enter the newest year you would like to search: ");
    scanf("%d", &newestSearch);

    printf("You chose to search %d-%d:\n\n", oldestSearch, newestSearch);
    printHeader();
    if (oldestSearch > newestSearch || oldestSearch < oldestSong || newestSearch > newestSong)
    {
        printf("Sorry, that date range is invalid");
        return;
    }

    // start search
    while (curr != NULL)
    {
        if (curr->year >= oldestSearch && curr->year <= newestSearch)
        {
            printSong(curr);
        }
        curr = curr->next;
    }
    startSearch(head);
}

void searchByArtist(struct Song *head)
{
    struct Song *curr = head;
    char searchArtist[BUFFER];

    printf("\nYou chose to search by artist. Please enter the name of the artist you would like to search for: ");
    scanf("\n%[^\n]s", searchArtist);
    printf("%s\n", searchArtist);

    // start search
    while (curr != NULL)
    {
        if (strstr(curr->artist, searchArtist) != NULL)
        {
            printSong(curr);
        }
        curr = curr->next;
    }
    startSearch(head);
}

void searchByTitle(struct Song *head)
{
    struct Song *curr = head;
    char searchTitle[BUFFER];

    printf("\nYou chose to search by title. Please enter the name of the song you would like to search for: ");
    scanf("\n%[^\n]s", searchTitle);
    printf("%s\n", searchTitle);

    // start search
    while (curr != NULL)
    {
        if (strstr(curr->title, searchTitle) != NULL)
        {
            printSong(curr);
        }
        curr = curr->next;
    }
    startSearch(head);
}

void searchByGenre(struct Song *head)
{
    struct Song *curr = head;
    char searchGenre[BUFFER];

    printf("\nYou chose to search by genre. Please enter the name of the genre you would like to search for: ");
    scanf("\n%[^\n]s", searchGenre);
    printf("%s\n", searchGenre);

    // start search
    while (curr != NULL)
    {
        if (strstr(curr->tags, searchGenre) != NULL)
        {
            printSong(curr);
        }
        curr = curr->next;
    }
    startSearch(head);
}

