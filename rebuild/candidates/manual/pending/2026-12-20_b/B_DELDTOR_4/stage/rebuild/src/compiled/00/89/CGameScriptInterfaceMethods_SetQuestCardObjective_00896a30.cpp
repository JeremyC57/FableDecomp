// CGameScriptInterface::SetQuestCardObjective -- update objective and play the hero log-entry cue
// Leaf: ?SetQuestCardObjective@CGameScriptInterfaceMethods@@QBEXABVCCharString@@000@Z
// Plan phase 4 (2026-11-05), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end().
#define FABLE_RETAIL_CTCQUESTCARD_FLAT_ISVIGNETTE   // NF291: IsVignette 0x007022E0 from CTCQuestCard.h (Ego_r + FableWin QBE). Retail00896A30,294 bytes.
// Name fix (agentNF7 2026-11-10): 0x013B89FC bound as the PDB's CTBaseSingletonNoDefaultAlloc<CQuestManager>::PClass through the shared engine/CTBaseSingletonNoDefaultAlloc.h (was a private stand-in global).
#include "fable_compiler.h"
#include "engine/CGameScriptInterface.h"
#include "engine/CPlayerManager.h"
#define CPlayer CPlayerPdb
#include "engine/CPlayer.h"
#undef CPlayer
#include "engine/CTCHeroStats.h"
#include "fable_string.h"
#include "engine/_quarantine/CTCInventoryBase.h"
class CTCBase;
enum ETCInterfaceType { };                                   // CTCBase interface type (values unused here)
#include "engine/CVectorMap.h"
typedef std::pair<ETCInterfaceType, CTCBase*> ComponentEntry;template <> class CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > { public:ComponentEntry *Start,*Finish,*Capacity;ComponentEntry* LowerBound(const ETCInterfaceType& key);};
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > ComponentMap; //0040F020
struct CThingNative{void* VTable;unsigned char Base[0x1c];unsigned int UsingComponents[9];ComponentMap Components;unsigned char Rest[0x41];unsigned char DeletedFlags;bool IsDead()const{return(DeletedFlags&1)!=0;}};
class CThingPlayerCreature : public CThingNative { };
class CPlayer : public CPlayerPdb { public: CThingPlayerCreature* GetPControlledCreature() const; }; //00487DC0

#include "engine/CQuestManager.h"
#include "engine/CTCQuestCard.h"
#include "engine/CTCBase.h"
struct QuestManagerMethods:CQuestManager{bool SetQuestCardObjective(const CCharString&,const CCharString&,const CCharString&,const CCharString&);bool IsQuestCardActive(const CCharString&)const;CThingNative* GetActiveQuestCardFromScriptName(const CCharString&)const;}; //004B0D30,004AF610,004B0C80
#include "engine/CTBaseSingletonNoDefaultAlloc.h"
// 0x013B89FC = CTBaseSingletonNoDefaultAlloc<CQuestManager>::PClass (private static; reached through the public inline Get())
struct QuestCardMethods:CTCQuestCard{}; //007022E0 IsVignette: the CTCQuestCard.h member (NF291; was declared on this stand-in); reads native Def+59, donor+5D differs due vector stride
class CCharString;
class CTCSoundPlayer { public:
    unsigned long PlayAttachedCriteria(CCharString const&a0, bool a1, bool a2, bool a3, long a4);   // 0x0066BD00 (Ego_r.pdb ?PlayAttachedCriteria@CTCSoundPlayer@@QAEKABVCCharString@@_N11J@Z)
};
struct SoundPlayerMethods:CTCBase{}; //0066BD00 returns sound handle, forwards to internal0066B120
FABLE_FORCEINLINE void PlayLogCue(SoundPlayerMethods* sound){CCharString cue("LOG_ENTRY",-1);((CTCSoundPlayer*)sound)->PlayAttachedCriteria(cue, false, true, false, -1);}
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_IS_THING_ALIVE_PLAYERCREATURE_SPEED_OWNER   // 0x0043DBD0, called with a visible body (VC7.1 then knows the reference is not kept)
#include "engine/ThingAlive.h"
struct CGameScriptInterfaceMethods:CGameScriptInterface{void SetQuestCardObjective(const CCharString&,const CCharString&,const CCharString&,const CCharString&)const;};
void CGameScriptInterfaceMethods::SetQuestCardObjective(const CCharString& quest,const CCharString& objective,const CCharString& region,const CCharString& extra)const{
 if(reinterpret_cast<QuestManagerMethods*>(&CTBaseSingletonNoDefaultAlloc<CQuestManager>::Get())->SetQuestCardObjective(quest,objective,region,extra)&&reinterpret_cast<QuestManagerMethods*>(&CTBaseSingletonNoDefaultAlloc<CQuestManager>::Get())->IsQuestCardActive(quest)){
 CThingNative* card=reinterpret_cast<QuestManagerMethods*>(&CTBaseSingletonNoDefaultAlloc<CQuestManager>::Get())->GetActiveQuestCardFromScriptName(quest);if(card&&!(card->DeletedFlags&1)&&(card->UsingComponents[3]&0x1000)){
 ComponentMap* map=&card->Components;ComponentEntry* it=map->LowerBound((ETCInterfaceType)108);ComponentEntry* end=map->Finish;QuestCardMethods* tc=static_cast<QuestCardMethods*>(((void*)(it==end||it->first>108?end:it)->second));if(!tc->IsVignette()){
 CThingPlayerCreature* hero=PlayerManager->GetMainPlayer().GetPControlledCreature();if(IS_THING_ALIVE(hero)&&(hero->UsingComponents[0]&0x10000)){
 ComponentMap* soundMap=&hero->Components;ComponentEntry* soundIt=soundMap->LowerBound((ETCInterfaceType)16);ComponentEntry* soundEnd=soundMap->Finish;SoundPlayerMethods* sound=static_cast<SoundPlayerMethods*>(((void*)(soundIt==soundEnd||soundIt->first>16?soundEnd:soundIt)->second));PlayLogCue(sound);
 }}}}
}