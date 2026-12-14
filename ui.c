// temporary terminal ui; leave main.c unchanged
#define main original_main
#include "main.c"
#undef main

// read a menu number
static int ui_read(int max) {
    char line[100], extra;
    int n;
    while (1) {
        if (!fgets(line, sizeof line, stdin)) return 0;
        if (sscanf(line, "%d %c", &n, &extra) == 1 && n >= 0 && n <= max)
            return n;
        printf("enter a number from 0 to %d: ", max);
    }
}

static void ui_header(const char *name) {
    printf("\n========================================\n");
    printf("  %s\n", name);
    printf("========================================\n");
}

// check quantities before calling the original functions
static int ui_available(struct recipe r) {
    for (int i = 0; i < r.list_length; i++) {
        int found = 0;
        for (int j = 0; j < pantry.list_length; j++) {
            if (strcmp(r.ingredients[i], pantry.ingredients[j]) == 0 &&
                pantry.ingredient_count[j] >= r.ingredient_count[i]) found = 1;
        }
        if (!found) return 0;
    }
    return 1;
}

static void ui_pantry(void) {
    ui_header("YOUR PANTRY");
    printf("%-25s %s\n", "ingredient", "quantity");
    for (int i = 0; i < pantry.list_length; i++)
        printf("%-25s %d\n", pantry.ingredients[i], pantry.ingredient_count[i]);
}

static void ui_recipes(void) {
    ui_header("RECIPES");
    for (int i = 0; i < recipe_list_length; i++) {
        struct recipe *r = recipe_list[i];
        printf("\n%d. %s [%s]\n", i+1, r->recipe_name,
               ui_available(*r) ? "ready" : "missing ingredients");
        for (int j = 0; j < r->list_length; j++)
            printf("   %d %s\n", r->ingredient_count[j], r->ingredients[j]);
    }
}

int main(void) {
    srand(time(NULL));
    while (1) {
        ui_header("RECIPE DAILY PLANNER");
        printf("  1. view pantry\n  2. view recipes\n  3. suggest a meal\n");
        printf("  4. make a meal\n  5. go to the store\n  0. exit\n");
        printf("----------------------------------------\nselect an option: ");
        int choice = ui_read(5);
        if (choice == 0) return 0;
        switch (choice) {
            case 1: ui_pantry(); break;
            case 2: ui_recipes(); break;
            case 3: {
                ui_header("MEAL SUGGESTIONS");
                int available = 0;
                for (int i = 0; i < recipe_list_length; i++)
                    if (ui_available(*recipe_list[i])) available = 1;
                if (available) suggest_meal_f();
                else printf("no meals available\n");
                break;
            }
            case 4: {
                ui_recipes();
                printf("\nchoose a recipe (0 to cancel): ");
                int n = ui_read(recipe_list_length);
                if (n > 0) {
                    if (ui_available(*recipe_list[n-1])) make_meal_f(*recipe_list[n-1]);
                    else printf("not enough ingredients\n");
                }
                break;
            }
            case 5: {
                ui_header("GROCERY STORE");
                printf("enter nonnegative whole numbers only\n");
                go_to_store_f();
                int c;
                while ((c = getchar()) != '\n' && c != EOF) {}
                break;
            }
        }
    }
}
