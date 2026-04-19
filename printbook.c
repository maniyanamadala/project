#include<stdio.h>
#include "contact.h"
void header_printf()
{
     char spaces[21];
    for(int i=0;i<20;i++)
    {
        spaces[i]=' ';
    }
    spaces[20]='\0';
    //      Index                 |      Name      |   Phone            |      E-Mail          |
    printf("\033[30;47m%s\033[0m%s\033[30;47m%s\033[0m%s\033[30;47m%s\033[0m%s\033[30;47m%s\033[0m\n","Index",&spaces[15],"Name",&spaces[4],"Phone",&spaces[5],"E-Mail");
}
void print_book(AddressBook *addressBook)
{
    header_printf();
    for(int i=0;i<addressBook->contactCount;i++)
    {
        Contact temp=addressBook->contacts[i];
        printf("%-10d%-20s%-20s%-30s\n",i+1,temp.name,temp.phone,temp.email);
    }
}