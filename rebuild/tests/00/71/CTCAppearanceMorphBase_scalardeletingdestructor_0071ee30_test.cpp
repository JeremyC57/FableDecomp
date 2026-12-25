// Behaviour test for 0x0071EE30 CTCAppearanceMorphBase::`scalar deleting destructor': runs the row's own function: ~CTCBase, then operator delete when bit 0 of the flags is set.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <new>
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#include "engine/ETCInterfaceType.h"
#include "fable_string.h"
#include "stlport/fable_map.h"
#include "engine/CTCBase.h"
class CTCAppearanceMorphBase : public CTCBase { public:            // declared only: the constructor and the class table come from the row's object
    CTCAppearanceMorphBase(CThing& thing);
    class CMeshMorphSet;
    virtual ETCInterfaceType GetInterfaceType() const;
protected:
    virtual void DoMorphUpdate();
public:
    virtual CTCAppearanceMorphBase::CMeshMorphSet* GetMeshTextureMorphs() const = 0;
};
#define FABLE_RETAIL_CCOUNTEDPOINTER_RESET_DECL_ONLY
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"
class CEngineTextureMorph { public: unsigned char body[0x14]; };
namespace std { template <> vector<CEngineTextureMorph>::~vector() { std::printf("unexpected call\n"); std::exit(1); } }   // 0x005BC0D3: the unused copy of the mesh morph set's destructor refers to it
class CThing { public: unsigned char body[0x98]; };
class CPersistContext; class CTCParamsBase; class CEnginePrimitivePrepareInfo;
static int g_failed = 0;
#define CHECK(c) do { if (!(c)) { ++g_failed; std::printf("check failed at line %d\n", __LINE__); } } while (0)
static void Unexpected(int line) { std::printf("unexpected call, line %d\n", line); std::exit(1); }
#define STUB { Unexpected(__LINE__); }
#define STUBR(x) { Unexpected(__LINE__); return x; }
// The class table in the row's object refers to every virtual function of the class (separate rows in retail): stubs for the link
void CTCBase::OnSerialise(CPersistContext&, bool) STUB
void CTCBase::OnRemove() STUB
void CTCBase::ConstructFromParams(const CTCParamsBase&) STUB
void CTCBase::OnCreate() STUB
void CTCBase::InitialActivate() STUB
void CTCBase::OnInitialActivate() STUB
void CTCBase::RenderUpdate(float) STUB
bool CTCBase::HasFrameUpdate() const STUBR(false)
void CTCBase::FrameUpdate() STUB
void CTCBase::BulletTimeFrameUpdate() STUB
void CTCBase::DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo&) STUB
void CTCBase::Copy(const CTCBase&) STUB
void CTCBase::OnDie() STUB
void CTCBase::OnKill() STUB
void CTCBase::OnLevelUnload() STUB
void CTCBase::OnSetInLimbo(bool) STUB
bool CTCBase::Validate(CCharString&) const STUBR(false)
bool CTCBase::IsFreeForDeletion() const STUBR(false)
bool CTCBase::IsSerialiseCreatable() const STUBR(false)
bool CTCBase::IsSerialisableForHeroState() const STUBR(false)
bool CTCBase::IsComponentSerialisable() const STUBR(false)
bool CTCBase::IsDriver() const STUBR(false)
bool CTCBase::IsCopyable() const STUBR(false)
void CTCBase::GlobalUpdate(bool) STUB
void CTCBase::HandleMessage(const NTCMessages::CMessageBase&) STUB
CBaseClass::CBaseClass() {}
CBaseClass::~CBaseClass() {}
CBaseClassNonCopyable::CBaseClassNonCopyable() {}
CBaseClassNonCopyable::~CBaseClassNonCopyable() {}
static int g_bases = 0, g_baseDtors = 0; static void* g_lastBaseDtor = 0; static CThing* g_baseThing = 0;
CTCBase::CTCBase(CThing& thing) { ++g_bases; g_baseThing = &thing; ParentThing = &thing; ToBeRemoved = false; IsInGlobalUpdateTCs = false; }
CTCBase::~CTCBase() { ++g_baseDtors; g_lastBaseDtor = this; }
ETCInterfaceType CTCAppearanceMorphBase::GetInterfaceType() const { Unexpected(__LINE__); return (ETCInterfaceType)0; }
void CTCAppearanceMorphBase::DoMorphUpdate() STUB
class CTCAppearanceMorphBase::CMeshMorphSet { public: long words[6]; };
static int g_resets = 0; static void* g_resetSelf = 0; static CTCAppearanceMorphBase::CMeshMorphSet* g_resetSet = 0;
template <> void CCountedPointer<CTCAppearanceMorphBase::CMeshMorphSet>::Reset(CTCAppearanceMorphBase::CMeshMorphSet* data) { ++g_resets; g_resetSelf = this; g_resetSet = data; }
class CTCHeroMorph : public CTCAppearanceMorphBase { public:       // the constructor and the class table come from the row's object
    CTCHeroMorph(CThing& thing);
    virtual ~CTCHeroMorph();
    virtual void OnSerialise(CPersistContext&, bool);
    virtual void OnInitialActivate();
    virtual bool HasFrameUpdate() const;
    virtual void FrameUpdate();
    virtual void Copy(const CTCBase&);
    virtual CCharString GetClassTypeName() const;
    virtual bool IsComponentSerialisable() const;
protected:
    virtual void DoMorphUpdate();
public:
    virtual CTCAppearanceMorphBase::CMeshMorphSet* GetMeshTextureMorphs() const;
    unsigned char body[0x64 - 0x0c];
};
static int g_heroDtors = 0; static void* g_lastHeroDtor = 0;
CTCHeroMorph::~CTCHeroMorph() { ++g_heroDtors; g_lastHeroDtor = this; }
void CTCHeroMorph::OnSerialise(CPersistContext&, bool) STUB
void CTCHeroMorph::OnInitialActivate() STUB
bool CTCHeroMorph::HasFrameUpdate() const STUBR(false)
void CTCHeroMorph::FrameUpdate() STUB
void CTCHeroMorph::Copy(const CTCBase&) STUB
bool CTCHeroMorph::IsComponentSerialisable() const STUBR(false)
void CTCHeroMorph::DoMorphUpdate() STUB
CTCAppearanceMorphBase::CMeshMorphSet* CTCHeroMorph::GetMeshTextureMorphs() const STUBR(0)
CCharString CTCHeroMorph::GetClassTypeName() const { Unexpected(__LINE__); return GetClassTypeName(); }
// The deleting destructor cannot be named in C++: it is called through slot 0 of the class table that the row's object holds.
typedef void* (__fastcall* DeletingDestructor)(void* self, int, unsigned int flags);
static void* RunSlot0(void* object, unsigned int flags) { return (*(DeletingDestructor**)object)[0](object, 0, flags); }
static int g_freed = 0; static void* g_lastFreed = 0;
void operator delete(void* p) { ++g_freed; g_lastFreed = p; }
// The base class is abstract. While an object of a class derived from it and from Spy is made, Spy's constructor runs behind the base's constructor and before the
// derived class table is stored: there the object holds the base's own table, the one with the row's function.
static unsigned char g_memory[0x40]; static void* g_baseTable = 0;
struct Spy { Spy() { g_baseTable = *(void**)g_memory; } };
struct Derived : CTCAppearanceMorphBase, Spy {
    Derived(CThing& thing) : CTCAppearanceMorphBase(thing) { }
    virtual CCharString GetClassTypeName() const { Unexpected(__LINE__); return GetClassTypeName(); }
    virtual CTCAppearanceMorphBase::CMeshMorphSet* GetMeshTextureMorphs() const STUBR(0)
};
int main()
{
    static CThing thing; new (g_memory) Derived(thing);
    CHECK(g_baseTable != 0 && g_baseTable != *(void**)g_memory);
    static void* storage[4]; storage[0] = g_baseTable; void* object = storage;
    void* table = *(void**)object;                                   // the base destructor stores its own table: put this one back before each run
    CHECK(RunSlot0(object, 0) == object && g_baseDtors == 1 && g_freed == 0);
    *(void**)object = table;
    CHECK(RunSlot0(object, 1) == object && g_baseDtors == 2 && g_freed == 1 && g_lastFreed == object);
    *(void**)object = table;
    CHECK(RunSlot0(object, 2) == object && g_baseDtors == 3 && g_freed == 1);
    CHECK(g_lastBaseDtor == object);
    std::printf(g_failed ? "0071ee30_TEST FAIL\n" : "CLandscapeBackgroundPatch_0071ee30_TEST PASS\n");
    return g_failed;
}
