// behaviour test for 0x007B2A90 CTCGuard::OnInitialActivate(), linked against the built member.
// Mangled-name models (PLAN3 S2_SPLIT26S): the row calls CDefClassBase::GetSubDef<CGuardDef> 0x007B44E0 on the
// parent thing's base def (its +0x70 CDefPointer<const CThingBaseDef>) into PDef (+0x0C), then the base CTCBase::OnInitialActivate
// 0x00686870; both are recording stubs here, and the virtual member is called non-virtually on test storage.
#include <cstdio>
#include <cstring>
template <class T> class CDefPointer { public: T* Object; };
class CDefClassBase { public: template <class T> bool GetSubDef(CDefPointer<const T>* out) const; };
class CThingBaseDef : public CDefClassBase { };
class CGuardDef;
class CThing { public: unsigned char _pad[0x70]; CDefPointer<const CThingBaseDef> PBaseDef; };
class CTCBase { public: virtual void OnInitialActivate(); CThing* ParentThing; bool ToBeRemoved; bool IsInGlobalUpdateTCs; };
class CTCGuard : public CTCBase {
public:
    virtual void OnInitialActivate();
    CDefPointer<const CGuardDef> PDef;
};
static const void* g_self = 0; static const void* g_out = 0; static int g_sub = 0, g_base = 0;
template <> bool CDefClassBase::GetSubDef<CGuardDef>(CDefPointer<const CGuardDef>* out) const
{
    g_self = this; g_out = out; ++g_sub; return true;
}
void CTCBase::OnInitialActivate() { if (g_sub == 1) ++g_base; }
int main()
{
    static unsigned char def[8]; CThing thing; std::memset(&thing, 0, sizeof(thing)); thing.PBaseDef.Object = (const CThingBaseDef*)def;
    static unsigned char mem[sizeof(CTCGuard)]; std::memset(mem, 0, sizeof(mem));
    CTCGuard* c = (CTCGuard*)mem; c->ParentThing = &thing;
    c->CTCGuard::OnInitialActivate();
    bool ok = g_sub == 1 && g_base == 1 && g_self == def && g_out == &c->PDef && (const unsigned char*)&c->PDef - mem == 0x0c;
    std::printf(ok ? "BUYHOUSE_ONCREATE_OK\n" : "BUYHOUSE_ONCREATE_FAIL\n");
    return ok ? 0 : 1;
}
