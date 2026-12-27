#include <cstdio>
// Behaviour test for CTCCreatureItemLevitationBase::~CTCCreatureItemLevitationBase (0x004DE6ED), linked with the row's object: the compiler's own destructor
// destroys the LevitatingItems list at +0x0C once, then runs the CTCBase base destructor once, on the object itself; the count and the frame behind the list stay.
// The row's object holds the class table too, so the test defines the virtual members that the table names; none of them may run.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_STLP_LIST_BASE_DTOR_DECL_ONLY
#include "fable_compiler.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CTCBase.h"
#include "stlport/fable_containers.h"

static int g_list = 0, g_base = 0, g_order = 0, g_other = 0;
static const void* g_listThis = 0;
static const void* g_baseThis = 0;
template <> std::_List_base<CThing*, std::allocator<CThing*> >::~_List_base() { g_list = g_list ? -1 : ++g_order; g_listThis = this; }

CBaseClass::CBaseClass() { ++g_other; }
CBaseClass::~CBaseClass() { }
CBaseClassNonCopyable::CBaseClassNonCopyable() { ++g_other; }
CBaseClassNonCopyable::~CBaseClassNonCopyable() { if (g_base != 2) ++g_other; }   // the end of the CTCBase destructor above
CTCBase::CTCBase(CThing&) { ++g_other; }
CTCBase::~CTCBase() { g_base = g_base ? -1 : ++g_order; g_baseThis = this; }
void CTCBase::OnSerialise(CPersistContext&, bool) { ++g_other; }
void CTCBase::OnRemove() { ++g_other; }
void CTCBase::ConstructFromParams(const CTCParamsBase&) { ++g_other; }
void CTCBase::OnCreate() { ++g_other; }
void CTCBase::InitialActivate() { ++g_other; }
void CTCBase::OnInitialActivate() { ++g_other; }
void CTCBase::RenderUpdate(float) { ++g_other; }
bool CTCBase::HasFrameUpdate() const { ++g_other; return false; }
void CTCBase::FrameUpdate() { ++g_other; }
void CTCBase::BulletTimeFrameUpdate() { ++g_other; }
void CTCBase::DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo&) { ++g_other; }
void CTCBase::Copy(const CTCBase&) { ++g_other; }
void CTCBase::OnDie() { ++g_other; }
void CTCBase::OnKill() { ++g_other; }
void CTCBase::OnLevelUnload() { ++g_other; }
void CTCBase::OnSetInLimbo(bool) { ++g_other; }
bool CTCBase::Validate(CCharString&) const { ++g_other; return false; }
bool CTCBase::IsFreeForDeletion() const { ++g_other; return false; }
bool CTCBase::IsSerialiseCreatable() const { ++g_other; return false; }
bool CTCBase::IsSerialisableForHeroState() const { ++g_other; return false; }
bool CTCBase::IsComponentSerialisable() const { ++g_other; return false; }
bool CTCBase::IsDriver() const { ++g_other; return false; }
bool CTCBase::IsCopyable() const { ++g_other; return false; }
void CTCBase::GlobalUpdate(bool) { ++g_other; }
void CTCBase::HandleMessage(const NTCMessages::CMessageBase&) { ++g_other; }

class CTCCreatureItemLevitationBase : public CTCBase {      // declares the destructor, so that the test holds no copy of it: the one that runs is the row's
public:
    virtual ~CTCCreatureItemLevitationBase();
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual void FrameUpdate();
    virtual bool HasFrameUpdate() const;
    virtual void DropItems();
protected:
    virtual void LeafUpdate();
};
ETCInterfaceType CTCCreatureItemLevitationBase::GetInterfaceType() const { ++g_other; return (ETCInterfaceType)0; }
void CTCCreatureItemLevitationBase::FrameUpdate() { ++g_other; }
bool CTCCreatureItemLevitationBase::HasFrameUpdate() const { ++g_other; return false; }
void CTCCreatureItemLevitationBase::DropItems() { ++g_other; }
void CTCCreatureItemLevitationBase::LeafUpdate() { ++g_other; }

int main()
{
    static unsigned long buf[8] = { 0, 0, 0, 0, 0x1234, 0x5678, 0x9abc, 0xdef0 };
    ((CTCCreatureItemLevitationBase*)buf)->CTCCreatureItemLevitationBase::~CTCCreatureItemLevitationBase();
    if (g_list != 1 || g_base != 2) { std::printf("BAD_ORDER\n"); return 1; }
    if (g_listThis != (char*)buf + 0xc || g_baseThis != (void*)buf) { std::printf("BAD_THIS\n"); return 1; }
    if (g_other != 0 || buf[4] != 0x1234 || buf[5] != 0x5678 || buf[6] != 0x9abc) { std::printf("BAD_OTHER\n"); return 1; }
    std::printf("DESTVAL_004de6ed_OK\n");
    return 0;
}
