#include <stdio.h>
void* __cdecl operator new(unsigned int, void*);
int main()
{
    unsigned char storage[128];
    for (unsigned i = 0; i < sizeof storage; ++i) {
        void* position = storage + i;
        if (::operator new(sizeof storage - i, position) != position)
            return 1;
    }
    puts("00405c10_TEST PASS");
    return 0;
}
