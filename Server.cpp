#define UNICODE
#include <winsock2.h>
#include <Windows.h>
#include <Say.hpp>
#include <thread>
#include <Gdiplus.h>
#include <chrono>

using namespace std;
using namespace Gdiplus;
using namespace std::chrono;

int main()
{
    Say(L"Server 啟動...\r\n");
    WSADATA data = {0};
    auto version = MAKEWORD(2,2);
    if(WSAStartup(version, &data)!=0)
    {
        Say(L"WSA Start up 有問題");
        WSACleanup();
        return 0;
    }
    Say(L"Server 結束...\r\n");      
    return 0;
}