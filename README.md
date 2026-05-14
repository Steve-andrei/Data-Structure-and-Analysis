Here's your humanized Contact Book description:

---

A C++ console application for managing personal and professional contacts with persistent file-backed storage and automatic alphabetical organization.

The Contact Book is a simple menu-driven program that helps users store, organize, search, and manage their contact information in one place. Users can add new contacts with a name, phone number, and email address, search for existing ones, delete outdated entries, and view the full contact list. Contacts are automatically sorted alphabetically and saved to a local text file so nothing is lost even after closing the program.

**Features**

**Add Contact** — Lets the user enter a name, phone number, and email. The program checks if any field is left empty and also checks if the contact name already exists before saving.

**View Contacts** — Shows all saved contacts in a clean numbered list, always arranged in alphabetical order for easy reading.

**Search Contact** — Lets the user type a name or phone number to find a specific contact. The program scans through the entire list and displays any matching result.

**Delete Contact** — Allows the user to pick a contact from the list and remove it. A confirmation prompt appears before anything is permanently deleted.

**Persistent Storage** — Every change is automatically saved to a local text file called contacts.txt. When the program is opened again, it loads all previously saved contacts right away.

On launch, the main menu is displayed:
```
===========================
       CONTACT BOOK
===========================
[1] Add Contact
[2] View All Contacts
[3] Search Contact
[4] Delete Contact
[5] Exit
===========================
```

Each contact is stored as a single line in contacts.txt using a pipe delimiter:
```
Ana|09171111111|ana@email.com
Ben|09282222222|ben@email.com
```

**Data Structures Used**

| Structure | Purpose |
|---|---|
| `struct Contact` | Holds the name, phone, and email of one contact |
| `vector<Contact>` | Stores all contacts dynamically in memory |

Contacts are kept in alphabetical order using C++ STL's built-in `sort()` function with a custom `compareNames()` comparator that sorts names in a case-insensitive ascending order. This runs automatically every time a new contact is added.
