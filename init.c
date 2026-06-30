#include "structuri.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
// initializarea defaultpage
void init_page_default(Page *page) {
    page->id = 0; // id pentru pagina default
    strcpy(page->url, "https://acs.pub.ro/"); // url pentru pagina default
    page->description = (char *)malloc(17 * sizeof(char));
    strcpy(page->description, "Computer Science");
}
// functia de initializare pentru pagina
void init_page(Page *page, int idpage, const char *url, const char *descript) {
    if (page == NULL) return;
    page->id = idpage;
    strncpy(page->url, url, 50);
    page->url[50] = '\0';  // Ultimul caracter, dacă nu a fost pus de strncpy
    // Alocăm memorie pentru description și copiem
    page->description = malloc(strlen(descript) + 1); // alocam exact cat este nevoie
    if (page->description != NULL) {
        strcpy(page->description, descript);
    }
}
// functia de initializare pentru tab
void init_tab(Tab *tab) {
    if (tab == NULL) {
        return;
    }
    tab->id = 0; // incrementez id-ul tab-ului
    tab->currentPage = (Page *)malloc(sizeof(Page)); // aloc memorie pentru pagina curenta default
    init_page_default(tab->currentPage);
    tab->forwardStack = NULL; // initializare stiva forward
    tab->backwardStack = NULL; // initializare stiva backward
}
// functia de initializare pentru browser
void init_browser(Browser *browser) {
    browser->list = malloc(sizeof(Tlist));
    // initializare nodul santinela
    browser->list->next = browser->list;
    browser->list->prev = browser->list;
    browser->list->tab = NULL;
    Tab *default_tab = malloc(sizeof(Tab));
    init_tab(default_tab);
    Tlist *new_node = malloc(sizeof(Tlist));
    // adaug tab default in lista
    new_node->tab = default_tab;
    new_node->next = browser->list;
    new_node->prev = browser->list;
    // actuazlizez nodul santinela
    browser->list->next = new_node;
    browser->list->prev = new_node;
    browser->currentTab = default_tab;
}
// functiile pentru stiva
void init_stack(Stack *stack) {
    if (stack == NULL) {
        return;
    }
    stack = NULL;
}
void push(StackPtr *stack, Page *page) {
    if (stack == NULL || page == NULL) {
        return;
    }
    Stack *newNode = (Stack*)malloc(sizeof(Stack)); // aloc memorie pentru un nod
    newNode->page = page; // adaug pagina in stiva
    newNode->next = *stack; // adaug nodul in stiva
    *stack = newNode;
}
Page *pop(Stack **stack) {
    if (!*stack) return NULL;
    Stack *temp = *stack;
    Page *page = temp->page;
    *stack = temp->next;
    free(temp);
    return page;
}