#include<stdio.h>
#include "contact.h"
#include "file.h"

int main()
{
    int choice;
    Addressbook addressbook;

    //addressbook.contactcount = 0;
    initialize(&addressbook);
    
    do
    {
        //printf("\nAddress Book Menu:\n");
    printf("\n===========================================\n");
    printf("        --- ADDRESS BOOK MENU ---     \n");
    printf("===========================================\n");
        printf("1. Create contact\n");
        printf("2. Search contact\n");
        printf("3. Edit contact\n");
        printf("4. Delete contact\n");
        printf("5. List all contact\n");
        printf("6. Save contact\n");
        printf("7. Exit\n");
        printf("\nEnter your Choice : ");
        scanf("%d",&choice);
        
        switch (choice) 
        { 
            case 1:
                createContact(&addressbook);
                break;
            case 2:
                searchContact(&addressbook);
                break;
            case 3:
                editContact(&addressbook);
                break;
            case 4:
                deleteContact(&addressbook);
                break;
            case 5:          
                listContacts(&addressbook);
                break;
            case 6:
                printf("Saving...\n");
                saveContactsToFile(&addressbook);
                break;
            case 7:
                printf("Exiting....\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }        
    
    } while (choice != 7);
    return 0;
}
