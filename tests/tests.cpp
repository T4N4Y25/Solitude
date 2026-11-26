#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"
#include <raylib.h>
#include <memory>
#include "Scene.h"

using namespace std;
TEST_CASE("Window can open with CMAKE"){
    auto width = GetScreenWidth();
    auto height = GetScreenHeight();

    InitWindow(width, height, "TestWindow");
    SetTargetFPS(60);

    CHECK(IsWindowReady() == true);
    CloseWindow();
    CHECK_FALSE(IsWindowReady() == true);
}

TEST_CASE("A scene window is created"){
    auto scene_ptr = make_unique<Scene>();
    scene_ptr -> CreateWindow();
    CHECK(scene_ptr -> Open() == true);
    scene_ptr -> Close();
    CHECK(scene_ptr->Open() == false);
}