#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"
#include "sorting.h"
#include "printbook.h"
#include "create_fun.h"
#include "animations.h"
#include "search_fun.h"
void listContacts(AddressBook *addressBook) 
{
    printf("\t1.Sort by Name\n");
    printf("\t2.Sort by Number\n");
    printf("\t3.Sort by E-Mail\n");
    printf("enter your choice : ");
    int sortstyle;
    scanf("%d",&sortstyle);
    switch(sortstyle)
    {
        case 1:
                merge(addressBook,0,addressBook->contactCount,name_sort);
                print_book(addressBook);
                break;

        case 2:
                merge(addressBook,0,addressBook->contactCount,phone_sort);
                print_book(addressBook);
                break;
        case 3:
                merge(addressBook,0,addressBook->contactCount,email_sort);
                print_book(addressBook);
                break;
        default:
                printf("Invalid choice\n");
                break;
    }
}

void initialize(AddressBook *addressBook) {
    addressBook->contactCount = 0;
    loadContactsFromFile(addressBook);
}

void saveAndExit(AddressBook *addressBook) {
    saveContactsToFile(addressBook); 
    lrr(15,50,'-',4,'[',']',50000);
    exit(EXIT_SUCCESS); // Exit the program
}


void createContact(AddressBook *addressBook)
{
    if(addressBook->contactCount==MAX_CONTACTS)
    {
        printf("Addressbook is full\n");
        return;
    }
    Contact new;
    do
    {
        printf("enter contact name : ");
        scanf("%s",new.name);
        if(validate_name(new.name))
        {
            continue;
        }
        if(check(addressBook,new.name,check_name))
        {
            general_error("Name Exists",color.red);
        }
        else break;
    }
    while(1);


    do
    {
        printf("\r\033[Kenter contact number : ");
        scanf("%s",new.phone);
        if(validate_phone(new.phone))
        {
            continue;
        }
        if(check(addressBook,new.phone,check_phone))
        {
            general_error("Number Exists",color.red);
        }
        else break;
    }while(1);

    do
    {
        printf("\r\033[Kenter contact E-Mail : ");
        scanf("%s",new.email);
        if(validate_email(new.email))
        {
            continue;
        }
        if(check(addressBook,new.email,check_email))
        {
            general_error("E-Mail Exists",color.red);
        }
        else break;
    }while(1);

    addressBook->contacts[addressBook->contactCount++]=new;
    successfull();
    // fd_back("DONE","Contact Created Successfully",color.green);
    usleep(200000);
    printf("\033[2J\033[H");
}

void searchContact(AddressBook *addressBook) 
{
    int search_choice;
    do
    {
        char temp[20];
        printf("\r\033[\tK1.Search by name\n");
        printf("\t2.Search by number\n");
        printf("\t3.Search by E-mail\n");
        printf("\t4.To go back\n");
        printf("----------------------->\n");
        printf("Enter the Searchchoice : ");
        scanf("%d",&search_choice);
        switch(search_choice)
        {
            case 1 : 
                    printf("Enter the name : ");
                    scanf(" %[^\n]",temp);
                    search(addressBook,temp,search_name);
                    break;
            case 2 :
                    printf("Enter the phone : ");
                    scanf(" %[^\n]",temp);
                    search(addressBook,temp,search_phone);
                    break;    
            case 3 :
                    printf("Enter the mail : ");
                    scanf(" %[^\n]",temp);
                    search(addressBook,temp,search_email);
                    break;
            case 4 : break;
            default:printf("Invalid Index");     
        }   
    }while(search_choice!=4);
}

void editContact(AddressBook *addressBook) //
{
    char arr[20];
	int edit_choice;
    int index=1;
    int temp=0;
    do
    {
        if(temp==0)
        {
            searchContact(addressBook);
            printf("enter the index : ");
            scanf("%d",&index);

            if(index>addressBook->contactCount || index<1)
            {
                general_blink("Invalid Index\n",color.red,2);
                continue;
            }
            printf("\t1.Edit Name\n");
            printf("\t2.Edit Phone\n");
            printf("\t3.Edit E-mail\n");
            printf("\t4.Main menu\n");
            printf("enter the choice : ");
            scanf("%d",&edit_choice);
        }
        switch(edit_choice)
        {
            case 1:
                    printf("Enter the Name : ");
                    scanf(" %[^\n]",arr);
                    if(validate_name(arr))
                    {
                        temp=1;
                        break;
                    }
                    if(check(addressBook,arr,check_name))
                    {
                        general_error("Name exists",color.red);
                        temp=1;
                        break;
                    }
                    general_dots("Editing name",color.blue,8);
                    strcpy(addressBook->contacts[index-1].name,arr);
                    general_blink("Name Edited Successfully",color.green,3);
                    edit_choice=4;
                    temp=0;
                    break;
            case 2:
                    printf("Enter the Phone : ");
                    scanf(" %[^\n]",arr);
                    if(validate_phone(arr))
                    {
                        temp=1;
                        break;
                    }
                    if(check(addressBook,arr,check_phone))
                    {
                        general_error("Number exists",color.red);
                        temp=1;
                        break;
                    }
                    general_dots("Editing Number",color.blue,8);
                    strcpy(addressBook->contacts[index-1].phone,arr);
                    general_blink("Number Edited Successfully",color.green,3);
                    edit_choice=4;
                    temp=0;
                    break;
            case 3:
                    printf("Enter the E-mail : ");
                    scanf(" %[^\n]",arr);
                    if(validate_email(arr))
                    {
                        temp=1;
                        break;
                    }
                    if(check(addressBook,arr,check_email))
                    {
                        general_error("E-Mail exists",color.red);
                        temp=1;
                        break;
                    }
                    general_dots("Editing E-Mail",color.blue,8);
                    strcpy(addressBook->contacts[index-1].email,arr);
                    general_blink("E-Mail Edited Successfully",color.green,3);
                    edit_choice=4;
                    break;
            case 4: break;
            default: printf("Invalid Input\n");
        }
    }while(edit_choice!=4);
}

void deleteContact(AddressBook *addressBook)
{
    int index=1;
    do
    {
            if(index==1)
            print_book(addressBook);
            printf("\nEnter '0' to search contacts to select Index \n");
            printf("Enter the index of the contact you want to Delete from the above list : ");
            scanf("%d",&index);
            if(index==0)
            {
                searchContact(addressBook);
                for(int i=0;i<6;i++)
                {
                    printf("\033[K\033[A");
                }
                printf("\r\033[K");
                continue;
            }
            if(index>addressBook->contactCount || index<1)
            {
                general_error("Invalid Index",color.red);
                for(int i=0;i<2;i++)
                {
                    printf("\r\033[A\033[K");
                }
                continue;
            }
            char ch;
            printf("press 'y' or 'Y' to continue\npress 'n' or'N' to cancel\nenter : ");
            scanf(" %c",&ch);
            if(ch=='N' || ch=='n')
            {
                general_blink("Cancelled Successfully",color.red,3);
                break;
            }
            addressBook->contacts[index-1]=addressBook->contacts[addressBook->contactCount-1];
            addressBook->contactCount--;
            general_blink("Contact Deleted Successfully",color.green,3);
            break;
    }while(1);   
}
