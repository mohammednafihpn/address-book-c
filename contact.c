#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "contact.h"
#include "file.h"


void listContacts(Addressbook *addressbook) 
{
    printf("\n===========================================\n");
    printf("      --- LIST ALL CONTACTS SECTION ---     \n");
    printf("===========================================\n");
    if (addressbook ->contactcount == 0)
    {// Sort contacts based on the chosen criteria
        printf("No contacts found\n ");
        return;
    }
    printf("==================================================================\n");
    printf("\n%-5s %-20s %-15s %-30s\n", "No.", "Name", "Phone", "Email");
    printf("==================================================================\n");
    int i;
    for (i = 0; i < addressbook->contactcount;i++)
    {
        printf("%-5d %-20s %-15s %-30s\n",i+1,addressbook->contacts[i].name,addressbook->contacts[i].phone,addressbook->contacts[i].email);
    }
}

void initialize(Addressbook *addressbook) {
    
    // Load contacts from file during initialization (After files)
    //loadContactsFromFile(addressBook);
    loadContactsFromFile(addressbook);
}

void saveAndExit(Addressbook *addressbook) 
{
    saveContactsToFile(addressbook); // Save contacts to file
    exit(EXIT_SUCCESS); // Exit the program
}


void createContact(Addressbook *addressbook)
{
    printf("\n===========================================\n");
    printf("        --- CREATE CONTACT SECTION ---      \n");
    printf("===========================================\n");

    if (addressbook->contactcount >= MAX_CONTACTS)
    {
        printf("Addressbook is full! Cannot add more contacts.\n");
        return;
    }
    Contact *c = &addressbook -> contacts[addressbook -> contactcount];
    int flag;
    int i;
    // name validation
    do
    {
        flag = 1;
        i = 0;
        printf("Enter Name : ");
        scanf(" %[^\n]",c -> name);
        while(c -> name[i] != '\0')
        {
            if(!isalpha(c->name[i]) && !isspace(c->name[i]) && c->name[i] != '.')
            {
                flag = 0 ;
                break;
            }
            i++;
        }
        if(!flag)
        {
            printf("Invalid name! Use letters, spaces, or dots only.\n");
        }
    }while(flag == 0);
    // phone validation
    do
    {
        flag = 1;
        i = 0;
        printf("Enter Phone Number (10 digits) : ");
        scanf(" %[^\n]",c -> phone);
        // CHECK FOR 10 DIGITS
        while(c -> phone[i] != '\0')
        {
            if(!isdigit(c->phone[i]))
            {
                flag = 0 ;
                break;
            }
            i++;
        }
        if(!flag || strlen(c->phone) != 10)
        {
            flag = 0;
            printf("Invalid phone number! Must contain exactly 10 digits.\n");
            continue;
        }
        // check phone no: already exists
        int j;
        for( j = 0;j < addressbook -> contactcount;j++)
        {
            if(strcmp(c -> phone,addressbook->contacts[j].phone) == 0)
                {
                    printf("Phone Number already exists! Please enter a unique phone number.\n");
                    flag = 0;
                    break;
                }
        }
    }while(flag == 0);
    // email valiadtion
    do {
        flag = 1;
        int at_count = 0; 
        i = 0;
        printf("Enter Email Address: ");
        scanf(" %[^\n]", c->email);
        
        while(c -> email[i] != '\0')
        {

            if(!islower(c->email[i]) && !isdigit(c->email[i]) && c->email[i] != '@' && c->email[i] != '.' && c->email[i] != '_')
            {
                printf("Invalid email! Use lowercase, digits, '@', '.', or '_' only.\n");
                flag = 0 ;
                break;
            }
            if (c->email[i] == '@') 
            {
                at_count++;
            }
            i++;
        }
        if (!flag)
        {
            continue;
        }

        //  check:  email contains '@' and '.com' at last
        int len = i;
        char *at = strchr(c->email,'@');
        if (at_count != 1 || len < 6 || strcmp(&c->email[len-4],".com") != 0 || at == c->email ||  at >= &c->email[len - 4] || *(at + 1) == '.')
        {
            printf("Invalid email format! Must have characters before and after '@' and end with '.com'.\n");
            flag = 0;
            continue;
        }
        int j;
        for( j = 0;j < addressbook -> contactcount;j++)
        {
            if(strcmp(c -> email,addressbook->contacts[j].email) == 0)
                {
                    printf("Email address already exists! Please enter a unique email address.\n");
                    flag = 0;
                    break;
                }
        }
    } while (flag == 0);

    addressbook ->contactcount++;
    printf("\nContact added Successfully!!!\n");    
}

int searchContact(Addressbook *addressbook) 
{
    printf("\n===========================================\n");
    printf("        --- SEARCH CONTACT SECTION ---      \n");
    printf("===========================================\n");
    /* Define the logic for search */
    if (addressbook->contactcount == 0)
    {
        printf("\nAddress book is empty! No contacts to search.\n");
        return -1;
    }
    int choice;
    printf("\nSearch Contact By:\n");
    printf("1. Name\n");
    printf("2. Phone\n");
    printf("3. Email\n");
    printf("\nEnter your Choice : ");
    scanf("%d",&choice);

    char searchterm[50];
    int matches[MAX_CONTACTS]; // store the array indices of matches
    int matchcount = 0;
    int i = 0;

    switch (choice)
    {
        case 1:
            printf("Enter Name: ");
            scanf(" %[^\n]",searchterm);

            i = 0;
            while(i < addressbook->contactcount)
            {
                if(strstr(addressbook->contacts[i].name,searchterm) != NULL)
                {
                    matches[matchcount] = i;
                    matchcount++;
                }
                i++;
            }
            if (matchcount == 0)
            {
                printf("No Contacts found conatining '%s'\n",searchterm);
                return -1;
            }
            break;
        case 2:
            printf("Enter Phone: ");
            scanf(" %[^\n]",searchterm);

            i = 0;
            while(i < addressbook->contactcount)
            {
                if(strcmp(addressbook->contacts[i].phone,searchterm) == 0)
                {
                    matches[matchcount] = i;
                    matchcount++;
                    break;
                }
                i++;
            }
            if (matchcount == 0)
            {
                printf("No Contacts found conatining '%s'\n",searchterm);
                return -1;
            }
            break;

        case 3:
            printf("Enter Email: ");
            scanf(" %[^\n]",searchterm);

            i = 0;
            while(i < addressbook->contactcount)
            {
                if(strcmp(addressbook->contacts[i].email,searchterm) == 0)
                {
                    matches[matchcount] = i;
                    matchcount++;
                    break;
                }
                i++;
            }
            if (matchcount == 0)
            {
                printf("No Contacts found conatining '%s'\n",searchterm);
                return -1;
            }
            break;

        default:
            printf("Invalid search choice!\n");
            return -1;
    }
    printf("\nMatches Found:\n");
    printf("====================================================================\n");
    printf("%-5s %-20s %-15s %-30s\n", "S.No", "Name", "Phone", "Email");
    printf("====================================================================\n");
    
    i = 0;
    while(i < matchcount)
    {
        int idx = matches[i];
        printf("%-5d %-20s %-15s %-30s\n", 
               i + 1, 
               addressbook->contacts[idx].name, 
               addressbook->contacts[idx].phone, 
               addressbook->contacts[idx].email);
        i++;
    }

    // Single match found: return index directly
    if (matchcount == 1) 
    {
        return matches[0];
    }

    // Multiple matches found: let user choose by S.No
    int select;
    printf("\nMultiple contacts found! Enter S.No (1 to %d) to select: ", matchcount);
    scanf("%d", &select);

    if (select < 1 || select > matchcount)
    {
        printf("Invalid S.No selection!\n");
        return -1;
    }
    return matches[select - 1];
}

void editContact(Addressbook *addressbook)
{
    printf("\n===========================================\n");
    printf("         --- EDIT CONTACT SECTION ---       \n");
    printf("===========================================\n");
	/* Define the logic for Editcontact */
    int index = searchContact(addressbook);
    if (index == -1)
    {
        return; 
    }
    
    int choice;
    printf("\nEdit Contact By:\n");
    printf("1. Name\n");
    printf("2. Phone\n");
    printf("3. Email\n");
    printf("Enter your Choice : ");
    scanf("%d",&choice);
    char editterm[50];
    int flag = 1;
    int i = 0;
    switch (choice)
    {
        case 1:
            printf("Enter New Name: ");
            scanf(" %[^\n]",editterm);
            i = 0;
            while(editterm[i] != '\0')
            {
                if(!isalpha(editterm[i]) && !isspace(editterm[i]) && editterm[i] != '.')
                {
                    flag = 0;
                    break;
                }
                i++;
            }
            if(!flag)
            {
                printf("Invalid name! Use letters, spaces, or dots only.\n");
                return;
            }
            else
            {
                strcpy(addressbook->contacts[index].name,editterm);
                printf("Name updated successfully!\n");
                break;
            }
        case 2:
            printf("EnterNew Phone Number: ");
            scanf(" %[^\n]",editterm);
            i = 0;
            while(editterm[i] != '\0')
            {
                if(!isdigit(editterm[i]))
                {
                    flag = 0 ;
                    break;
                }
                i++;
            }
            if(!flag || strlen(editterm) != 10)
            {
                flag = 0;
                printf("Invalid phone number! Must contain exactly 10 digits.\n");
                return;
            }
            int j;
            for (j = 0; j < addressbook->contactcount; j++)
            {
                if (j != index && strcmp(editterm, addressbook->contacts[j].phone) == 0)
                {
                    printf("Phone number already exists! Editing cancelled.\n");
                    return;
                }
            }
            strcpy(addressbook->contacts[index].phone,editterm);
            printf("Phone number updated successfully!\n");
            break;
        case 3:
            printf("Enter New Email: ");
            scanf(" %[^\n]",editterm);
            i = 0;
            int at_count = 0;
            while(editterm[i] != '\0')
            {
                if(!islower(editterm[i]) && !isdigit(editterm[i]) && editterm[i] != '@' && editterm[i] != '.' && editterm[i] != '_')
                {
                    printf("Invalid email! Use lowercase, digits, '@', '.', or '_' only.\n");
                    flag = 0 ;
                    return;
                }
                if (editterm[i] == '@') 
                {
                    at_count++;
                }
                i++;
            }
            
            // check: Ensure email contains '@' and end with ".com"
            int len = i;
            char *at = strchr(editterm, '@');

            if (at_count != 1 || len < 6 || strcmp(&editterm[len - 4], ".com") != 0 || at == editterm || at >= &editterm[len - 4] || *(at + 1) == '.') 
            {
                printf("Invalid email format! Editing Cancelled !!.\n");
                return;
            }
            // check email already present 
            for (j = 0; j < addressbook->contactcount; j++)
            {
                if (j != index && strcmp(editterm, addressbook->contacts[j].email) == 0)
                {
                    printf("Email address already exists! Edit cancelled.\n");
                    return;
                }
            }
            strcpy(addressbook->contacts[index].email,editterm);
            printf("Email updated successfully!\n");
            break;

        default:
            printf("Invalid edit choice\n");    
    }
    
}

void deleteContact(Addressbook *addressbook)
{
    printf("\n===========================================\n");
    printf("        --- DELETE CONTACT SECTION ---      \n");
    printf("===========================================\n");
	/* Define the logic for deletecontact */
    int index = searchContact(addressbook);
    if (index == -1)
    {
        return;
    }
    printf("\nSelected Contact: %s (%s)\n", addressbook->contacts[index].name, addressbook->contacts[index].phone);
    printf("Do you want to delete the selected contact  (y/n) : ");
    char ch;
    int i;
    scanf(" %c",&ch);
    if (ch == 'y' || ch == 'Y')
    {
        for(i = index;i<addressbook->contactcount - 1;i++)
        {
            addressbook->contacts[i] = addressbook->contacts[i + 1];
        }
        addressbook -> contactcount--;
        printf("Contact deleted successfully\n");
    }
    else
    {
        printf("Deletion cancelled\n");
    }
   
}