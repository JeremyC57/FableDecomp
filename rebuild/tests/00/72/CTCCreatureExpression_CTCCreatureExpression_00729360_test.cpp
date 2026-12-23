// 0x00729360 CTCCreatureExpression's constructor: the row's function: CTCBase gets the owner, the state list is one sentinel linked to itself, Blinking is off
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "../src/compiled/00/72/CTCCreatureExpression_CTCCreatureExpression_00729360.cpp"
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
    static unsigned char thing[0x200]; union { double align; unsigned char bytes[0x40]; } body; memset(&body, 0xCD, sizeof body);
    CTCCreatureExpression* p = new (body.bytes) CTCCreatureExpression(*(CThing*)thing);
    void** node = *(void***)(body.bytes + 0x0C);
    bool ok = sizeof(CTCCreatureExpression) == 0x14 && g_base == 1 && g_parent == (CThing*)thing && *(void**)(body.bytes + 4) == thing
        && node[0] == node && node[1] == node && body.bytes[0x10] == 0 && body.bytes[0x14] == 0xCD && p->GetInterfaceType() == TCI_CREATURE_EXPRESSION;
    printf(ok ? "00729360_TEST PASS\n" : "00729360_TEST FAIL\n");
    return ok ? 0 : 1;
}
