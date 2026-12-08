/*
name:karatik shiralashetti
project:mp3tagreader
start date:21/09/2026
end date: 30/09/2026*/
#include<stdio.h>
#include<string.h>
#include"mp3tag.h"
int main(int argc, char *argv[])
{
    
    
    char filename[100];
    Mp3tag tag={0};
    
    if(strcmp(argv[1],"-v")==0)
    {
        //open file in reading bainary data
        FILE *mp3_file_pointer = fopen(argv[2], "rb");
        if (mp3_file_pointer == NULL)
        {
            printf("Unable to open file\n");
            return 1;
        }
        //calling the view function
        view(mp3_file_pointer,&tag);
        //printing the details of song
        printf("title    :%s\n",tag.title);
        printf("artist   :%s\n",tag.artist);
        printf("album    :%s\n",tag.album);
        printf("year     :%s\n",tag.year);
        printf("language :%s\n",tag.language);
        printf("comment  :%s\n",tag.comment);
        fclose(mp3_file_pointer);     
    }
    // else{
    //     printf("invalid input\n");
    // }
    else if(argc==5&&strcmp(argv[1],"-e")==0)//for edit command
    {
        char option;
        option=argv[2][1];
        //check which option is entered by user
        if(option!='t' && option!='a' &&option!='A' &&option!='y' &&option!='g' &&option!='c')
        {
            printf("invalid input\n");
            return 1;
        }
        //calling the edittag function
        edit_tags(argv[4], option, argv[3]);
        FILE *mp3_file_pointer = fopen(argv[4], "rb");
        if(mp3_file_pointer==NULL)//check if file is NULL or not
        {
            printf("unable to open updated file\n");
        }
        view(mp3_file_pointer,&tag);
        
        fclose(mp3_file_pointer);
    }
    else if(argc == 2 && strcmp(argv[1], "-h") == 0)//for the help command
    {
        printf("for help\n");
        printf("./a.out -e -t New Title song.mp3\n");
        printf("./a.out -e -a New Artist song.mp3\n");
        printf("./a.out -e -A New Album song.mp3\n");
        printf("./a.out -e -y NewYear song.mp3\n");
        printf("./a.out -e -l New Language song.mp3\n");
        printf("./a.out -e -c New Comment song.mp3\n");
        
    }
    else{
        printf("invalid input\n");
    }
    return 0;
}
