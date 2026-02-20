// #include <iostream>
// #include <SDL.h>
// #include <cmath>
//
// using namespace std;
//
// int main(int argc, char *argv[])
// {
//     int n=4;
//     int h=300;
//     int d=60;
//     int X,Y,x2,y2;
//     // int n,h,d,X,Y;
//     // int x,yX,Y;
//     // int v1,v2;
//     // cin>>n>>h>>d;
//     double rad=(d*3.14)/180;
//
//     if (SDL_Init(SDL_INIT_VIDEO) < 0) {
//         std::cout << ":خطا" << SDL_GetError() << std::endl;
//         return 1;
//     }
//     SDL_Window* win = SDL_CreateWindow("بازتاب نور",
//                                           SDL_WINDOWPOS_CENTERED,
//                                           SDL_WINDOWPOS_CENTERED,
//                                           800, 600,
//                                           SDL_WINDOW_SHOWN);
//
//     if (win == nullptr) {
//         std::cout << "خطا: " << SDL_GetError() << std::endl;
//         SDL_Quit();
//         return 1;
//     }
//
//     SDL_Renderer* ren = SDL_CreateRenderer(win, -1, SDL_RENDERER_ACCELERATED);
//
//     SDL_SetRenderDrawColor(ren, 255, 255, 255, 255);
//     SDL_RenderClear(ren);
//     SDL_SetRenderDrawColor(ren, 255, 0, 0, 255);
//
//     int x=790,y=600-h;
//     double v1= (-cos(rad)) * 1.5;
//     double v2= (-sin(rad)) * 1.5;
//
//      X = x;
//      Y = y;
//
//     for (int i=0;i<n;i++)
//         {
//          x2 = X;
//          y2 = Y;
//         while ((x2>1)&&(x2<799)&&(y2>1)&&(y2<599)){x2 += v1;y2 += v2;}
//
//         SDL_RenderDrawLine(ren, X, Y, x2, y2);
//         SDL_RenderPresent(ren);
//         SDL_Delay(500);
//
//         X =x2;
//         Y =y2;
//         // x2 = X;
//         // y2 = Y;
//
//         if ((X<=1)||(X>=799)){v1 = -v1;}
//         if ((Y<=1)||(Y>=599)){v2 = -v2;}
//         }
//     SDL_RenderPresent(ren);
//
//     bool quit = false;
//     SDL_Event e;
//     while (!quit) {
//         while (SDL_PollEvent(&e)) {
//             if (e.type == SDL_QUIT) {
//                 quit = true;
//             }
//         }
//         SDL_Delay(10);
//     }
//
//     SDL_DestroyRenderer(ren);
//     SDL_DestroyWindow(win);
//     SDL_Quit();
//
//     return 0;
// }
//
#include <iostream>
#include <SDL.h>
#include <cmath>

using namespace std;

int main(int argc, char *argv[])
{
    int n = 5;        // تعداد بازتاب‌ها
    int h = 300;      // ارتفاع ورودی
    int d = 85;       // زاویه

    double rad = (d * 3.14159) / 180;

    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        cout << "خطا: " << SDL_GetError() << endl;
        return 1;
    }

    SDL_Window* win = SDL_CreateWindow("بازتاب نور",
                                       SDL_WINDOWPOS_CENTERED,
                                       SDL_WINDOWPOS_CENTERED,
                                       800, 600,
                                       SDL_WINDOW_SHOWN);
    if (win == nullptr) {
        cout << "خطا: " << SDL_GetError() << endl;
        SDL_Quit();
        return 1;
    }

    SDL_Renderer* ren = SDL_CreateRenderer(win, -1, SDL_RENDERER_ACCELERATED);

    // نقطه شروع (راست صفحه)
    int startX = 790;
    int startY = 600 - h;

    // سرعت حرکت
    double vx = -cos(rad) * 3;
    double vy = -sin(rad) * 3;

    // نقطه فعلی
    int currentX = startX;
    int currentY = startY;

    // رنگ پس‌زمینه
    SDL_SetRenderDrawColor(ren, 255, 255, 255, 255);
    SDL_RenderClear(ren);
    SDL_SetRenderDrawColor(ren, 255, 0, 0, 255);

    for (int i = 0; i < n; i++) {
        int nextX = currentX;
        int nextY = currentY;

        // حرکت تا برخورد به دیوار
        while (true) {
            nextX += vx;
            nextY += vy;

            if (nextX <= 1 || nextX >= 799 || nextY <= 1 || nextY >= 599) {
                break;
            }
        }

        // رسم خط از نقطه فعلی تا نقطه برخورد
        SDL_RenderDrawLine(ren, currentX, currentY, nextX, nextY);
        SDL_RenderPresent(ren);
        SDL_Delay(500);

        // به‌روزرسانی نقطه فعلی
        currentX = nextX;
        currentY = nextY;

        // تغییر جهت
        if (currentX <= 1 || currentX >= 799) vx = -vx;
        if (currentY <= 1 || currentY >= 599) vy = -vy;
    }

    // نگه داشتن آخرین حالت
    SDL_RenderPresent(ren);

    bool quit = false;
    SDL_Event e;
    while (!quit) {
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_QUIT)
                quit = true;
        }
        SDL_Delay(10);
    }

    SDL_DestroyRenderer(ren);
    SDL_DestroyWindow(win);
    SDL_Quit();

    return 0;
}