// Links the row object: CGameScriptInterface::SetTrapAsActive switches the trap component (kind 0x7d) of the script thing's thing on or off.
#include <stdio.h>
#include <string.h>
struct Component { unsigned long words[8]; };
struct Entry { long kind; void* component; };
struct Thing {                                            // flags of the components at +0x20, their sorted map at +0x44
    unsigned long words[128]; Entry entries[4];
    void Init(long kind, void* component, void* other)
    {
        memset(this, 0, sizeof *this);
        entries[0].kind = kind - 1; entries[0].component = other; entries[1].kind = kind; entries[1].component = component; entries[2].kind = kind + 1; entries[2].component = other;
        words[17] = (unsigned long)entries; words[18] = (unsigned long)(entries + 3); words[19] = (unsigned long)(entries + 4);
        words[8 + (kind >> 5)] |= 1UL << (kind & 31); ((unsigned char*)words)[0x91] = 0xFE;           // alive: bit 0 is clear
    }
    void Drop(long kind) { words[8 + (kind >> 5)] = ~(1UL << (kind & 31)); }    // every component of the word but this one
    void Past(void* component) { entries[1].kind += 2; entries[2].kind += 2; entries[3].kind = 0; entries[3].component = component; }     // no entry of the kind: the end of the map is read
    void Kill() { ((unsigned char*)words)[0x91] |= 1; }
};

class CThing;
class CScriptThing { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual CThing* GetPThing() const; Thing* Item; };
void CScriptThing::v0() {} void CScriptThing::v1() {} void CScriptThing::v2() {} void CScriptThing::v3() {} void CScriptThing::v4() {} void CScriptThing::v5() {}
void CScriptThing::v6() {} void CScriptThing::v7() {} void CScriptThing::v8() {} void CScriptThing::v9() {} void CScriptThing::v10() {} CThing* CScriptThing::GetPThing() const { return (CThing*)Item; }
class CGameScriptInterface { public: virtual void SetTrapAsActive(const CScriptThing& thing, bool active) const; };
class CTCTrapBase { public: void ManualActivate(); void ManualDeactivate(); };
static int g_on, g_off; static const void* g_trap;
void CTCTrapBase::ManualActivate() { ++g_on; g_trap = this; }
void CTCTrapBase::ManualDeactivate() { ++g_off; g_trap = this; }
#define CHECK(x) if (!(x)) { printf("00895130_TEST FAIL line %d\n", __LINE__); return 1; }
int main()
{
    Component trap, other; static Thing thing; thing.Init(0x7d, &trap, &other); unsigned long face[4]; CScriptThing script; script.Item = &thing;
    const CGameScriptInterface* self = (const CGameScriptInterface*)face;
#define SET(on) self->CGameScriptInterface::SetTrapAsActive(script, on);
    SET(true) CHECK(g_on == 1 && g_off == 0 && g_trap == &trap)
    g_trap = 0; SET(false) CHECK(g_on == 1 && g_off == 1 && g_trap == &trap)
    thing.Past(&other); SET(true) CHECK(g_on == 2 && g_trap == &other)          // no entry of the kind: the end of the map is read
    thing.Drop(0x7d); SET(true) SET(false) CHECK(g_on == 2 && g_off == 1)
    script.Item = 0; SET(true) SET(false) CHECK(g_on == 2 && g_off == 1)
    printf("00895130_TEST PASS\n");
    return 0;
}
