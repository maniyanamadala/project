#include "search_fun.h"
char _tolower(char ch)
{
    if(ch>='A' && ch<='Z')
    return (char)ch+32;
    return ch;
}
int search_name(Contact *a,char *name)
{
    char *string=a->name;
    int str_len=strlen(string),name_len=strlen(name);
    if(name_len>str_len)return 0;
    int i=0;
    while(str_len-name_len-i>=0)
    {
        int index=i;
        int j=0;
        for(;j<name_len;j++)
        {
            if(_tolower(string[index++])!=_tolower(name[j]))break;
        }
        if(j==name_len)return 1;
        i++;
    }
    return 0;
}
int search_phone(Contact *a,char *phone)
{
    char *string=a->phone;
    int str_len=strlen(string),ph_len=strlen(phone);
    if(ph_len>str_len)return 0;
    int i=0;
    while(str_len-ph_len-i>=0)
    {
        int index=i;
        int j=0;
        for(;j<ph_len;j++)
        {
            if(string[index++]!=phone[j])break;
        }
        if(j==ph_len)return 1;
        i++;
    }
    return 0;
}
int search_email(Contact *a,char *mail)
{
    char *string=a->email;
    int str_len=strlen(string),mail_len=strlen(mail);
    if(mail_len>str_len)return 0;
    int i=0;
    while(str_len-mail_len-i>=0)
    {
        int index=i;
        int j=0;
        for(;j<mail_len;j++)
        {
            if(_tolower(string[index++])!=_tolower(mail[j]))break;
        }
        if(j==mail_len)return 1;
        i++;
    }
    return 0;
}
int search(AddressBook *addressBook,char *name,int (*type)(Contact *,char *))
{
    int n=addressBook->contactCount;
    int check=0;
    int count=0;
    printf("\n");
    for(int i=0;i<n;i++)
    {
        Contact *temp=&addressBook->contacts[i];
        general_search("searching",i+1,n);
        if(type(temp,name))
        {
            if(check==0)
            {
                check+=4;
                printf("\n\n");
                header_printf();
                printf("\n");
                usleep(100000);
            }
            else
            {
                for(int j=0;j<check;j++)
                {
                    printf("\r\033[B");
                }
            }
            printf("%-10d%-20s%-20s%-30s\n",i+1,temp->name,temp->phone,temp->email);
            count++;
            check++;
            for(int j=0;j<check;j++)
            {
                printf("\r\033[A");
            }
        }
    }
    printf("Search completed %s'%d'%s of %s'%d'%s results found for -----> %s\"%s\"%s",color.blue,count,color.reset,color.blue,n,color.reset,color.blue,name,color.reset);
    for(int i=0;i<check;i++)
    {
        printf("\033[B");
    }
    printf("\n\r---------> End of List <--------\n");
    printf("\r\n");
    if(count==0)general_blink("No Contacts Found",color.red,3);
    return check;
}