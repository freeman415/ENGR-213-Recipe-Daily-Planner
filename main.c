#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <stdbool.h>
#include <string.h>
#include <time.h>


struct pantry{ //Ingredients already owned. List of ingredients, and quantity
    char ingredients[10][99];
    int ingredient_count[10];
    int list_length;
};

struct pantry pantry = {
    {"Eggs", "Bread", "Cheese", "Chicken", "Rice", "Butter"},
    {12, 10, 8, 6, 5, 10},
    6
}; //Initialize values for pantry
struct recipe{ //Recipe has a name, list of ingredients, and quantity
    char recipe_name[99];
    char ingredients[10][99];
    int ingredient_count[10];
    int list_length;
};

// Initialize six recipes
struct recipe recipe1 = {"Scrambled Eggs", {"Eggs", "Butter"}, {2, 1}, 2};

struct recipe recipe2 = {"Grilled Cheese", {"Bread", "Cheese", "Butter"}, {2, 2, 1}, 3};

struct recipe recipe3 = {"Chicken Sandwich", {"Bread", "Cheese", "Chicken"}, {2, 1, 1}, 3};

struct recipe recipe4 = {"Chicken Fried Rice", {"Eggs", "Chicken", "Rice", "Butter"}, {2, 1, 1, 1}, 4};

struct recipe recipe5 = {"Cheese Omelette", {"Eggs", "Cheese", "Butter"}, {2, 2, 1}, 3};

struct recipe recipe6 = {"Chicken and Rice", {"Chicken", "Rice", "Butter"}, {1, 1, 1}, 3};

// List of all recipes
struct recipe* recipe_list[] = {&recipe1, &recipe2, &recipe3, &recipe4, &recipe5, &recipe6};
const int recipe_list_length = sizeof(recipe_list)/sizeof(recipe_list[0]);

void suggest_meal_f(){
    bool can_make; //tracks if each ingedient is available
    int pantry_ingredient_count; //Quantiy of that ingredient in the pantry
    struct recipe* can_make_recipe_list[recipe_list_length]; //List of recipes with sufficient ingredients
    int can_make_recipe_number = 0; //Number of recipes with sufficient ingredients
    int random_list_index; //randomly picked recipe with sufficient ingredients


    //Iterate through all recipes
    for(int i=0;i<recipe_list_length;i++){
        can_make = true; //At start of new recipe, reset can_make to true

        //iterate through ingredients in specific recipe
        for(int j=0;j<recipe_list[i]->list_length;j++){ 

            //Count quanity in pantry
            pantry_ingredient_count = 0;
            for(int k=0;k<pantry.list_length;k++){ //Iterate through entire pantry to find index with matching ingredient name
                if(strcmp(pantry.ingredients[k],recipe_list[i]->ingredients[j])==0){
                    pantry_ingredient_count = pantry.ingredient_count[k];
                }
            }
            can_make = can_make && (recipe_list[i]->ingredient_count[j] <= pantry_ingredient_count); //Check if sufficient quanity in pantry
            
        }
        //Finished iterating through ingredients, either add to can_make_recipe_list, or tell user it cannot be made
        if(can_make){
            can_make_recipe_list[can_make_recipe_number] = recipe_list[i];
            can_make_recipe_number+=1;
        }
    }

    //List recipes that can be made
    printf("These recipes can be made:\n");
    for(int i=0;i<can_make_recipe_number;i++){
        printf("   %s\n",can_make_recipe_list[i]->recipe_name);
    }
    //Pick a random recipe
    random_list_index = rand()%can_make_recipe_number;
    printf("We recommend: %s\n",can_make_recipe_list[random_list_index]->recipe_name);
    printf("Recipe requires:\n");
    for (int j = 0; j < can_make_recipe_list[random_list_index]->list_length; j++){
        printf("   %d %s\n", can_make_recipe_list[random_list_index]->ingredient_count[j], can_make_recipe_list[random_list_index]->ingredients[j]);
    }
}


int make_meal_f(struct recipe r){
    int found, j, i;
    for(i=0;i<r.list_length;i++){       //going through every ingredient in the recipe
        for(j=0;j<pantry.list_length;j++){       //searching pantry for ingredient in the recipe
            if(strcmp(pantry.ingredients[j], r.ingredients[i])==0){     //comparing ingredient names
                pantry.ingredient_count[j] -= r.ingredient_count[i];    // ingredient quantity

                found = 1;
                break;
            }
        }

        if(found==0){           //if the ingredient wanted is not there
            printf("%s not found in the pantry.\n", r.ingredients[i]);
            return 0;
        }
    }
    
    printf("You made %s.\n", r.recipe_name);

    return 1;
}

void go_to_store_f(){                          //query user for what ingredients to buy and adds ingredients to pantry
    int price[6] = {3,3,2,5,1,1}, input, total_cost = 0;
    for(int i=0;i<pantry.list_length;i++){     //Displays how much stuff is in the pantry and costs
        printf("Pantry contains %d %s\n",pantry.ingredient_count[i],pantry.ingredients[i]);
        printf("%ss cost $%d each\n",pantry.ingredients[i], *(price+i));
    }
    for(int i=0;i<pantry.list_length;i++){     //Gets input for how much stuff is being bought
        printf("Input number of %ss to buy: ",pantry.ingredients[i]);
        scanf("%d", &input);
        pantry.ingredient_count[i] += input;
        *(price+i) *= input;
        total_cost += *(price+i);
    }
    printf("The total cost is: $%d\n",total_cost);
    for(int i=0;i<pantry.list_length;i++){     //Displays how much stuff is in the pantry and costs
        printf("Pantry now contains %d %s\n",pantry.ingredient_count[i],pantry.ingredients[i]);
    }
}

void main(){
    int choice;
    char input[100];
    srand(time(NULL));
    do {
        printf("\n========================================\n");
        printf("          RECIPE DAILY PLANNER\n");
        printf("========================================\n");
        printf("  1. view pantry\n  2. view recipes\n");
        printf("  3. suggest a meal\n  4. make a meal\n");
        printf("  5. go to the store\n  0. exit\n");
        printf("----------------------------------------\nselect an option: ");
        if (!fgets(input, sizeof input, stdin)) return;
        char extra;
        if (sscanf(input, "%d %c", &choice, &extra) != 1) continue;
        char meal_to_make[100];
        int meal_index=-1;
        int available = 0;
        switch (choice) {
            case 1:
                printf("\n%-25s %s\n", "ingredient", "quantity");
                for (int n = 0; n < pantry.list_length; n++){
                    printf("%-25s %d\n", pantry.ingredients[n], pantry.ingredient_count[n]);
                }
                break;
            case 2:
                for (int n = 0; n < recipe_list_length; n++) {
                    printf("\n%d. %s\n", n+1, recipe_list[n]->recipe_name);
                    for (int j = 0; j < recipe_list[n]->list_length; j++)
                        printf("   %d %s\n", recipe_list[n]->ingredient_count[j], recipe_list[n]->ingredients[j]);
                }
                break;
            case 3: 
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
            case 4: 
                printf("Enter name of meal to make:"); 
                fgets(meal_to_make,sizeof(meal_to_make),stdin);
                meal_to_make[strcspn(meal_to_make,"\n")]=0; //Remove trailing newline so strcmp works
                
                //Find index of matching recipe
                for (int n = 0; n < recipe_list_length; n++) {
                    if (strcmp(meal_to_make, recipe_list[n]->recipe_name) == 0){
                        meal_index=n; //match found
                    }
                }

                //Perform make_meal_f, or tell user that there is no match
                if(meal_index==-1){
                    printf("Entered meal does not match any meal in recipe list!\n");
                } else {
                    make_meal_f(*recipe_list[meal_index]);
                }
                break;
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
