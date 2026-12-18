#define UNICODE
#include <winsock2.h>
#include <Windows.h>
#include <Say.hpp>
#include <thread>
#include <Gdiplus.h>
#include <chrono>
#include <map>


using namespace std;
using namespace Gdiplus;
using namespace std::chrono;

/*
    env var start
*/

namespace env{
    const int connectionMax = 500;
    const int buffSize = 1000;
}
/*
    env var end
*/

bool serverUp = true;


wstring ServingFunction(long long int id, SOCKET * socPtr)
{
    
    SOCKET servingSoc = accept(*socPtr, 0, 0);    
    if(servingSoc == INVALID_SOCKET)
    {
        Say(to_wstring(id) + wstring(L" Accept 有問題"));
        WSACleanup();
        closesocket(servingSoc);
        return L"Server function 異常";
    }
    return L"Server function 關閉";   
}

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
    
    if(bind(soc, reinterpret_cast<SOCKADDR*>(&addr), sizeof(addr)) != 0)
    {
        Say(L"socket bind 有問題");
        closesocket(soc);
        WSACleanup();        
        return 0;
    }       
    
    if(listen(soc, 1000) != 0)
    {
        Say(L"socket listen 有問題");
        closesocket(soc);
        WSACleanup();        
        return 0;
    }
    
    /* to be deleted */   
    
    SOCKET servingSoc = accept(soc, 0, 0);   
    
    wchar_t buffer[]=L"我是趙昱普❤️❤️➡️";
    
    Say(to_wstring((int)sizeof(buffer)));
    
    
    send(servingSoc, (char*)(buffer), sizeof(buffer), 0);   
    
    
    
    
    /* to be deleted */   
    
    
    Say(L"Server 結束...\r\n");      
    system("pause");
    return 0;
}   