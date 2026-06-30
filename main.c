#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "structuri.h"

int main() {
    int contorTab = 1; // contor pentru id-ul tab-ului
    Browser *browser = (Browser *)malloc(sizeof(Browser));
    init_browser(browser);
    FILE *file = fopen("tema1.in", "r");
    FILE *fileout = fopen("tema1.out", "w");
    int n;
    Page vector[MAX_PAGES];
    fscanf(file, "%d", &n);
    fgetc(file);
    for(int i = 1; i <= n; i++) {
        int id;
        char url[51];
        char descriere[100];
        fscanf(file, "%d", &id);
        fgetc(file);
        fgets(url, 51, file);
        url[strlen(url) - 1] = '\0';
        fgets(descriere, 100, file);
        descriere[strlen(descriere) - 1] = '\0';
        init_page(&vector[i], id, url, descriere);
    }
    char command[30];
    int m;
    fscanf(file, "%d", &m);
    for (int i = 0; i < m; i++) {
        fscanf(file, "%s", command);
        if(strcmp(command, "NEW_TAB") == 0) {
            new_tab(browser, contorTab++);
        }
        else if(strcmp(command, "CLOSE") == 0) {
            close_tab(browser, fileout);
        }
        else if(strcmp(command, "OPEN") == 0) {
            int tabid;
            fscanf(file, "%d", &tabid);
            open_tab(browser, tabid, fileout);
        }
        else if(strcmp(command, "NEXT") == 0) {
            next_tab(browser);
        }
        else if(strcmp(command, "PREV") == 0) {
            prev_tab(browser);
        }
        else if(strcmp(command, "PAGE") == 0) {
            int pageid;
            fscanf(file, "%d", &pageid);
            open_page(browser, pageid, vector, n, fileout);
        }
        else if (strcmp(command, "PRINT") == 0) {
            print(browser, fileout);
        }
        else if (strcmp(command, "PRINT_HISTORY") == 0) {
            int tabid;
            fscanf(file, "%d", &tabid);
            print_history(browser, tabid, fileout);
        }
        else if (strcmp(command, "BACKWARD") == 0) {
            backward(browser, fileout);
        }
        else if (strcmp(command, "FORWARD") == 0) {
            forward(browser, fileout);
        } 
    }

    for(int i = 1; i <= n; i++) {
         free_page(&vector[i]);
    }
    free_browser(browser);
    fclose(file);
    fclose(fileout);
    return 0;
}