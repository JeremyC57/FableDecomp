#include <stdio.h>
#define FABLE_DUAL_PATH_TEST
#include "engine/GFROR13.h"
long __fastcall GFROR13(unsigned long);
int main() {
    unsigned long state=37;
    for (int i=0; i<65536; ++i) {
        state=state*1664525u+1013904223u;
        unsigned long expected=(state>>13)|(state<<19);
        if (static_cast<unsigned long>(GFROR13(state))!=expected ||
            fable_portable::GFRotateRight13(state)!=expected) return 1;
    }
    puts("00497890_TEST PASS");
    return 0;
}
