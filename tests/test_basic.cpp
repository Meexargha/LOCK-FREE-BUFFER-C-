#include <cassert>
#include "../include/ring_buffer.h"

int main()
{
    LockFreeRingBuffer<int> buffer(4);

    assert(buffer.push(1));
    assert(buffer.push(2));

    int x;
    assert(buffer.pop(x) && x == 1);
    assert(buffer.pop(x) && x == 2);

    assert(!buffer.pop(x));

    return 0;
}