#define FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_STLP_TREE_CONSTFIND
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define FABLE_RETAIL_STLP_LIST_SIZE_DISTANCE
#define FABLE_RETAIL_STLP_LIST_PUSHBACK_NOINLINE
#define FABLE_RETAIL_STLP_RB_INCREMENT_SIZE_OWNER_PASS27
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
// Leaf: ?GetBestSpeechForCreature@CombatDialogueManager@@QBEKABVCThingCreatureBase@@0ABVCCombatManager@@@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_LEADER_INITIALISE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_PEEKTC_ORIGINAL_CHAIN
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGPHYSICAL_HEALTH_PERCENTAGE
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_WORLDFRAME
#define FABLE_RETAIL_CMAINGAMECOMPONENT_WORLD
#define FABLE_RETAIL_CMAINGAMECOMPONENT_GETWORLD
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_MESSAGEEVENTMANAGER
#define FABLE_RETAIL_COMBAT_DIALOGUE_EVENTS_PASS32
#define FABLE_RETAIL_CTCENTITYEVENTS
#define FABLE_RETAIL_CTCENTITYEVENTS_GETEVENT_BODY
#define FABLE_RETAIL_STLP_LIST_REVERSE
#define FABLE_RETAIL_STLP_LIST

#define FABLE_RETAIL_NENTITYEVENTS_BASE_ORIGINAL_PASS26
#define FABLE_RETAIL_NCREATUREMODE_QUERIES
#define FABLE_RETAIL_CMESSAGEEVENT
#define FABLE_RETAIL_CMESSAGEEVENTFILTERS
#define FABLE_RETAIL_CMESSAGEEVENTFILTERS_ISOFTYPE_CTOR
#define FABLE_RETAIL_CMESSAGEEVENTMANAGER_FINDALL
#define FABLE_RETAIL_CTCWIFE_MARRY
#define FABLE_RETAIL_COPINIONREACTIONMANAGER
#include "engine/CThingCreatureBase.h"
#include "engine/CCombatManager.h"
#include "engine/CCombatDialogueDef.h"
#include "engine/CMainGameComponent.h"
#include "engine/CWorld.h"
#include "engine/GFRandom.h"
#include "engine/NCreatureMode.h"
#include "engine/EOpinionAttitudeType.h"
#include "engine/COpinionReactionManager.h"
#include "engine/NEntityEvents_CEventHitThing.h"
#include "engine/NEntityEvents_CEventExpressionPerformedTo.h"
#include "engine/NEntityEvents_CEventFilter_None.h"
#include "engine/CTCEntityEvents.h"
#include "engine/CMessageEventManager.h"
#include "engine/CMessageEventFilters.h"


// The input graph uses the retail object fields and actual list sentinel links.
// Only calls crossing the speech system's boundary are replaced here.
template<class T> static T& field(void* object, unsigned offset)
{
    return *reinterpret_cast<T*>(static_cast<unsigned char*>(object) + offset);
}
static unsigned long component_data[(sizeof(CMainGameComponent)+3)/4];
static unsigned long creature_data[(sizeof(CThingCreatureBase)+3)/4], enemy_data[(sizeof(CThingCreatureBase)+3)/4];
static unsigned long peer_data[(sizeof(CThingCreatureBase)+3)/4];
static unsigned long info_data[(sizeof(CCombatantInfo)+3)/4];
static bool allowed, enemy_down, peer_down;
static float health;
static long frame;
static unsigned long seed;
static EOpinionAttitudeType attitude;
CMainGameComponent* CMainGameComponent::PMainGameComponent = reinterpret_cast<CMainGameComponent*>(component_data);
inline bool CombatDialogueManager::IsSpeechAllowed(const CThingCreatureBase& c) const
{
    return static_cast<const void*>(&c) == creature_data && allowed;
}
inline long CMainGameComponent::GetCurrentWorldFrame() const { return frame; }
inline unsigned long* CWorld::GetWorldSeed() const { return &seed; }
inline long __fastcall GFROR13(unsigned long x) { return (x >> 13) | (x << 19); }
inline bool __fastcall NCreatureMode::IsKnockedDown(const CThing& c)
{
    if (static_cast<const void*>(&c)==enemy_data) return enemy_down;
    if (static_cast<const void*>(&c)==peer_data) return peer_down;
    return false;
}
inline float CThingPhysical::GetHealthPercentage() const { return health; }
inline EOpinionReactionType COpinionReactionManager::GetAttitudeOrReactionType(const CThing&, bool, const bool*, const CTCOpinionSource*) const { return (EOpinionReactionType)0; }
inline EOpinionAttitudeType COpinionReactionManager::GetThingAttitudeToPlayer(const CThing&)const {return attitude;}
inline const CCombatantInfo& CCombatManager::GetCombatantInfo(const CThingCreatureBase&)const
{
    return *reinterpret_cast<CCombatantInfo*>(info_data);
}
#ifndef FABLE_TEST_WITH_MESSAGES
inline bool CMessageEventFilter_IsOfType::operator()(const CMessageEvent& event) const { return event.Type==Type; }
#endif

typedef unsigned char* Bytes;
struct ListNode {ListNode* next; ListNode* prev;};
static void empty(ListNode& head) {head.next=&head;head.prev=&head;}
static void append(ListNode& head,ListNode& node)
{
    node.prev=head.prev;node.next=&head;head.prev->next=&node;head.prev=&node;
}
struct EventNode {ListNode node; void* event; void* info;};
struct EventObject {void** table;long frame;unsigned char data[16];};
static NEntityEvents::EEventType __fastcall hit_type(void*) {return NEntityEvents::EVENT_HIT_THING;}
static NEntityEvents::EEventType __fastcall expression_type(void*) {return NEntityEvents::EVENT_EXPRESSION_PERFORMED_TO;}
static void events(void* slot,void* component,void* entries,ListNode& list)
{
    field<unsigned long>(slot,0x28)=4;
    field<long>(entries,0)=0x42;
    field<void*>(entries,4)=component;
    field<void*>(slot,0x44)=entries;
    field<void*>(slot,0x48)=static_cast<char*>(entries)+8;
    field<void*>(component,0xc)=&list;
}
struct GroupNode {unsigned color;GroupNode* parent;GroupNode* left;GroupNode* right;unsigned long key;long next_frame;};
struct AttackerNode {unsigned color;AttackerNode* parent;AttackerNode* left;AttackerNode* right;unsigned __int64 id;void* creature;};
template<class T> static void require(T fn) { if (!fn) abort(); }
int main()
{
    require(&CombatDialogueManager::IsSpeechAllowed);
    require(&CMainGameComponent::GetCurrentWorldFrame);
    require(&CWorld::GetWorldSeed);
    require(&GFROR13);
    require(&NCreatureMode::IsKnockedDown);
    require(&CThingPhysical::GetHealthPercentage);
    require(&COpinionReactionManager::GetAttitudeType);
    require(&COpinionReactionManager::GetThingAttitudeToPlayer);
    typedef const CCombatantInfo& (CCombatManager::*Lookup)(const CThingCreatureBase&) const;
    require(static_cast<Lookup>(&CCombatManager::GetCombatantInfo));
#ifndef FABLE_TEST_WITH_MESSAGES
    require(&CMessageEventFilter_IsOfType::operator());
#endif
    unsigned long dlg[(sizeof(CombatDialogueManager)+3)/4]={0},def[(sizeof(CCombatDialogueDef)+3)/4]={0};
    unsigned long world[(sizeof(CWorld)+3)/4]={0},message_manager[2]={0},combat_manager[(sizeof(CCombatManager)+3)/4]={0};
    unsigned long entries1[2]={0},entries2[2]={0},tc1[4]={0},tc2[4]={0},opinion[4]={0};
    field<void*>(component_data,0x24)=world;field<void*>(world,0x60)=message_manager;field<void*>(world,0x74)=opinion;
    field<void*>(dlg,0x0c)=def;
    const unsigned offsets[]={0x7c,0x6c,0x5c,0x58,0x80,0x78,0x84};
    for(unsigned k=0;k<7;++k) field<long>(def,offsets[k])=10+k;
    GroupNode sentinel={0},groups[3]={0};
    const unsigned long keys[]={10,13,14};
    for(int j=0;j<3;++j) groups[j].key=keys[j];
    sentinel.parent=&groups[1];sentinel.left=groups;sentinel.right=&groups[2];groups[1].parent=&sentinel;
    groups[1].left=groups;groups[1].right=&groups[2];groups[0].parent=groups[2].parent=&groups[1];field<void*>(dlg,0)=&sentinel;
    ListNode le,lh,lm;
    events(creature_data,tc1,entries1,le);events(enemy_data,tc2,entries2,lh);
    unsigned long message_space[2][2+(sizeof(CMessageEvent)+3)/4]={0};field<void*>(message_manager,4)=&lm;
    void* vhit[2]={0,(void*)hit_type},*vexp[2]={0,(void*)expression_type};
    EventObject hit={vhit,0,{0}},exp={vexp,0,{0}};
    EventNode hitnode={{0,0},&hit,0},expnode={{0,0},&exp,0},wrongnode={{0,0},&exp,0};
    AttackerNode aheader={0},attackers[2]={0};
    attackers[0].creature=creature_data; attackers[1].creature=peer_data;
    field<void*>(info_data,0x34)=&aheader;
    CThingCreatureBase& c=*reinterpret_cast<CThingCreatureBase*>(creature_data);
    CThingCreatureBase& e=*reinterpret_cast<CThingCreatureBase*>(enemy_data);
    CombatDialogueManager& manager=*reinterpret_cast<CombatDialogueManager*>(dlg);
    CCombatManager& combat=*reinterpret_cast<CCombatManager*>(combat_manager);
    unsigned runs=0;
    const unsigned long seeds[]={1,2,43,114};
    for(unsigned i=0;i<65536;++i) {
        allowed=(i&1)!=0; frame=31;
        for(int g=0;g<3;++g)groups[g].next_frame=(i&(2<<g)) ? frame : frame+1;
        empty(le);empty(lh);empty(lm);
        bool has_hit=(i&16)!=0,decapitate=(i&32)!=0,has_exp=(i&64)!=0;
        hit.data[12]=(unsigned char)decapitate;
        if(has_hit)append(lh,hitnode.node);
        append(lh,wrongnode.node);
        if(has_exp)append(le,expnode.node);
        bool has_spell=(i&128)!=0;
        field<long>(message_space[0]+2,8)=7;
        field<long>(message_space[1]+2,8)=68;
        append(lm,*reinterpret_cast<ListNode*>(message_space[0]));
        if(has_spell)append(lm,*reinterpret_cast<ListNode*>(message_space[1]));
        enemy_down=(i&256)!=0;peer_down=(i&512)!=0;
        bool has_peer=(i&1024)!=0;
        aheader.parent=&attackers[0];aheader.left=&attackers[0];aheader.right=has_peer?&attackers[1]:&attackers[0];
        attackers[0].parent=&aheader;attackers[0].right=has_peer?&attackers[1]:0;attackers[1].parent=&attackers[0];
        health=(i&2048)?0.149f:0.15f; bool enemy_ai=(i&4096)!=0;field<unsigned char>(enemy_data,0x10)=enemy_ai?2:1;
        seed=seeds[((i>>13)&1)|((i>>14)&2)]; unsigned long old=seed, stepped=old*0x24a1UL+0x24dfUL;
        unsigned long rotated=(stepped>>13)|(stepped<<19);
        attitude=(i&16384)?OPINION_ATTITUDE_TYPE_FEAR:OPINION_ATTITUDE_TYPE_LOVE;
        unsigned expected=12;
        if(!allowed) expected=0;
        else if(groups[0].next_frame<=frame && has_hit && decapitate) expected=10;
        else if(enemy_down) expected=11;
        else if(has_exp) expected=12;
        else if(groups[1].next_frame<=frame && has_spell) expected=13;
        else if(groups[2].next_frame<=frame && has_peer && peer_down) expected=14;
        else if(health<0.15f) expected=15;
        else if(enemy_ai && rotated%100>50 && attitude==OPINION_ATTITUDE_TYPE_FEAR) expected=16;
        bool draw=allowed && !(groups[0].next_frame<=frame && has_hit && decapitate) && !enemy_down && !has_exp
            && !(groups[1].next_frame<=frame && has_spell) && !(groups[2].next_frame<=frame && has_peer && peer_down)
            && health>=0.15f && enemy_ai;
        unsigned got=manager.GetBestSpeechForCreature(c,e,combat);
        if(got!=expected || seed!=(draw?rotated:old)) {printf("case %lu expected %u got %u\n",(unsigned long)i,expected,got);return 1;}
        ++runs;
    }
    printf("%u cases\n008af990_TEST PASS\n",runs);return 0;
}

// Instantiate the shared const lookup with the exact key, pair, traits and allocator.
namespace std {
typedef pair<const unsigned long,CombatDialogueManager::TSpeechGroupInfo> SpeechValue;
typedef _Rb_tree<unsigned long,SpeechValue,_Select1st<SpeechValue>,less<unsigned long>,allocator<SpeechValue> > SpeechTree;
template SpeechTree::const_iterator SpeechTree::find(const unsigned long&) const;
}
