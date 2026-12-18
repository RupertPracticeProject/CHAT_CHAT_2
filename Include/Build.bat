@echo off
if not defined tmpbk ( set "tmpbk=%TMP%" )
if not exist Tmp\ ( mkdir Tmp )
set "TMP=Tmp"
if not defined pathbk ( set "pathbk=%PATH%" )
set "PATH=C:\msys64\ucrt64\bin;%PATH%";


@rem    輸出功能

g++ -c Say.cpp
ar rcs libSay.a Say.o






set "TMP=%tmpbk%"
set "PATH=%pathbk%"