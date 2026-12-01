/* Startup Resource Management System - Final Report (Modules 1 to 5)
   Module 5: dynamic memory (malloc, calloc, realloc, free) and file handling */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum Category { HARDWARE, SOFTWARE, SUPPLIES };
struct Date { int day, month, year; };
union Detail { int warranty; int seats; int packSize; };
typedef struct {
    char name[30];
    int qty;
    float cost;
    enum Category cat;
    struct Date bought;          /* nested structure */
    union Detail info;           /* union */
} Resource;

Resource *store;                 /* dynamic array of structures */
int *issued;                     /* units issued per resource (calloc) */
int count = 0, cap = 2;          /* records used / records allocated */
float budget = 50000;            /* global variable */

/* ---- Module 3 functions (unchanged) ---- */
int findResource(char key[]) {
    int i;
    for (i = 0; i < count; i++)
        if (strcmp(store[i].name, key) == 0)
            return i;
    return -1;
}
float totalCost(int req, float cost) { return req * cost; }      /* by value */
void approve(int *qty, float *bud, int req, float total) {       /* by reference */
    *qty = *qty - req;
    *bud = *bud - total;
}
int requestCount() { static int n = 0; n++; return n; }          /* static */
int stockUnits(int n) {                                          /* recursion */
    if (n == 0) return 0;
    return store[n - 1].qty + stockUnits(n - 1);
}

/* ---- Module 5: dynamic memory ---- */
void growStore() {                       /* realloc: double the capacity */
    Resource *t = realloc(store, cap * 2 * sizeof(Resource));
    int *u = realloc(issued, cap * 2 * sizeof(int));
    int i;
    if (t == NULL || u == NULL) { printf("Out of memory.\n"); exit(1); }
    store = t;
    issued = u;
    for (i = cap; i < cap * 2; i++) issued[i] = 0;   /* realloc does not zero */
    cap = cap * 2;
    printf("Store grown to %d records.\n", cap);
}

/* ---- Module 5: file handling ---- */
void logRequest(char key[], int req, char result[]) {     /* text file, append */
    FILE *fp = fopen("requests.txt", "a");
    if (fp == NULL) { printf("Cannot open log.\n"); return; }
    fprintf(fp, "Request %d: %s x%d -> %s\n", requestCount(), key, req, result);
    fclose(fp);
}

void saveData() {                          /* binary file + text copy */
    FILE *fp = fopen("store.dat", "wb");
    FILE *tp = fopen("store.txt", "w");
    int i;
    if (fp == NULL || tp == NULL) { printf("Cannot save.\n"); return; }
    fwrite(&count, sizeof(int), 1, fp);
    fwrite(&budget, sizeof(float), 1, fp);
    fwrite(store, sizeof(Resource), count, fp);
    fwrite(issued, sizeof(int), count, fp);
    fprintf(tp, "Budget %.0f\n", budget);
    for (i = 0; i < count; i++)
        fprintf(tp, "%s %d %.0f %d\n", store[i].name, store[i].qty,
                store[i].cost, store[i].cat);
    fclose(fp);
    fclose(tp);
    printf("Saved %d records.\n", count);
}

void loadData() {                          /* runs once at start-up */
    FILE *fp = fopen("store.dat", "rb");
    if (fp == NULL) { printf("No saved data. Starting fresh.\n"); return; }
    fread(&count, sizeof(int), 1, fp);
    fread(&budget, sizeof(float), 1, fp);
    while (cap < count) growStore();
    fread(store, sizeof(Resource), count, fp);
    fread(issued, sizeof(int), count, fp);
    fclose(fp);
    printf("Loaded %d records, budget Rs %.0f.\n", count, budget);
}

void viewRecord() {                        /* fseek: jump straight to record n */
    FILE *fp = fopen("store.dat", "rb");
    Resource r;
    int n;
    long size;
    printf("Record number (1 to n): ");
    scanf("%d", &n);
    if (fp == NULL) { printf("No saved file. Save first.\n"); return; }
    fseek(fp, 0, SEEK_END);
    size = ftell(fp);                      /* file size in bytes */
    if (n < 1 || n > count) { printf("No such record.\n"); fclose(fp); return; }
    fseek(fp, sizeof(int) + sizeof(float) + (n - 1) * sizeof(Resource), SEEK_SET);
    fread(&r, sizeof(Resource), 1, fp);
    printf("Record %d: %s qty %d cost %.0f (file %ld bytes)\n",
           n, r.name, r.qty, r.cost, size);
    fclose(fp);
}

/* ---- menu actions ---- */
void addResource() {
    Resource *r;
    int c;
    if (count == cap) growStore();         /* grow only when full */
    r = &store[count];
    printf("Name, quantity, unit cost: ");
    scanf("%29s %d %f", r->name, &r->qty, &r->cost);
    if (r->qty < 0 || r->cost <= 0) { printf("Invalid values. Not saved.\n"); return; }
    printf("Category (0 Hardware, 1 Software, 2 Supplies): ");
    scanf("%d", &c);
    r->cat = c;
    printf("Warranty months / licence seats / pack size: ");
    scanf("%d", &r->info.warranty);
    printf("Purchase date (day month year): ");
    scanf("%d %d %d", &r->bought.day, &r->bought.month, &r->bought.year);
    issued[count] = 0;
    count++;
    printf("Resource added.\n");
}

void allocateResource() {
    char key[30], msg[40];
    int req, found;
    float total;
    printf("Resource name and quantity needed: ");
    scanf("%29s %d", key, &req);
    found = findResource(key);
    if (found == -1) strcpy(msg, "not found");
    else if (req <= 0) strcpy(msg, "invalid quantity");
    else if (req > store[found].qty) strcpy(msg, "rejected, stock");
    else {
        total = totalCost(req, store[found].cost);
        if (total > budget) strcpy(msg, "rejected, budget");
        else {
            approve(&store[found].qty, &budget, req, total);
            issued[found] += req;
            strcpy(msg, "approved");
        }
    }
    printf("%s: %s\n", key, msg);
    logRequest(key, req, msg);             /* every request goes to the log */
}

void showStock() {
    int i;
    for (i = 0; i < count; i++) {
        printf("%s qty %d cost %.0f issued %d ", store[i].name, store[i].qty,
               store[i].cost, issued[i]);
        if (store[i].qty == 0) printf("Out of stock\n");
        else if (store[i].qty < 5) printf("Low\n");
        else printf("Sufficient\n");
    }
    printf("Total units (recursion): %d\n", stockUnits(count));
    printf("Budget left: Rs %.0f\n", budget);
}

int main() {
    int choice;
    store = malloc(cap * sizeof(Resource));        /* malloc: first block */
    issued = calloc(cap, sizeof(int));             /* calloc: zero-filled */
    if (store == NULL || issued == NULL) { printf("Out of memory.\n"); return 1; }
    loadData();
    do {
        printf("\n1 Add 2 Allocate 3 Display 4 View record 5 Save 6 Exit\nChoice: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1: addResource();      break;
            case 2: allocateResource(); break;
            case 3: showStock();        break;
            case 4: viewRecord();       break;
            case 5: saveData();         break;
            case 6: saveData(); printf("Goodbye.\n"); break;
            default: printf("Invalid choice.\n");
        }
    } while (choice != 6);
    free(store);                                   /* release memory */
    free(issued);
    return 0;
}
