// Test port (agent C32X) of the Codex pass-32 test for 0x008F18C0.
// Linked against the row object (FABLE_TEST_LINK_SUBJECT); the Codex-local respell of
// 0x004BFFC0 ClearHighlighted is replaced by a host model that forwards to the
// ClearMeshEffect model, as retail 0x004BFFC0 is a single jmp to ClearMeshEffect.
// The pass line is printed with the lowercase address the verifier pass_pattern expects.
#define FABLE_TEST_LINK_SUBJECT
// Leaf: ?UpdateHighlightedCard@CTCTavernGameCardBase@@UAEXXZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_UPDATEAI_VECTOR_SUB_PASS29
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_EFFECT_ENTRY_PASS23
#define FABLE_RETAIL_C3DVECTOR_CROSS_XY_GROUP
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_CTAVERNGAMECARDBASEDEF_HIGHLIGHT_COLOUR_PUBLIC_PASS24
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_DONOR_NAMES_PASS23
#define FABLE_RETAIL_CTHING_GETTC_ASSERT_ID_PASS32
#define FABLE_RETAIL_ASSERT_DEAD_ARM
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGOBJECT
#define FABLE_RETAIL_CTHINGOBJECT_CREATE
#define FABLE_RETAIL_CTCTAVERNGAME
#define FABLE_RETAIL_CTAVERNGAMECARDBASEDEF
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_HIGHLIGHT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CARD_HIGHLIGHT_UPDATE_PASS32
#define FABLE_RETAIL_CTCTAVERNGAME_GETGAMESTATE
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFPOINTER_RELEASE_POINTEE
#define FABLE_RETAIL_CTCTAVERNGAME_GETDEF_OUTOFLINE
#define FABLE_RETAIL_CTAVERNGAMECARDBASEDEF_TYPENAME
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE
#define FABLE_RETAIL_CGAMECOMPONENT
#define FABLE_RETAIL_CCLASSFACTORY
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_SCOPED_PTR
#include "stlport/fable_containers.h"
#include "fable_game.h"
#include "engine/CThingObject.h"
#include "engine/CRightHandedSet.h"
#include "engine/CTavernGameCardBaseDef.h"
#include "engine/CDefClassBase_GetSubDef.h"
#include "engine/CTCTavernGameCardBase.h"
#include "engine/NGraphicAppearance_CTCGraphicAppearance.h"


#include <stdio.h>
#include <string.h>

typedef NGraphicAppearance::CTCGraphicAppearance Appearance;
static unsigned long things[3][(sizeof(CThingObject)+3)/4];
static unsigned long appearances[2][(sizeof(Appearance)+3)/4];
static unsigned long rawDefinition[(sizeof(CTavernGameCardBaseDef)+3)/4];
static unsigned long parentDefinition[(sizeof(CThingBaseDef)+3)/4];
static unsigned long rawTable[(sizeof(CTCTavernGameCardBase)+3)/4];
static unsigned long rawManager[(sizeof(CDefinitionManager)+3)/4];
static C3DVector positions[3];
static int reads[3], clearCalls[2], setCalls[2], soundCalls, infoCalls, managerCalls;
static int madeStrings, freedStrings, errors;
static int tag;
bool __fastcall GFAssertFailed(const char*, const char*, const char*, unsigned long)
{
    ++errors;
    return false;
}
static const char* textOf(const CCharString& text) {return *reinterpret_cast<const char* const*>(&text);}
CCharString::CCharString(const char* text,long length) {
    if(length!=-1) ++errors;
    *reinterpret_cast<const char**>(this)=text;
    ++madeStrings;
}
CCharString::~CCharString() {++freedStrings;}
const C3DVector& CThing::GetPos() const {
    for(int i=0;i<3;++i) if(this==reinterpret_cast<const CThing*>(things[i])){++reads[i];return positions[i];}
    ++errors;return positions[0];
}
static const long subInfo[2]={37,17};
static const void* __fastcall getSubInfo(const CDefClassBase* self,void*,const CCharString& type) {
    ++infoCalls;
    if(self!=reinterpret_cast<const CDefClassBase*>(parentDefinition)||strcmp(textOf(type),"CTavernGameCardBaseDef")) ++errors;
    return subInfo;
}
CDefPointer<CDefClassBase> CDefinitionManager::GetPDefFromGlobalIndex(long index) {
    ++managerCalls;
    if(this!=reinterpret_cast<CDefinitionManager*>(rawManager)||index!=37)++errors;
    CDefPointer<CDefClassBase> result;
    *reinterpret_cast<CDefClassBase**>(&result)=reinterpret_cast<CDefClassBase*>(rawDefinition);
    ++rawDefinition[1];
    return result;
}
unsigned long CTCTavernGame::PlaySoundW(const CCharString& sound) {
    if(this!=reinterpret_cast<CTCTavernGame*>(rawTable)||strcmp(textOf(sound),"TAVERN_GAME_OBJECT_SELECTION_CHANGE")) ++errors;
    ++soundCalls;return 1;
}
void Appearance::ClearMeshEffect(void* owner) {
    if(owner!=rawTable||this!=reinterpret_cast<Appearance*>(appearances[0])&&this!=reinterpret_cast<Appearance*>(appearances[1]))++errors;
    ++clearCalls[this==reinterpret_cast<Appearance*>(appearances[1])];
}
void Appearance::SetAsHighlighted(float width,float screen,const CRGBColour& colour,bool a,bool b,
    NGraphicAppearance::EAppearanceMeshEffectPriority priority,void* owner) {
    if(owner!=rawTable||width!=1.25f+tag||screen!=0.0f||a||b||int(priority)!=3||
        &colour!=reinterpret_cast<const CRGBColour*>(rawDefinition+0x54/4)||*(const unsigned long*)&colour!=0xa052371b||
        this!=reinterpret_cast<Appearance*>(appearances[0])&&this!=reinterpret_cast<Appearance*>(appearances[1])) ++errors;
    ++setCalls[this==reinterpret_cast<Appearance*>(appearances[1])];
}
// Host model of 0x004BFFC0 (retail: jmp ClearMeshEffect).
void NGraphicAppearance::CTCGraphicAppearance::ClearHighlighted(void* owner) {ClearMeshEffect(owner);}
int main() {
    CTCTavernGameCardBase* table=reinterpret_cast<CTCTavernGameCardBase*>(rawTable);
    static void* parentVtable[15];
    parentVtable[14]=(void*)getSubInfo;parentDefinition[0]=(unsigned long)parentVtable;
    parentDefinition[0x1c/4]=(unsigned long)rawManager;
    static unsigned long parentThing[(sizeof(CThing)+3)/4];
    parentThing[0x70/4]=(unsigned long)parentDefinition;rawTable[1]=(unsigned long)parentThing;
    static CCard card[2]; CCard* cards[2]={card,card+1};
    static unsigned long tcMaps[2][3][2];
    for(int j=0;j<2;++j) {
        card[j].Thing=reinterpret_cast<CThingObject*>(things[j+1]);
        tcMaps[j][0][0]=11;tcMaps[j][1][0]=0x5b;tcMaps[j][2][0]=0x9f;
        tcMaps[j][1][1]=(unsigned long)appearances[j];
        things[j+1][0x28/4]=0x08000000;
        things[j+1][0x44/4]=(unsigned long)tcMaps[j];things[j+1][0x48/4]=(unsigned long)(tcMaps[j]+3);
        things[j+1][0x4c/4]=(unsigned long)(tcMaps[j]+3);
    }
    table->Pointer=reinterpret_cast<CThingObject*>(things[0]);
    unsigned long cases=0;
    for(tag=0;tag<2;++tag)for(int axes=0;axes<2;++axes)for(int state=0;state<2;++state)
     for(int length=0;length<3;++length)for(int previous=-1;previous<2;++previous)
      for(int px=-5;px<=5;++px)for(int py=-3;py<=3;++py) {
        rawDefinition[1]=4;rawDefinition[0x54/4]=0xa052371b;
        const float halfX=1.0f+tag,halfY=2.0f-tag;
        *(float*)(rawDefinition+0x2c/4)=2*halfX;*(float*)(rawDefinition+0x30/4)=2*halfY;
        *(float*)(rawDefinition+0x50/4)=1.25f+tag;
        C3DVector* basis=(C3DVector*)&table->GamePositionRHSet;
        basis[0]=C3DVector(0,0,1);basis[1]=axes?C3DVector(1,0,0):C3DVector(0,1,0);
        table->GamePositionPos=C3DVector(2,-3,7);
        for(int id=0;id<3;++id) {
            float x=id==0?float(px):float(id-1)*2-1;
            float y=id==0?float(py):float(id-1);
            positions[id]=axes?C3DVector(y+2,-x-3,7+10*id):C3DVector(x+2,y-3,7+10*id);
        }
        rawTable[0x128/4]=(unsigned long)cards;rawTable[0x12c/4]=(unsigned long)(cards+length);rawTable[0x130/4]=(unsigned long)(cards+2);
        rawTable[0xc0/4]=state?23:22;table->HighlightedCard=previous<0?0:cards[previous];
        memset(reads,0,sizeof(reads));memset(clearCalls,0,sizeof(clearCalls));memset(setCalls,0,sizeof(setCalls));
        soundCalls=infoCalls=managerCalls=madeStrings=freedStrings=errors=0;
        table->CTCTavernGameCardBase::UpdateHighlightedCard();
        int expected=-1,visited=0;
        if(state)for(int k=0;k<length;++k) {
            ++visited;
            if(px>=2*k-1-halfX&&px<=2*k-1+halfX&&py>=k-halfY&&py<=k+halfY){expected=k;break;}
        }
        int sound=expected>=0&&previous!=expected;
        if(table->HighlightedCard!=(expected<0?0:cards[expected])||reads[0]!=1||reads[1]!=(visited>0)||reads[2]!=(visited>1)||
            clearCalls[0]!=(previous==0)||clearCalls[1]!=(previous==1)||setCalls[0]!=(expected==0)||setCalls[1]!=(expected==1)||
            soundCalls!=sound||infoCalls!=1||managerCalls!=1||madeStrings!=1+sound||freedStrings!=madeStrings||rawDefinition[1]!=4||errors) {
            printf("case %lu previous %d expected %d errors %d refs %lu\n",cases,previous,expected,errors,rawDefinition[1]);return 1;
        }
        ++cases;
      }
    printf("008f18c0_TEST PASS %lu cases\n",cases);return 0;
}