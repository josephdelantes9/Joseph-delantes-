/*
 * Name    : Joseph Missiona Delantes
 * Section : IT-112 BSIT-1A
 * Project : #36 Laboratory Equipment Borrowing (Phase 2: array of structures and pointers)
 */
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX      50    
#define LEN      40     
#define BORROWED 0
#define RETURNED 1

typedef struct {
    char equipment[LEN];
    char borrower[LEN];
    int  status;          
} Record;


void readText(const char *prompt, char *dest, int size);
int  readInt(const char *prompt, int min, int max);
void toProperCase(char *s);
void toLowerCopy(const char *src, char *dest);
const char *statusText(int s);
void printRecord(const Record *r, int number);
void loadSamples(Record *list, int *n);
void addRecord(Record *list, int *n);
void displayAll(const Record *list, int n);
void updateRecord(Record *list, int n);
void deleteRecord(Record *list, int *n);
void searchRecords(const Record *list, int n);
void sortRecords(Record *list, int n);
void swapRecords(Record *a, Record *b);
void listUnreturnedByBorrower(const Record *list, int n);


int main(void)
{
    Record list[MAX];
    int    n = 0;
    int    choice;

    loadSamples(list, &n);

    do {
        printf("\n=== LABORATORY EQUIPMENT BORROWING ===\n");
        printf("1. Add record\n2. Display all\n3. Update record\n4. Delete record\n");
        printf("5. Search\n6. Sort A-Z\n7. List unreturned equipment by borrower\n0. Exit\n");
        choice = readInt("Choice: ", -1000, 1000);

        switch (choice) {
            case 1: addRecord(list, &n);               break;
            case 2: displayAll(list, n);               break;
            case 3: updateRecord(list, n);             break;
            case 4: deleteRecord(list, &n);            break;
            case 5: searchRecords(list, n);            break;
            case 6: sortRecords(list, n);              break;
            case 7: listUnreturnedByBorrower(list, n); break;
            case 0: printf("Goodbye!\n");              break;
            default: printf("Invalid choice. Please pick 0-7.\n");
        }
    } while (choice != 0);

    return 0;
}


void readText(const char *prompt, char *dest, int size)
{
    int len;
    int ch;

    do {
        printf("%s", prompt);
        if (fgets(dest, size, stdin) == NULL) {
            dest[0] = '\0';
            return;
        }
        len = (int)strlen(dest);
        if (len > 0 && dest[len - 1] == '\n') {
            dest[len - 1] = '\0';
        } else {
            while ((ch = getchar()) != '\n' && ch != EOF)
                ;
        }
        if (dest[0] == '\0')
            printf("Input cannot be empty.\n");
    } while (dest[0] == '\0');
}


int readInt(const char *prompt, int min, int max)
{
    char  buf[LEN];
    char *p;
    int   ok, value;

    while (1) {
        printf("%s", prompt);
        if (fgets(buf, sizeof buf, stdin) == NULL)
            return 0;
        buf[strcspn(buf, "\n")] = '\0';

        ok = (buf[0] != '\0');
        for (p = buf; *p != '\0'; p++)
            if (!isdigit((unsigned char)*p) && !(p == buf && *p == '-' && *(p + 1) != '\0'))
                ok = 0;

        if (ok) {
            value = atoi(buf);
            if (value >= min && value <= max)
                return value;
        }
        if (min == -1000)
            return -1;
        printf("Enter a whole number from %d to %d.\n", min, max);
    }
}


void toProperCase(char *s)
{
    int newWord = 1;
    for (; *s != '\0'; s++) {
        if (isalpha((unsigned char)*s)) {
            *s = newWord ? (char)toupper((unsigned char)*s)
                         : (char)tolower((unsigned char)*s);
            newWord = 0;
        } else {
            newWord = (*s == ' ');
        }
    }
}


void toLowerCopy(const char *src, char *dest)
{
    while (*src != '\0')
        *dest++ = (char)tolower((unsigned char)*src++);
    *dest = '\0';
}


const char *statusText(int s)
{
    return (s == BORROWED) ? "Borrowed" : "Returned";
}


void printRecord(const Record *r, int number)
{
    printf("%-4d %-*s %-*s %-10s\n", number, LEN - 1, r->equipment,
           LEN - 1, r->borrower, statusText(r->status));
}


void loadSamples(Record *list, int *n)
{
    static const char *eq[]  = {"Microscope", "Bunsen Burner", "Beaker Set",
                                "Centrifuge", "Test Tube Rack", "Pipette",
                                "Analytical Balance", "Petri Dish Set", "Hot Plate",
                                "Graduated Cylinder", "Erlenmeyer Flask", "Spectrophotometer"};
    static const char *bor[] = {"Naruto Uzumaki", "Mikasa Ackerman", "Naruto Uzumaki",
                                "Light Yagami", "Mikasa Ackerman", "Light Yagami",
                                "Edward Elric", "Hinata Hyuga", "Edward Elric",
                                "Hinata Hyuga", "Light Yagami", "Mikasa Ackerman"};
    static const int   st[]  = {BORROWED, RETURNED, BORROWED, BORROWED, BORROWED, RETURNED,
                                BORROWED, RETURNED, BORROWED, BORROWED, RETURNED, BORROWED};
    int i;

    for (i = 0; i < 12; i++) {
        strcpy((list + i)->equipment, eq[i]);
        strcpy((list + i)->borrower,  bor[i]);
        (list + i)->status = st[i];
    }
    *n = 12;
}


void addRecord(Record *list, int *n)
{
    Record *r;
    if (*n >= MAX) {
        printf("List is full. Cannot add.\n");
        return;
    }
    r = list + *n;
    readText("Equipment: ", r->equipment, LEN);  toProperCase(r->equipment);
    readText("Borrower : ", r->borrower, LEN);   toProperCase(r->borrower);
    r->status = readInt("Status (0=Borrowed, 1=Returned): ", 0, 1);
    (*n)++;
    printf("Record added.\n");
}


void displayAll(const Record *list, int n)
{
    const Record *p;
    if (n == 0) {
        printf("No records.\n");
        return;
    }
    printf("\n%-4s %-*s %-*s %-10s\n", "No.", LEN - 1, "Equipment", LEN - 1, "Borrower", "Status");
    for (p = list; p < list + n; p++)
        printRecord(p, (int)(p - list) + 1);
}


void updateRecord(Record *list, int n)
{
    Record *r;
    int field;
    if (n == 0) {
        printf("Nothing to update; list is empty.\n");
        return;
    }
    displayAll(list, n);
    r     = list + (readInt("Record number to update: ", 1, n) - 1);
    field = readInt("Field (1=Equipment, 2=Borrower, 3=Status): ", 1, 3);

    if (field == 1) {
        readText("New equipment: ", r->equipment, LEN);  toProperCase(r->equipment);
    } else if (field == 2) {
        readText("New borrower: ", r->borrower, LEN);    toProperCase(r->borrower);
    } else {
        r->status = readInt("New status (0=Borrowed, 1=Returned): ", 0, 1);
    }
    printf("Record updated.\n");
}


void deleteRecord(Record *list, int *n)
{
    Record *p;
    if (*n == 0) {
        printf("Nothing to delete; list is empty.\n");
        return;
    }
    displayAll(list, *n);
    p = list + (readInt("Record number to delete: ", 1, *n) - 1);
    for (; p < list + *n - 1; p++)
        *p = *(p + 1);
    (*n)--;
    printf("Record deleted.\n");
}


void searchRecords(const Record *list, int n)
{
    char key[LEN], keyLow[LEN], textLow[LEN];
    const Record *p;
    int field, found = 0;

    if (n == 0) {
        printf("No records.\n");
        return;
    }
    field = readInt("Search by (1=Equipment, 2=Borrower): ", 1, 2);
    readText("Search text: ", key, LEN);
    toLowerCopy(key, keyLow);

    for (p = list; p < list + n; p++) {
        toLowerCopy(field == 1 ? p->equipment : p->borrower, textLow);
        if (strstr(textLow, keyLow) != NULL) {
            printRecord(p, (int)(p - list) + 1);
            found++;
        }
    }
    if (!found)
        printf("No match found.\n");
}


void swapRecords(Record *a, Record *b)
{
    Record tmp = *a;
    *a = *b;
    *b = tmp;
}


void sortRecords(Record *list, int n)
{
    int    i;
    Record *p;
    char   a[LEN], b[LEN];

    if (n == 0) {
        printf("No records.\n");
        return;
    }

    for (i = 0; i < n - 1; i++) {
        for (p = list; p < list + n - 1 - i; p++) {
            toLowerCopy(p->equipment, a);
            toLowerCopy((p + 1)->equipment, b);
            if (strcmp(a, b) > 0)
                swapRecords(p, p + 1);
        }
    }
    printf("Sorted A-Z by equipment.\n");
    displayAll(list, n);
}


void listUnreturnedByBorrower(const Record *list, int n)
{
    char key[LEN], keyLow[LEN], nameLow[LEN];
    const Record *p;
    int found = 0;

    if (n == 0) {
        printf("No records.\n");
        return;
    }
    readText("Borrower name (partial ok): ", key, LEN);
    toLowerCopy(key, keyLow);

    printf("\nUnreturned equipment:\n");
    for (p = list; p < list + n; p++) {
        toLowerCopy(p->borrower, nameLow);
        if (p->status == BORROWED && strstr(nameLow, keyLow) != NULL) {
            printf("  %-*s (borrowed by %s)\n", LEN - 1, p->equipment, p->borrower);
            found++;
        }
    }
    if (!found)
        printf("  None found for that borrower.\n");
}
