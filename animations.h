#ifndef ANIMATIONS_H
#define ANIMATIONS_H
#include<unistd.h>
#include<stdio.h>
#include "contact.h"
#include<string.h>
void colour_initialize();
typedef struct colours
{
    char black[10];
    char red[10];
    char blue[10];
    char green[10];
    char reset[10];
    char yellow[10];
}colour;
extern colour color;
void general_error(char *input_string,char *colour_type);
void successfull();
void fd_back(char *display_string,char *blinking_string,char *color_type);
void general_search(char *,int present,int total);
void general_blink(char *string,char *color_type,int count);
void general_dots(char *string,char *color_type,int n);
void lrr(int bar_length,int no_of_times,char symbol,int symbol_length,char start_symbol,char end_symbol,unsigned int delay);
#endif