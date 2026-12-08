#ifndef MP3TAG_H
#define MP3TAG_H

typedef struct 
{
    char title[100];
    char artist[100];
    char album[100];
    char year[10];
    char language[50];
    char comment[100];
    FILE*fptr;
} Mp3tag;
void view(FILE *mp3_fp, Mp3tag *mp3);//decleration of view
void edit_tags(char *file_name, char choice, char *value); //decleration of edit tags
void swap(unsigned int *size); //decleration of swaping
#endif