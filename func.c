#include "structuri.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
void new_tab(Browser *browser, int cntTab) {
    if (browser == NULL) {
        fprintf(stderr, "Browser-ul nu exista\n");
        return;
    }
    // create new tab
    Tab *newTab = (Tab *)malloc(sizeof(Tab));
    init_tab(newTab);
    newTab->id = cntTab; //setez id incrementat
    Tlist *newNode = (Tlist *)malloc(sizeof(Tlist));
    newNode->tab = newTab;
    if (browser->list == NULL) {
        // create sentinel node
        browser->list = (Tlist *)malloc(sizeof(Tlist));
        browser->list->next = browser->list;
        browser->list->prev = browser->list;
        browser->list->tab = NULL;
    }
    // insert the new node
    newNode->next = browser->list;
    newNode->prev = browser->list->prev;
    browser->list->prev->next = newNode;
    browser->list->prev = newNode;
    browser->currentTab = newTab; // set current tab
}
void close_tab(Browser *browser, FILE *fileout) {
    if (browser == NULL || browser->list == NULL) {
        fprintf(fileout, "403 Forbidden\n");
        return;
    }
    Tlist *tmp = browser->list->next;
    if (tmp == browser->list) {
        fprintf(fileout, "403 Forbidden\n");
        return;
    }
    while (tmp != browser->list) { // parcurgem lista
        if (browser->currentTab == tmp->tab) {
            // verificam daca este tab-ul cu id 0
            if (tmp->tab->id == 0) {
                fprintf(fileout, "403 Forbidden\n");
                return;
            }
            browser->currentTab = tmp->prev->tab;
            tmp->prev->next = tmp->next; // eliminam nodul curent
            tmp->next->prev = tmp->prev;
            // eliberam memoria
            free_tab(tmp->tab);
            free(tmp->tab);
            free(tmp);
            return; // ieșim din funcție, tab-ul a fost găsit și șters
        }
        tmp = tmp->next;
    }
    //fprintf(fileout, "403 Forbidden\n");
}
void open_tab(Browser *browser, int tabid, FILE *fileout) {
    Tlist *tmp = browser->list->next; // incepem cu primul tab din lista
    while (tmp != browser->list) { // parcurgem lista de tab-uri
        if (tmp->tab->id == tabid) {
            browser->currentTab = tmp->tab;
            return; // ieșim din funcție, tab-ul a fost găsit
        }
    tmp = tmp->next;
    }
    fprintf(fileout,"403 Forbidden\n"); // in cazul in care tab-ul nu a fost gasit
}
void next_tab(Browser *browser) {
    Tlist *tmp = browser->list->next; // incepem cu primul tab din lista
    while (tmp != browser->list) { // parcurgem lista de tab-uri
        if (tmp->tab == browser->currentTab) {
            if (tmp->next == browser->list) { // daca tab-ul curent este ultimul
                browser->currentTab = browser->list->next->tab;
            } else { 
                browser->currentTab = tmp->next->tab;
            }
            return;
        }
        tmp = tmp->next;
    }
}
void prev_tab(Browser *browser) {
    Tlist *tmp = browser->list->next;
    while (tmp != browser->list) {
        if (tmp->tab == browser->currentTab) {
            if (tmp->prev == browser->list) { // daca tab-ul curent este primul
                browser->currentTab = browser->list->prev->tab;
            } else {
                    browser->currentTab = tmp->prev->tab;
            }
            return;
        }
        tmp = tmp->next;
    }
}
void print(Browser *browser, FILE *fileout) {
    Tlist *tmp = browser->list->next; // incepem cu primul tab din lista
    while (tmp != browser->list && tmp->tab != browser->currentTab) { // parcurg lista pentru a ajunge la tabul curent
        tmp = tmp->next;
    }
    Tlist *iter = tmp; // incepem sa iteram de la tabul curent
    do {
        if (iter != browser->list) { // daca suntem la utlimul tab, sarim peste santinela
            fprintf(fileout,"%d ", iter->tab->id);
        }
        iter = iter->next;
    } while (iter != tmp); 
    fprintf(fileout,"\n");
    fprintf(fileout,"%s\n", browser->currentTab->currentPage->description);

}
void open_page(Browser *browser, int pageid, Page vector[], int n, FILE *fileout) {
    if (!browser || !browser->currentTab || !vector) {
        fprintf(fileout, "403 Forbidden\n");
        return;
    }
    if (pageid == 0) {
        fprintf(fileout, "403 Forbidden\n");
        return;
    }
    Page *page = NULL;
    for (int i = 1; i <= n; i++) {
        if (vector[i].id == pageid) {
            page = &vector[i];
            break;
        }
    }
    if (!page) {
        fprintf(fileout, "403 Forbidden\n");
        return;
    }
    if (browser->currentTab->currentPage && 
        browser->currentTab->currentPage->id != pageid) {
        push(&browser->currentTab->backwardStack, browser->currentTab->currentPage); // adaugam pagina curenta in stiva de backward
    }
    clear_stack(&browser->currentTab->forwardStack);
    init_stack(browser->currentTab->forwardStack);
    browser->currentTab->currentPage = (Page *)malloc(sizeof(Page));
    init_page(browser->currentTab->currentPage, page->id, page->url, page->description);
}

void backward(Browser *browser, FILE *fileout) {
    if (!browser->currentTab->backwardStack) {
        fprintf(fileout, "403 Forbidden\n");
        return;
    }
    // adaugam pagina curenta in stiva de forward
    push(&browser->currentTab->forwardStack, browser->currentTab->currentPage);
    // scoatem pagina din stiva de backward
    browser->currentTab->currentPage = pop(&browser->currentTab->backwardStack);
}

void forward(Browser *browser, FILE *fileout) {
    if (!browser->currentTab->forwardStack) {
        fprintf(fileout, "403 Forbidden\n");
        return;
    }
    push(&browser->currentTab->backwardStack, browser->currentTab->currentPage);
    browser->currentTab->currentPage = pop(&browser->currentTab->forwardStack);
}
void print_history(Browser *browser, int tabid, FILE *fileout) {
    if (!browser || !browser->list) {
        fprintf(fileout, "403 Forbidden\n");
        return;
    }
    Tlist *tmp= browser->list->next;
    while (tmp!= browser->list && tmp->tab->id != tabid) { // parcurgem lista de tab-uri pana gasim id necesar
        tmp= tmp->next;
    }
    if (tmp== browser->list) {
        fprintf(fileout, "403 Forbidden\n");
        return;
    }
    Tab *tab = tmp->tab;
    Stack *forward = tab->forwardStack;
    Stack *invers = NULL;
    while (forward) { // inversam stiva de forward
        Stack *aux = forward->next;
        forward->next = invers;
        invers = forward;
        forward = aux;
    }
    while (invers) { // afisam paginile din stiva inversata
        fprintf(fileout, "%s\n", invers->page->url);
        invers = invers->next;
    }
    fprintf(fileout, "%s\n", tab->currentPage->url);
    Stack *backward = tab->backwardStack;
    while (backward) { /// afisam paginile din stiva de backward
        fprintf(fileout, "%s\n", backward->page->url);
        backward = backward->next;
    }
}