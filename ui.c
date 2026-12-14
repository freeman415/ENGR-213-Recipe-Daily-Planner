// include original main.c without changing it
#define main original_main
#include "main.c"
#undef main

// clear terminal screen
static void ui_clear(void) {
    printf("\033[2J\033[H");
    fflush(stdout);
}

// wait before returning to menu
static void ui_pause(void) {
    printf("\npress enter to return to menu...");
    fflush(stdout);
    getchar();
}

// read and validate user input
static int ui_read(int max) {
    char line[100], extra;
    int n;

    while (1) {
        if (!fgets(line, sizeof line, stdin))
            return 0;

        if (sscanf(line, "%d %c", &n, &extra) == 1
            && n >= 0 && n <= max)
            return n;

        printf("enter a number from 0 to %d: ", max);
    }
}

// print dividing line
static void ui_line(void) {
    printf("----------------------------------------\n");
}

// print section heading
static void ui_header(const char *name) {
    printf("\n========================================\n");
    printf("  %s\n", name);
    printf("========================================\n");
}

// check if ingredients are available
static int ui_available(struct recipe r) {
    for (int i = 0; i < r.list_length; i++) {
        int found = 0;

        for (int j = 0; j < pantry.list_length; j++) {
            if (strcmp(r.ingredients[i], pantry.ingredients[j]) == 0 &&
                pantry.ingredient_count[j] >= r.ingredient_count[i])
                found = 1;
        }

        if (!found)
            return 0;
    }

    return 1;
}

// display pantry
static void ui_pantry(void) {
    ui_header("YOUR PANTRY");

    printf("%-25s %s\n", "ingredient", "quantity");
    ui_line();

    for (int i = 0; i < pantry.list_length; i++) {
        printf("%-25s %d\n",
               pantry.ingredients[i],
               pantry.ingredient_count[i]);
    }

    ui_line();
}

// display recipes
static void ui_recipes(void) {
    ui_header("RECIPES");

    for (int i = 0; i < recipe_list_length; i++) {
        struct recipe *r = recipe_list[i];

        printf("%d. %s\n", i + 1, r->recipe_name);

        if (ui_available(*r))
            printf("   status: ready\n");
        else
            printf("   status: missing ingredients\n");

        printf("\n   ingredients:\n");

        for (int j = 0; j < r->list_length; j++) {
            printf("   %-20s %d\n",
                   r->ingredients[j],
                   r->ingredient_count[j]);
        }

        ui_line();
    }
}

// display main menu
static void ui_menu(void) {
    ui_header("RECIPE DAILY PLANNER");

    printf("  1. view pantry\n");
    printf("  2. view recipes\n");
    printf("  3. suggest a meal\n");
    printf("  4. make a meal\n");
    printf("  5. go to the store\n");

    ui_line();

    printf("  0. exit\n");

    ui_line();

    printf("select an option: ");
}

// main program
int main(void) {
    srand(time(NULL));

    while (1) {
        ui_clear();
        ui_menu();

        int choice = ui_read(5);

        ui_clear();

        switch (choice) {

            // view pantry
            case 1:
                ui_pantry();
                break;

            // view recipes
            case 2:
                ui_recipes();
                break;

            // suggest a meal
            case 3: {
                ui_header("MEAL SUGGESTIONS");

                int available = 0;

                for (int i = 0; i < recipe_list_length; i++) {
                    if (ui_available(*recipe_list[i]))
                        available = 1;
                }

                if (available)
                    suggest_meal_f();
                else
                    printf("no meals available\n");

                printf("\n");
                ui_line();

                break;
            }

            // make a meal
            case 4: {
                ui_recipes();

                printf("\nchoose a recipe (0 to cancel): ");
                int n = ui_read(recipe_list_length);

                if (n == 0)
                    continue;

                ui_clear();
                ui_header("COOKING");

                printf("selected recipe: %s\n",
                       recipe_list[n - 1]->recipe_name);

                ui_line();

                if (ui_available(*recipe_list[n - 1]))
                    make_meal_f(*recipe_list[n - 1]);
                else
                    printf("not enough ingredients\n");

                printf("\n");
                ui_line();

                break;
            }

            // grocery store
            case 5: {
                ui_header("GROCERY STORE");

                printf("enter the quantity of each ingredient\n");
                printf("enter 0 for ingredients you do not need\n");

                ui_line();
                printf("\n");

                go_to_store_f();

                printf("\n");
                ui_line();

                // clear remaining input
                int c;
                while ((c = getchar()) != '\n' && c != EOF) {}

                ui_header("SHOPPING COMPLETE");
                ui_pantry();

                break;
            }

            // exit program
            case 0:
                ui_header("GOODBYE");

                printf("thanks for using the recipe planner!\n");

                ui_line();

                return 0;
        }

        ui_pause();
    }
}
#define main original_main
#include "main.c"
#undef main

// read and validate user input
static int ui_read(int max) {
    char line[100], extra;
    int n;

    while (1) {
        if (!fgets(line, sizeof line, stdin))
            return 0;

        if (sscanf(line, "%d %c", &n, &extra) == 1
            && n >= 0 && n <= max)
            return n;

        printf("enter a number from 0 to %d: ", max);
    }
}

// print dividing line
static void ui_line(void) {
    printf("----------------------------------------\n");
}

// print section heading
static void ui_header(const char *name) {
    printf("\n========================================\n");
    printf("  %s\n", name);
    printf("========================================\n");
}

// check if ingredients are available
static int ui_available(struct recipe r) {
    for (int i = 0; i < r.list_length; i++) {
        int found = 0;

        for (int j = 0; j < pantry.list_length; j++) {
            if (strcmp(r.ingredients[i], pantry.ingredients[j]) == 0 &&
                pantry.ingredient_count[j] >= r.ingredient_count[i])
                found = 1;
        }

        if (!found)
            return 0;
    }

    return 1;
}

// display pantry
static void ui_pantry(void) {
    ui_header("YOUR PANTRY");

    printf("%-25s %s\n", "ingredient", "quantity");
    ui_line();

    for (int i = 0; i < pantry.list_length; i++) {
        printf("%-25s %d\n",
               pantry.ingredients[i],
               pantry.ingredient_count[i]);
    }

    ui_line();
}

// display recipes
static void ui_recipes(void) {
    ui_header("RECIPES");

    for (int i = 0; i < recipe_list_length; i++) {
        struct recipe *r = recipe_list[i];

        printf("%d. %s\n", i + 1, r->recipe_name);

        if (ui_available(*r))
            printf("   status: ready\n");
        else
            printf("   status: missing ingredients\n");

        printf("\n   ingredients:\n");

        for (int j = 0; j < r->list_length; j++) {
            printf("   %-20s %d\n",
                   r->ingredients[j],
                   r->ingredient_count[j]);
        }

        ui_line();
    }
}

// display main menu
static void ui_menu(void) {
    ui_header("RECIPE DAILY PLANNER");

    printf("  1. view pantry\n");
    printf("  2. view recipes\n");
    printf("  3. suggest a meal\n");
    printf("  4. make a meal\n");
    printf("  5. go to the store\n");

    ui_line();

    printf("  0. exit\n");

    ui_line();

    printf("select an option: ");
}

// main program
int main(void) {
    srand(time(NULL));

    while (1) {
        ui_menu();

        int choice = ui_read(5);

        switch (choice) {

            // view pantry
            case 1:
                ui_pantry();
                break;

            // view recipes
            case 2:
                ui_recipes();
                break;

            // suggest a meal
            case 3: {
                ui_header("MEAL SUGGESTIONS");

                int available = 0;

                for (int i = 0; i < recipe_list_length; i++) {
                    if (ui_available(*recipe_list[i]))
                        available = 1;
                }

                if (available)
                    suggest_meal_f();
                else
                    printf("no meals available\n");

                printf("\n");
                ui_line();

                break;
            }

            // make a meal
            case 4: {
                ui_recipes();

                printf("\nchoose a recipe (0 to cancel): ");
                int n = ui_read(recipe_list_length);

                if (n > 0) {
                    ui_header("COOKING");

                    printf("selected recipe: %s\n",
                           recipe_list[n - 1]->recipe_name);

                    ui_line();

                    if (ui_available(*recipe_list[n - 1]))
                        make_meal_f(*recipe_list[n - 1]);
                    else
                        printf("not enough ingredients\n");

                    printf("\n");
                    ui_line();
                }

                break;
            }

            // grocery store
            case 5: {
                ui_header("GROCERY STORE");

                printf("enter the quantity of each ingredient\n");
                printf("enter 0 for ingredients you do not need\n");

                ui_line();
                printf("\n");

                go_to_store_f();

                printf("\n");
                ui_line();

                // clear remaining input
                int c;
                while ((c = getchar()) != '\n' && c != EOF) {}

                ui_header("SHOPPING COMPLETE");
                ui_pantry();

                break;
            }

            // exit program
            case 0:
                ui_header("GOODBYE");

                printf("thanks for using the recipe planner!\n");

                ui_line();

                return 0;
        }
    }
}
