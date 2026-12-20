#include <raylib.h>
#include <stdlib.h>
#include <stdio.h>


typedef struct UI_Rect UI_Rect;

struct UI_Rect{

    Rectangle current;
    Rectangle absolute;
    Rectangle min_abs;
    Rectangle max_abs;
    Rectangle percent;

    Rectangle padding;

    Vector2 child_max;
    
    UI_Rect* children;
    size_t child_ammount;
    
};

void DrawUI_Rect(UI_Rect*);
void CalcUI(UI_Rect*);



int main(){


    InitWindow(800, 600, "NewRay");

    UI_Rect bob;
    bob.current = (Rectangle){50,50,100,100};
    bob.absolute = bob.current;


    UI_Rect child1;
    UI_Rect child2;
    UI_Rect child3;

    child1.current = (Rectangle){0,0,150,50};
    child1.absolute = child1.current;
    child1.padding = (Rectangle){4,4,4,4};
    child2.current = (Rectangle){0,100,200,100};
    child2.absolute = child2.current;
    child2.padding = (Rectangle){4,4,4,4};
    child3.current = (Rectangle){0,200,60,100};
    child3.absolute = child3.current;
    child3.padding = (Rectangle){4,4,4,4};

    bob.children = malloc(sizeof(UI_Rect) * 4);

    bob.children[0] = child1;
    bob.children[1] = child2;
    bob.children[2] = child3;
    
    bob.child_ammount = 3;
    
    bob.padding = (Rectangle){4,4,4,4};

     while(!WindowShouldClose()){

        CalcUI(&bob);
        
        if(IsMouseButtonDown(0)){ 
            Vector2 pos = GetMousePosition();
            bob.absolute.x = pos.x;
            bob.absolute.y = pos.y;
        }

        BeginDrawing();

        ClearBackground(RAYWHITE);
        DrawUI_Rect(&bob);
        DrawRectangle(bob.current.x, bob.current.y, 8, 8, BLACK);
        DrawRectangle(bob.current.x, bob.current.y + 108, 8, 8, BLACK);
        DrawRectangle(bob.current.x, bob.current.y + 216, 8, 8, BLACK);


        EndDrawing();

    }

    return 0;

}


void DrawUI_Rect(UI_Rect *elm){
   DrawRectangleRec(elm->current, BLUE);
   int index = 0;
   UI_Rect *current = &elm->children[0];
   while(index < elm->child_ammount){
       index += 1;
       DrawRectangleRec(current->current, RED);
       current = &elm->children[index];

   }
}

void CalcUI(UI_Rect* parent){

    UI_Rect* current = &parent->children[0];
    
    // Set Child Position with offest by Padding
    int index = 0;
    // int accume_x = 0;
    int accume_y = 0;
    current = &parent->children[0];
    UI_Rect* previous = &parent->children[0];
    UI_Rect* next = &parent->children[0];
    UI_Rect* elmZero = &parent->children[0];
    while(index < parent->child_ammount){
        
        if(index + 1 <= parent->child_ammount) next = &parent->children[index + 1];
        else next = &parent->children[0];
        
        if(index - 1 >= 0) previous = &parent->children[index - 1];
        else previous = &parent->children[0];
        
        // if we are at index 0 we ignore except chidlren[0]
        if(index == 0 && parent->child_ammount > 1){
            accume_y += parent->children[index].padding.y + next->padding.y;;
            current->current.x = parent->absolute.x + current->absolute.x + parent->padding.x + parent->children[index].padding.x;
            current->current.y = parent->absolute.y + current->absolute.y + parent->padding.y + parent->children[index].padding.y;
        } 
        else if(index > 0 && index != parent->child_ammount - 1){
            accume_y += previous->padding.y;
            current->current.x = parent->absolute.x + current->absolute.x + parent->padding.x + parent->children[index].padding.x;
            current->current.y = parent->absolute.y + current->absolute.y + parent->padding.y + accume_y;
        }
        else if(index + 1 == parent->child_ammount && index == parent->child_ammount - 1){
            accume_y += previous->padding.y;
            current->current.x = parent->absolute.x + current->absolute.x + parent->padding.x + parent->children[index].padding.x;
            current->current.y = parent->absolute.y + current->absolute.y + parent->padding.y + parent->children[index].padding.y + accume_y;
        }
            
        index += 1;
        current = &parent->children[index];
    }
    
    Vector2 max = (Vector2){0,0};
    
    // Get max width
    index = 0;
    int diff = 0;
    current = &parent->children[0];
    while(index < parent->child_ammount){
        index += 1;
        max.x = max.x > current->current.width + current->absolute.x + current->padding.width ? max.x : current->absolute.width + current->absolute.x + current->padding.width;
        current = &parent->children[index];

    }
    if(diff = max.x - parent->absolute.width > 0) diff = max.x - parent->absolute.width + parent->padding.width;
    parent->current.width = parent->absolute.width + parent->padding.width + parent->padding.x + diff;
    
    // Get max height
    index = 0;
    diff = 0;
    current = &parent->children[0];
    while(index < parent->child_ammount){
        index += 1;
        max.y = max.y > current->absolute.height + current->absolute.y ? max.y : current->absolute.height + current->absolute.y;
        current = &parent->children[index];

    }
     if(diff = max.y - parent->absolute.height > 0) diff = max.y - parent->absolute.height;
    parent->current.height = parent->absolute.height + parent->padding.height + parent->padding.y + diff;
    
    
    
    
    // Set Parent Position by Absolute
    parent->current.x = parent->absolute.x;
    parent->current.y = parent->absolute.y;
    

}
