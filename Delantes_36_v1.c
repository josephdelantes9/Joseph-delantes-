/*
 * Name    : Joseph Missiona Delantes
 * Section : IT-112 BSIT-1A
 * Project : #36 Laboratory Equipment Borrowing (Phase 1: parallel arrays and strings)
 */
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX      50    
#define LEN      40      
#define BORROWED 0
#define RETURNED 1


void readText(const char *prompt, char *dest, int size);
int  readInt(const char *prompt, int min, int max);
void toProperCase(char *s);
void toLowerCopy(const char *src, char *dest);
const char *statusText(int s);
void loadSamples(char eq[][LEN], char bor[][LEN], int st[], int *n);
void addRecord(char eq[][LEN], char bor[][LEN], int st[], int *n);
void displayAll(char eq[][LEN], char bor[][LEN], int st[], int n);
void updateRecord(char eq[][LEN], char bor[][LEN], int st[], int n);
void deleteRecord(char eq[][LEN], char bor[][LEN], int st[], int *n);
void searchRecords(char eq[][LEN], char bor[][LEN], int st[], int n);
void sortRecords(char eq[][LEN], char bor[][LEN], int st[], int n);
void swapRecords(char eq[][LEN], char bor[][LEN], int st[], int i, int j);
void listUnreturnedByBorrower(char eq[][LEN], char bor[][LEN], int st[], int n);


int main(void)
{
    char equipment[MAX][LEN];
    char borrower[MAX][LEN];
    int  status[MAX];
    int  n = 0;
    int  choice;

    loadSamples(equipment, borrower, status, &n);

    do {
        printf("\n=== LABORATORY EQUIPMENT BORROWING ===\n");
        printf("1. Add record\n2. Display all\n3. Update record\n4. Delete record\n");
        printf("5. Search\n6. Sort A-Z\n7. List unreturned equipment by borrower\n0. Exit\n");
        choice = readInt("Choice: ", -1000, 1000);

        switch (choice) {
            case 1: addRecord(equipment, borrower, status, &n);          break;
            case 2: displayAll(equipment, borrower, status, n);          break;
            case 3: updateRecord(equipment, borrower, status, n);        break;
            case 4: deleteRecord(equipment, borrower, status, &n);       break;
            case 5: searchRecords(equipment, borrower, status, n);       break;
            case 6: sortRecords(equipment, borrower, status, n);         break;
            case 7: listUnreturnedByBorrower(equipment, borrower, status, n); break;
            case 0: printf("Goodbye!\n");                                break;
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
    char buf[LEN];
    int  i, ok, value;

    while (1) {
        printf("%s", prompt);
        if (fgets(buf, sizeof buf, stdin) == NULL)
            return 0;
        buf[strcspn(buf, "\n")] = '\0';

        ok = (buf[0] != '\0');
        for (i = 0; buf[i] != '\0'; i++)
            if (!isdigit((unsigned char)buf[i]) && !(i == 0 && buf[i] == '-' && buf[1] != '\0'))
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
    int i, newWord = 1;
    for (i = 0; s[i] != '\0'; i++) {
        if (isalpha((unsigned char)s[i])) {
            s[i] = newWord ? (char)toupper((unsigned char)s[i])
                           : (char)tolower((unsigned char)s[i]);
            newWord = 0;
        } else {
            newWord = (s[i] == ' ');
        }
    }
}


void toLowerCopy(const char *src, char *dest)
{
    int i;
    for (i = 0; src[i] != '\0'; i++)
        dest[i] = (char)tolower((unsigned char)src[i]);
    dest[i] = '\0';
}


const char *statusText(int s)
{
    return (s == BORROWED) ? "Borrowed" : "Returned";
}


void loadSamples(char eq[][LEN], char bor[][LEN], int st[], int *n)
{
    strcpy(eq[0], "Microscope");     strcpy(bor[0], "Naruto Uzumaki");  st[0] = BORROWED;
    strcpy(eq[1], "Bunsen Burner");  strcpy(bor[1], "Mikasa Ackerman"); st[1] = RETURNED;
    strcpy(eq[2], "Beaker Set");     strcpy(bor[2], "Naruto Uzumaki");  st[2] = BORROWED;
    strcpy(eq[3], "Centrifuge");     strcpy(bor[3], "Light Yagami");     st[3] = BORROWED;
    strcpy(eq[4], "Test Tube Rack"); strcpy(bor[4], "Mikasa Ackerman"); st[4] = BORROWED;
    strcpy(eq[5], "Pipette");        strcpy(bor[5], "Light Yagami");     st[5] = RETURNED;
    strcpy(eq[6], "Analytical Balance"); strcpy(bor[6], "Edward Elric"); st[6] = BORROWED;
    strcpy(eq[7], "Petri Dish Set"); strcpy(bor[7], "Hinata Hyuga");   st[7] = RETURNED;
    strcpy(eq[8], "Hot Plate");      strcpy(bor[8], "Edward Elric"); st[8] = BORROWED;
    strcpy(eq[9], "Graduated Cylinder"); strcpy(bor[9], "Hinata Hyuga"); st[9] = BORROWED;
    strcpy(eq[10], "Erlenmeyer Flask"); strcpy(bor[10], "Light Yagami"); st[10] = RETURNED;
    strcpy(eq[11], "Spectrophotometer"); strcpy(bor[11], "Mikasa Ackerman"); st[11] = BORROWED;
    *n = 12;
}


void addRecord(char eq[][LEN], char bor[][LEN], int st[], int *n)
{
    if (*n >= MAX) {
        printf("List is full. Cannot add.\n");
        return;
    }
    readText("Equipment: ", eq[*n], LEN);   toProperCase(eq[*n]);
    readText("Borrower : ", bor[*n], LEN);  toProperCase(bor[*n]);
    st[*n] = readInt("Status (0=Borrowed, 1=Returned): ", 0, 1);
    (*n)++;
    printf("Record added.\n");
}


void displayAll(char eq[][LEN], char bor[][LEN], int st[], int n)
{
    int i;
    if (n == 0) {
        printf("No records.\n");
        return;
    }
    printf("\n%-4s %-*s %-*s %-10s\n", "No.", LEN - 1, "Equipment", LEN - 1, "Borrower", "Status");
    for (i = 0; i < n; i++)
        printf("%-4d %-*s %-*s %-10s\n", i + 1, LEN - 1, eq[i], LEN - 1, bor[i], statusText(st[i]));
}


void updateRecord(char eq[][LEN], char bor[][LEN], int st[], int n)
{
    int pos, field;
    if (n == 0) {
        printf("Nothing to update; list is empty.\n");
        return;
    }
    displayAll(eq, bor, st, n);
    pos   = readInt("Record number to update: ", 1, n) - 1;
    field = readInt("Field (1=Equipment, 2=Borrower, 3=Status): ", 1, 3);

    if (field == 1) {
        readText("New equipment: ", eq[pos], LEN);  toProperCase(eq[pos]);
    } else if (field == 2) {
        readText("New borrower: ", bor[pos], LEN);  toProperCase(bor[pos]);
    } else {
        st[pos] = readInt("New status (0=Borrowed, 1=Returned): ", 0, 1);
    }
    printf("Record updated.\n");
}


void deleteRecord(char eq[][LEN], char bor[][LEN], int st[], int *n)
{
    int pos, i;
    if (*n == 0) {
        printf("Nothing to delete; list is empty.\n");
        return;
    }
    displayAll(eq, bor, st, *n);
    pos = readInt("Record number to delete: ", 1, *n) - 1;
    for (i = pos; i < *n - 1; i++) {
        strcpy(eq[i],  eq[i + 1]);
        strcpy(bor[i], bor[i + 1]);
        st[i] = st[i + 1];
    }
    (*n)--;
    printf("Record deleted.\n");
}


void searchRecords(char eq[][LEN], char bor[][LEN], int st[], int n)
{
    char key[LEN], keyLow[LEN], textLow[LEN];
    int  field, i, found = 0;

    if (n == 0) {
        printf("No records.\n");
        return;
    }
    field = readInt("Search by (1=Equipment, 2=Borrower): ", 1, 2);
    readText("Search text: ", key, LEN);
    toLowerCopy(key, keyLow);

    for (i = 0; i < n; i++) {
        toLowerCopy(field == 1 ? eq[i] : bor[i], textLow);
        if (strstr(textLow, keyLow) != NULL) {
            printf("%-4d %-*s %-*s %-10s\n", i + 1, LEN - 1, eq[i], LEN - 1, bor[i], statusText(st[i]));
            found++;
        }
    }
    if (!found)
        printf("No match found.\n");
}


void swapRecords(char eq[][LEN], char bor[][LEN], int st[], int i, int j)
{
    char tmp[LEN];
    int  t;
    strcpy(tmp, eq[i]);  strcpy(eq[i], eq[j]);   strcpy(eq[j], tmp);
    strcpy(tmp, bor[i]); strcpy(bor[i], bor[j]); strcpy(bor[j], tmp);
    t = st[i]; st[i] = st[j]; st[j] = t;
}


void sortRecords(char eq[][LEN], char bor[][LEN], int st[], int n)
{
    int  i, j;
    char a[LEN], b[LEN];

    if (n == 0) {
        printf("No records.\n");
        return;
    }

    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - 1 - i; j++) {
            toLowerCopy(eq[j], a);
            toLowerCopy(eq[j + 1], b);
            if (strcmp(a, b) > 0)
                swapRecords(eq, bor, st, j, j + 1);
        }
    }
    printf("Sorted A-Z by equipment.\n");
    displayAll(eq, bor, st, n);
}


void listUnreturnedByBorrower(char eq[][LEN], char bor[][LEN], int st[], int n)
{
    char key[LEN], keyLow[LEN], nameLow[LEN];
    int  i, found = 0;

    if (n == 0) {
        printf("No records.\n");
        return;
    }
    readText("Borrower name (partial ok): ", key, LEN);
    toLowerCopy(key, keyLow);

    printf("\nUnreturned equipment:\n");
    for (i = 0; i < n; i++) {
        toLowerCopy(bor[i], nameLow);
        if (st[i] == BORROWED && strstr(nameLow, keyLow) != NULL) {
            printf("  %-*s (borrowed by %s)\n", LEN - 1, eq[i], bor[i]);
            found++;
        }
    }
    if (!found)
        printf("  None found for that borrower.\n");
}
