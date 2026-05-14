

---

A C++ console application for managing personal and professional contacts with persistent file-backed storage and automatic alphabetical organization.

The Contact Book is a menu-driven system that allows users to store, organize, search, and manage contact information. Users can add new contacts with a name, phone number, and email address, search for existing ones, delete outdated entries, and view the full contact list — all sorted alphabetically and saved to a local text file so data is preserved across sessions.

**Features**

**Add Contact** — Input a resident's name, phone, and email with automatic duplicate checking and empty field validation

**View Contacts** — Display all saved contacts in a numbered, alphabetically sorted list

**Search Contact** — Find a specific contact instantly by entering their exact name or phone number using linear search

**Delete Contact** — Remove a contact from the list with confirmation prompt before permanently deleting

**Persistent Storage** — All contacts are saved to a local text file (contacts.txt) and reloaded automatically on startup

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
| `struct Contact` | Holds name, phone, and email of one contact |
| `vector<Contact>` | Stores all contacts dynamically in memory |

Point values for sorting use C++ STL's built-in `sort()` with a custom `compareNames()` comparator that sorts contacts case-insensitively in ascending alphabetical order.