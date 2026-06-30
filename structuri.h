#include <stdio.h>
#define MAX_PAGES 50
typedef struct page { // structura pentru o pagina
    int id;
    char url[51];
    char *description;
} Page;

typedef struct stack {
    Page *page;
    struct stack *next; // pointer la varful stivei

} Stack, *StackPtr;

typedef struct tab {
    int id;
    Page *currentPage;
    Stack *backwardStack; // stiva cu paginile deschise pentru a ajunge la pagina curenta
    Stack *forwardStack; // stiva cu paginile care au fost deschise anterior
} Tab;

// lista dublu inlatuita pentru tab-uri 
typedef struct tabsList {
    Tab *tab;
    struct tabsList *next;
    struct tabsList *prev;
} Tlist;

typedef struct browser {
    Tab *currentTab;
    Tlist *list;
} Browser;
// functiile de initializare
void init_page_default(Page *page);
void init_page(Page *page, int idpage, const char *url, const char *descript);
void init_tab(Tab *tab);
void init_browser(Browser *browser);
void init_stack(Stack *stack);
void init_tlist(Tlist *list);
// functiile de dezalocare
void free_stack(Stack **stack);
void free_tab(Tab *tab);
void free_tlist(Tlist *list);
void free_browser(Browser *browser);
void free_page(Page *page);
// functiile in browser
void new_tab(Browser *browser, int cntTab);
void close_tab(Browser *browser, FILE *fileout);
void open_tab(Browser *browser, int tabid, FILE *fileout);
void next_tab(Browser *browser);
void prev_tab(Browser *browser);
void open_page(Browser *browser, int pageid, Page vector[], int n, FILE *fileout);
void backward(Browser *browser, FILE *fileout);
void forward(Browser *browser, FILE *fileout);
void print(Browser *browser, FILE *fileout);
void print_history(Browser *browser, int tabid, FILE *fileout);
// functii de utilizare pentru stive
void push(StackPtr *stack, Page *page);
Page *pop(StackPtr *stack);
void clear_stack(StackPtr *stack);
