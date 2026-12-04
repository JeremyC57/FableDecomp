#define FABLE_RETAIL_CWIDESTRING_FORCEINLINE_DATA_TEXT_EQ
#define FABLE_RETAIL_READ_ACTION
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_PCREATURE
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_TEXTBANK
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CSUBTITLERENDERER
#define FABLE_RETAIL_CSUBTITLERENDERER_SETTEXT
#define FABLE_RETAIL_CDATABANK
#define FABLE_RETAIL_CWIDESTRING_TEXT_EQ
#define FABLE_RETAIL_CWIDESTRING_TEXT_EQ_STLP_INLINE
#define FABLE_RETAIL_STLP_CHAR_TRAITS_LENGTH
#define FABLE_RETAIL_CWIDESTRING_FORCEINLINE_EQ
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureAction_Read.h"
#include "engine/CMainGameComponent.h"
#include "engine/CPlayer.h"
#include "engine/CPlayerGui.h"
#include "engine/NGameText_CDataBank.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static unsigned long game[(sizeof(CMainGameComponent)+3)/4], gui[(sizeof(CPlayerGui)+3)/4];
static unsigned long actor[(sizeof(CCreatureAction_Read)+3)/4], creature[(sizeof(CThingCreatureBase)+3)/4];
static unsigned long player[(sizeof(CPlayer)+3)/4], font[8], bank[8];
static unsigned long tag[4], translated[4];
static unsigned short words[9] = { 'A','B','C','D','E','F','G','H',0 };
static unsigned count, render_calls, bank_calls, assign_calls, player_calls, char_destructions, wide_destructions;
static unsigned mode;
static void check(bool ok) { if (!ok) { printf("read scenario %u failed\n",count); exit(1); } }
static void put(void* base, unsigned off, void* ptr) { memcpy(static_cast<char*>(base)+off,&ptr,sizeof(ptr)); }
static void* get(const void* base, unsigned off) { void* result; memcpy(&result,static_cast<const char*>(base)+off,sizeof(result)); return result; }
CMainGameComponent* CMainGameComponent::PMainGameComponent = reinterpret_cast<CMainGameComponent*>(game);
static CCountedPointer<CPlayerGui> gui_pointer() {
    CCountedPointer<CPlayerGui> p; p.Data = reinterpret_cast<CPlayerGui*>(gui); return p;
}
template<> CCountedPointer<CPlayerGui> CTBaseSingletonNoDefaultAlloc<CPlayerGui>::PClass = gui_pointer();
const CPlayer& CCreatureActionBase::PeekPlayer() const {
    check(this==reinterpret_cast<CCreatureActionBase*>(actor)); ++player_calls;
    return *reinterpret_cast<CPlayer*>(player);
}
CCharString::CCharString() : PStringData(0) {}
CCharString::CCharString(const CCharString& other) : PStringData(other.PStringData) {}
CCharString::~CCharString() { ++char_destructions; }
CWideString::CWideString() : PStringData(0) {}
CWideString::CWideString(const CWideString& other) : PStringData(other.PStringData) {}
CWideString::~CWideString() { ++wide_destructions; }
const CWideString& CWideString::operator=(const CWideString& other) {
    check(get(&other,0)==tag); ++assign_calls; PStringData=other.PStringData; return *this;
}
CCharString CWideString::ToCharString() const {
    check(get(this,0)==tag); return CCharString();
}
const CWideString NGameText::CDataBank::GetTextBySymbol(const CCharString&) const {
    check(this==reinterpret_cast<const NGameText::CDataBank*>(bank)); ++bank_calls; CWideString result;
    put(&result,0,mode ? translated : 0); return result;
}
CBaseObject* CBaseIntelligentPointer::GetPItem() const {
    check(static_cast<const void*>(this)==static_cast<const void*>(reinterpret_cast<char*>(actor)+8));
    return reinterpret_cast<CThingCreatureBase*>(creature);
}
const CMainGameComponent& CThing::PeekComponent() const {
    check(this==reinterpret_cast<CThingCreatureBase*>(creature)); return *CMainGameComponent::Get();
}
void CSubtitleRenderer::SetText(const CFontBank& current, const CWideString& text, unsigned long flags,float duration,bool click_past,bool pause) {
    check(static_cast<const void*>(this)==static_cast<const void*>(reinterpret_cast<char*>(gui)+0x18));
    check(static_cast<const void*>(&current)==font && get(&text,0)==(mode>=2 ? translated : tag));
    check(flags==0x123 && duration==4.0f && !click_past && pause);
    ++render_calls;
}
int main() {
    put(game,0x14,bank); put(game,0x1614c,font); put(actor,0xa8,tag);
    for(unsigned local=0;local<2;++local) for(mode=0;mode<10;++mode) {
        reinterpret_cast<CPlayer*>(player)->Local=local!=0;
        put(translated,0,words); put(translated,4,words+(mode==0 ? 0 : mode-1)); put(translated,8,words+8);
        bank_calls=render_calls=assign_calls=player_calls=wide_destructions=char_destructions=0;
        reinterpret_cast<CCreatureAction_Read*>(actor)->CCreatureAction_Read::PerformAction();
        check(player_calls==1 && bank_calls==local && render_calls==local && assign_calls==(local && mode<2));
        check((char_destructions>0)==(local!=0) && (wide_destructions>0)==(local!=0)); ++count;
    }
    printf("00844600_TEST PASS %u player/translation combinations\n",count); return 0;
}

template <> int __cdecl std::__char_traits_base<unsigned short, unsigned short>::compare(
    const unsigned short* lhs, const unsigned short* rhs, unsigned int count)
{
    unsigned int index;
    for (index = 0; index < count; ++index)
    {
        // First difference decides the order.
        if (lhs[index] != rhs[index])
            return lhs[index] < rhs[index] ? -1 : 1;
    }
    return 0;
}