#include <iostream>
#include <windows.h>
#include <cassert>
#include "../include/ring_buffer.h"

const int N = 1000000;
LockFreeRingBuffer<int> buffer(1024);

DWORD WINAPI producerFunc(LPVOID)
{
    for (int i = 0; i < N;)
    {
        if (buffer.push(i))
            ++i;
        else
            Sleep(0);
    }
    return 0;
}

DWORD WINAPI consumerFunc(LPVOID)
{
    int expected = 0, value;

    while (expected < N)
    {
        if (buffer.pop(value))
        {
            assert(value == expected);
            expected++;
        }
        else
        {
            Sleep(0);
        }
    }
    return 0;
}

int main()
{
    HANDLE p = CreateThread(NULL, 0, producerFunc, NULL, 0, NULL);
    HANDLE c = CreateThread(NULL, 0, consumerFunc, NULL, 0, NULL);

    WaitForSingleObject(p, INFINITE);
    WaitForSingleObject(c, INFINITE);

    std::cout << "Test passed\n";
    return 0;
}