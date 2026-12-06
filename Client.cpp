#define UNICODE
#include <Windows.h>
#include <fcntl.h>
#include <iostream>
#include <string>
#include <io.h>
#include <thread>
#include <Gdiplus.h>
#include <chrono>

using namespace std;
using namespace Gdiplus;
using namespace std::chrono;

void Say(wstring str)
{
    system("chcp 65001");
    _setmode(_fileno(stdin), _O_U8TEXT);
    _setmode(_fileno(stdout), _O_U8TEXT);
    HANDLE hOutput = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD dw;
    WriteConsole(
        hOutput,
        str.c_str(),
        wcslen(str.c_str()),
        &dw,
        NULL
    );
}

int main()
{
    Say(L"哈哈");   
    return 0;
}