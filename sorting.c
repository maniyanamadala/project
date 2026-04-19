#include<string.h>
#include "contact.h"


int name_sort(Contact a,Contact b)
{
    return strcmp(a.name,b.name);
}



int phone_sort(Contact a,Contact b)
{
    return strcmp(a.phone,b.phone);
}



int email_sort(Contact a,Contact b)
{
    return strcmp(a.email,b.email);
}

void merging(AddressBook *addressBook,int start,int mid,int end,int (*type)(Contact a,Contact b))
{
    int i=start;
    int j=mid;
    int index=0;
    Contact temp[end-start+1];
    while(i<mid && j<end)
    {
        if(type(addressBook->contacts[i],addressBook->contacts[j])>0)
        {
            temp[index++]=addressBook->contacts[j++];
        }
        else
        {
            temp[index++]=addressBook->contacts[i++];
        }
    }
    while(i<mid)
    {
        temp[index++]=addressBook->contacts[i++];
    }
    while(j<end)
    {
        temp[index++]=addressBook->contacts[j++];
    }
    index=0;
    for(int k=start;k<end;k++)
    {
        addressBook->contacts[k]=temp[index++];
    }
}


void merge(AddressBook *addressBook,int start,int end,int (*type)(Contact a,Contact b))
{
    if(end-start<=1)return;
    int mid=(start+end)/2;
    merge(addressBook,start,mid,type);
    merge(addressBook,mid,end,type);
    merging(addressBook,start,mid,end,type);
}