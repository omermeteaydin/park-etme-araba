/*******************************************************************************************
 *
 *   raylib game template
 *
 *   <Game title>
 *   <Game description>
 *
 *   This game has been created using raylib (www.raylib.com)
 *   raylib is licensed under an unmodified zlib/libpng license (View raylib.h for details)
 *
 *   Copyright (c) 2021 Ramon Santamaria (@raysan5)
 *
 ********************************************************************************************/
#include <iostream>
#include "raylib.h"
#include <cmath>
#define BACKGROUNDCOLOR \
    (Color){143, 134, 120}
// #define CARCOLOR (Color) RED
#define ROTATIONSPEED 150
using namespace std;
void bitisEkrani(float *carX, float *carY, int *carWidth, int *carHeight, float *carSpeed);
int main()
{
    const int width = 1600;
    const int height = 900;
    // hghfghfhghj
    InitWindow(width, height, "Araba Park Etme");
    // InitAudioDevice();
    //  SetTargetFPS(60); yavaslatiyor 22.30

    Image carImage = LoadImage("araba_animasyon/PNG/Car_3_Main_Positions/Car_3_01.png");
    ImageRotateCW(&carImage); // CW=Clockwise saat yonunde 90 derece dondurme o yuzden dikey duruyor konteynirlar
    Texture2D carTexture = LoadTextureFromImage(carImage);

    Image container = LoadImage("obstacles/PNG/Decor_Items/Container_C.png");
    ImageRotateCW(&container);
    Texture2D containerTexture = LoadTextureFromImage(container);
    // cout << sizeof(containerTexture) << endl;

    Image container2 = LoadImage("obstacles/PNG/Decor_Items/Container_D.png");
    ImageRotateCCW(&container2);
    Texture2D containerTexture2 = LoadTextureFromImage(container2);

    Rectangle carTextureRect = {
        // drawtexturepro'nun source'u
        .x = 0,
        .y = 0,
        .width = carTexture.width,
        .height = carTexture.height,
    };
    /*Rectangle containerTextureRef = {
        .x = 0,
        .y = 0,
        .width = containerTexture.width,
        .height = containerTexture.height}; */

    int carWidth = 50;
    int carHeight = 80;
    float carX = width / 2 - carWidth / 2;
    float carY = height / 2 - carHeight / 2;
    float carSpeed = 0;
    float carMaxSpeed = 2;
    int carDirection = -1; //-1 yukarı 1 aşağı
    float carRotation = -180;
    while (!WindowShouldClose())
    {

        float deltaTime = GetFrameTime(); // Fps önemi olmadan aynı hızda gitmesini sagliyor
        BeginDrawing();
        ClearBackground(BACKGROUNDCOLOR);

        if (IsKeyDown(KEY_UP))
        {
            carDirection = -1;
            carSpeed += 0.5 * deltaTime;
            if (carSpeed > carMaxSpeed)
            {
                carSpeed = carMaxSpeed;
            }
        }
        else if (IsKeyDown(KEY_DOWN))
        {
            carDirection = 1;
            carSpeed -= 0.5 * deltaTime;
            if (carSpeed > carMaxSpeed)
            {
                carSpeed = carMaxSpeed;
            }
        }
        else
        {
            carSpeed += 0.5 * deltaTime * carDirection;
            if (carDirection == -1 && carSpeed < 0)
            {
                carSpeed = 0;
            }
            else if (carDirection == 1 && carSpeed > 0)
            {
                carSpeed = 0;
            }
        }
        if (carSpeed > 0 || carSpeed < 0) // hareket etmeden donmesini engellemek icin
        {
            if (IsKeyDown(KEY_LEFT))
            {
                carRotation -= ROTATIONSPEED * deltaTime;
            }
            else if (IsKeyDown(KEY_RIGHT))
            {
                carRotation += ROTATIONSPEED * deltaTime;
            }
        }

        if (carRotation >= 360)
        {
            carRotation = 0;
        }

        float radians = PI * carRotation / 180; // radins=π*degrees/180 //RAD2DEG de kullanabilirdik
        float xMove = carSpeed * cosf(radians);
        float yMove = carSpeed * sinf(radians);

        carX += xMove;
        carY += yMove;
        Rectangle carRec = {
            .x = carX,
            .y = carY,
            .width = carHeight,
            .height = carWidth,
        };

        Vector2 carOrigin = {
            .x = carWidth / 2,
            .y = carHeight / 2,
        };
        Color parkingColor = RED;

        DrawRectangle(30, 30, 50, 80, parkingColor);
        DrawTexture(containerTexture, 120, 366, WHITE); // 1.konteynir
        DrawTexture(containerTexture2, 120, 10, WHITE); // 2.konteynir
        DrawTexturePro(carTexture, carTextureRect, carRec, carOrigin, carRotation, WHITE);
        float centerX = 10;
        float centerY = 10;
        int radius = 25;
        Color circle = RED;

        // DrawCircleV(carOrigin, radius, RED);
        DrawCircle(centerX, centerY, radius, RED);
        //   DrawTexturePro(containerTexture, containerTextureRef, {256, 256}, {30, 266}, (float)carRotation, WHITE);
        //    DrawRectanglePro(carRec, carOrigin, carRotation, CARCOLOR);
        //     DrawRectangle(carX, carY, carWidth, carHeight, CARCOLOR); // 50 ve 80 pixel cinsinden
        if (CheckCollisionRecs({carRec.x, carRec.y, (float)carWidth, (float)carHeight}, {120, 366, 256, 256}))
        {
            bitisEkrani(&carX, &carY, &carWidth, &carHeight, &carSpeed);
            // carX = carRec.x;
            // carY = carRec.y;
            // carX = width / 2;
            // carY = height / 2;
            // carSpeed = 0;
        }

        if (CheckCollisionRecs({carRec.x, carRec.y, (float)carWidth, (float)carHeight}, {30, 30, 50, 80})) // 30 30 park pozisyonunun  koordinatı
        {
            DrawText("Tebrikler! Arabayi Basarili Bir Sekilde Park Ettiniz.", width / 2, height / 2, 30, WHITE);
        }

        EndDrawing();
    }
    CloseWindow();
    return 0;
}

void bitisEkrani(float *carX, float *carY, int *carWidth, int *carHeight, float *carSpeed)
{
    //*carX = 0;
    //*carY = 0;
    //*carWidth = 0;
    //*carHeight = 0;
    *carSpeed = 0;
    // DrawCircle()
    DrawRectangle(400, 400, 300, 50, BLACK);
    DrawText("Kaza Yaptiniz!!!", 400, 400, 30, WHITE);
    // DrawText("")
}