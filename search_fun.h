#ifndef SEARCH_FUN
#define SEARCH_FUN

#include "contact.h"
#include<stdio.h>
#include<string.h>
#include "printbook.h"
#include"animations.h"
#include<string.h>
int search_name(Contact *contact,char *name);
int search_phone(Contact *contact,char *phone);
int search_email(Contact *contact,char *mail);
int search(AddressBook *addressBook,char *name,int (*type)(Contact *,char *));
char _tolower(char ch);
#endif