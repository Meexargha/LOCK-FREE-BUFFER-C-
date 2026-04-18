#include <iostream>
#include <windows.h>
#include <chrono>
#include "../include/ring_buffer.h"

constexpr int NUM_ITEMS = 50000000;

LockFreeRingBuffer<int> buffer(1024 * 1024);

// Producer
DWORD WINAPI producerFunc(LPVOID)
{
    for (int i = 0; i < NUM_ITEMS;)
    {
        if (buffer.push(i))
        {
            ++i;
        }
        else
        {
            Sleep(0);
        }
    }
    return 0;
}

// Consumer
DWORD WINAPI consumerFunc(LPVOID)
{
    int value;
    int count = 0;

    while (count < NUM_ITEMS)
    {
        if (buffer.pop(value))
        {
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
    auto start = std::chrono::high_resolution_clock::now();

    HANDLE producer = CreateThread(NULL, 0, producerFunc, NULL, 0, NULL);
    HANDLE consumer = CreateThread(NULL, 0, consumerFunc, NULL, 0, NULL);

    WaitForSingleObject(producer, INFINITE);
    WaitForSingleObject(consumer, INFINITE);

    auto end = std::chrono::high_resolution_clock::now();

    double seconds = std::chrono::duration<double>(end - start).count();
    double throughput = NUM_ITEMS / seconds / 1e6;

    std::cout << "Time: " << seconds << " sec\n";
    std::cout << "Throughput: " << throughput << " M ops/sec\n";

    return 0;
}