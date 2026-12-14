#ifdef FABLE_TEST_WITH_CARD_STORAGE
#define FABLE_TEST_WITH_CARD_GETDEF
#endif
#ifdef FABLE_TEST_WITH_CARD_GETDEF
#define FABLE_TEST_WITH_CARD_RANDOM
#endif
#define FABLE_TEST_LINK_SUBJECT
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
// 007d75a0
// Leaf: ?GetRandomCard@CTCTavernGameCardPairs@@UAEXAAJ0JJ@Z
// Flags: none
// Inline-budget: The native CCardDef constructor expands only the observed layers of base initialization. Four physical deleting destructors agree; the base assignment remains under review.
#define FABLE_RETAIL_CCARDDEF_CTOR_PASS29
#define FABLE_RETAIL_CDEFPOINTER_RELEASE_SELFDELETING_POINTEE
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_ORIGINAL_SCOPES_PASS22
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#define FABLE_RETAIL_CDEFCLASSBASE_CTOR_SUBDEF_FRIEND
#define FABLE_RETAIL_DEF_CLASS_BASE_CTORS
#define FABLE_RETAIL_CVECTORMAP_CTOR
#define FABLE_PDCB_TYPED_MEMBERS
#define FABLE_RETAIL_CPARENTDEFCLASSBASE
#ifndef FABLE_TEST_WITH_CARD_STORAGE
#define FABLE_RETAIL_CDEFCLASSBASE_IMPLICIT_ASSIGN
#define FABLE_RETAIL_PDCB_IMPLICIT_ASSIGN
#endif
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
// Unrelated virtual methods abort if the selected row calls them.
inline void CBaseObject::Validate() const { abort(); }
inline void CClass::Save(CCharString&) { abort(); }
inline void CTCBase::OnSerialise(CPersistContext&, bool) { abort(); }
inline void CTCBase::OnRemove() { abort(); }
inline void CTCBase::ConstructFromParams(const CTCParamsBase&) { abort(); }
inline void CTCBase::OnCreate() { abort(); }
inline void CTCBase::InitialActivate() { abort(); }
inline void CTCBase::OnInitialActivate() { abort(); }
inline void CTCBase::RenderUpdate(float) { abort(); }
inline bool CTCBase::HasFrameUpdate() const { abort(); }
inline void CTCBase::FrameUpdate() { abort(); }
inline void CTCBase::BulletTimeFrameUpdate() { abort(); }
inline void CTCBase::DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo&) { abort(); }
inline void CTCBase::Copy(const CTCBase&) { abort(); }
inline void CTCBase::OnDie() { abort(); }
inline void CTCBase::OnKill() { abort(); }
inline void CTCBase::OnLevelUnload() { abort(); }
inline void CTCBase::OnSetInLimbo(bool) { abort(); }
inline bool CTCBase::Validate(CCharString&) const { abort(); }
inline bool CTCBase::IsFreeForDeletion() const { abort(); }
inline bool CTCBase::IsSerialiseCreatable() const { abort(); }
inline bool CTCBase::IsSerialisableForHeroState() const { abort(); }
inline bool CTCBase::IsComponentSerialisable() const { abort(); }
inline bool CTCBase::IsDriver() const { abort(); }
inline bool CTCBase::IsCopyable() const { abort(); }
inline void CTCBase::GlobalUpdate(bool) { abort(); }
inline void CTCBase::HandleMessage(const NTCMessages::CMessageBase&) { abort(); }
inline void CTCTavernGame::OnSerialise(CPersistContext&, bool) { abort(); }
inline void CTCTavernGame::OnInitialActivate() { abort(); }
inline bool CTCTavernGame::HasFrameUpdate() const { abort(); }
inline void CTCTavernGame::FrameUpdate() { abort(); }
inline void CTCTavernGame::DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo&) { abort(); }
inline ETCInterfaceType CTCTavernGame::GetInterfaceType() const { abort(); }
inline void CTCTavernGame::ProcessInput(const CInputEvent&, CProcessedInput&, CInputProcessTavernGame*) { abort(); }
inline void CTCTavernGame::EnterGame() { abort(); }
inline void CTCTavernGame::LeaveGame() { abort(); }
inline void CTCTavernGame::NewGame() { abort(); }
inline void CTCTavernGame::NewRound() { abort(); }
inline void CTCTavernGame::EndRound() { abort(); }
inline void CTCTavernGame::QuitMidGame() { abort(); }
inline void CTCTavernGame::Greeting() { abort(); }
inline void CTCTavernGame::Options() { abort(); }
inline void CTCTavernGame::Instructions() { abort(); }
inline void CTCTavernGame::Betting() { abort(); }
inline void CTCTavernGame::ReactionAndPayout() { abort(); }
inline bool CTCTavernGame::UpdateValues() { abort(); }
inline void CTCTavernGame::Farewell() { abort(); }
inline CWideString CTCTavernGame::GetWinPhrase() { abort(); }
inline CWideString CTCTavernGame::GetAdditionalInfo() { abort(); }
inline CWideString CTCTavernGame::GetBet() { abort(); }
inline CWideString CTCTavernGame::GetPlayersMoney() { abort(); }
inline CWideString CTCTavernGame::GetTotalWinnings() { abort(); }
inline void CTCTavernGame::DrawBetAndMoney(const CEnginePrimitivePrepareInfo&, float, float, float, float, float, float) { abort(); }
inline void CTCTavernGameCardBase::ProcessInput(const CInputEvent&, CProcessedInput&, CInputProcessTavernGame*) { abort(); }
inline void CTCTavernGameCardBase::DealCards() { abort(); }
inline void CTCTavernGameCardBase::CardsMoving() { abort(); }
inline void CTCTavernGameCardBase::CardsFinishedMoving() { abort(); }
inline void CTCTavernGameCardBase::CardsTurning() { abort(); }
inline void CTCTavernGameCardBase::TurnCardsBack() { abort(); }
inline void CTCTavernGameCardBase::CardsMainGame() { abort(); }
inline long CTCTavernGameCardBase::GetCardOrder() { abort(); }
inline void CTCTavernGameCardBase::GetRandomCard(long&, long&, long, long) { abort(); }
inline bool CTCTavernGameCardBase::SelectCard() { abort(); }
inline void CTCTavernGameCardBase::ShuffleCards() { abort(); }
inline void CTCTavernGameCardBase::UpdateHighlightedCard() { abort(); }
inline bool CResource::UnloadResource() { abort(); }
inline unsigned long CResource::GetUnloadableMemory() const { abort(); }
inline bool CResource::IsResourceLoaded() const { abort(); }
inline void CResource::OnResourceLoaded() { abort(); }
inline bool CResource::CanAbortResourceLoad(long) const { abort(); }
inline void CResource::OnResourceLoadAborted() { abort(); }
inline unsigned long CResource::GetDebugMemoryInUse() const { abort(); }
inline void CResource::ResetDebugMemoryInUse() { abort(); }
inline bool CDefClassBase::UnloadResource() { abort(); }
inline CDefString CDefClassBase::GetInstantiationName() const { abort(); }
inline void CDefClassBase::SetInstantiationName(CDefString) { abort(); }
inline void CDefClassBase::AddSubDef(const CCharString&, long, long) { abort(); }
inline void CDefClassBase::RemoveSubDef(const CCharString&) { abort(); }
inline CDefClassBase::CSubDefInfo* CDefClassBase::GetPSubDefInfo(const CCharString&) { abort(); }
inline const CDefClassBase::CSubDefInfo* CDefClassBase::GetPSubDefInfo(const CCharString&) const { abort(); }
inline bool CDefClassBase::IsParentDef() const { abort(); }
inline void CDefClassBase::PostTransfer() { abort(); }
inline void CDefClassBase::InternalSaveBinary(CDataOutputStream&) { abort(); }
inline void CDefClassBase::InternalLoadBinary(CDataInputStream&) { abort(); }
inline void CDefClassBase::Validate(const CValidateDefinitionInitBase&, const CCharString&) const { abort(); }
inline CVectorMap<unsigned long, CDefClassBase::CSubDefInfo, CKeyPairCompareLess<unsigned long, CDefClassBase::CSubDefInfo> >* CDefClassBase::GetPSubDefInfoMap() { abort(); }
inline void CTavernGameCardBaseDef::Copy(const CDefClassBase*) { abort(); }
inline unsigned long CTavernGameCardBaseDef::GetSizeofClass() { abort(); }
inline void CTavernGameCardBaseDef::Transfer(CPersistContext&) { abort(); }

inline void CTCTavernGameCardPairs::ProcessInput(const CInputEvent&, CProcessedInput&, CInputProcessTavernGame*) { abort(); }
inline bool CTCTavernGameCardPairs::SelectCard() { abort(); }
inline void CCardDef::Transfer(CPersistContext&) { abort(); }
#ifndef FABLE_TEST_WITH_CARD_RANDOM
inline void CCardDef::Copy(const CDefClassBase*) { abort(); }
#endif
#ifndef FABLE_TEST_WITH_CARD_RANDOM
inline unsigned long CCardDef::GetSizeofClass() { return sizeof(*this); }
#endif
inline CBaseClass::CBaseClass() {}
inline CBaseClass::~CBaseClass() {}
inline CBaseClassNonCopyable::CBaseClassNonCopyable() {}
inline CBaseClassNonCopyable::~CBaseClassNonCopyable() {}
inline CBaseObject::CBaseObject() : IntelligentPointer(0) {}
inline CBaseObject::~CBaseObject() {}
inline CBaseIntelligentPointer::CBaseIntelligentPointer() : PData(0) {}
inline CBaseIntelligentPointer::~CBaseIntelligentPointer() {}
#ifndef FABLE_TEST_WITH_CARD_GETDEF
inline CCharString::CCharString() : PStringData(0) {}
inline CCharString::~CCharString() {}
#endif
inline CWideString::CWideString() : PStringData(0) {}
inline CWideString::~CWideString() {}
inline CTCBase::CTCBase(CThing& thing) : ParentThing(&thing) {}
inline CTCBase::~CTCBase() {}
inline CTCTavernGame::CTCTavernGame(CThing& thing) : CTCBase(thing) {}
inline CTCTavernGame::~CTCTavernGame() {}
inline CTCTavernGameCardBase::CTCTavernGameCardBase(CThing& thing) : CTCTavernGame(thing) {}
inline CTCTavernGameCardPairs::CTCTavernGameCardPairs(CThing& thing) : CTCTavernGameCardBase(thing) {}
#ifndef FABLE_TEST_WITH_CARD_STORAGE
inline CResource::CResource() : ResourceList(0),PrevResource(0),NextResource(0),ResourceSize(0),LastUsedFrame(0) { IVRefCount = 1; }
inline CResource::~CResource() {}
#endif
inline CSubDefClassBase::CSubDefClassBase() {}
inline CTavernGameCardBaseDef::CTavernGameCardBaseDef() {}
inline CTavernGameCardBaseDef::~CTavernGameCardBaseDef() {}
inline void CIVCountedPointeeBase::Delete() const { abort(); }
inline CDefString CParentDefClassBase::GetInstantiationName() const { abort(); }
inline void CParentDefClassBase::SetInstantiationName(CDefString) { abort(); }
inline void CParentDefClassBase::AddSubDef(const CCharString&, long, long) { abort(); }
inline void CParentDefClassBase::RemoveSubDef(const CCharString&) { abort(); }
inline CDefClassBase::CSubDefInfo* CParentDefClassBase::GetPSubDefInfo(const CCharString&) { abort(); }
inline const CDefClassBase::CSubDefInfo* CParentDefClassBase::GetPSubDefInfo(const CCharString&) const { abort(); }
inline bool CParentDefClassBase::IsParentDef() const { abort(); }
inline void CParentDefClassBase::InternalSaveBinary(CDataOutputStream&) { abort(); }
inline void CParentDefClassBase::InternalLoadBinary(CDataInputStream&) { abort(); }
inline CVectorMap<unsigned long, CDefClassBase::CSubDefInfo, CKeyPairCompareLess<unsigned long, CDefClassBase::CSubDefInfo> >* CParentDefClassBase::GetPSubDefInfoMap() { abort(); }

inline CParentDefClassBase::CParentDefClassBase(const CParentDefClassBase& parent) {
    *this = parent;
}
#ifndef FABLE_TEST_WITH_CARD_STORAGE
namespace std {
template<class T, class A>
inline vector<T,A>& vector<T,A>::operator=(const vector<T,A>& rhs) {
    // Card templates in this fixture carry no sub-definitions.
    assert(size() == 0 && rhs.size() == 0);
    return *this;
}
}
#endif
static CTavernGameCardBaseDef* definition;
#ifndef FABLE_TEST_WITH_CARD_GETDEF
inline void CTCTavernGameCardBase::GetCardDef(CDefPointer<const CTavernGameCardBaseDef>* result) {
    result->Object=definition; definition->AddRef();
}
#else
extern "C" void setupCardDefinition(void*,void*);
extern "C" unsigned countPackReads();
#endif
static unsigned long seed, draws;
#ifndef FABLE_TEST_WITH_CARD_RANDOM
inline unsigned long* CTCBase::GetPWorldSeed() const { return &seed; }
inline long __fastcall GFROR13(unsigned long value) {
    ++draws;
    assert(draws <= 32768);
    unsigned int bits = (unsigned int)value;
    return (long)((bits >> 13) | (bits << 19));
}
#else
extern "C" void cardSeedManager(unsigned long*);
#endif
class CardPairsFixture : public CTCTavernGameCardPairs {
public:
    using CTCTavernGameCardBase::Cards;
    using CTCBase::GetPWorldSeed;
    explicit CardPairsFixture(CThing& thing) : CTCTavernGameCardPairs(thing) {}
    virtual CCharString GetClassTypeName() const { abort(); }
    virtual CWideString GetBestScore() { abort(); }
    virtual CWideString GetCurrentScore() { abort(); }
    virtual CWideString GetRequiredScore() { abort(); }
};
#ifdef FABLE_TEST_WITH_CARD_STORAGE
struct SubDefinitionEntry {unsigned long key;long defIndex,parentIndex;};
struct SubDefinitionStorage {SubDefinitionEntry* first;SubDefinitionEntry* last;SubDefinitionEntry* limit;};
static SubDefinitionStorage& subDefinitions(CCardDef& card) {
    return *reinterpret_cast<SubDefinitionStorage*>(reinterpret_cast<char*>(&card)+0x29);
}
static void exerciseCardSubDefinitions() {
    unsigned allocations=0,reuses=0,cases=0;
    for(unsigned oldSize=0;oldSize<7;++oldSize)for(unsigned capacity=oldSize;capacity<8;++capacity)
        for(unsigned size=0;size<9;++size){
            CCardDef source,destination;
            SubDefinitionStorage& src=subDefinitions(source);SubDefinitionStorage& dst=subDefinitions(destination);
            src.first=size?static_cast<SubDefinitionEntry*>(malloc(size*sizeof(SubDefinitionEntry))):0;
            src.last=src.limit=size?src.first+size:0;
            dst.first=capacity?static_cast<SubDefinitionEntry*>(malloc(capacity*sizeof(SubDefinitionEntry))):0;
            dst.last=capacity?dst.first+oldSize:0;dst.limit=capacity?dst.first+capacity:0;
            for(unsigned i=0;i<size;++i){src.first[i].key=size+i*19;src.first[i].defIndex=oldSize*31+i;src.first[i].parentIndex=-long(i+capacity+1);}
            SubDefinitionEntry* original=dst.first;
            destination.CCardDef::Copy(&source);
            assert(static_cast<unsigned>(dst.last-dst.first)==size);
            assert((size<=capacity)==(dst.first==original));
            if(size>capacity)++allocations;else ++reuses;
            assert(!size || !memcmp(src.first,dst.first,size*sizeof(SubDefinitionEntry)));
            ++cases;
        }
    assert(allocations && reuses);
    printf("%u real vector assignments, %u allocations and %u reused or empty buffers\n",cases,allocations,reuses);
}
#endif

int main() {
#ifdef FABLE_TEST_WITH_CARD_STORAGE
    exerciseCardSubDefinitions();
#endif
    CThing owner;
    CardPairsFixture game(owner);
    CTavernGameCardBaseDef def;
    definition=&def;
#ifdef FABLE_TEST_WITH_CARD_GETDEF
    setupCardDefinition(&owner,&def);
#endif
#ifdef FABLE_TEST_WITH_CARD_RANDOM
    cardSeedManager(&seed);
#endif
    {CDefPointer<const CTavernGameCardBaseDef> visible;game.GetCardDef(&visible);assert(visible.Object==&def);}
    assert(game.GetPWorldSeed()==&seed && static_cast<unsigned long>(GFROR13(1))==0x80000UL);

    std::vector<CCardDef> pack(52);
    def.CardPack.swap(pack);
    for (int i=0; i<52; ++i) {
        def.CardPack[i].CardName = i;
        def.CardPack[i].CardVal = i % 13;
    }
#ifdef FABLE_TEST_WITH_CARD_RANDOM
    unsigned checksum=0;
    for(unsigned i=0;i<52;++i){CCardDef clone;clone.CCardDef::Copy(&def.CardPack[i]);assert(clone.GetSizeofClass()==0x44 && clone.CardName==i && clone.CardVal==i%13);checksum+=clone.CardVal;}
    assert(checksum==312);puts("52 physical CCardDef copies and size queries");
#endif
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
                assert(seed == expected_seed);
#ifndef FABLE_TEST_WITH_CARD_RANDOM
                assert(draws == expected_draws);
#endif
                assert(def.GetRefCount() == 1);
                ++cases;
            }
        }
    }
    assert(cases == 7168);
#ifdef FABLE_TEST_WITH_CARD_GETDEF
    assert(countPackReads()==7169);*reinterpret_cast<void**>(reinterpret_cast<char*>(&owner)+0x70)=0;puts("7169 original card-pack lookups with balanced definition references");
#endif
    printf("%lu deterministic card draws verified\n", cases);
    puts("007d75a0_TEST PASS");
    return 0;
}
