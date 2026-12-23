// CGameScriptInterface::DebugGetAllTextEntriesForTargetedThing(set<CCharString>& entries) const -- clear the entries, then list the text entries of the debug narrator when one is set, else of the hero's current target's text bank (retrying with the "_1_5" suffix when the plain bank name yields nothing)
// Leaf: ?DebugGetAllTextEntriesForTargetedThing@CGameScriptInterface@@UBEXAAV?$set@KU?$less@K@std@@V?$allocator@K@2@@std@@@Z
// Naming wave 18: the global stand-in g_pMainGameComponent (0x013B86A0) is the protected static CMainGameComponent::PMainGameComponent, read through the
//   inline static accessor Get() as retail code outside the class does (name-only: the bytes are unchanged).
// Retail: Fable.exe (TLC, VC7.1) @ 0x008A0CB0, 454 bytes, `ret 4`.
// Callees: the tree erase 0x004CF810 (STLport _Rb_tree::_M_erase), CBasicString<char>::operator==(const char*) 0x004115A0,
//   the text data bank's GetAllTextEntriesForNarrator 0x009C8990, the player-manager / player accessors 0x00449960 /
//   0x00487DD0, the const component-map LowerBound 0x004365B0 (TC 8 targeting, TC 15 text), the target accessor (slot 33),
//   CBankFile::GetBankHandle 0x004FAEE0 (by value), CCharString compare 0x0099E960, operator+(const CCharString&, const char*)
//   0x0099F600 (fastcall), ~CCharString 0x0099EAE0. Globals: the main game component 0x013B86A0, the debug narrator name
//   0x013B86F8, the text language 0x013B86C0 (descriptive names).
// Shape: the target's text bank is a named local taken before the first narrator call (retail keeps it in edi, pushed at
//   entry, and reuses it for the "_1_5" retry); each call re-fetches the bank handle by value.
// Name fix (agentNF26, 2026-11-12, FAM09 follow-up): the object binders below now use the PDB object names (Ego_r.pdb + FableWin.pdb
//   `dynamic initializer for '...'`, defining rows named by agentFAM09):
//   0x013B86F8 GDebugPlaySpeechForNarratorName (global; initializer 0x0121A070), was g_DebugNarrator.
#include "fable_compiler.h"
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_SET
#define FABLE_RETAIL_STLP_TREE_ERASE
#define FABLE_RETAIL_STLP_SET_EMPTY
#include "stlport/fable_map.h"
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_NGAMETEXT_GETALLTEXTENTRIES_DECL
#include "engine/NGameText_CDataBank.h"
#include "engine/ETCInterfaceType.h"
#define FABLE_RETAIL_CTCTALK_GETDIALOGUEVOICE_DECL_PASS33
#include "engine/CTCTalk.h"                                 // GetDialogueVoice 0x004FAEE0, declared only
template <class K, class V> class CKeyPairCompareLess;
template <class K, class V, class TCompare> class CVectorMap;
typedef std::pair<ETCInterfaceType, CTCBase*> ComponentEntry;
template <> class CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > { public:
    ComponentEntry* Start;
    ComponentEntry* Finish;
    const ComponentEntry* LowerBound(const ETCInterfaceType& key) const;   // 0x004365B0
};
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > ComponentMap;
class CThing { public:
    void*          VTable;
    unsigned char  Base[0x1c];
    unsigned long  UsingComponents[9];                   // +0x20
    ComponentMap   Components;                           // +0x44
    unsigned char  State[0x20];
    unsigned long  ThingTypeFlags;                       // +0x6c
    unsigned char  Metadata[0x21];
    unsigned char  LifeFlags;                            // +0x91
};
class CThingPlayerCreature : public CThing { };
struct CTCTargeting {
    virtual void v000(); virtual void v001(); virtual void v002(); virtual void v003(); virtual void v004(); virtual void v005(); virtual void v006(); virtual void v007();
    virtual void v008(); virtual void v009(); virtual void v010(); virtual void v011(); virtual void v012(); virtual void v013(); virtual void v014(); virtual void v015();
    virtual void v016(); virtual void v017(); virtual void v018(); virtual void v019(); virtual void v020(); virtual void v021(); virtual void v022(); virtual void v023();
    virtual void v024(); virtual void v025(); virtual void v026(); virtual void v027(); virtual void v028(); virtual void v029(); virtual void v030(); virtual void v031();
    virtual void v032();
    virtual CThing* GetTarget() const;   // slot 33 (+0x84)
};
class CPlayer { public: const CThingPlayerCreature* PeekPControlledCreature() const; };      // 0x00487DD0
// CPlayerManager: the shared model engine/CPlayerManager.h (Ego_r.pdb CPlayerManager; the five accessors declared
//   there with their retail addresses: GetPlayer 0x004498C0 / 0x00449910, GetMainPlayer 0x00449970 / 0x00449960,
//   GetMainPlayerNumber 0x00449700).
#include "engine/CPlayerManager.h"
   // 0x00449960
class CMainGameComponent {
protected:
    static CMainGameComponent* PMainGameComponent;      // 0x013B86A0 ?PMainGameComponent@CMainGameComponent@@1PAV1@A (protected static; ESTABLISHED_SPELLINGS)
public:
    static CMainGameComponent* __fastcall Get() { return PMainGameComponent; }   // Ego_r / FableWin ?Get@CMainGameComponent@@SIPAV1@XZ (inline)
private: public:
    unsigned char   Data[0x14];
    NGameText::CDataBank*  TextBank;                            // +0x14
    unsigned char   Data2[4];
    CPlayerManager* PlayerManager;                       // +0x1c
    const CPlayerManager& PeekPlayerManager() const { return *PlayerManager; }   // FableWin.pdb ?PeekPlayerManager@CMainGameComponent@@QBEABVCPlayerManager@@XZ
};
extern CCharString GDebugPlaySpeechForNarratorName;                      // 0x013B86F8
extern long g_TextLanguage;                              // 0x013B86C0
template <class T, long TYPE> FABLE_FORCEINLINE T* GetComponent(const CThing* thing)
{
    const ComponentMap* map = &thing->Components;
    const ComponentEntry* it = map->LowerBound((ETCInterfaceType)TYPE);
    const ComponentEntry* end = map->Finish;
    return (T*)((void*)((it == end || it->first > TYPE) ? end : it)->second);
}
class CGameScriptInterface { public:
    virtual void v000();
    virtual void DebugGetAllTextEntriesForTargetedThing(std::set<unsigned long>& entries) const;   // Ego_r / FableWin UBE
};

void CGameScriptInterface::DebugGetAllTextEntriesForTargetedThing(std::set<unsigned long>& entries) const
{
    entries.clear();
    const CThing* hero;
    CThing* target;
    if (GDebugPlaySpeechForNarratorName == "" && (hero = CMainGameComponent::Get()->PeekPlayerManager().GetMainPlayer().PeekPControlledCreature()) != 0
        && !(hero->LifeFlags & 1) && (hero->UsingComponents[0] & 0x100)
        && (target = GetComponent<CTCTargeting, 8>(hero)->GetTarget()) != 0 && (target->ThingTypeFlags & 0x10)) {
        if (target->UsingComponents[0] & 0x8000) {
            CTCTalk* text = GetComponent<CTCTalk, 0xf>(target);
            if (text->GetDialogueVoice() != "") {
                NGameText::CDataBank* bank = CMainGameComponent::Get()->TextBank;
                bank->GetAllTextEntriesForNarrator(text->GetDialogueVoice(), entries, g_TextLanguage);
                if (entries.empty())
                    bank->GetAllTextEntriesForNarrator(text->GetDialogueVoice() + "_1_5", entries, g_TextLanguage);
            }
        }
    } else {
        CMainGameComponent::Get()->TextBank->GetAllTextEntriesForNarrator(GDebugPlaySpeechForNarratorName, entries, g_TextLanguage);
    }
}
