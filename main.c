#include <stdio.h>
#include "contact.h"
#include "animations.h"
int main() {
    colour_initialize();
    int choice;
    AddressBook addressBook;
    initialize(&addressBook); // Initialize the address book

    do {
        printf("\nAddress Book Menu:\n");
        printf("1. Create contact\n");
        printf("2. Search contact\n");
        printf("3. Edit contact\n");
        printf("4. Delete contact\n");
        printf("5. List all contacts\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        if(scanf("%d", &choice)!=1)
        {
            while(getchar()!='\n')
            continue;
        }
        
        switch (choice) {
            case 1:
                createContact(&addressBook); //done
                break;
            case 2:
                searchContact(&addressBook); //done
                break;
            case 3:
                editContact(&addressBook); //done
                break;
            case 4:
                deleteContact(&addressBook);//
                break;
            case 5:
                listContacts(&addressBook); //done
                break;
            case 6:
                saveAndExit(&addressBook);
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 6);
    
       return 0;
}
