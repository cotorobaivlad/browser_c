#include "structuri.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
void free_page(Page *page) {
    if (page != NULL) { // daca pagina nu este nula
        if(page->description != NULL) {
            free(page->description); // dezaloc memorie pentru description
        }
    }
}
void free_tab(Tab *tab) {
    if (tab == NULL) {
        return;
    }
    free_page(tab->currentPage);
    free(tab->currentPage);
    tab->currentPage = NULL;
    clear_stack(&tab->backwardStack);
    clear_stack(&tab->forwardStack);
}
void clear_stack(StackPtr *stack) {
    if (stack == NULL) {
        return;
    }
    while (*stack != NULL) {
        Stack *temp = *stack;
        *stack = temp->next;
        free(temp);
    }
}
void free_browser(Browser *browser) {
    if (browser == NULL) {
        return;
    }
    if (browser->list != NULL) {
        Tlist *tmp = browser->list->next;
        while (tmp != browser->list) {
            Tlist *aux = tmp->next;
            if (tmp->tab != NULL) {
                free_tab(tmp->tab);
                free(tmp->tab);
                tmp->tab = NULL;
            }
            free(tmp);
            tmp = aux;
        }
        free(browser->list);
        browser->list = NULL;
    }
    free(browser);
    browser = NULL;
}
