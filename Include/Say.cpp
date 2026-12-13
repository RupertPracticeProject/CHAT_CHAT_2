#define UNICODE
#include <Windows.h>
#include "Say.hpp"
#include <fcntl.h>
#include <iostream>
#include <string>
#include <io.h>
using namespace std;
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
