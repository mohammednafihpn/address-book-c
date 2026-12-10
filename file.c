#include <stdio.h>
#include "file.h"

void saveContactsToFile(Addressbook *addressbook) 
{
    // Stub for saving
    printf("\n===========================================\n");
    printf("      --- SAVE CONTACTS TO FILE ---     \n");
    printf("===========================================\n");
    FILE *fp = fopen("contacts.txt","w");
    if (fp == NULL)
    {
        printf("Error :Unable Open File\n");
        return;
    }
    fprintf(fp, "%d\n", addressbook->contactcount);

    //  Loop contactcount times and print name,phone,email separated by commas
    int i;
    for (i = 0; i < addressbook->contactcount; i++) 
    {
        fprintf(fp, "%s,%s,%s\n", 
                addressbook->contacts[i].name, 
                addressbook->contacts[i].phone, 
                addressbook->contacts[i].email);
    }

    fclose(fp);
    printf("Contacts saved to 'contacts.txt' successfully!\n");
}


void loadContactsFromFile(Addressbook *addressbook)
{
    // Stub for loading
    printf("\n===========================================\n");
    printf("      --- LOAD CONTACTS FROM FILE ---     \n");
    printf("===========================================\n");
    FILE *fp = fopen("contacts.txt","r");
    if (fp == NULL)
    {
        addressbook->contactcount = 0;
        return;
    }
    if (fscanf(fp, "%d\n",&addressbook -> contactcount) != 1)
    {
        addressbook->contactcount = 0;
        fclose(fp);
        return;
    }
    int i;
    for(i = 0;i<addressbook->contactcount;i++)
    {
        fscanf(fp, "%[^,],%[^,],%[^\n]\n",addressbook->contacts[i].name,addressbook->contacts[i].phone,addressbook->contacts[i].email);
    }
    fclose(fp);
    printf("Loaded %d contacts from 'contacts.txt'.\n",addressbook->contactcount);
}