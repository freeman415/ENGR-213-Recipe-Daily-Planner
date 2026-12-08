#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <stdbool.h>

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
struct recipe recipe2 = {"Food2",{"carrot","egg"},{6,8},2};

void suggest_meal_f(){
    printf("Pantry length: %d\n",pantry.list_length);
    for(int i=0;i<pantry.list_length;i++){
        printf("Pantry contains %d %s\n",pantry.ingredient_count[i],pantry.ingredients[i]);
    }
    printf("Recipe 1 name: %s\n",recipe1.recipe_name);
    for(int i=0;i<recipe1.list_length;i++){
        printf("Recipe1 requires %d %s\n",recipe1.ingredient_count[i],recipe1.ingredients[i]);
    }
    printf("Recipe 2 name: %s\n",recipe2.recipe_name);
    for(int i=0;i<recipe2.list_length;i++){
        printf("Recipe2 requires %d %s\n",recipe2.ingredient_count[i],recipe2.ingredients[i]);
    }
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
