#include "contact.h"
#include<string.h>
#include "animations.h"
#include<stdlib.h>
int check_name(Contact *a,char *name)
{
    return strcmp(a->name,name);
}

int check_phone(Contact *a,char *phone)
{
    return strcmp(a->phone,phone);
}

int check_email(Contact *a,char *email)
{
    return strcmp(a->email,email);
}

int check(AddressBook *addressBook,char *string,int (*type)(Contact *,char *))
{
    int n=addressBook->contactCount;
    for(int i=0;i<n;i++)
    {
        if(type(&addressBook->contacts[i],string)==0)return 1;
    }
    return 0;
}

// validating inputs
int validate_email(char *string)
{
    char *com=".com";
    int com_len=4;
    int str_len=strlen(string);
    int i;
    for(i=0;i<com_len;i++)
    {
        if(com[i]!=string[str_len-com_len+i])
        {
            fd_back(com,"Missing",color.red);     
            return 1;
        }
    }
    i=str_len-com_len;
    if(string[--i]=='@')
    {
        fd_back("@\"NULL\".com","Domain missing",color.red);
        return 1;
    }
    while(i>=0)
    {
        if(string[i--]=='@')
        {
            if(i==-1)
            {
                fd_back("\"NULL\"@\"domain\".com","empty mail",color.red);
                return 1;
            }
            return 0;
        }
    }
    fd_back("@","Missing",color.red);
    return 1;
}
int validate_name(char *string)
{
    if(string[0]>='0' && string[0]<='9')
    {
        char input[26]="first character is --> ";
        int len=strlen(input);
        char *temp=input;
        input[len++]=string[0];
        input[len]='\0';
        fd_back(temp,"Name should start with alphabet",color.red);
        return 1;
    }
    return 0;
}
int validate_phone(char *string)
{
    int length=strlen(string);
    long long num=atoi(string);
    if(string[0]=='-')
    {
        fd_back("Entered Number is Negative","Phone number must be positive",color.red);
        return 1;
    }
    for(int i=0;string[i]!='\0';i++)
    {
        if(string[i]<'0' || string[i]>'9')
        {
            general_error("Number should contain digits only",color.red);
            return 1;
        }
    }
    if(length==10)return 0;
    else if(length<10)
    {
        length=10-length;
        char input[20];
        char *temp=input;
        input[0]=length+'0';
        strcpy(&input[1]," numbers");
        fd_back(temp,"Missing",color.red);
    }
    else
    {
        length-=10;
        int temp=length;
        int count=0;
        while(length>0)
        {
            count++;
            length=length/10;
        }
        char input[count+20];
        char *temp1=input;
        int i=0;
        while(count>0)
        {
            input[count-1]=temp%10 + '0';
            temp=temp/10;
            count--;
            i++;
        }
        strcpy(&input[i]," numbers");
        fd_back(temp1,"Found Extra",color.red);
    }
    return 1;
}
int validate(char *string,int (*type)(char *))
{
    return type(string);
}