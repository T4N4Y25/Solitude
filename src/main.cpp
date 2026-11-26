#include <iostream>
#include "Scene.h"
#include <memory>

using namespace std;

int main(){
    auto screen_ptr = make_unique<Scene>(GetScreenWidth(), GetScreenHeight(), 60, GetColor(0x131919));
    screen_ptr->CreateWindow();

    while(screen_ptr -> Open() && !screen_ptr->ShouldClose()){
        BeginDrawing();
            ClearBackground(screen_ptr->getColour());
        EndDrawing();
    }
    return 0;
}