// Behaviour test of 0x006D4D00 CIntelligentPointer<CThingAICreature>::Get, run on the row's own object: it returns what GetPItem of the same pointer returns.
// The object calls CBaseIntelligentPointer::GetPItem; the test defines it and records the object it is called on.
#include <stdio.h>
class CBaseObject { public: int Id; };
class CThingAICreature;
class CBaseIntelligentPointer { public: void* Table; CBaseObject* Item; CBaseObject* GetPItem() const; };
template <class T> class CIntelligentPointer : public CBaseIntelligentPointer { public: T* Get() const; };
static const void* g_on; static int g_calls;
CBaseObject* CBaseIntelligentPointer::GetPItem() const { g_on = this; ++g_calls; return Item; }
int main()
{
    CBaseObject a, b; CIntelligentPointer<CThingAICreature> p[2]; p[0].Table = p[1].Table = 0; p[0].Item = &a; p[1].Item = &b;
    bool ok = (void*)p[0].Get() == &a && g_on == &p[0] && (void*)p[1].Get() == &b && g_on == &p[1];
    p[0].Item = 0; ok = ok && p[0].Get() == 0 && g_on == &p[0] && g_calls == 3 && p[1].Item == &b;
    printf(ok ? "006d4d00_TEST PASS\n" : "006d4d00_TEST FAIL\n"); return !ok;
}
