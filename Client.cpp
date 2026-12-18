#define UNICODE
#include <Windows.h>
#include <thread>
#include <Gdiplus.h>
#include <chrono>
#include <Say.hpp>

using namespace std;
using namespace Gdiplus;
using namespace std::chrono;


/*
    env var start
*/

namespace env
{
    const int connectionMax = 500;
    const int buffSize = 1000;
}



/*
    env var end
*/


int main()
{
    Say(L"Client 啟動...\r\n");
    WSADATA data = {0};
    auto version = MAKEWORD(2,2);
    if(WSAStartup(version, &data)!=0)
    {
        Say(L"WSA Start up 有問題");
        WSACleanup();
        return 0;
    }
    
    SOCKET soc = socket(AF_INET, SOCK_STREAM, 0);
    if(soc == INVALID_SOCKET)
    {
        Say(L"socket up 有問題");
        closesocket(soc);
        WSACleanup();        
        return 0;
    }
    
    sockaddr_in addr = {0};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(5500);
    addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    
    if(connect(soc, reinterpret_cast<SOCKADDR*>(&addr), sizeof(addr)) != 0)
    {
        Say(L"socket bind 有問題");
        closesocket(soc);
        WSACleanup();        
        return 0;
    }    
    
    
    wchar_t buffer[100];
    
    
    recv(soc, (char*)buffer, 100, 0);
    
    
    
    Say(wstring(buffer));         
    
    Say(L"Client 結束...\r\n");         
    system("pause");
    return 0;
}