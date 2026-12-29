// public: struct std::_List_iterator<class NUISystem::CActionParam *, struct std::_Nonconst_traits<class NUISystem::CActionParam *>> __thiscall std::list<class NUISystem::CActionParam *, class std::allo
// Leaf: ?begin@?$list@PAVCActionParam@NUISystem@@V?$allocator@PAVCActionParam@NUISystem@@@std@@@std@@QAE?AU?$_List_iterator@PAVCActionParam@NUISystem@@U?$_Nonconst_traits@PAVCActionParam@NUISystem@@@std@@@2@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00429A85; MATCH, and the COMDAT is identical (bytes, relocation names) to the caller's copy.
// Identity (LF23, LF22_TINST_B1; best evidence, one source): the retail caller 0x0041E6D3 (NUISystem::CManager::Action) binds this address under
//   exactly this spelling (census) and emits a pick-any copy of it that is byte-identical to this function; no PDB name
//   set lists this instance (descriptive_names basis one-source:caller-binding).
//   Was the stand-in spelling ?begin@?$list@PAVCList@NUISystem@@V?$allocator@PAVCList@NUISystem@@@std@@@std@@QAE?AU?$_List_iterator@PAVCList....
// Model: the caller 0x0041E6D3's own declarations (its directives, forward declarations and type definitions, no function bodies) and one
//   explicit instantiation of the member (FZ2 template-instance generator, tinst3; generated at 61ffd082fe).
// Cleanup: carries the caller's row-local model (owner decision EXTRA_RULES b8b2bf130d: allowed, listed in LOCAL_MODEL_CLEANUP.tsv).
// Size mode: 0x00429A85 is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_REVERSE
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_CONSTFIND    
#define FABLE_RETAIL_STLP_BITSET_TEST_DECL
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CMANAGER
#define FABLE_RETAIL_CMANAGER_ACTION
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_PLAYERMANAGER
#define FABLE_RETAIL_CMAINGAMECOMPONENT_GETPLAYERMANAGER
#define FABLE_RETAIL_CMAINGAMECOMPONENT_GETWORLD
#define FABLE_RETAIL_CPLAYERMANAGER
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CACTIONPARAMULONG
#define FABLE_RETAIL_CACTIONPARAMSLONG
#define FABLE_RETAIL_CACTIONPARAMFLOAT
#define FABLE_RETAIL_CCOUNTEDPOINTER_CALLED_CTOR
#define FABLE_RETAIL_CCOUNTEDPOINTER_VISIBLE_CALLED_CTOR
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CLIST
#define FABLE_RETAIL_PASS22_SLIDER_PROCESS_EVENT    
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCHERO_TITLE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_VTABLE
#define FABLE_RETAIL_CTCINVENTORYBASE_ISOPEN
#define FABLE_RETAIL_CUSERPROFILEMANAGER_SETTERS
#define FABLE_RETAIL_CGAMEEVENT_CTOR
#define FABLE_RETAIL_CMAINGAMECOMPONENT_ADDGAMEEVENT
#define FABLE_RETAIL_CSPELLCONTAINERLIST_VIRTUALS
#define FABLE_RETAIL_CACTIONPARAMEBOOL
#define FABLE_RETAIL_CWIDESTRING_TEXT_EQ
#define FABLE_RETAIL_CWIDESTRING_TEXT_EQ_HELPER
#define FABLE_RETAIL_CWIDESTRING_FORCEINLINE_EQ
#define FABLE_RETAIL_CWIDESTRING_FORCEINLINE_DATA_TEXT_EQ
#define FABLE_RETAIL_STLP_LIST_NOINLINE_NE
#define FABLE_RETAIL_STLP_MAP_FORCEINLINE_BEGIN
#define FABLE_RETAIL_C2DVECTOR_FORCEINLINE_CTOR
#define FABLE_RETAIL_C2DEXTENTSI_FORCEINLINE_CTOR
#define FABLE_RETAIL_CSURFACE_FORCEINLINE_DTOR
#define FABLE_RETAIL_CMENUENTRY_ACTION
#define FABLE_RETAIL_CMENUENTRY_GFORCEPROCESSING    
#define FABLE_RETAIL_CSPRITE_PUBLIC_TEXTURE
#define FABLE_RETAIL_CTEXTURE
#define FABLE_RETAIL_CTEXTURE_SIZED
#define FABLE_RETAIL_CSURFACE
#define FABLE_RETAIL_CSURFACE_COPYFROMMEMORY
#define FABLE_RETAIL_CSURFACE_BITMAP
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CTCINVENTORYBASE_PERITEMDATA
#define FABLE_RETAIL_CACTION_ISVALID
#define FABLE_RETAIL_CPIXELFORMAT
#define FABLE_RETAIL_CCLICKABLE_SHARED_ACTION
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CTCHero.h"
#include "engine/NInventory_CTCInventoryBase.h"
#include "engine/CGameEvent.h"
#include "engine/CMainGameComponent.h"
#include "engine/CPlayerManager.h"
#include "engine/CPlayer.h"
#include "engine/NUISystem_CManager.h"
#include "engine/NUISystem_CComponent.h"
#include "engine/NUISystem_CAction.h"
#include "engine/NUISystem_CActionParamULONG.h"
#include "engine/NUISystem_CActionParamSLONG.h"
#include "engine/NUISystem_CActionParamFloat.h"
#include "engine/NUISystem_CActionParamString.h"
#include "engine/NUISystem_CDeletion.h"
#include "engine/NUISystem_CSprite.h"
#include "engine/NUISystem_CList.h"
#include "engine/NUISystem_CSpellContainerList.h"
#include "engine/NUISystem_CUIState.h"
#include "engine/CCountedPointer.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CDefClassBase.h"
#include "engine/CUserProfileManager.h"
#include "engine/CASoundManager.h"
#include "engine/NUISystem_CActionParamEBOOL.h"
#include "engine/NUISystem_CMenuEntry.h"
#include "engine/NUISystem_CMesh.h"
#include "engine/NUISystem_CViewport.h"
#include "engine/NUISystem_CText.h"
#include "engine/NUISystem_CEditBox.h"
#include "engine/NUISystem_CUIMiscThingsDef.h"
#include "engine/C2DExtentsI.h"
#include "engine/CPixelFormat.h"
#include "engine/CTexture.h"
#include "engine/CSurface.h"
class CObjectAugmentationsDef : public CDefClassBase { };
#pragma pack(push, 1)
class CEngineGraphic {
public:
     
     
     
    CEngineGraphic();
    CEngineGraphic(EEngineGraphicType type, unsigned long bankIndex, float animStep, float renderSizeX, bool additiveAlpha);
    unsigned long BankIndex;                                          
    float AnimStep;                                                   
    float RenderSizeX;                                                
    bool AdditiveAlpha;                                               
    unsigned char Type;                                               
};
#pragma pack(pop)
class CThingBaseDef : public CDefClassBase { };
class CThingObjectDef : public CThingBaseDef {
public:
    unsigned char _pad_0x25[0x70 - sizeof(CThingBaseDef)];
    CEngineGraphic Graphic;                                           
};
class CAnimationEntry {
public:
    long AnimIndex;                                                   
};
class CAnimFilterBase {                                               
public:
    virtual bool Accept(const CAnimationEntry* entry) const;          
    virtual CAnimFilterBase* Clone() const;
    ~CAnimFilterBase() { }
};
class CAnimFilterNoGroup : public CAnimFilterBase {                   
public:
    virtual bool Accept(const CAnimationEntry* entry) const;          
    virtual CAnimFilterBase* Clone() const;                           
};
class CAnimationSet {
public:
 public: CAnimationEntry const& GetAnim(CCharString const&, long, CAnimFilterBase const&) const; };
class CAppearanceDef : public CDefClassBase {
public:
    unsigned char _pad_0x25[0x34 - sizeof(CDefClassBase)];
    CAnimationSet Animation;                                          
};
enum EWeaponClass { };
class CWeaponDef : public CDefClassBase {
public:
    unsigned char _pad_0x25[0x2c - sizeof(CDefClassBase)];
    EWeaponClass Class;                                               
};
class CAugmentationDef : public CDefClassBase {
public:
    unsigned char _pad_0x25[0x30 - sizeof(CDefClassBase)];
    unsigned long InventoryGraphic;                                   
};
namespace std {
template <class _InputIter, class _Tp> _InputIter __fastcall find(_InputIter first, _InputIter last, const _Tp& val)
{
    while (first != last && !(*first == val))
        ++first;
    return first;
}
}
#pragma auto_inline(off)
template <class T> bool CDefinitionManager::GetDef(long index, CDefPointer<const T>* out) const
{
    if (index <= 0)
        return false;
    CDefPointer<const CDefClassBase> def = GetPDefFromGlobalIndex(index);
    if (def.IsNull())
        return false;
    out->SetDynamicCast(def);
    return true;
}
template <> bool CDefClassBase::GetSubDef<CObjectAugmentationsDef>(CDefPointer<const CObjectAugmentationsDef>* out) const;
template <> bool CDefClassBase::GetSubDef<CAppearanceDef>(CDefPointer<const CAppearanceDef>* out) const;
template <> bool CDefClassBase::GetSubDef<CWeaponDef>(CDefPointer<const CWeaponDef>* out) const;
template <> bool CDefClassBase::GetSubDef<CAugmentationDef>(CDefPointer<const CAugmentationDef>* out) const;
#pragma auto_inline(on)
enum EHeroAbility { };
enum EHeroTrainableStatType { };
class CThingPlayerCreature : public CThing { };
inline CThingPlayerCreature* CPlayer::GetPPlayerCharacter() const { return PlayerCharacter.Get(); }
class CTCHeroStats {
public:
    long GetMoralityMax() const;                                      
    void SetMorality(long morality);                                  
    void ForceRenownLevelTo(long level);                              
    unsigned char _pad_0x00[0x74];
    long RenownMaxLevel;                                              
    unsigned char _pad_0x78[0x10c - 0x78];
    long NumTeleports;                                                
};
class CTCInventoryWeapons : public NInventory::CTCInventoryBase {
public:
    virtual const std::vector<long>& GetInitialItems() const;         
    virtual NUISystem::CComponent* ConstructScreenPC(NUISystem::CComponent*);    
    void SetThingAsActiveWeapon(long, NUISystem::CComponent*);        
    void RefreshWeaponDescriptions();                                 
    void AugmentWeapon(long, long, bool&);                            
    long GetFreeAugmentationSlotForWeapon(long);                      
    static const CCharString& __fastcall GetWeaponDescriptionString();    
    static const CCharString& __fastcall GetWeaponTitleString();      
    float GetActiveMeleeWeaponDamage() const;                         
    float GetActiveProjectileWeaponDamage() const;                    
    void ConstructWeaponDescriptionContainer(NUISystem::CComponent*, long, float) const;    
    void SetWeaponMappingToMenuEntry(NUISystem::CComponent*, long);   
    void AddComponentToAvailableWeaponsEntries(NUISystem::CComponent*);    
    void RefreshAugmentationsLeftDescriptions();                      
    unsigned char _pad_0x130[0x198 - 0x130];
    std::list<NUISystem::CComponent*> AvailableWeaponsEntries;       
};
class CTCInventoryMap : public NInventory::CTCInventoryBase {
public:
    bool IsTeleportValid() const;                                     
    void TeleportHeroToRegionTeleporter(long) const;                  
    void TeleportHeroToGuildSealRecallLocation() const;               
    NUISystem::CComponent* ConstructQuestsScreen(NUISystem::CComponent*);    
    void DropQuest(long);                                             
    NUISystem::CComponent* ConstructLogbookList(NUISystem::CComponent*);        
    NUISystem::CComponent* ConstructLogbookListPC(NUISystem::CComponent*);      
    NUISystem::CComponent* ConstructQuestsScreenPC(NUISystem::CComponent*);     
};
class CTCInventoryQuests : public NInventory::CTCInventoryBase {
public:
    void TakeQuest(long);                                             
    void TeleportToBoastingPodium();                                  
    long GetQuestPositionAndRemoveIt(long);                           
};
class CTCInventoryExperience : public NInventory::CTCInventoryBase {
public:
    void BuyAbility(EHeroAbility, long);                              
    void BuyStat(EHeroTrainableStatType, long);                       
    void UndoBuyAbility(EHeroAbility, bool);                          
    void UndoBuyStat(EHeroTrainableStatType, bool);                   
    bool IsTutorialPlayed(const CCharString&);                        
    unsigned char _pad_0x130[0x134 - 0x130];
    std::map<CCharString, unsigned long> TutorialSoundHandles;        
};
class CTCInventory : public NInventory::CTCInventoryBase {
public:
    virtual const std::vector<long>& GetInitialItems() const;         
    virtual NUISystem::CComponent* ConstructScreenPC(NUISystem::CComponent*);    
    void SetThingAsQuickAccessItem(long, long, bool);                 
    void AdjustGameplayOptionsSliders();                              
    void AdjustAudioOptionsSliders();                                 
    void AdjustVideoOptionsSliders();                                 
    void ConstructStyleCardsScreen(long, long, long, NUISystem::CComponent*);      
    void ConstructStyleCardsScreenPC(long, long, long, NUISystem::CComponent*);    
    void AssignThingPC(long, unsigned long, NUISystem::CComponent*);               
    void UnAssignThingPC(unsigned long, NUISystem::CComponent*);                   
    void AssignThingSwappingPC(long, unsigned long, long, NUISystem::CComponent*, NUISystem::CComponent*);    
    static const CCharString& __fastcall GetItemDescriptionString();  
    static const CCharString& __fastcall GetItemNameTableString();    
    static const CCharString& __fastcall GetItemIconString();         
    void ConstructItemDescription(CWideString&, long);                
    void SetEditBoxValues();                                          
    void DeactivateAllEditBoxes(bool);                                
    void SetThingToAssign(long thing) { ThingToAssign = thing; }                   
    void SetThingSlotToSwap(long slot) { ThingSlotToSwap = slot; }                 
    void SetComponentSlotToSwap(NUISystem::CComponent* component) { PComponentSlotToSwap = component; }    
     
     
    long GetThingSlotToSwap() { return ThingSlotToSwap; }
    NUISystem::CComponent* GetComponentSlotToSwap() { return PComponentSlotToSwap; }
    unsigned char _pad_0x130[0x134 - 0x130];
    long ThingToAssign;                                               
    long ThingSlotToSwap;                                             
    NUISystem::CComponent* PComponentSlotToSwap;                      
    unsigned char _pad_0x140[0x21c - 0x140];
    long CurrentOpenMenu;                                             
};
class CTCInventoryClothing : public NInventory::CTCInventoryBase {
public:
    void AddClothing(long);                                           
    void RefreshDescriptions();                                       
    void AddClothingToMannequin(long);                                
    void ResetMannequin();                                            
    NUISystem::CComponent* ConstructScreenPC(NUISystem::CComponent*);    
    static const CCharString& __fastcall GetClothingDescriptionString();    
    static const CCharString& __fastcall GetClothingIconString();     
    static const CCharString& __fastcall GetClothingTitleString();    
    void SetClothingMappingToMenuEntry(NUISystem::CComponent*, long);    
};
class CTCInventoryStats : public NInventory::CTCInventoryBase {
public:
    virtual NUISystem::CComponent* ConstructPersonalityList(NUISystem::CComponent*);    
    virtual NUISystem::CComponent* ConstructExperienceList(NUISystem::CComponent*);     
    virtual NUISystem::CComponent* ConstructExperienceListPC(NUISystem::CComponent*);   
    virtual NUISystem::CComponent* ConstructPersonalityListPC(NUISystem::CComponent*);  
    static CWideString __fastcall GetXString();                       
};
class CHeroAbilityDef : public CDefClassBase {
public:
    unsigned char _pad_0x0c[0x98 - sizeof(CDefClassBase)];
    long ABXYPriority;                                                
};
class CTCInventoryAbilities : public NInventory::CTCInventoryBase {
public:
    void AssignAbility(long, unsigned long);                          
    void UnAssignAbility(unsigned long);                              
    void AssignAbilityPC(long, unsigned long, NUISystem::CComponent*);     
    void UnAssignAbilityPC(unsigned long, NUISystem::CComponent*);                 
    void ResetAssignedAbilities();                                                 
    void ResetAssignedAbilitiesPC();                                               
    NUISystem::CComponent* ConstructPCExpressionsList(NUISystem::CComponent*);     
    NUISystem::CComponent* ConstructPCMagicList(NUISystem::CComponent*);           
    void SetSpellToAssign(EHeroAbility spell) { SpellToAssign = spell; }           
    void SetSpellSlotToSwap(long slot) { SpellSlotToSwap = slot; }                 
    void SetComponentSlotToSwap(NUISystem::CComponent* component) { PComponentSlotToSwap = component; }    
     
    long GetSpellSlotToSwap() { return SpellSlotToSwap; }
    NUISystem::CComponent* GetComponentSlotToSwap() { return PComponentSlotToSwap; }
    void AssignAbilitySwappingPC(EHeroAbility, unsigned long, long, NUISystem::CComponent*, NUISystem::CComponent*);    
    CDefPointer<const CHeroAbilityDef> GetAbilityPDef(EHeroAbility) const;         
    unsigned char _pad_0x130[0x134 - 0x130];
    EHeroAbility SpellToAssign;                                       
    long SpellSlotToSwap;                                             
    NUISystem::CComponent* PComponentSlotToSwap;                      
};
class CTCQuickAccessMenu : public CTCBase {
public:
    bool IsActive() const;                                            
    bool IsQuitting() const;                                          
    void Deactivate();                                                
};
class CTCInventoryTrade : public NInventory::CTCInventoryBase {
public:
    virtual void OpenInventoryPC();                                   
    virtual void CloseInventoryPC();                                  
    void BuyItem(NUISystem::CComponent*, long);                       
    void BuyItemPC(NUISystem::CComponent*, long);                     
    void SellItem(NUISystem::CComponent*, long);                      
    void SellItemPC(NUISystem::CComponent*, long);                    
    static const CCharString& __fastcall GetSellItemIconString();     
    static const CCharString& __fastcall GetSellItemDescriptionString();    
    static const CCharString& __fastcall GetBuyItemIconString();      
    static const CCharString& __fastcall GetBuyItemDescriptionString();     
    static const CCharString& __fastcall GetWantedItemIconString();   
    static const CCharString& __fastcall GetWantedItemDescriptionString();  
    long GetNumberOfSellItems(NUISystem::CComponent*) const;          
    long GetNumberOfBuyItems(NUISystem::CComponent*) const;           
    void RemoveFromItemSellList(NUISystem::CComponent*);              
    void RemoveFromItemBuyList(NUISystem::CComponent*);               
    bool IsSpecialCase(long);                                         
    NUISystem::CComponent* ConstructTradeDescription(long, unsigned long, bool, bool);    
    bool ConstructSellActionsList(NUISystem::CComponent*, long, long, bool);      
    bool ConstructSellActionsListPC(NUISystem::CComponent*, long, long, bool);    
    bool ConstructBuyActionsList(NUISystem::CComponent*, long, long, bool);       
    bool ConstructBuyActionsListPC(NUISystem::CComponent*, long, long, bool);     
    unsigned char _pad_0x130[0x218 - 0x130];
    bool InventoryTradeOpen;                                          
    unsigned char _pad_0x219[0x224 - 0x219];
    NUISystem::CComponent* PCurrentOpenTradeMenu;                     
};
class CTCInventoryItem {
public:
    static bool __fastcall IsAugmentation(long);                      
    static CWideString __fastcall GetDescription(long);               
    static CEngineGraphic __fastcall GetEngineGraphic(long);          
    static CRightHandedSet __fastcall GetStartingRightHandedSet(long);    
};
template <class T> class CTBaseSingletonNoDefaultAlloc {
public:
    static T& __fastcall Get() { return *PClass; }
private:
    static CCountedPointer<T> PClass;
};
class CQuestManager : public CTBaseSingletonNoDefaultAlloc<CQuestManager> {
public:
    class CBoast;
    CBoast* GetBoast(long, CCharString);                              
    void SetBoastAsMade(long, CCharString);                           
};
class CTCBoastUI {
public:
    void BoastTaken(const CQuestManager::CBoast*);                    
    void Deactivate();                                                
};
class CTCTavernGame {
public:
    void ChangeBet(bool);                                             
};
class CTCGamePlayer : public CTCBase {
public:
    CTCTavernGame* GetGame() const;                                   
};
class CTCQuestCompletionUI : public CTCBase {
public:
    bool IsActive() const { return Active; }
    bool IsQuitting() const { return Quitting; }
    void Deactivate();                                                
    bool Active;                                                      
    unsigned char _pad_0x0d[0x1c - 0x0d];
    bool Quitting;                                                    
};
class CTCInGameMenu {
public:
    void LoadGame(long);                                              
                                                                      
    void SetToSave(long);                                             
    void CloseInGameMenuViaGameEvent();                               
    void PCSetQuitToFrontEnd();                                       
    void ConstructSaveGameFileDescription(CWideString&, long);        
    unsigned char _pad_0x00[0x84];
    std::vector<CCharString> FileRegionMiniMapNames;                  
};
class CPlayerGuiDef {
public:
    unsigned char _pad_0x000[0x94c];
    std::map<CCharString, long> MiniMapGraphics;                      
};
class CPlayerGui : public CTBaseSingletonNoDefaultAlloc<CPlayerGui> {
public:
    static const CPlayerGuiDef& __fastcall PeekGuiDef();              
    bool IsLiveGUIMode() const { return LiveGuiMode; }
    void ToggleLiveGui();                                             
    void FlashQuickAccessDPadIcon(long button, bool flash);           
    unsigned char _pad_0x000[0x2be];
    bool LiveGuiMode;                                                 
};
class CWeapon;
class CTCWeapon {
public:
    static bool __fastcall IsMeleeWeaponClass(EWeaponClass);          
};
class CTCPhotojournalCapture {
public:
    void SetDiscardScreenshot(bool discard) { DiscardScreenShot = discard; }
    void OnCaptionEntered(const CWideString&);                        
    void ClosePhotojournalCapture();                                  
    unsigned char _pad_0x00[0x10];
    bool DiscardScreenShot;                                           
};
class CTCHeroOnlineScoreboard {
public:
    void OnPlayerSelectedClan(CWideString, NUISystem::CComponent*);   
    void OnOkClicked();                                               
};
CWideString __fastcall GFIntToWideString(long);
class CWorld {
public:
    void ResetToFrontEnd();                                           
};
template <class T> __declspec(noinline) bool __fastcall IS_THING_ALIVE(const T& thing)
{
    return thing != 0 && !thing->IsDead();
}
namespace NGameText {
class CDataBank;
}
bool __fastcall GFPlayFullScreenXBoxMovie(const CCharString&, unsigned long, unsigned long = 0, unsigned long = 0, unsigned long = 0,
                                          const NGameText::CDataBank* = 0, class CIEngine* = 0, bool = true, float = -1.0f,
                                          bool (__fastcall*)() = 0, class CXMVPlayerBuffers* = 0, CWideString* = 0);
extern CASoundManager* PSoundManager;
extern bool GTeleportOpenedFromMap;
namespace NUISystem {
class CFrontEndManager : public CObserver {
public:
    static CFrontEndManager* __fastcall GetInstance();                
    virtual void Action(CCountedPointer<CAction>&);                   
    void GetScoreboardOptionsToProfile();                             
    void GotoPreviousScreen(bool);                                    
    void ResetSlidersToProfileValues();                               
    void DeactivateAllEditBoxes(CComponent*);                         
};
template <class T> class CActionParamCCountedPointer : public CActionParam {
public:
    CCountedPointer<T> Value;                                         
};
class CActionParam2DVector : public CActionParam {
public:
    C2DVector Value;                                                  
};
class CRedefinerList {
public:
    static bool __fastcall CanAcceptChanges();                        
    static void __fastcall ResetKeysToDefaults(bool wasd);            
};
#define SILENCE_SOUND_GROUPS() \
    if (PSoundManager) { \
        PSoundManager->SetGainFader(0x10, 0.0f, 0.0f); \
        PSoundManager->SetGainFader(0x80, 0.0f, 0.0f); \
        PSoundManager->SetGainFader(0x40, 0.0f, 0.0f); \
    }
#define OPEN_INVENTORY(type) { \
        NInventory::CTCInventoryBase* inventory; \
        if (PPlayer->GetTC(type, &inventory) && inventory) \
            inventory->OpenInventory(); \
    }
#define CLOSE_INVENTORY(type) { \
        NInventory::CTCInventoryBase* inventory; \
        if (PPlayer->GetTC(type, &inventory) && inventory) \
            inventory->CloseInventory(); \
    }
#define CLOSE_INVENTORY_EVENT(type) { \
        NInventory::CTCInventoryBase* inventory; \
        if (PPlayer->GetTC(type, &inventory) && inventory) \
            inventory->AddCloseInventoryEvent(); \
    }
}

template std::_List_iterator<NUISystem::CActionParam *, std::_Nonconst_traits<NUISystem::CActionParam *> > std::list<NUISystem::CActionParam *, std::allocator<NUISystem::CActionParam *> >::begin();
