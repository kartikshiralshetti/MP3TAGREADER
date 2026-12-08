#include <stdio.h>
#include <string.h>
#include"mp3tag.h"
//swaping the values
void swap(unsigned int *size)
{
    char *ptr = (char *)size;
    char temp = *(ptr);
    *(ptr) = *(ptr + 3);
    *(ptr + 3) = temp;

    temp = *(ptr + 1);
    *(ptr + 1) = *(ptr + 2);
    *(ptr + 2) = temp;
}

void display(int size, FILE *fp, char *comment, int is_comment)//definition of display function
{
    if (!is_comment || size < 4 || size > 99)
        return;

    unsigned char encoding;
    char language[3];

    if (fread(&encoding, 1, 1, fp) != 1)//check encoding is reading or not
        return;

    if (fread(language, 1, 3, fp) != 3)//check language is reading or not 
        return;

    int remaining = size - 4;
    int j = 0;

    // Copy language code
    comment[j++] = language[0];
    comment[j++] = language[1];
    comment[j++] = language[2];

    // Read remaining data, ignoring null bytes
    while (remaining > 0 && j < 99)
    {
        int ch = fgetc(fp);//read one byte
        remaining--;//decreases the no of bytes

        if (ch == EOF)//check reaches the end of file
            break;

        if (ch != '\0')
            comment[j++] = (char)ch;
    }

    comment[j] = '\0';
}
void view(FILE *mp3_fp, Mp3tag *mp3)//function defination of view
{
    //skiping the first 10 bytes
    fseek(mp3_fp, 10, SEEK_SET);
    char Tag[5];
    char Tags[6][4] = {"TIT2", "TALB", "TYER", "TCOM", "TPE1", "TCON"};
    unsigned int size = 0;
    char data_cont[100];
    
    for (int i = 0; i < 6; i++)
    {
        //read the tag
        fread(Tag, 1, 4, mp3_fp);
        Tag[4] = '\0';
        fread(&size, 4, 1, mp3_fp);//read the size
        fseek(mp3_fp, 2, SEEK_CUR);//skip 3 bytes 
        swap(&size);//swaping the size with function call
        
        if (size <= 1 || size > 99)
        {
            printf("Invalid size = %u tag=%s\n", size,Tag);
            return;
        }

        if (strcmp(Tag, "COMM") == 0)//compare tag with comment
        {
            display(size, mp3_fp, mp3->comment, 1);//call display function
        }
        else
        {
            fread(data_cont, 1, size, mp3_fp);//read the data count
            memmove(data_cont, data_cont + 1, size - 1);
            data_cont[size-1] = '\0';

            if (strcmp(Tag, "TIT2") == 0)//compare the tag with title
                strcpy(mp3->title, data_cont);
            else if (strcmp(Tag, "TALB") == 0)//compare tag with album
                strcpy(mp3->album, data_cont);
            else if (strcmp(Tag, "TYER") == 0)//compare tag with year
                strcpy(mp3->year, data_cont);
            else if (strcmp(Tag, "TPE1") == 0)//compare tag with artist
                strcpy(mp3->artist, data_cont);
            else if (strcmp(Tag, "TCON") == 0)//compare tag with Language
                strcpy(mp3->language, data_cont);
        }
            //printf("%d -> %s : ", i, Tag);
            
    }
}
