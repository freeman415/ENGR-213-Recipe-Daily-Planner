#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "ui.h"


#define main original_main
// temporary workaround for the undeclared loop variable
static int i;
#include "main.c"
#undef main

void run_ui(void) {
    int choice;
    char input[100];
    srand(time(NULL));
    do {
        printf("\n========================================\n");
        printf("          RECIPE DAILY PLANNER\n");
        printf("========================================\n");
        printf("  1. view pantry\n  2. view recipes\n");
        printf("  3. suggest a meal\n  4. make a meal (coming soon)\n");
        printf("  5. go to the store\n  0. exit\n");
        printf("----------------------------------------\nselect an option: ");
        if (!fgets(input, sizeof input, stdin)) return;
        char extra;
        if (sscanf(input, "%d %c", &choice, &extra) != 1) continue;
        switch (choice) {
            case 1:
                printf("\n%-25s %s\n", "ingredient", "quantity");
                for (int n = 0; n < pantry.list_length; n++)
                    printf("%-25s %d\n", pantry.ingredients[n], pantry.ingredient_count[n]);
                break;
            case 2:
                for (int n = 0; n < recipe_list_length; n++) {
                    printf("\n%d. %s\n", n+1, recipe_list[n]->recipe_name);
                    for (int j = 0; j < recipe_list[n]->list_length; j++)
                        printf("   %d %s\n", recipe_list[n]->ingredient_count[j], recipe_list[n]->ingredients[j]);
                }
                break;
            case 3: {

                int available = 0;
                for (int n = 0; n < recipe_list_length; n++) {
                    int ok = 1;
                    for (int j = 0; j < recipe_list[n]->list_length; j++) {
                        int found = 0;
                        for (int k = 0; k < pantry.list_length; k++)
                            if (strcmp(pantry.ingredients[k], recipe_list[n]->ingredients[j]) == 0 && pantry.ingredient_count[k] >= recipe_list[n]->ingredient_count[j]) found = 1;
                        if (!found) ok = 0;
                    }
                    if (ok) available = 1;
                }
                if (available) suggest_meal_f();
                else printf("no meals available\n");
                break;
            }
            case 4: printf("meal maker is still under development\n"); break;
            case 5:
                printf("enter nonnegative whole numbers for each ingredient\n");
                go_to_store_f();
                { int c; while ((c = getchar()) != '\n' && c != EOF) {} }
                break;
            case 0: return;
            default: printf("invalid option\n");
        }
    } while (1);
}

int main(void) {
    run_ui();
    return 0;
}
