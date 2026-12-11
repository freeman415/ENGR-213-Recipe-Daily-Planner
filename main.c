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

    //Print all ingredients in the pantry
    printf("Pantry length: %d\n",pantry.list_length);
    for(int i=0;i<pantry.list_length;i++){
        printf("Pantry contains %d %s\n",pantry.ingredient_count[i],pantry.ingredients[i]);
    }

    //Iterate through all recipes
    printf("Recipe list length: %d\n",recipe_list_length);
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
            //List quantity in recipe and in pantry
            printf("%s requires %d %s, pantry has %d\n",recipe_list[i]->recipe_name,recipe_list[i]->ingredient_count[i],recipe_list[i]->ingredients[j],pantry_ingredient_count);
            can_make = can_make && (recipe_list[i]->ingredient_count[j] <= pantry_ingredient_count); //Check if sufficient quanity in pantry
            
        }
        //Finished iterating through ingredients, either add to can_make_recipe_list, or tell user it cannot be made
        if(can_make){
            printf("Can make %s\n",recipe_list[i]->recipe_name);
            can_make_recipe_list[can_make_recipe_number] = recipe_list[i];
            can_make_recipe_number+=1;
        } else{
            printf("Cannot make %s\n",recipe_list[i]->recipe_name);
        }
    }

    //List recipes that can be made
    printf("These recipes can be made:\n");
    for(int i=0;i<can_make_recipe_number;i++){
        printf("%s\n",can_make_recipe_list[i]->recipe_name);
    }
    //Pick a random recipe
    random_list_index = rand()%can_make_recipe_number;
    printf("We recommend: %s\n",can_make_recipe_list[random_list_index]->recipe_name);

/*
    printf("Recipe 1 name: %s\n",recipe1.recipe_name);
    for(int i=0;i<recipe1.list_length;i++){
        printf("Recipe1 requires %d %s\n",recipe1.ingredient_count[i],recipe1.ingredients[i]);
    }
    printf("Recipe 2 name: %s\n",recipe2.recipe_name);
    for(int i=0;i<recipe2.list_length;i++){
        printf("Recipe2 requires %d %s\n",recipe2.ingredient_count[i],recipe2.ingredients[i]);
    }
    */
}
  //iterate through recipe list and determine which recipes have sufficient ingredients in pantry
  //select a recipe

int make_meal_f(struct recipe r){
    int found, j;
    for(j=0;i<r.list_length;i++){       //going through every ingredient in the recipe
        if(strcmp(pantry.ingredients[j], r.ingredients[i])==0){     //comparing ingredient names
            pantry.ingredient_count[j] -= r.ingredient_count[i];    // ingredient quantity

            found = 1;
            break;
        }
    }

    if(found==0){           //if the ingredient wanted it not there
        printf("%s not found in the pantry.\n", r.ingredients[i]);
        return 0;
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

int main(){
  //Loading?
  srand(time(NULL)); //suggest_meal_f uses rand(), so seed the random number generator with time value
  bool exit = false;
  do{

    suggest_meal_f();
    go_to_store_f();
    exit=true;
    //Query user for current action

    /*
    switch(action){
      case suggest_meal:
        suggest_meal_f();
        break;
      case make_meal:
        meak_meal_f();
        break;
      case go_to_store:
        go_to_store_f();
        break;
    }
        */
        
  }while(!exit);
}
