/*
 * Digital Notice Board System
 * Jai Saini | 0261CSDS241 | C Programming (DCSE0151)
 * All five modules of the PBL report in one program.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 10

/* ========== Module 1: Notice data design and input/output ========== */
struct Notice1 {
    int id;
    char title[50];
    char message[100];
    char date[11];
};

void module1(void) {
    struct Notice1 n;

    n.id = 1;
    strcpy(n.title, "Mid-Term Exam Schedule");
    strcpy(n.message, "Mid-term exams start from 5 Nov.");
    strcpy(n.date, "28-10-2026");

    printf("==== DIGITAL NOTICE BOARD ====\n");
    printf("Notice ID : %d\n", n.id);
    printf("Title : %s\n", n.title);
    printf("Message : %s\n", n.message);
    printf("Date : %s\n", n.date);
}

/* ========== Module 2: Menu system and notice operations ========== */
struct Notice2 {
    int id;
    char title[50];
    char message[100];
};

struct Notice2 board2[MAX];
int count2 = 0;

void addNotice2(const char *t, const char *m) {
    if (count2 == MAX) { printf("Board is full!\n"); return; }
    board2[count2].id = count2 + 1;
    strcpy(board2[count2].title, t);
    strcpy(board2[count2].message, m);
    count2++;
    printf("Notice added.\n");
}

void viewNotices(void) {
    int i;
    if (count2 == 0) { printf("No notices.\n"); return; }
    for (i = 0; i < count2; i++)
        printf("[%d] %s - %s\n", board2[i].id, board2[i].title, board2[i].message);
}

void deleteNotice(int id) {
    int i, j;
    for (i = 0; i < count2; i++) {
        if (board2[i].id == id) {
            for (j = i; j < count2 - 1; j++)
                board2[j] = board2[j + 1];
            count2--;
            printf("Notice %d deleted.\n", id);
            return;
        }
    }
    printf("Notice not found.\n");
}

void module2(void) {
    int choice = 0;
    while (choice != 4) {
        printf("\n1.Add 2.View 3.Delete 4.Exit\nChoice: ");
        if (scanf("%d", &choice) != 1) break;
        switch (choice) {
            case 1: addNotice2("Holiday", "College closed on Friday."); break;
            case 2: viewNotices(); break;
            case 3: deleteNotice(1); break;
            case 4: printf("Goodbye!\n"); break;
            default: printf("Invalid choice.\n");
        }
    }
}

/* ========== Module 3: Functions and pointers ========== */
struct Notice3 { int id; char title[50]; int views; };

struct Notice3 board3[MAX];
int count3 = 0;                      /* global scope */

int nextId(void) {                   /* static keeps its value between calls */
    static int id = 0;
    return ++id;
}

void addNotice3(const char *title) {
    if (count3 == MAX) { printf("Board is full!\n"); return; }
    board3[count3].id = nextId();
    strncpy(board3[count3].title, title, 49);
    board3[count3].title[49] = '\0';
    board3[count3].views = 0;
    count3++;
}

void viewByValue(int v) { v++; }           /* changes only a copy */
void viewByReference(int *v) { (*v)++; }   /* changes the original */

/* recursive search: returns pointer to the notice, or NULL */
struct Notice3 *findNotice(struct Notice3 *p, int n, int id) {
    if (n == 0) return NULL;
    if (p->id == id) return p;
    return findNotice(p + 1, n - 1, id);
}

void showAll(void) {
    struct Notice3 *p;               /* local (auto) pointer */
    for (p = board3; p < board3 + count3; p++)
        printf("[%d] %s (views: %d)\n", p->id, p->title, p->views);
}

void module3(void) {
    struct Notice3 *found;

    addNotice3("Exam Schedule");
    addNotice3("Sports Day");
    addNotice3("Library Timing");

    viewByValue(board3[0].views);
    printf("After call by value : %d\n", board3[0].views);
    viewByReference(&board3[0].views);
    printf("After call by reference : %d\n", board3[0].views);

    found = findNotice(board3, count3, 2);
    if (found != NULL) printf("Found ID 2: %s\n", found->title);
    if (findNotice(board3, count3, 9) == NULL) printf("ID 9 not found\n");

    showAll();
}

/* ========== Module 4: Structures, unions, enum and typedef ========== */
typedef enum { EXAM, EVENT, HOLIDAY } Category;
typedef struct { int day, month, year; } Date;

typedef union {                      /* only one member is used at a time */
    int roomNo;                      /* for EXAM */
    char venue[20];                  /* for EVENT */
    int days;                        /* for HOLIDAY */
} Detail;

typedef struct {
    int id;
    char title[30];
    Category type;
    Date date;                       /* nested structure */
    Detail info;
} Notice4;

/* same members as Detail, kept as a structure for size comparison */
struct DetailStruct { int roomNo; char venue[20]; int days; };

void showNotice(const Notice4 *n) {
    printf("[%d] %s | %02d-%02d-%d | ", n->id, n->title,
           n->date.day, n->date.month, n->date.year);
    switch (n->type) {
        case EXAM:    printf("Exam, Room %d\n", n->info.roomNo); break;
        case EVENT:   printf("Event at %s\n", n->info.venue); break;
        case HOLIDAY: printf("Holiday, %d day(s)\n", n->info.days); break;
    }
}

void module4(void) {
    Notice4 board[3] = {             /* array of structures */
        {1, "Mid-Term Exam", EXAM, {5, 11, 2026}, {.roomNo = 204}},
        {2, "Sports Day", EVENT, {12, 12, 2026}, {.venue = "Main Ground"}},
        {3, "Winter Break", HOLIDAY, {25, 12, 2026}, {.days = 1}}
    };
    int i;

    for (i = 0; i < 3; i++)
        showNotice(&board[i]);

    printf("Size of union : %zu bytes\n", sizeof(Detail));
    printf("Size of structure : %zu bytes\n", sizeof(struct DetailStruct));
}

/* ========== Module 5: Dynamic memory allocation and file handling ========== */
typedef struct { int id; char title[30]; } Notice5;

void fail(const char *msg) { printf("%s\n", msg); exit(1); }

void module5(void) {
    int i, n = 2, total;
    long textSize, binSize;
    FILE *fp;
    Notice5 one, *temp, *copy;

    Notice5 *board = malloc(n * sizeof *board);          /* 2 notices */
    if (board == NULL) fail("Memory error");
    board[0] = (Notice5){1, "Exam Schedule"};
    board[1] = (Notice5){2, "Sports Day"};

    temp = realloc(board, (n + 1) * sizeof *board);      /* grow to 3 */
    if (temp == NULL) fail("Memory error");
    board = temp;
    board[n++] = (Notice5){3, "Library Timing"};

    fp = fopen("notices.txt", "w+");                     /* text file */
    if (fp == NULL) fail("File error");
    for (i = 0; i < n; i++)
        fprintf(fp, "%d|%s\n", board[i].id, board[i].title);
    textSize = ftell(fp);
    rewind(fp);

    copy = calloc(n, sizeof *copy);                      /* zero-filled */
    if (copy == NULL) fail("Memory error");
    for (total = 0; total < n; total++)
        if (fscanf(fp, "%d|%29[^\n]", &copy[total].id,
                   copy[total].title) != 2) break;
    fclose(fp);

    printf("Loaded %d notices from notices.txt\n", total);
    for (i = 0; i < total; i++)
        printf("[%d] %s\n", copy[i].id, copy[i].title);

    fp = fopen("notices.dat", "wb+");                    /* binary file */
    if (fp == NULL) fail("File error");
    if (fwrite(board, sizeof *board, n, fp) != (size_t)n) fail("Write error");
    fseek(fp, 0, SEEK_END);
    binSize = ftell(fp);
    fseek(fp, (long)sizeof(Notice5), SEEK_SET);          /* 2nd record */
    if (fread(&one, sizeof one, 1, fp) != 1) fail("Read error");
    fclose(fp);

    printf("Record 2 via fseek: [%d] %s\n", one.id, one.title);
    printf("Text file : %ld bytes\n", textSize);
    printf("Binary file : %ld bytes\n", binSize);

    free(board);
    free(copy);
}

int main(void) {
    printf("\n--- Module 1 ---\n"); module1();
    printf("\n--- Module 2 ---\n"); module2();
    printf("\n--- Module 3 ---\n"); module3();
    printf("\n--- Module 4 ---\n"); module4();
    printf("\n--- Module 5 ---\n"); module5();
    return 0;
}
