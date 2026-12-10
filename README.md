# CLI Address Book in C

A modular, menu-driven Command-Line Interface (CLI) Address Book implemented in C. Engineered with strict input sanitization, duplicate-entry prevention, interactive disambiguation for partial search matches, and persistent disk serialization.

## Key Features & Validations
* **Full CRUD Lifecycle:** Create, search, edit, delete, and list up to `100` structured contact records (`Name`, `Phone`, `Email`).
* **Strict Input Sanitization:**
  * **Name:** Validates alphabetic characters, spaces, and periods only.
  * **Phone Number:** Enforces exact 10-digit numeric strings and blocks duplicate phone numbers across records.
  * **Email Address:** Validates lowercase alphanumeric/symbol formatting (`@`, `.`, `_`), enforces a single `@` delimiter with a `.com` domain suffix, and prevents duplicate email entries.
* **Interactive Search & Disambiguation:** Supports substring matching (`strstr`) for names and exact matching (`strcmp`) for phone numbers and emails. When multiple contacts match a query, users select the target record by serial number (`S.No`) before editing or deleting.
* **Persistent Disk Storage:** Automatically loads existing records from `contacts.txt` at startup (`initialize`) and serializes contact counts and comma-delimited records back to disk (`saveContactsToFile`).

## Project Architecture
```text
├── main.c          # Application entry point and interactive CLI menu loop
├── contact.h       # Contact/Addressbook struct definitions, MAX_CONTACTS macro, and prototypes
├── contact.c       # Core CRUD operations, input validation rules, and search disambiguation
├── file.h          # File I/O function declarations
├── file.c          # Disk serialization and deserialization routines (contacts.txt)
└── contacts.txt    # Persistent comma-delimited contact database
```

## Build & Run
Compile all source modules using GCC:
```bash
gcc main.c contact.c file.c -Wall -Wextra -o address_book
./address_book
```

## Sample Terminal Session
```text
===========================================
      --- LOAD CONTACTS FROM FILE ---     
===========================================
Loaded 2 contacts from 'contacts.txt'.

===========================================
        --- ADDRESS BOOK MENU ---     
===========================================
1. Create contact
2. Search contact
3. Edit contact
4. Delete contact
5. List all contact
6. Save contact
7. Exit

Enter your Choice : 5

===========================================
      --- LIST ALL CONTACTS SECTION ---     
===========================================
==================================================================

No.   Name                 Phone           Email                         
==================================================================
1     Nafih PN             9876543210      nafih@gmail.com               
2     Arjun Menon          9123456780      arjun.menon@gmail.com         
```
