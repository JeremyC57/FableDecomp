// Behaviour test for 0x004E74F8, the destructor of CTCCarrying. It runs the row's own code: the constructor and the destructor of the class.
// The callees are stand-ins that note who was called and for which offset of the object.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../src/compiled/00/4e/DestvalstdallocatorstdpairCCharStringCSymbolMapCSymbolInfostdpairCCharStringCSym_CSymbolInfo_004e74f8.cpp"
#pragma optimize("", on)
#include "fable_string.h"

static char* g_object;
static char g_log[256];
static std::pair<long, CIntelligentPointer<CThing> >* g_slots;
static void Log(const char* what, const void* where) { sprintf(g_log + strlen(g_log), "%s%x ", what, (unsigned)((const char*)where - g_object)); }

// Stand-ins for the functions that the object calls.
CBaseClass::CBaseClass() { }
CBaseClass::~CBaseClass() { }
CBaseClassNonCopyable::CBaseClassNonCopyable() { }
CBaseClassNonCopyable::~CBaseClassNonCopyable() { }
CTCBase::CTCBase(CThing&) { }
CTCBase::~CTCBase() { Log("base ", this); }
typedef std::_List_base<CIntelligentPointer<CThing>, CThingPointerAllocator> TListBase;
typedef std::pair<long, CIntelligentPointer<CThing> > TSlot;
template<> TListBase::_List_base(const CThingPointerAllocator& allocator) : _M_node(allocator, (std::_List_node<CIntelligentPointer<CThing> >*)0) { }
template<> void TListBase::clear() { Log("clear ", this); }
namespace std { template<> void __fastcall __destroy_aux(TSlot* first, TSlot* last, const __false_type&) { if (first == g_slots) sprintf(g_log + strlen(g_log), "slots %d ", (int)(last - first)); } }
// Stand-ins for the class table; the test calls none of them.
void CTCBase::HandleMessage(const NTCMessages::CMessageBase&) { }
void CTCBase::GlobalUpdate(bool) { }
bool CTCBase::IsCopyable() const { return false; }
bool CTCBase::IsDriver() const { return false; }
bool CTCBase::IsComponentSerialisable() const { return false; }
bool CTCBase::IsSerialisableForHeroState() const { return false; }
bool CTCBase::IsSerialiseCreatable() const { return false; }
bool CTCBase::IsFreeForDeletion() const { return false; }
bool CTCBase::Validate(CCharString&) const { return false; }
void CTCBase::OnLevelUnload() { }
void CTCBase::OnDie() { }
void CTCBase::Copy(const CTCBase&) { }
void CTCBase::DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo&) { }
void CTCBase::BulletTimeFrameUpdate() { }
void CTCBase::RenderUpdate(float) { }
void CTCBase::OnInitialActivate() { }
void CTCBase::InitialActivate() { }
void CTCBase::ConstructFromParams(const CTCParamsBase&) { }
void CTCBase::OnRemove() { }
void CTCBase::OnSetInLimbo(bool) { }
void CTCBase::OnKill() { }
void CTCBase::FrameUpdate() { }
bool CTCBase::HasFrameUpdate() const { return false; }
void CTCBase::OnCreate() { }
void CTCBase::OnSerialise(CPersistContext&, bool) { }
CCharString CTCCarrying::GetClassTypeName() const { return *(const CCharString*)g_object; }
CCharString::CCharString(const CCharString&) { }
CCharString::~CCharString() { }
ETCInterfaceType CTCCarrying::GetInterfaceType() const { return TCI_CARRYING; }
void CTCCarrying::OnSetInLimbo(bool) { }
void CTCCarrying::OnKill() { }
void CTCCarrying::FrameUpdate() { }
bool CTCCarrying::HasFrameUpdate() const { return false; }
void CTCCarrying::OnCreate() { }

int main()
{
    static double owner[32];
    CTCCarrying* carrying = (CTCCarrying*)malloc(sizeof(CTCCarrying));
    memset(carrying, 0, sizeof(CTCCarrying));
    g_object = (char*)carrying;
    new (carrying) CTCCarrying(*(CThing*)owner);
    if (sizeof(CTCCarrying) != 0x28) { printf("FAIL size %x\n", (unsigned)sizeof(CTCCarrying)); return 1; }

    // Two carry slots, in storage of their own at +0x0C. The list of the primary slot at +0x24 goes first, then the slots, and the base last.
    g_slots = (TSlot*)malloc(2 * sizeof(TSlot));
    TSlot** storage = (TSlot**)(g_object + 0x0c);
    storage[0] = g_slots; storage[1] = storage[2] = g_slots + 2;
    carrying->CTCCarrying::~CTCCarrying();
    if (strcmp(g_log, "clear 24 slots 2 base 0 ") != 0) { printf("FAIL log %s\n", g_log); return 1; }
    printf("004e74f8_TEST PASS\n");
    free(carrying);
    return 0;
}
