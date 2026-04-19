#ifndef CHECK_H
#define CHECK_H
#include "contact.h"

int check_name(Contact *,char *);

int check_phone(Contact *,char *);

int check_email(Contact *,char *);

int check(AddressBook *,char *,int (*type)(Contact *,char *));

int validate(char *,int (*function)(char *));
int validate_email(char *string);
int validate_name(char *string);
int validate_phone(char *string);

#endif