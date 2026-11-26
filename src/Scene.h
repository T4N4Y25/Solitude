#include <raylib.h>


class Scene {
    public:
        Scene(int width = 800, int height = 800, int target = 60, Color dColour = BLACK): 
        screenWidth{width}, 
        screenHeight{height}, 
        FPS{target}, 
        colour{dColour}
        {}

        void CreateWindow(){
            if(!Open()){
            InitWindow(screenWidth, screenHeight, "Scene");
            SetTargetFPS(FPS);
            }
        }

        bool Open(){
            return IsWindowReady();
        }

        void Close(){
            if(Open()){
                CloseWindow();
            }
        }

        bool ShouldClose(){
            return WindowShouldClose();
        }

        Color getColour(){return colour;}

        ~Scene(){Close();}
    private:
        int screenWidth;
        int screenHeight;
        int FPS;
        Color colour;
};