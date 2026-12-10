#ifndef FILE_H
#define FILE_H

#include "contact.h"

void saveContactsToFile(Addressbook *addressbook);
void loadContactsFromFile(Addressbook *addressbook);

#endif