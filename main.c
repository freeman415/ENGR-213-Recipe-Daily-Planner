#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <stdbool.h>
#include <string.h>
#include <time.h>


struct pantry{                                                     //Sets how many ingredients there are
    char ingredients[10][99];
    int ingredient_count[10];
    int list_length;
};
struct pantry pantry = {{"apple","banana","carrot","d","egg","figs"},{1,2,3,4,5,6},6};      //Naming ingredients
struct recipe{                                                        //Making first recipe
    char recipe_name[99];
    char ingredients[10][99];
    int ingredient_count[10];
    int list_length;
};
struct recipe recipe1 = {"Food1",{"apple","banana","d"},{11,22,1},3};
struct recipe recipe2 = {"Food2",{"carrot","egg"},{2,2},2};
struct recipe recipe3 = {"Food3",{"carrot","egg"},{1,2},2};
struct recipe recipe4 = {"Food4",{"carrot","egg"},{2,1},2};

struct recipe* recipe_list[] = {&recipe1,&recipe2,&recipe3,&recipe4};
const int recipe_list_length = sizeof(recipe_list)/sizeof(recipe_list[0]);

void suggest_meal_f(){
    bool can_make;
    int pantry_ingredient_count;
    struct recipe* can_make_recipe_list[recipe_list_length];
    int can_make_recipe_number = 0;
    int random_list_index;

    printf("Pantry length: %d\n",pantry.list_length);
    for(int i=0;i<pantry.list_length;i++){
        printf("Pantry contains %d %s\n",pantry.ingredient_count[i],pantry.ingredients[i]);
    }

    printf("Recipe list length: %d\n",recipe_list_length);
    for(int i=0;i<recipe_list_length;i++){
        can_make = true;

        for(int j=0;j<recipe_list[i]->list_length;j++){
            
            pantry_ingredient_count = 0;
            for(int k=0;k<pantry.list_length;k++){
                if(strcmp(pantry.ingredients[k],recipe_list[i]->ingredients[j])==0){
                    pantry_ingredient_count = pantry.ingredient_count[k];
                }
            }
            printf("%s requires %d %s, pantry has %d\n",recipe_list[i]->recipe_name,recipe_list[i]->ingredient_count[i],recipe_list[i]->ingredients[j],pantry_ingredient_count);
            can_make = can_make && (recipe_list[i]->ingredient_count[j] <= pantry_ingredient_count);
            
        }
        if(can_make){
            printf("Can make %s\n",recipe_list[i]->recipe_name);
            can_make_recipe_list[can_make_recipe_number] = recipe_list[i];
            can_make_recipe_number+=1;
        } else{
            printf("Cannot make %s\n",recipe_list[i]->recipe_name);
        }
    }

    printf("These recipes can be made:\n");
    for(int i=0;i<can_make_recipe_number;i++){
        printf("%s\n",can_make_recipe_list[i]->recipe_name);
    }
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
  //reduce pantry by ingredients in recipe
}

int go_to_store_f(){
  //query user for what ingredients to buy
  //add ingredients to pantry
}

int main(){
  //Loading?
  srand(time(NULL));
  bool exit = false;
  do{

    suggest_meal_f();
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
