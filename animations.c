#include "animations.h"


//colour
colour color;
void colour_initialize()
{
    strcpy(color.black,"\033[1;30m");
    strcpy(color.red,"\033[1;31m");
    strcpy(color.green,"\033[1;32m");
    strcpy(color.yellow,"\033[1;33m");
    strcpy(color.blue,"\033[1;34m");
    strcpy(color.reset,"\033[0m");
}
void general_blink(char *string,char *colour_type,int n)
{
    printf("\033[?25l");
    for(int i=0;i<n;i++)
    {
        printf("\r\033[K");
        fflush(stdout);
        usleep(400000);
        printf("\r%s%s%s",colour_type,string,color.reset);
        fflush(stdout);
        usleep(400000);
    }
    printf("\n\033[?25h");
}
void general_dots(char *string,char *colour_type,int n)
{
    printf("\033[?25l");
    char arr[3]="...";
    for(int i=0;i<n;i++)
    {
        printf("\r\033[K%s%s%s",colour_type,string,color.reset);
        printf("\r\033[K%s%s %s%s",colour_type,string,&arr[3-i%4],color.reset);
        fflush(stdout);
        usleep(200000);
    }
    printf("\033[?25h");
}
void general_search(char *string,int present,int total)
{
    printf("\033[?25l");
    int n=4;
    char *stick="|/-\\";
    for(int i=0;i<n;i++)
    {
        printf("\r\033[K%s %d of %d ",string,present,total);
        printf("%c",stick[i%4]);
        fflush(stdout);
        usleep(50000);
    }
    printf("\033[?25h");
    printf("\r");
}
// creating contact
void general_error(char *string,char *color_type)
{
    int n=3;
    printf("\033[?25l");
    for(int i=0;i<n;i++)
    {
        printf("\r\033[KOOPS!");
        fflush(stdout);
        usleep(300000);
        printf("\rOOPS! %s%s%s",color_type,string,color.reset);
        fflush(stdout);
        usleep(300000);
    }
    printf("\r\033[A\033[K");
    printf("\033[?25h");
}

void successfull()
{
    int n=10;
    char *string1="Creating Contact";
    char *string2="Contact Created Successfully";
    char *stick="|/-\\";
    printf("\033[?25l");
    printf("------------------------------------------->\n");
    for(int i=0;i<n;i++)
    {
        int index=i%4;
        printf("\r\033[K%s",string1);
        printf("  %c",stick[index]);
        fflush(stdout);
        usleep(200000);
    }
    printf("\r\033[K");
    for(int i=0;i<3;i++)
    {
        printf("\r\033[K");
        fflush(stdout);
        usleep(300000);
        printf("%s%s%s",color.green,string2,color.reset);
        fflush(stdout);
        usleep(300000);
    }
    // printf("\r\033[A\033[K");
    printf("\033[?25h");
}

// validating inputs
void fd_back(char *string1,char *string2,char *colour)
{
    printf("\033[?25l");
    int start=0,end=strlen(string1);
    while(start<=end)
    {
        printf("\r\033[K");
        for(int i=0;i<start;i++)
        {
            printf(" ");
        }
        printf("[");
        for(int i=0;i<end-start;i++)
        {
            printf(" ");
        }
        printf("]");
        fflush(stdout);
        usleep(100000);
        end--;
        start++;
    }
    start--;
    end++;
    while(start>=0)
    {
        start--;
        end++;
        printf("\r\033[K");
        for(int i=0;i<start;i++)
        {
            printf(" ");
        }
        printf("[");
        for(int i=start;i<end;i++)
        {
            printf("%s%c%s",colour,string1[i],color.reset);
        }
        printf("]");
        fflush(stdout);
        usleep(100000);
    }
    for(int i=0;i<3;i++)
    {
        printf("\r\033[K[%s%s%s]",colour,string1,color.reset);
        fflush(stdout);
        usleep(300000);
        printf("\r\033[K[%s%s%s] %s%s%s",colour,string1,color.reset,colour,string2,color.reset);
        fflush(stdout);
        usleep(300000);
    }
    printf("\033[A\033\r\033[K");
    printf("\033[?25h");
}
void lrr(int bar_length,int no_of_times,char symbol,int symbol_length,char start_symbol,char end_symbol,unsigned int delay)
{
    printf("\033[?25l");
    int var_len=symbol_length;
    char var[var_len];
    for(int i=0;i<var_len;i++)
    {
        var[i]=symbol;
    }
    int n=no_of_times,size=bar_length,start=0;
    int index=0;
    for(int i=0;i<n;i++)
    {
        printf("\r\033[KSaving contacts ");
        printf("%c",start_symbol);
        for(int j=0;j<start;j++)
        {
            printf("%c",var[index%var_len]);
            index++;
        }
        for(int j=start;j<i%size;j++)
        {
            printf(" ");
        }
        for(int j=0;j<var_len-start;j++)
        {
            printf("%c",var[index%var_len]);
            index++;
        }
        for(int j=i%size+var_len-1;j<size;j++)
        {
            printf(" ");
        }
        printf("%c",end_symbol);
        fflush(stdout);
        usleep(delay);
        if(size-var_len<=i%size)start=var_len-(size-i%size);
        else start=0;
    }
    printf("\r\033[KSaving contacts [---> Done <---]\n");
    printf("\033[?25h");
}