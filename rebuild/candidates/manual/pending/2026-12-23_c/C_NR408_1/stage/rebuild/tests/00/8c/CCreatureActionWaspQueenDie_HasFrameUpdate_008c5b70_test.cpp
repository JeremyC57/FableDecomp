// Test for 0x008C5B70 CCreatureAction_WaspQueenDie::HasFrameUpdate() const: the function under test comes from the object of its row, here it is only declared.
// It answers true and does not touch the object.
#include <stdio.h>
#include <string.h>
class CCreatureAction_WaspQueenDie { public: virtual bool HasFrameUpdate() const; };   // the row
int main()
{
    unsigned char raw[256], was[256];
    memset(raw, 0, sizeof raw); memset(was, 0, sizeof was);
    const CCreatureAction_WaspQueenDie* action = (const CCreatureAction_WaspQueenDie*)raw;
    bool ok = action->CCreatureAction_WaspQueenDie::HasFrameUpdate() == true;
    ok = ok && memcmp(raw, was, sizeof raw) == 0;
    if (!ok) { puts("RB_8c5b70 FAIL"); return 1; }
    puts("RB_8c5b70_OK");
    return 0;
}
