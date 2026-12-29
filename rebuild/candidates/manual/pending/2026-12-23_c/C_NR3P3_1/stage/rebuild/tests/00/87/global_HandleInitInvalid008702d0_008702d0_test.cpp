// Behaviour test for 0x008702D0 CThingComponentSet::CEntry::CEntry(), linked with the object that holds the row (the file of 0x00870480): the name gets table position -1, the driver type 0
// and the override flag false; an entry has nine bytes and the constructor writes no other. It works at any address (the entries of an array are packed).
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <new>
class CThingComponentSet { public: class CEntry { public: unsigned char Data[9]; CEntry(); }; };
#pragma comment(linker, "/alternatename:?resize@?$CSmallVector@VCEntry@CThingComponentSet@@$07@@QAEXJABVCEntry@CThingComponentSet@@@Z=_abort")   // called by push_back in that object, not used here
int main()
{
    unsigned char area[32], want[32];
    for (int at = 0; at < 12; ++at) {
        memset(area, 0x5A, sizeof(area)); memset(want, 0x5A, sizeof(want));
        memset(want + at, 0xFF, 4); memset(want + at + 4, 0, 5);
        CThingComponentSet::CEntry* entry = new (area + at) CThingComponentSet::CEntry;
        if ((unsigned char*)entry != area + at || memcmp(area, want, sizeof(area)) != 0) { printf("FAIL at %d\n", at); return 1; }
    }
    printf("HANDLE_INIT_INVALID_PASS\n");
    return 0;
}
