// behaviour test for 0x007E8140 CTCActionUseReadable::OnCreate(), linked against the built member.
// Mangled-name models (PLAN3 S2_SPLIT26S): the row calls the base CTCActionUseBase::OnCreate 0x007EAC10, then
// CDefClassBase::GetSubDef<CReadableDef> 0x007E8200 on the parent thing's base def (its +0x70 CDefPointer<const CThingBaseDef>) into
// PDef (+0x14); both are recording stubs here, and the member is called non-virtually on test storage.
#include <cstdio>
#include <cstring>
template <class T> class CDefPointer { public: T* Object; };
class CDefClassBase { public: template <class T> bool GetSubDef(CDefPointer<const T>* out) const; };
class CThingBaseDef : public CDefClassBase { };
class CReadableDef;
class CThing { public: unsigned char _pad[0x70]; CDefPointer<const CThingBaseDef> PBaseDef; };
class CTCBase { public: virtual void OnCreate(); CThing* ParentThing; bool ToBeRemoved; bool IsInGlobalUpdateTCs; };
class CTCActionUseBase : public CTCBase { public: virtual void OnCreate(); unsigned char _pad0c[8]; };
class CTCActionUseReadable : public CTCActionUseBase { public: virtual void OnCreate(); CDefPointer<const CReadableDef> PDef; };
static const void* g_self = 0; static const void* g_out = 0; static int g_sub = 0, g_base = 0;
template <> bool CDefClassBase::GetSubDef<CReadableDef>(CDefPointer<const CReadableDef>* out) const
{
    if (g_base == 1) { g_self = this; g_out = out; ++g_sub; } return true;
}
void CTCBase::OnCreate() { }
void CTCActionUseBase::OnCreate() { ++g_base; }
int main()
{
    static unsigned char def[8]; CThing thing; std::memset(&thing, 0, sizeof(thing)); thing.PBaseDef.Object = (const CThingBaseDef*)def;
    static unsigned char mem[sizeof(CTCActionUseReadable)]; std::memset(mem, 0, sizeof(mem));
    CTCActionUseReadable* c = (CTCActionUseReadable*)mem; c->ParentThing = &thing;
    c->CTCActionUseReadable::OnCreate();
    bool ok = g_base == 1 && g_sub == 1 && g_self == def && g_out == &c->PDef && (const unsigned char*)&c->PDef - mem == 0x14;
    std::printf(ok ? "PASS_UseReadable_OnCreate\n" : "FAIL_UseReadable_OnCreate\n");
    return ok ? 0 : 1;
}
