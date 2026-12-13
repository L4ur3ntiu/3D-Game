#include "raylib.h"
#include <stdlib.h>
#include <math.h>

void CopaciRandom(Vector3 copaci[15]){
    for(int i=0;i<15;i++)
    {
        copaci[i].x=(float)GetRandomValue(-20, 20);
        copaci[i].y=0.0f;
        copaci[i].z=(float)GetRandomValue(-20, 20);
        if(i>0){
            if((copaci[i-1].x==copaci[i].x && copaci[i-1].z==copaci[i].z) ||
               (fabsf(copaci[i-1].x-copaci[i].x)<2.0f &&
                fabsf(copaci[i-1].z-copaci[i].z)<2.0f)) {
                copaci[i].x=(float)GetRandomValue(-20, 20);
                copaci[i].z=(float)GetRandomValue(-20, 20);
            }
        }
    }
}

int main(void) {
    InitWindow(1600, 1000, "First Person 3D - WASD");
    DisableCursor(); 
    SetTargetFPS(120);

    Camera3D camera = { 0 };
    camera.position = (Vector3){ 0.0f, 1.5f, 5.0f };
    camera.target   = (Vector3){ 0.0f, 1.5f, 0.0f };
    camera.up       = (Vector3){ 0.0f, 1.0f, 0.0f };

    camera.projection = CAMERA_PERSPECTIVE;

    Vector3 cubPos = { 0.0f, 1.0f, -5.0f };

    Vector3 copaci[15] = {0};
    CopaciRandom(copaci);

    Vector3 defaultCameraPosition = camera.position;
    Vector3 defaultCameraTarget = camera.target;

    float limit = 24.0f;
    float fallSpeed = 0.0f;
    int isDead = 0;

    // Textura si modelul solului (create o singura data)
    Texture2D texIarba = LoadTexture("assets/grassq.png");
    SetTextureWrap(texIarba, TEXTURE_WRAP_REPEAT);
    GenTextureMipmaps(&texIarba);
    SetTextureFilter(texIarba, TEXTURE_FILTER_ANISOTROPIC_16X);

    Mesh meshSol = GenMeshPlane(50.0f, 50.0f, 1, 1);
    for (int i = 0; i < meshSol.vertexCount * 2; i++) {
        meshSol.texcoords[i] *= 50.0f;
    }

    Model modelSol = LoadModelFromMesh(meshSol);
    modelSol.materials[0].maps[MATERIAL_MAP_DIFFUSE].texture = texIarba;

    // Cronometru pentru leganatul camerei (view bobbing)
    float bobTimer = 0.0f;

    while (!WindowShouldClose()) {
        camera.fovy = 60.0f;
        if(isDead == 0){
            Vector3 lastCameraPosition = camera.position;
            Vector3 lastCameraTarget = camera.target;
            
            UpdateCamera(&camera, CAMERA_FIRST_PERSON);
            if (camera.position.x > limit || camera.position.x < -limit ||
                camera.position.z > limit || camera.position.z < -limit) {
                fallSpeed += 20.0f * GetFrameTime();
                camera.position.y -= fallSpeed * GetFrameTime();
                camera.target.y -= fallSpeed * GetFrameTime();
                if(camera.position.y < -20.0f) {
                    fallSpeed = 0.0f;
                    isDead = 1;
                }
            } 
            // View bobbing cand te misti pe pamant
            else if (IsKeyDown(KEY_W) || IsKeyDown(KEY_S) || IsKeyDown(KEY_A) || IsKeyDown(KEY_D)) {
                bobTimer += GetFrameTime() * (IsKeyDown(KEY_LEFT_SHIFT) ? 14.0f : 9.0f);
                float dif = (1.5f + sinf(bobTimer) * 0.06f) - camera.position.y;
                camera.position.y += dif;
                camera.target.y   += dif;
            }

            if(IsKeyDown(KEY_LEFT_SHIFT) && IsKeyDown(KEY_W)) {
                // Directia salvata inainte de miscare ca sa nu se roteasca camera
                float dirX = camera.target.x - camera.position.x;
                float dirZ = camera.target.z - camera.position.z;
                camera.position.x += dirX * 0.5f * GetFrameTime();
                camera.position.z += dirZ * 0.5f * GetFrameTime();
                camera.target.x   += dirX * 0.5f * GetFrameTime();
                camera.target.z   += dirZ * 0.5f * GetFrameTime();

                camera.fovy = 65.0f;
            }

            for(int i=0;i<15;i++)
            {
                if(fabsf(camera.position.x-copaci[i].x)<0.8f &&
                   fabsf(camera.position.z-copaci[i].z)<0.8f){
                    if(fabsf(lastCameraPosition.x-copaci[i].x)>=0.8f){
                        camera.position.x = lastCameraPosition.x;
                        camera.target.x = lastCameraTarget.x;   
                    }
                    if(fabsf(lastCameraPosition.z-copaci[i].z)>=0.8f){
                        camera.position.z = lastCameraPosition.z;
                        camera.target.z = lastCameraTarget.z;
                    }
                }
            }
        }

        BeginDrawing();
            ClearBackground(SKYBLUE);
            DrawFPS(10,40);

            BeginMode3D(camera);
                // Desenarea solului texturat
                DrawModel(modelSol, (Vector3){ 0.0f, 0.0f, 0.0f }, 1.0f, WHITE);

                for(int i=0;i<15;i++)
                {
                    DrawCylinder((Vector3){ copaci[i].x, 0.0f, copaci[i].z },
                                 0.25f, 0.4f, 5.0f, 8, BROWN);  
                    DrawSphere((Vector3){ copaci[i].x, 5.0f, copaci[i].z },
                               2.0f, DARKGREEN);                
                }

                DrawCube(cubPos, 2.0f, 2.0f, 2.0f, GOLD);
                DrawCubeWires(cubPos, 2.0f, 2.0f, 2.0f, ORANGE);
            EndMode3D();

            if(isDead == 1){
                DrawText("You died. Press R to Restart", 100, 100, 80, RED);
                if(IsKeyPressed(KEY_R)){
                    camera.position = defaultCameraPosition;
                    camera.target = defaultCameraTarget;
                    isDead = 0;
                }
            }

            DrawText("WASD - Miscare | Mouse - Privire | ESC - Iesire", 20, 20, 20, DARKGRAY);
            DrawText(TextFormat("x: %.1f, y: %.1f, z: %.1f",
                camera.position.x,
                camera.position.y,
                camera.position.z), 20, 60, 30, DARKGRAY);
        EndDrawing();
    }

    // Eliberarea memoriei la inchidere
    UnloadModel(modelSol);
    UnloadTexture(texIarba);
    CloseWindow();
    return 0;
}