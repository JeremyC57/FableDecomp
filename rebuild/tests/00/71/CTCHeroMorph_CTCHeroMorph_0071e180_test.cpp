// Behaviour test for 0x0071E180 CTCHeroMorph::CTCHeroMorph: runs the row's own function on memory filled with 0xAA and reads every member at its place.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <new>
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCAPPEARANCEMORPHBASE
#define FABLE_RETAIL_VT_CTCAPPEARANCEMORPHBASE
#define FABLE_RETAIL_CTCAPPEARANCEMORPHBASE_CONSTRUCT
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#include "engine/ETCInterfaceType.h"
#include "fable_string.h"
#include "stlport/fable_map.h"
#include "engine/CTCAppearanceMorphBase.h"
#include "engine/CTCBase.h"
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
static long At(const unsigned char* p, int offset) { return *(const long*)(p + offset); }
int main()
{
    static CThing thing; static unsigned char memory[0x64]; std::memset(memory, 0xaa, sizeof(memory));
    CTCHeroMorph* morph = new (memory) CTCHeroMorph(thing);
    CHECK((void*)morph == memory && g_bases == 1 && g_baseThing == &thing && At(memory, 0x04) == (long)&thing);
    CHECK(At(memory, 0x0c) == 0 && At(memory, 0x10) == 0);                                   // PMeshMorphSet
    CHECK(g_resets == 1 && g_resetSelf == memory + 0x0c && g_resetSet != 0);
    int i; for (i = 0; i < 6; ++i) CHECK(g_resetSet->words[i] == 0);                         // a fresh, empty set
    for (i = 0x14; i <= 0x18; i += 4) { long* node = (long*)At(memory, i); CHECK(node != 0 && node[0] == (long)node && node[1] == (long)node); }   // two empty lists
    CHECK(At(memory, 0x14) != At(memory, 0x18));
    CHECK(At(memory, 0x1c) == 0 && At(memory, 0x20) == 0 && At(memory, 0x24) == 0);          // Tattoos
    long* header = (long*)At(memory, 0x28);                                                  // CustomToBankIndex
    CHECK(header != 0 && *(unsigned char*)header == 0 && header[1] == 0 && header[2] == (long)header && header[3] == (long)header && At(memory, 0x2c) == 0);
    CHECK(At(memory, 0x34) == 0 && At(memory, 0x38) == 0 && memory[0x3c] == 0 && memory[0x3d] == 0);
    for (i = 0x40; i <= 0x5c; i += 4) CHECK(*(float*)(memory + i) == (i == 0x54 ? 0.5f : 0.0f));
    CHECK(memory[0x60] == 0);
    std::printf(g_failed ? "0071e180_TEST FAIL\n" : "0071e180_TEST PASS\n");
    return g_failed;
}
