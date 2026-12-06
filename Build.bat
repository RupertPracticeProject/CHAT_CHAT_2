@echo off
if not defined tmpbk ( set "tmpbk=%TMP%" )
if not exist Tmp\ ( mkdir Tmp )
set "TMP=Tmp"
if not defined pathbk ( set "pathbk=%PATH%" )
set "PATH=C:\msys64\ucrt64\bin;%PATH%";
if exist Server.exe ( del Server.exe )
g++ -o Server.exe Server.cpp -static -static-libgcc -static-libstdc++ -lmsimg32 -lgdi32 -lgdiplus -lws2_32 -lwinmm -ldwmapi -lodbc32
if exist Client.exe ( del Client.exe )
g++ -o Client.exe Client.cpp -static -static-libgcc -static-libstdc++ -lmsimg32 -lgdi32 -lgdiplus -lws2_32 -lwinmm -ldwmapi -lodbc32
set "TMP=%tmpbk%"
set "PATH=%pathbk%"