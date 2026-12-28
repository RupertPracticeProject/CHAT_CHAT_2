#define UNICODE
#define SEND_BUTTON 1001

#include <Windows.h>
#include <thread>
#include <Gdiplus.h>
#include <chrono>
#include <Say.hpp>

using namespace std;
using namespace Gdiplus;
using namespace std::chrono;
SOCKET soc;



LRESULT CALLBACK WndProc(HWND handle, UINT message, WPARAM wparam, LPARAM lparam)
{
    switch(message)
    {
        case WM_DESTROY:
        {
            goto END;
        }
        case WM_COMMAND:
        {
            switch(HIWORD(wparam))
            {
                case BN_CLICKED:
                {
                    switch(LOWORD(wparam))
                    {
                        case SEND_BUTTON:
                        {
                            wchar_t buffer[1000];    
                            recv(soc, (char*)buffer, 1000, 0);
                            Say(wstring(buffer));                        
                            break;                            
                        }                        
                    }
                    break;                    
                }
            }
            break;
        }
    }
    return DefWindowProc(handle, message, wparam, lparam);
    END:
        PostQuitMessage(0);
        return 0;
}


/*
    env var start
*/

namespace env
{
    const int connectionMax = 500;
    const int buffSize = 1000;
    const int defaultWinWidth = 1000;
    const int defaultWinHeight = 500;    
    HFONT hFont = CreateFont(
        defaultWinWidth/40, defaultWinHeight/20,0,
        0,0,0,0,0,
        1,1,1,1,1,
        L"Segoe UI Emoji"
    );
}



/*
    env var end
*/


int main()
{
    WNDCLASS wndClass = {0};
    wndClass.lpszClassName = L"MainFrame";
    wndClass.lpfnWndProc = WndProc;
    wndClass.hbrBackground = (HBRUSH)2;
    wndClass.style = CS_HREDRAW | CS_VREDRAW;
    RegisterClass(&wndClass);    
    HWND baseWin = CreateWindow(
        L"MainFrame",
        L"",
        WS_OVERLAPPED | WS_VISIBLE | WS_SYSMENU,
        CW_USEDEFAULT,
        CW_USEDEFAULT,
        env::defaultWinWidth,
        env::defaultWinHeight,
        NULL,
        NULL,
        NULL,
        NULL
    );
    HWND sendBtn = CreateWindow(
        L"Button",
        L"送出➡️",
        WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON | SS_CENTER,
        (env::defaultWinWidth)/12*10,
        (env::defaultWinHeight)/12*10,
        (env::defaultWinWidth)/7,
        (env::defaultWinHeight)/7,
        baseWin,
        reinterpret_cast<HMENU>(SEND_BUTTON),
        NULL,
        NULL
    );    
    HWND inputTextBox = CreateWindow(
        L"Edit",
        L"",
        WS_CHILD | WS_VISIBLE | ES_MULTILINE | ES_AUTOVSCROLL,
        (env::defaultWinWidth)/12,
        (env::defaultWinHeight)/12*10,
        (env::defaultWinWidth)/10*7,
        (env::defaultWinHeight)/7,
        baseWin,
        NULL,
        NULL,
        NULL
    );    
    SendMessage(sendBtn, WM_SETFONT, (WPARAM)(env::hFont), TRUE);
    SendMessage(inputTextBox, WM_SETFONT, (WPARAM)(env::hFont), TRUE);
    
    
    
    
    Say(L"Client 啟動...\r\n");
    WSADATA data = {0};
    auto version = MAKEWORD(2,2);
    if(WSAStartup(version, &data)!=0)
    {
        Say(L"WSA Start up 有問題");
        WSACleanup();
        return 0;
    }
    
    soc = socket(AF_INET, SOCK_STREAM, 0);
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
    
    
    
    for(MSG msg; GetMessage(&msg, NULL, 0, 0) > 0; TranslateMessage(&msg), DispatchMessage(&msg));
       
    
    Say(L"Client 結束...\r\n");         
    system("pause");
    return 0;
}