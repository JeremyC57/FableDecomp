// Self-contained fixture using actual shared classes and normal object lifetimes.
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#ifndef _MSC_VER
#define __fastcall
#define __cdecl
#define __stdcall
#define __int64 long long
#define __declspec(x)
#define FABLE_PORTABLE
#include <strings.h>
#define _stricmp strcasecmp
enum EBlackjackWinStates {};
enum ECardGameType {};
#endif
#include "engine/ETCInterfaceType.h"
#define FABLE_RETAIL_PASS23_HOST_TEST_ABI
#define FABLE_RETAIL_STLP_HOST_TAGS_PASS23
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_BLACKJACK_DEAL_PASS23
#define FABLE_RETAIL_TAVERN_PAIRS_TEST_CONSTRUCTION
#define FABLE_RETAIL_STLP_VECTOR_SWAP
#define private public
// 007d75a0
// Leaf: ?GetRandomCard@CTCTavernGameCardPairs@@UAEXAAJ0JJ@Z
// Flags: none
// Inline-budget: The native CCardDef constructor expands only the observed layers of base initialization. Four physical deleting destructors agree; the base assignment remains under review.
#define FABLE_RETAIL_CCARDDEF_CTOR_PASS29
#define FABLE_RETAIL_CDEFPOINTER_RELEASE_SELFDELETING_POINTEE
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_ORIGINAL_SCOPES_PASS22
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#define FABLE_RETAIL_DEF_CLASS_BASE_CTORS
#define FABLE_RETAIL_CVECTORMAP_CTOR
#define FABLE_PDCB_TYPED_MEMBERS
#define FABLE_RETAIL_CPARENTDEFCLASSBASE
#define FABLE_RETAIL_CDEFCLASSBASE_IMPLICIT_ASSIGN
#define FABLE_RETAIL_PDCB_IMPLICIT_ASSIGN
#define FABLE_RETAIL_TAVERN_PAIRS_RANDOM_PASS29
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCTAVERNGAME
#define FABLE_RETAIL_CTCTAVERNGAME_GETDEF_OUTOFLINE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_CTAVERNGAMECARDBASEDEF
#define FABLE_RETAIL_CTHINGOBJECT
#define FABLE_RETAIL_CTAVERNGAMECARDBASEDEF_CARDPACK
#define FABLE_RETAIL_CTCBASE_WORLDSEED
#define FABLE_RETAIL_CTCTAVERNGAMECARDPAIRS_GETRANDOMCARD
#include <stddef.h>
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
#include "engine/CRightHandedSet.h"
#include "engine/CDefString.h"
#include "engine/CVectorMap.h"
#include "engine/CParentDefClassBase.h"

#include "engine/CCardDef.h"

#include "engine/CTCTavernGame.h"
#include "engine/CTCTavernGameCardBase.h"
#include "engine/CTCTavernGameCardPairs.h"
#include "engine/CTavernGameDef.h"
#include "engine/CTavernGameCardBaseDef.h"
#include "engine/GFRandom.h"
#ifndef FABLE_TEST_LINK_SUBJECT
#include "007d75a0.cpp"
#endif
#undef private
// Unrelated virtual methods abort if the selected row calls them.
void CBaseObject::Validate() const { abort(); }
void CClass::Save(CCharString&) { abort(); }
void CTCBase::OnSerialise(CPersistContext&, bool) { abort(); }
void CTCBase::OnRemove() { abort(); }
void CTCBase::ConstructFromParams(const CTCParamsBase&) { abort(); }
void CTCBase::OnCreate() { abort(); }
void CTCBase::InitialActivate() { abort(); }
void CTCBase::OnInitialActivate() { abort(); }
void CTCBase::RenderUpdate(float) { abort(); }
bool CTCBase::HasFrameUpdate() const { abort(); }
void CTCBase::FrameUpdate() { abort(); }
void CTCBase::BulletTimeFrameUpdate() { abort(); }
void CTCBase::DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo&) { abort(); }
void CTCBase::Copy(const CTCBase&) { abort(); }
void CTCBase::OnDie() { abort(); }
void CTCBase::OnKill() { abort(); }
void CTCBase::OnLevelUnload() { abort(); }
void CTCBase::OnSetInLimbo(bool) { abort(); }
bool CTCBase::Validate(CCharString&) const { abort(); }
bool CTCBase::IsFreeForDeletion() const { abort(); }
bool CTCBase::IsSerialiseCreatable() const { abort(); }
bool CTCBase::IsSerialisableForHeroState() const { abort(); }
bool CTCBase::IsComponentSerialisable() const { abort(); }
bool CTCBase::IsDriver() const { abort(); }
bool CTCBase::IsCopyable() const { abort(); }
void CTCBase::GlobalUpdate(bool) { abort(); }
void CTCBase::HandleMessage(const NTCMessages::CMessageBase&) { abort(); }
void CTCTavernGame::OnSerialise(CPersistContext&, bool) { abort(); }
void CTCTavernGame::OnInitialActivate() { abort(); }
bool CTCTavernGame::HasFrameUpdate() const { abort(); }
void CTCTavernGame::FrameUpdate() { abort(); }
void CTCTavernGame::DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo&) { abort(); }
ETCInterfaceType CTCTavernGame::GetInterfaceType() const { abort(); }
void CTCTavernGame::ProcessInput(const CInputEvent&, CProcessedInput&, CInputProcessTavernGame*) { abort(); }
void CTCTavernGame::EnterGame() { abort(); }
void CTCTavernGame::LeaveGame() { abort(); }
void CTCTavernGame::NewGame() { abort(); }
void CTCTavernGame::NewRound() { abort(); }
void CTCTavernGame::EndRound() { abort(); }
void CTCTavernGame::QuitMidGame() { abort(); }
void CTCTavernGame::Greeting() { abort(); }
void CTCTavernGame::Options() { abort(); }
void CTCTavernGame::Instructions() { abort(); }
void CTCTavernGame::Betting() { abort(); }
void CTCTavernGame::ReactionAndPayout() { abort(); }
bool CTCTavernGame::UpdateValues() { abort(); }
void CTCTavernGame::Farewell() { abort(); }
CWideString CTCTavernGame::GetWinPhrase() { abort(); }
CWideString CTCTavernGame::GetAdditionalInfo() { abort(); }
CWideString CTCTavernGame::GetBet() { abort(); }
CWideString CTCTavernGame::GetPlayersMoney() { abort(); }
CWideString CTCTavernGame::GetTotalWinnings() { abort(); }
void CTCTavernGame::DrawBetAndMoney(const CEnginePrimitivePrepareInfo&, float, float, float, float, float, float) { abort(); }
void CTCTavernGameCardBase::ProcessInput(const CInputEvent&, CProcessedInput&, CInputProcessTavernGame*) { abort(); }
void CTCTavernGameCardBase::DealCards() { abort(); }
void CTCTavernGameCardBase::CardsMoving() { abort(); }
void CTCTavernGameCardBase::CardsFinishedMoving() { abort(); }
void CTCTavernGameCardBase::CardsTurning() { abort(); }
void CTCTavernGameCardBase::TurnCardsBack() { abort(); }
void CTCTavernGameCardBase::CardsMainGame() { abort(); }
long CTCTavernGameCardBase::GetCardOrder() { abort(); }
void CTCTavernGameCardBase::GetRandomCard(long&, long&, long, long) { abort(); }
bool CTCTavernGameCardBase::SelectCard() { abort(); }
void CTCTavernGameCardBase::ShuffleCards() { abort(); }
void CTCTavernGameCardBase::UpdateHighlightedCard() { abort(); }
bool CResource::UnloadResource() { abort(); }
unsigned long CResource::GetUnloadableMemory() const { abort(); }
bool CResource::IsResourceLoaded() const { abort(); }
void CResource::OnResourceLoaded() { abort(); }
bool CResource::CanAbortResourceLoad(long) const { abort(); }
void CResource::OnResourceLoadAborted() { abort(); }
unsigned long CResource::GetDebugMemoryInUse() const { abort(); }
void CResource::ResetDebugMemoryInUse() { abort(); }
bool CDefClassBase::UnloadResource() { abort(); }
CDefString CDefClassBase::GetInstantiationName() const { abort(); }
void CDefClassBase::SetInstantiationName(CDefString) { abort(); }
void CDefClassBase::AddSubDef(const CCharString&, long, long) { abort(); }
void CDefClassBase::RemoveSubDef(const CCharString&) { abort(); }
CDefClassBase::CSubDefInfo* CDefClassBase::GetPSubDefInfo(const CCharString&) { abort(); }
const CDefClassBase::CSubDefInfo* CDefClassBase::GetPSubDefInfo(const CCharString&) const { abort(); }
bool CDefClassBase::IsParentDef() const { abort(); }
void CDefClassBase::PostTransfer() { abort(); }
void CDefClassBase::InternalSaveBinary(CDataOutputStream&) { abort(); }
void CDefClassBase::InternalLoadBinary(CDataInputStream&) { abort(); }
void CDefClassBase::Validate(const CValidateDefinitionInitBase&, const CCharString&) const { abort(); }
CVectorMap<unsigned long, CDefClassBase::CSubDefInfo, CKeyPairCompareLess<unsigned long, CDefClassBase::CSubDefInfo> >* CDefClassBase::GetPSubDefInfoMap() { abort(); }
void CTavernGameCardBaseDef::Copy(const CDefClassBase*) { abort(); }
unsigned long CTavernGameCardBaseDef::GetSizeofClass() { abort(); }
void CTavernGameCardBaseDef::Transfer(CPersistContext&) { abort(); }

void CTCTavernGameCardPairs::ProcessInput(const CInputEvent&, CProcessedInput&, CInputProcessTavernGame*) { abort(); }
bool CTCTavernGameCardPairs::SelectCard() { abort(); }
void CCardDef::Transfer(CPersistContext&) { abort(); }
void CCardDef::Copy(const CDefClassBase*) { abort(); }
unsigned long CCardDef::GetSizeofClass() { return sizeof(*this); }
CBaseClass::CBaseClass() {}
CBaseClass::~CBaseClass() {}
CBaseClassNonCopyable::CBaseClassNonCopyable() {}
CBaseClassNonCopyable::~CBaseClassNonCopyable() {}
CBaseObject::CBaseObject() : IntelligentPointer(0) {}
CBaseObject::~CBaseObject() {}
CBaseIntelligentPointer::CBaseIntelligentPointer() : PData(0) {}
CBaseIntelligentPointer::~CBaseIntelligentPointer() {}
CCharString::CCharString() : PStringData(0) {}
CCharString::~CCharString() {}
CWideString::CWideString() : PStringData(0) {}
CWideString::~CWideString() {}
CTCBase::CTCBase(CThing& thing) : ParentThing(&thing) {}
CTCBase::~CTCBase() {}
CTCTavernGame::CTCTavernGame(CThing& thing) : CTCBase(thing) {}
CTCTavernGame::~CTCTavernGame() {}
CTCTavernGameCardBase::CTCTavernGameCardBase(CThing& thing) : CTCTavernGame(thing) {}
CTCTavernGameCardPairs::CTCTavernGameCardPairs(CThing& thing) : CTCTavernGameCardBase(thing) {}
CResource::CResource() : ResourceList(0),PrevResource(0),NextResource(0),ResourceSize(0),LastUsedFrame(0) { IVRefCount = 1; }
CResource::~CResource() {}
CSubDefClassBase::CSubDefClassBase() {}
CTavernGameCardBaseDef::CTavernGameCardBaseDef() {}
CTavernGameCardBaseDef::~CTavernGameCardBaseDef() {}
void CIVCountedPointeeBase::Delete() const { abort(); }
CDefString CParentDefClassBase::GetInstantiationName() const { abort(); }
void CParentDefClassBase::SetInstantiationName(CDefString) { abort(); }
void CParentDefClassBase::AddSubDef(const CCharString&, long, long) { abort(); }
void CParentDefClassBase::RemoveSubDef(const CCharString&) { abort(); }
CDefClassBase::CSubDefInfo* CParentDefClassBase::GetPSubDefInfo(const CCharString&) { abort(); }
const CDefClassBase::CSubDefInfo* CParentDefClassBase::GetPSubDefInfo(const CCharString&) const { abort(); }
bool CParentDefClassBase::IsParentDef() const { abort(); }
void CParentDefClassBase::InternalSaveBinary(CDataOutputStream&) { abort(); }
void CParentDefClassBase::InternalLoadBinary(CDataInputStream&) { abort(); }
CVectorMap<unsigned long, CDefClassBase::CSubDefInfo, CKeyPairCompareLess<unsigned long, CDefClassBase::CSubDefInfo> >* CParentDefClassBase::GetPSubDefInfoMap() { abort(); }

CParentDefClassBase::CParentDefClassBase(const CParentDefClassBase& parent) {
    *this = parent;
}
namespace std {
template<class T, class A>
vector<T,A>& vector<T,A>::operator=(const vector<T,A>& rhs) {
    // Card templates in this fixture carry no sub-definitions.
    assert(size() == 0 && rhs.size() == 0);
    return *this;
}
}
static CTavernGameCardBaseDef* definition;
void CTCTavernGameCardBase::GetCardDef(CDefPointer<const CTavernGameCardBaseDef>* result) {
    result->Object=definition; definition->AddRef();
}
static unsigned long seed, draws;
unsigned long* CTCBase::GetPWorldSeed() const { return &seed; }
long __fastcall GFROR13(unsigned long value) {
    ++draws;
    assert(draws <= 32768);
    unsigned int bits = (unsigned int)value;
    return (long)((bits >> 13) | (bits << 19));
}
class CardPairsFixture : public CTCTavernGameCardPairs {
public:
    using CTCTavernGameCardBase::Cards;
    explicit CardPairsFixture(CThing& thing) : CTCTavernGameCardPairs(thing) {}
    virtual CCharString GetClassTypeName() const { abort(); }
    virtual CWideString GetBestScore() { abort(); }
    virtual CWideString GetCurrentScore() { abort(); }
    virtual CWideString GetRequiredScore() { abort(); }
};
int main() {
    CThing owner;
    CardPairsFixture game(owner);
    CTavernGameCardBaseDef def;
    definition=&def;
    std::vector<CCardDef> pack(52);
    def.CardPack.swap(pack);
    for (int i=0; i<52; ++i) {
        def.CardPack[i].CardName = i;
        def.CardPack[i].CardVal = i % 13;
    }
    CCard history[6];
    unsigned long cases = 0;
    for (int count = 0; count <= 6; ++count) {
        std::vector<CCard*> selected(count);
        for (int i = 0; i < count; ++i) {
            history[i].Name = i * 7;
            history[i].Value = history[i].Name % 13;
            selected[i] = &history[i];
        }
        game.Cards.swap(selected);
        for (int half = 0; half <= count; ++half) {
            // Zero exercises exclusion against all previous cards. The other
            // cases request a different card matching one particular prior value.
            long current = half == 0 ? count + 1 : 7 + half;
            for (unsigned int start = 0; start < 256; ++start) {
                unsigned int expected_seed = start * 2654435761u;
                seed = expected_seed;
                unsigned long expected_draws = 0;
                long expected_name;
                bool accepted;
                do {
                    unsigned int stepped = expected_seed * 0x24a1u + 0x24dfu;
                    expected_seed = (stepped >> 13) | (stepped << 19);
                    ++expected_draws;
                    assert(expected_draws <= 32768);
                    expected_name = expected_seed % 52;
                    if (half) {
                        const CCard& paired = history[half - 1];
                        accepted = paired.Name != expected_name && paired.Value == expected_name % 13;
                    } else {
                        accepted = true;
                        for (int j = 0; j < count; ++j)
                            if (history[j].Name == expected_name || history[j].Value == expected_name % 13)
                                accepted = false;
                    }
                } while (!accepted);
                draws = 0;
                long name = -1, value = -1;
                game.GetRandomCard(name, value, current, 14);
                assert(name == expected_name && value == expected_name % 13);
                assert(seed == expected_seed && draws == expected_draws);
                assert(def.GetRefCount() == 1);
                ++cases;
            }
        }
    }
    assert(cases == 7168);
    printf("%lu deterministic card draws verified\n", cases);
    puts("007d75a0_TEST PASS");
    return 0;
}
