// 程序入口

#if defined(_WIN32)
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

#include "App.h"

using namespace std;

int main()
{
#if defined(_WIN32)

    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    App app;
    return app.run();
}
