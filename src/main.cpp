#include <iostream>
#include <windows.h>
#include "../include/ring_buffer.h"

LockFreeRingBuffer<int> buffer(1024);
const int N = 50;

// Producer
DWORD WINAPI producerFunc(LPVOID)
{
    for (int i = 0; i < N;)
    {
        if (buffer.push(i))
        {
            ++i;
        }
        else
        {
            Sleep(0); // backoff
        }
    }
    return 0;
}

// Consumer
DWORD WINAPI consumerFunc(LPVOID)
{
    int value;
    int count = 0;

    while (count < N)
    {
        if (buffer.pop(value))
        {
            std::cout << value << "\n";
            ++count;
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
    HANDLE producer = CreateThread(NULL, 0, producerFunc, NULL, 0, NULL);
    HANDLE consumer = CreateThread(NULL, 0, consumerFunc, NULL, 0, NULL);

    WaitForSingleObject(producer, INFINITE);
    WaitForSingleObject(consumer, INFINITE);

    CloseHandle(producer);
    CloseHandle(consumer);

    std::cout << "\nDone\n";
    return 0;
}