// Standalone behaviour test for CThingCreatureBase::SetUpdateMovementVectorThisFrame @ 0x00661ea0 (agent BEH31 port): drives the row's
// ?SetUpdateMovementVectorThisFrame@CThingCreatureBase@@QAEX_N@Z on a flat 0x200-byte creature and checks that only bit 1 of the +0x15D
// flag byte follows the argument (every other bit of that byte and its neighbours unchanged). Prints the registered PassPattern.
#include <stdio.h>

class CThingCreatureBase {
public:
    void SetUpdateMovementVectorThisFrame(bool);
};

int main(void)
{
    static unsigned char thing[0x200];
    CThingCreatureBase* creature = (CThingCreatureBase*)thing;
    int fails = 0;
    thing[0x15c] = 0x5a; thing[0x15e] = 0xa5;
    thing[0x15d] = 0xfd;
    creature->SetUpdateMovementVectorThisFrame(true);
    if (thing[0x15d] != 0xff) { printf("F1 %02x\n", thing[0x15d]); fails++; }
    creature->SetUpdateMovementVectorThisFrame(false);
    if (thing[0x15d] != 0xfd) { printf("F2 %02x\n", thing[0x15d]); fails++; }
    thing[0x15d] = 0x00;
    creature->SetUpdateMovementVectorThisFrame(true);
    if (thing[0x15d] != 0x02) { printf("F3 %02x\n", thing[0x15d]); fails++; }
    creature->SetUpdateMovementVectorThisFrame(true);
    if (thing[0x15d] != 0x02) { printf("F4 %02x\n", thing[0x15d]); fails++; }
    creature->SetUpdateMovementVectorThisFrame(false);
    if (thing[0x15d] != 0x00) { printf("F5 %02x\n", thing[0x15d]); fails++; }
    if (thing[0x15c] != 0x5a || thing[0x15e] != 0xa5) { printf("F6 neighbours\n"); fails++; }
    if (fails == 0) printf("PERSIST_OK\n");
    return fails;
}
