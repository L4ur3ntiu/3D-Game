#include "raylib.h"
#include <stdlib.h>
#include <math.h>
void CopaciRandom(Vector3 copaci[15]){
    for(int i=0;i<15;i++)
                {
                    copaci[i].x=(float)GetRandomValue(-20.0f,20.0f);
                    copaci[i].y=0.0f;
                    copaci[i].z=(float)GetRandomValue(-20.0f,20.0f);
                    if(i>0){
                        if((copaci[i-1].x==copaci[i].x &&copaci[i-1].z==copaci[i].z)||
                            (fabs(copaci[i-1].x-copaci[i].x)<2.0f&&
                            fabs(copaci[i-1].z-copaci[i].z)<2.0f)) {
                            copaci[i].x=(float)GetRandomValue(-20.0f,20.0f);
                            copaci[i].z=(float)GetRandomValue(-20.0f,20.0f);
                        }
                    }
                }
}

int main(void) {
    InitWindow(1600, 1000, "First Person 3D - WASD");
    DisableCursor(); 
    SetTargetFPS(60);

    Camera3D camera = { 0 };
    camera.position = (Vector3){ 0.0f, 1.5f, 5.0f };
    camera.target   = (Vector3){ 0.0f, 1.5f, 0.0f };
    camera.up       = (Vector3){ 0.0f, 1.0f, 0.0f };
    camera.fovy     = 60.0f;
    camera.projection = CAMERA_PERSPECTIVE;

    Vector3 cubPos = { 0.0f, 1.0f, -5.0f };

    Vector3 copaci[15] = {0};
    CopaciRandom(copaci);

    

    float limit = 24.0f;
    while (!WindowShouldClose()) {
        

        Vector3 oldPos = camera.position;
        Vector3 oldTarget = camera.target;
        UpdateCamera(&camera, CAMERA_FIRST_PERSON);
        if(camera.position.x > limit || camera.position.x < -limit || camera.position.z >limit||camera.position.z < -limit)
        {
            camera.position.x = oldPos.x;
            camera.position.z = oldPos.z;
            camera.target.x = oldTarget.x;
            camera.target.z = oldTarget.z;
        }
        

        

        BeginDrawing();
            ClearBackground(SKYBLUE);
            DrawFPS(10,40);

            BeginMode3D(camera);
                DrawPlane((Vector3){0.0f, 0.0f, 0.0f}, (Vector2){50.0f, 50.0f}, DARKGREEN); // Deseneaza un plan verde
                for(int i=0;i<15;i++)
                {
                    DrawCube(copaci[i], 1.0f, 5.0f, 1.0f, BROWN);
                    DrawCubeWires(copaci[i], 1.0f, 5.0f, 1.0f, DARKBROWN);
                }

                DrawCube(cubPos, 2.0f, 2.0f, 2.0f, GOLD);
                DrawCubeWires(cubPos, 2.0f, 2.0f, 2.0f, ORANGE);
            EndMode3D();

            DrawText("WASD - Miscare | Mouse - Privire | ESC - Iesire", 20, 20, 20, DARKGRAY);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}