#ifndef CONTACT_H
#define CONTACT_H
#define MAX_CONTACTS 100

typedef struct Contact
{
    char name[50];
    char phone[20];
    char email[50];
}Contact;

typedef struct Addressbook
{
    Contact contacts[MAX_CONTACTS];
    int contactcount;
}Addressbook;

void initialize(Addressbook *addressbook);
void createContact(Addressbook *addressbook);
int searchContact(Addressbook *addressbook);
void editContact(Addressbook *addressbook);
void deleteContact(Addressbook *addressbook);
void listContacts(Addressbook *addressbook);
void saveContact(Addressbook *addressbook);
void exitContact(Addressbook *addressbook);

#endif

