#include <stdio.h>
#include <string.h>
#include<stdlib.h>
#include "mp3tag.h"

void edit_tags(char *file_name, char choice, char *value)//function defination
{
    FILE *source;
    FILE *destination;

    unsigned char id3_header[10];
    unsigned char frame_id[5];
    unsigned char frame_size[4];
    unsigned char frame_flags[2];
    unsigned char encode;

    int update_done = 0;
    //open source file
    source = fopen(file_name, "rb");
    if (source == NULL)
    {
        printf("ERROR: Unable to open file\n");
        return;
    }
    //open destination file
    destination = fopen("temp.mp3", "wb");
    if (destination == NULL)
    {
        printf("ERROR: Unable to create temp file\n");
        fclose(source);
        return;
    }

    fread(id3_header, 1, 10, source); //reader header of id3
    fwrite(id3_header, 1, 10, destination);

    for (int count = 0; count < 6; count++)
    {
        unsigned int frame_length;
        unsigned int modified_length;
        unsigned char modified_size[4];
        int match = 0;
        //read frame id
        fread(frame_id, 1, 4, source);
        frame_id[4] = '\0';
        //read frame size
        if(fread(frame_size, 1, 4, source)!=4)
        {
            printf("Error reading frame size\n");
        }

        frame_length = ((unsigned int)frame_size[0] << 24) |
                       ((unsigned int)frame_size[1] << 16) |
                       ((unsigned int)frame_size[2] << 8) |
                       frame_size[3];
        
        //read frame flags
        fread(frame_flags, 1, 2, source);
        //read encodeed data
        fread(&encode, 1, 1, source);
        //select the choice to which tag to be edit
        if (choice == 't' && strcmp((char *)frame_id, "TIT2") == 0)
            match = 1;
        else if (choice == 'a' && strcmp((char *)frame_id, "TPE1") == 0)
            match = 1;
        else if (choice == 'A' && strcmp((char *)frame_id, "TALB") == 0)
            match = 1;
        else if (choice == 'y' && strcmp((char *)frame_id, "TYER") == 0)
            match = 1;
        else if (choice == 'g' && strcmp((char *)frame_id, "TCON") == 0)
            match = 1;
        else if (choice == 'c' && strcmp((char *)frame_id, "COMM") == 0)
            match = 1;

        if (!match)
        {
            fwrite(frame_id, 1, 4, destination);
            fwrite(frame_size, 1, 4, destination);
            fwrite(frame_flags, 1, 2, destination);
            fwrite(&encode, 1, 1, destination);
            char *content=malloc(frame_length-1);
            if (frame_length > 1)
            {
                fread(content, 1, frame_length-1, source);
                fwrite(content, 1, frame_length-1, destination);
            }
        }
        else
        {
            modified_length = strlen(value) + 1;

            modified_size[0] = (modified_length >> 24) & 0xFF;
            modified_size[1] = (modified_length >> 16) & 0xFF;
            modified_size[2] = (modified_length >> 8) & 0xFF;
            modified_size[3] = modified_length & 0xFF;

            fwrite(frame_id, 1, 4, destination);
            fwrite(modified_size, 1, 4, destination);
            fwrite(frame_flags, 1, 2, destination);
            fwrite(&encode, 1, 1, destination);
            fwrite(value, 1, strlen(value), destination);

            if (frame_length > 1)
                fseek(source, frame_length - 1, SEEK_CUR);

            update_done = 1;
            break;
        }
    }

    {
        unsigned char block[1024];
        size_t read_count;

        while ((read_count = fread(block, 1, sizeof(block), source)) > 0)
            fwrite(block, 1, read_count, destination);
    }

    fseek(source, 0, SEEK_END);
    long original_size = ftell(source);

    fseek(destination, 0, SEEK_END);
    long modified_size = ftell(destination);

    fclose(source);
    fclose(destination);

    if (update_done)
    {
        remove(file_name);
        rename("temp.mp3", file_name);

        printf("\n==========================================\n");
        printf("       Tag updated successfully\n");
        
        //printf("\n          SIZES OF FILES\n\n");
        // printf("Original file size : %ld bytes\n", original_size);
        // printf("Updated file size  : %ld bytes\n", modified_size);
        // printf("==========================================\n");

        printf("\nUpdated Tag:\n");

        switch (choice)//which tag to be edit
        {
            case 't':
                printf("Title   : %s\n", value);
                break;

            case 'a':
                printf("Artist  : %s\n", value);
                break;

            case 'A':
                printf("Album   : %s\n", value);
                break;

            case 'y':
                printf("Year    : %s\n", value);
                break;

            case 'g':
                printf("Genre   : %s\n", value);
                break;

            case 'c':
                printf("Comment : %s\n", value);
                break;
        }
        printf("==========================================\n");
    }
    else
    {
        remove("temp.mp3");
        printf("\nSelected tag not found\n");
    }
}