// CTCInventoryQuests::CloseInventoryPC() -- closes the PC quest screen: unless the hero-information screen is still active, restores the sound categories, resets the player's GUI state, returns the hero-info manager to the previous screen, deletes every UI component, notifies the front end, clears the front-end node list and closes the menus; then closes the base view, clears the primitive handles and the quest cards, re-enables the HUD and stamps the world's close frame
// Leaf: ?CloseInventoryPC@CTCInventoryQuests@@QAEXXZ
// Leaf: CloseInventoryPC@CTCInventoryQuests
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Naming wave 18: the global stand-in g_pPlayerGui (0x013B8790) is the private static CCountedPointer<CPlayerGui>
//   CTBaseSingletonNoDefaultAlloc<CPlayerGui>::PClass, read through the inline static accessor Get() (name-only: the bytes are unchanged).
// Naming wave 18: the global stand-in g_pMainGameComponent (0x013B86A0) is the protected static CMainGameComponent::PMainGameComponent, read through the
//   inline static accessor Get() as retail code outside the class does (name-only: the bytes are unchanged).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00621720, 761 bytes, plain `ret`. Speed TU (no pragmas, no frame pointer).
// Sound manager (agentSND2, 2026-11-10): PSoundManager is the shared engine/CASoundManager.h one; the local CSoundSystem model is gone and its slots carry the header names (RefreshCategory -> SetGainFader slot 46).
// Callees: NHeroInformationScreens::CBase slot 3 (IsInventoryScreen) on the +0x130 base, the sound system (0x013B8394) slot 46,
//   CTBaseSingleton<CUserProfileManager>::Get 0x0040D2A0, NUISystem::CManager::GetInstance 0x0041E5F2 and slots 6/29/37/40/42,
//   CPlayerGui::GetPHeroInfoScreensManager 0x00437CD0 ((&CTBaseSingletonNoDefaultAlloc<CPlayerGui>::Get()) 0x013B8790) + 0x0066E799, memmove 0x00BFEAE6, free 0x00BFEA14,
//   the HUD owner slots 56/76 (CMainGameComponent::Get() +0x28 -> +0x2C), menu close 0x0041D165, CTCInventoryBase::CloseInventory
//   0x005BD597, CEnginePrimitiveHandle::Clear 0x0041BE70 + vector erase 0x00440D70, quest-card operator= 0x006255B0 and
//   __destroy_aux 0x005C2A8E (`__fastcall`), CTCBase::GetWorld 0x00686A70, CWorld::GetFrame 0x0049D870.
// Shape: the sound / front-end block is the landed CTCInventoryTrade::CloseInventoryPC (0x0059E2C7) form; Components.clear()
//   and the node-list clear are the inline STLport bodies (memmove copy, free per node); the quest-card vector is cleared twice
//   through the inline STLport erase (counted copy loop, then __destroy_aux with an uninitialised __false_type tag); the
//   primitive-handle loop caches the end pointer and the erase goes through an inline clear().
// Layout: local view -- Components +0x0C, quest cards (0x2C-byte elements) +0x20, hero-info CBase +0x130, primitive handles
//   +0x134, refresh flag +0x14D, previous hero-info screen +0x168.
// NF48 (round 7): the CHandleVector stand-in is STLport 4.6.2 std::vector<CEnginePrimitiveHandle> from the shared stlport/fable_containers.h;
// FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE keeps vector<CEnginePrimitiveHandle>::erase(iterator, iterator) 0x00440D70 out of line as retail calls it.
// NF217 (2026-11-21, q12372): the local NHeroInformationScreens::CManager / CBase models are gone: the row uses the shared
//   engine/NHeroInformationScreens_CManager.h (+ _CBase.h). 0x0066E799 now binds the PDB
//   ?SelectScreenOfType@CManager@NHeroInformationScreens@@QAEXW4EScreenType@2@@Z (was the stand-in ?SetScreen@...@@QAEXJ@Z), both PDBs
//   (Ego_r.pdb 0x006A0C9B, FableWin.pdb 0x02115ADC) and the reloc_bindings witness 0x00577216; the +0x130 CBase's slot 3 is the header's
//   IsInventoryScreen (was the stand-in IsActive; 0x00577216 calls it there); the +0x168 member is Ego_r.pdb's EScreenType PreviousScreenType.
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
#include "stlport/fable_containers.h"
#include "fable_compiler.h"
extern "C" void* __cdecl memmove(void* dst, const void* src, unsigned int n);   // 0x00BFEAE6
extern "C" void __cdecl free(void* p);                 // 0x00BFEA14
namespace NUISystem {
class CComponent { public:
    virtual ~CComponent();
};
}
struct CComponentVector {
    NUISystem::CComponent** _M_start;
    NUISystem::CComponent** _M_finish;
    NUISystem::CComponent** _M_end_of_storage;
    unsigned long size() const { return _M_finish - _M_start; }
    NUISystem::CComponent*& operator[](unsigned long i) { return _M_start[i]; }
    static NUISystem::CComponent** copy_trivial(NUISystem::CComponent** first, NUISystem::CComponent** last, NUISystem::CComponent** result)
    {
        if (first == last)
            return result;
        unsigned int n = (char*)last - (char*)first;
        return (NUISystem::CComponent**)((char*)memmove(result, first, n) + n);
    }
    void erase(NUISystem::CComponent** first, NUISystem::CComponent** last)
    {
        _M_finish = copy_trivial(last, _M_finish, first);
    }
    void clear() { erase(_M_start, _M_finish); }
};
struct __false_type {};
struct CQuestCard {                                    // 0x2c bytes
    unsigned char Data[0x2c];
    CQuestCard& operator=(const CQuestCard& other);    // 0x006255B0
};
void __fastcall __destroy_aux(CQuestCard* first, CQuestCard* last, const __false_type&);   // 0x005C2A8E
struct CQuestCardVector {
    CQuestCard* _M_start;
    CQuestCard* _M_finish;
    CQuestCard* _M_end_of_storage;
    static CQuestCard* copy(CQuestCard* first, CQuestCard* last, CQuestCard* result)
    {
        for (int n = last - first; n > 0; --n) {
            *result = *first;
            ++first;
            ++result;
        }
        return result;
    }
    void erase(CQuestCard* first, CQuestCard* last)
    {
        CQuestCard* i = copy(last, _M_finish, first);
        __false_type tag;
        __destroy_aux(i, _M_finish, tag);
        _M_finish = i;
    }
    void clear() { erase(_M_start, _M_finish); }
};
class CEnginePrimitiveHandle { public:
    long a, b;
    void Clear();                                      // 0x0041BE70
};
struct CRefCounted {
    virtual void v0();
    virtual void DeleteThis();                       // slot 1 (+0x04)
    long RefCount;                                   // +0x04
    void Release() { if (--RefCount == 0) DeleteThis(); }
};
struct CPlayerData : CRefCounted {
    unsigned char _pad08[0x1a8 - 0x08];
    long SomeState;                                  // +0x1a8
};
struct CPlayerPtr {
    CPlayerData* Data;
    FABLE_FORCEINLINE ~CPlayerPtr() { if (Data) Data->Release(); }
};
namespace NUISystem {
class CManager {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05();
    virtual void Slot6();                            // +0x18
    virtual void v07(); virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28();
    virtual void Slot29();                           // +0x74
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36();
    virtual void Slot37();                           // +0x94
    virtual void v38(); virtual void v39();
    virtual void Slot40(long* state, bool b);        // +0xA0
    virtual void v41();
    virtual CPlayerPtr Slot42();                     // +0xA8
    static CManager* __fastcall GetInstance();   // 0x0041E5F2
    static void __fastcall OnCloseMenus();       // 0x0041D165 (Ego_r 0x0042D999 / FableWin 0x01B101F9 ?OnCloseMenus@CManager@NUISystem@@SIXXZ; was the free CloseMenus, NF218 q12384)
};
}
struct CNodeListNode { CNodeListNode* _M_next; CNodeListNode* _M_prev; };
struct CNodeList {
    CNodeListNode* _M_node;
    void clear()
    {
        CNodeListNode* cur = _M_node->_M_next;
        while (cur != _M_node) {
            CNodeListNode* tmp = cur;
            cur = cur->_M_next;
            free(tmp);
        }
        _M_node->_M_next = _M_node;
        _M_node->_M_prev = _M_node;
    }
};
extern CNodeList g_frontEndNodeList;                 // 0x013B8A98
struct CHudOwner {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05();
    virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39(); virtual void v40(); virtual void v41();
    virtual void v42(); virtual void v43(); virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(); virtual void v49(); virtual void v50(); virtual void v51(); virtual void v52(); virtual void v53();
    virtual void v54(); virtual void v55();
    virtual void Slot56(long a, long b);             // +0xE0
    virtual void v57(); virtual void v58(); virtual void v59();
    virtual void v60(); virtual void v61(); virtual void v62(); virtual void v63(); virtual void v64(); virtual void v65();
    virtual void v66(); virtual void v67(); virtual void v68(); virtual void v69(); virtual void v70(); virtual void v71();
    virtual void v72(); virtual void v73(); virtual void v74(); virtual void v75();
    virtual void SetEnabled(bool enabled);           // slot 76 (+0x130)
};
struct CWorldPart {
    unsigned char _pad_0x00[0x2c];
    CHudOwner* Hud;                                  // +0x2c
};
class CMainGameComponent {
protected:
    static CMainGameComponent* PMainGameComponent;      // 0x013B86A0 ?PMainGameComponent@CMainGameComponent@@1PAV1@A (protected static; ESTABLISHED_SPELLINGS)
public:
    static CMainGameComponent* __fastcall Get() { return PMainGameComponent; }   // Ego_r / FableWin ?Get@CMainGameComponent@@SIPAV1@XZ (inline)
private: public:
    unsigned char _pad_0x00[0x28];
    CWorldPart* World;                               // +0x28
};
#include "engine/CASoundManager.h"
class CUserProfileManager { public:
    unsigned char _pad00[0x0c];
    bool  UseNewProfileValues;                          // +0x0c
    unsigned char _pad0d[0x24 - 0x0d];
    float SoundVolume;                                 // +0x24
    unsigned char _pad28[0x2c - 0x28];
    float DialogueVolume;                               // +0x2c
    unsigned char _pad30[0xe4 - 0x30];
    float SoundVolumeNewProfile;                           // +0xe4
    unsigned char _pade8[0xec - 0xe8];
    float DialogueVolumeNewProfile;                         // +0xec
    float GetSoundVolume() const { return UseNewProfileValues ? SoundVolumeNewProfile : SoundVolume; }
    float GetDialogueVolume() const { return UseNewProfileValues ? DialogueVolumeNewProfile : DialogueVolume; }
    static CUserProfileManager& __fastcall Get();    // 0x0040D2A0
};
class CWorld { public:
    unsigned char _pad00[0x8c];
    long InventoryClosedFrame;                       // +0x8c
public:
    static long __fastcall GetFrame();   // 0x0049D870
};
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CMANAGER
#include "engine/NHeroInformationScreens_CManager.h"   // CBase (IsInventoryScreen slot 3), CManager::SelectScreenOfType 0x0066E799
#include "engine/CCountedPointer.h"
template <class T> class CTBaseSingletonNoDefaultAlloc {              // the CRTP singleton base of CPlayerGui
    static CCountedPointer<T> PClass;                                // 0x013B8790 ?PClass@?$CTBaseSingletonNoDefaultAlloc@VCPlayerGui@@@@0V?$CCountedPointer@VCPlayerGui@@@@A (private static)
public:
    static T& __fastcall Get() { return *PClass; }                   // Ego_r / FableWin ?Get@?$CTBaseSingletonNoDefaultAlloc@VCPlayerGui@@@@SIAAVCPlayerGui@@XZ (inline)
};
class CPlayerGui { public:
    NHeroInformationScreens::CManager* GetPHeroInfoScreensManager() const;   // 0x00437CD0
};
class CTCBase
{
protected:
    CWorld& GetWorld() const;   // 0x00686A70
};
namespace NInventory {
class CTCInventoryBase : public CTCBase
{
public:
};
}

class CTCInventoryQuests : public NInventory::CTCInventoryBase { public:
    void*            __vftable;                      // +0x00
    void*            ParentThing;                    // +0x04
    unsigned char    _pad08[0x0c - 0x08];
    CComponentVector Components;                     // +0x0c
    unsigned char    _pad18[0x20 - 0x18];
    CQuestCardVector QuestCards;                     // +0x20
    unsigned char    _pad2c[0x130 - 0x2c];
    NHeroInformationScreens::CBase Screen;           // +0x130
    std::vector<CEnginePrimitiveHandle>    PrimitiveHandles;               // +0x134
    unsigned char    _pad140[0x14d - 0x140];
    bool             NeedsRefresh;                   // +0x14d
    unsigned char    _pad14e[0x168 - 0x14e];
    NHeroInformationScreens::EScreenType PreviousScreenType;   // +0x168 (Ego_r.pdb CTCInventoryQuests::PreviousScreenType is EScreenType)
    void BaseCloseInventory();                       // 0x005BD597 (CTCInventoryBase::CloseInventory)
    void CloseInventoryPC();
};
void CTCInventoryQuests::CloseInventoryPC()
{
    if (!Screen.IsInventoryScreen()) {
        if (PSoundManager) {
            PSoundManager->SetGainFader(0x10, CUserProfileManager::Get().GetSoundVolume(), 0.0f);
            PSoundManager->SetGainFader(0x40, CUserProfileManager::Get().GetDialogueVolume(), 0.0f);
            PSoundManager->SetGainFader(0x80, CUserProfileManager::Get().GetSoundVolume(), 0.0f);
        }
        NUISystem::CManager* a = NUISystem::CManager::GetInstance();
        NUISystem::CManager* b = NUISystem::CManager::GetInstance();
        b->Slot40(&a->Slot42().Data->SomeState, true);
        CTBaseSingletonNoDefaultAlloc<CPlayerGui>::Get().GetPHeroInfoScreensManager()->SelectScreenOfType(PreviousScreenType);
        for (unsigned long i = 0; i < Components.size(); ++i)
            delete Components[i];
        Components.clear();
        NUISystem::CManager::GetInstance()->Slot6();
        NUISystem::CManager::GetInstance()->Slot29();
        g_frontEndNodeList.clear();
        NUISystem::CManager::GetInstance()->Slot37();
        CMainGameComponent::Get()->World->Hud->Slot56(0, 0);
        NUISystem::CManager::OnCloseMenus();
    }
    BaseCloseInventory();
    NeedsRefresh = true;
    CEnginePrimitiveHandle* last = PrimitiveHandles.end();
    for (CEnginePrimitiveHandle* it = PrimitiveHandles.begin(); it != last; ++it)
        it->Clear();
    PrimitiveHandles.clear();
    QuestCards.clear();
    QuestCards.clear();
    CMainGameComponent::Get()->World->Hud->SetEnabled(true);
    CWorld* world = (&GetWorld());
    world->InventoryClosedFrame = CWorld::GetFrame();
}// Naming (HP3, 2026-11-29): the local CUserProfileManager model's volume accessors and members take their Ego_r.pdb names: +0x24 / +0xE4 are
//   SoundVolume / SoundVolumeNewProfile and +0x2C / +0xEC are DialogueVolume / DialogueVolumeNewProfile (the VOLUME block of
//   engine/CUserProfileManager.h; group 0x40 is the dialogue fader, as in 0x005FCE60). The unreferenced pick-any copies were spelled
//   ?GetSFXVolume / ?GetMusicVolume, and the second carried the name of the different function 0x0054A4F0 (MusicVolume +0x28).
