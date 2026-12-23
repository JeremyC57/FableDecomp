// 0x00729A00 CTCCreatureExpression's deleting destructor, through slot 0 of the class table that the row's object holds: the list's nodes go, then the base, then the memory if asked
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "../src/compiled/00/72/CTCCreatureExpression_scalardeletingdestructor_00729a00.cpp"
#include <stdlib.h>
static int g_freed; static void* g_freed_at;
void operator delete(void* p) { ++g_freed; g_freed_at = p; }
#include <stdio.h>
#include <string.h>
#include <new>
static int g_base, g_base_gone; static CThing* g_parent;
// Stand for the CTCBase functions of the class table and the class's own virtuals
CTCBase::CTCBase(CThing& parent) : ParentThing(&parent), ToBeRemoved(false), IsInGlobalUpdateTCs(false) { ++g_base; g_parent = &parent; }
CTCBase::~CTCBase() { ++g_base_gone; }
CCharString::CCharString() : PStringData(0) {}
CCharString::CCharString(const CCharString&) : PStringData(0) {}
CCharString::~CCharString() {}
bool CTCCreatureExpression::HasFrameUpdate() const { return true; }
void CTCCreatureExpression::FrameUpdate() {}
ETCInterfaceType CTCCreatureExpression::GetInterfaceType() const { return TCI_CREATURE_EXPRESSION; }
CCharString CTCCreatureExpression::GetClassTypeName() const { return CCharString(); }
CBaseClass::CBaseClass() {}
CBaseClass::~CBaseClass() {}
CBaseClassNonCopyable::CBaseClassNonCopyable() {}
CBaseClassNonCopyable::~CBaseClassNonCopyable() {}
void CTCBase::HandleMessage(NTCMessages::CMessageBase const &) {}
void CTCBase::GlobalUpdate(bool) {}
bool CTCBase::IsCopyable() const { return false; }
bool CTCBase::IsDriver() const { return false; }
bool CTCBase::IsComponentSerialisable() const { return false; }
bool CTCBase::IsSerialisableForHeroState() const { return false; }
bool CTCBase::IsSerialiseCreatable() const { return false; }
bool CTCBase::IsFreeForDeletion() const { return false; }
bool CTCBase::Validate(CCharString &) const { return false; }
void CTCBase::OnSetInLimbo(bool) {}
void CTCBase::OnLevelUnload() {}
void CTCBase::OnKill() {}
void CTCBase::OnDie() {}
void CTCBase::Copy(CTCBase const &) {}
void CTCBase::DrawPreparePrimitivesForRendering(CEnginePrimitivePrepareInfo const &) {}
void CTCBase::BulletTimeFrameUpdate() {}
void CTCBase::FrameUpdate() {}
bool CTCBase::HasFrameUpdate() const { return false; }
void CTCBase::RenderUpdate(float) {}
void CTCBase::OnInitialActivate() {}
void CTCBase::InitialActivate() {}
void CTCBase::OnCreate() {}
void CTCBase::ConstructFromParams(CTCParamsBase const &) {}
void CTCBase::OnRemove() {}
void CTCBase::OnSerialise(CPersistContext &,bool) {}
int main()
{
    static unsigned char thing[0x200]; bool ok = true;
    for (unsigned flags = 0; flags < 2; ++flags) {
        void* memory = malloc(sizeof(CTCCreatureExpression)); g_base_gone = g_freed = 0; g_freed_at = 0;
        CTCBase* p = new (memory) CTCCreatureExpression(*(CThing*)thing);
        void** head = *(void***)((char*)memory + 0x0C); void** node = (void**)malloc(8 + 0x14);     // one state behind the sentinel
        node[0] = node[1] = head; head[0] = head[1] = node;
        if (flags) delete p; else p->~CTCBase();
        ok = ok && g_base_gone == 1 && g_freed == (int)flags && g_freed_at == (flags ? memory : 0);
        free(memory);
    }
    printf(ok ? "AUTO_TINY_00729a00_TEST PASS\n" : "AUTO_TINY_00729a00_TEST FAIL\n");
    return ok ? 0 : 1;
}
