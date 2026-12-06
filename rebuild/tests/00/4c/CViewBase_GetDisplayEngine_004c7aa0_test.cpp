// Behaviour test for 0x004C7AA0 CThing::GetWorld: the World reference of the current thing manager (+0x24 in retail).
#include <stdio.h>
class CWorld { public: int Tag; };
class CThingManager { public:
    char Pad[0x24];
    CWorld& World;                                   // +0x24
    CThingManager(CWorld& w) : World(w) { }
    CWorld& GetWorld() { return World; }
};
class CThing { public:
    static CThingManager* PCurrentThingManager;
    static CThingManager* GetPCurrentThingManager() { return PCurrentThingManager; }
    CWorld& GetWorld() { return GetPCurrentThingManager()->GetWorld(); }
};
CThingManager* CThing::PCurrentThingManager = 0;
int main()
{
    CWorld w1, w2; w1.Tag = 1; w2.Tag = 2;
    CThingManager m1(w1), m2(w2); CThing t;
    CThing::PCurrentThingManager = &m1; bool ok = &t.GetWorld() == &w1;
    CThing::PCurrentThingManager = &m2; ok = ok && &t.GetWorld() == &w2 && t.GetWorld().Tag == 2;
    if (!ok) { printf("FAIL_0x004c7aa0\n"); return 1; }
    printf("OK_0x004c7aa0\n");
    return 0;
}
