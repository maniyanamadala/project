#ifndef SORTING_H
#define SORTING_h

#include "contact.h"

int name_sort(Contact ,Contact );
int phone_sort(Contact ,Contact );
int email_sort(Contact ,Contact );
void merging(AddressBook *addressBook,int start,int mid,int end,int (*type)(Contact a,Contact b));
void merge(AddressBook *addressBook,int start,int end,int (*type)(Contact a,Contact b));

#endif