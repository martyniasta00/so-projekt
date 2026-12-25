#pragma once
#include <cstdio>
#include <cstdlib>

// Wypisuje komunikat bledu systemowego (errno) i konczy proces
inline void blad(const char *msg) 
{
    perror(msg);
    exit(1);
}