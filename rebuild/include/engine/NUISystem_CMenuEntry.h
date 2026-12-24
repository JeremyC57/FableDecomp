#ifndef FABLE_ENGINE_NUISYSTEM_CMENUENTRY_H
#define FABLE_ENGINE_NUISYSTEM_CMENUENTRY_H
#ifdef FABLE_RETAIL_CMENUENTRY_OVERRIDES
#ifndef FABLE_RETAIL_CMENUENTRY_UPDATE
#define FABLE_RETAIL_CMENUENTRY_UPDATE
#endif
#ifndef FABLE_RETAIL_CMENUENTRY_HP31_DECLS
#define FABLE_RETAIL_CMENUENTRY_HP31_DECLS
#endif
#ifndef FABLE_RETAIL_CMENUENTRY_VSLOTS
#define FABLE_RETAIL_CMENUENTRY_VSLOTS
#endif
#ifndef FABLE_RETAIL_CMENUENTRY_ISCLICKABLE
#define FABLE_RETAIL_CMENUENTRY_ISCLICKABLE
#endif
#ifndef FABLE_RETAIL_CMENUENTRY_ACTIONPARAMS
#define FABLE_RETAIL_CMENUENTRY_ACTIONPARAMS
#endif
#ifndef FABLE_RETAIL_CMENUENTRY_ACTIONLISTS
#define FABLE_RETAIL_CMENUENTRY_ACTIONLISTS
#endif
#ifndef FABLE_RETAIL_CMENUENTRY_GETACTIONS
#define FABLE_RETAIL_CMENUENTRY_GETACTIONS
#endif
#ifndef FABLE_RETAIL_CMENUENTRY_GOFORWARD_BACKWARDS
#define FABLE_RETAIL_CMENUENTRY_GOFORWARD_BACKWARDS
#endif
#endif
// NUISystem::CMenuEntry (new, chunk 765): RTTI .?AVCMenuEntry@NUISystem@@, single direct base NUISystem::CClickable at +0 (ghidra_out/rtti_bases.tsv).
// Vtables 0x0124662C (+0, slot 0 the ??_G 0x0053E8E0), 0x01246604 (+4, CObserver) and 0x012465FC (+0x18, CActionParam) (rtti-vtables.tsv).
// Name set: Ego_r.pdb / FableWin.pdb ??0CMenuEntry@NUISystem@@QAE@J@Z, ??0CMenuEntry@NUISystem@@QAE@ABV01@@Z, ??1CMenuEntry@NUISystem@@UAE@XZ.
// Ego_r.pdb members (492 bytes) LastInputTime +452, IsAvailable +456, PUIActionParams +460, PThingActionParams +464, PActions +468,
// PActionsOnSelected +472, PActionsOnBack +476, PPreActions +480, PActionsOnUnselected +484, PActionsOnVisible +488 sit 0x30 lower
// in retail (on the 0x194-byte retail CClickable): the constructor 0x0053DFE0 sets +0x198 to 1 and clears +0x19C..+0x1B8, then
// calls 0x0053DA30 (GetDataFromDef: the PDB name set has ?GetDataFromDef@CMenuEntry@NUISystem@@QAEXXZ and every sibling
// component constructor ends with its GetDataFromDef; the catalog's "InitializeRumbleActions" is in neither PDB); sizeof 0x1BC.
// The overrides come with FABLE_RETAIL_CMENUENTRY_OVERRIDES.
#include "engine/NUISystem_CClickable.h"
#if defined(FABLE_RETAIL_CMENUENTRY_GOFORWARD_BACKWARDS) && !defined(FABLE_RETAIL_CMENUENTRY_GETACTIONS)
#error "FABLE_RETAIL_CMENUENTRY_GOFORWARD_BACKWARDS (slots 155 / 156) needs FABLE_RETAIL_CMENUENTRY_GETACTIONS (slot 154)"
#endif
#if defined(FABLE_RETAIL_CMENUENTRY_GETACTIONS) && !(defined(FABLE_RETAIL_CMENUENTRY_ACTIONPARAMS) && defined(FABLE_RETAIL_CMENUENTRY_ACTIONLISTS))
#error "FABLE_RETAIL_CMENUENTRY_GETACTIONS (slot 154) needs FABLE_RETAIL_CMENUENTRY_ACTIONPARAMS + FABLE_RETAIL_CMENUENTRY_ACTIONLISTS (slots 150-153)"
#endif
namespace NUISystem {
class CMenuEntry : public CClickable {
public:
    CMenuEntry(long);
    CMenuEntry(const CMenuEntry&);
    virtual ~CMenuEntry();
#ifdef FABLE_RETAIL_CMENUENTRY_OVERRIDES
    // Opt-in (kit C_UITABLES_1): the slots in which the table 0x0124662C differs from the base class's, as in Fable.exe;
    // Ego_r.pdb / FableWin.pdb spellings. Declarations only, no layout change. It takes the older switches for the other slots along (top of the file).
    virtual void Initialise();                                          //  43 0x0053D190
    virtual void ChangeState(unsigned long);                            //  48 0x0053D3B0
    virtual void AddChild(CCountedPointer<CComponent>&);                //  59 0x0053D150
    virtual void AddChildDynamically(CCountedPointer<CComponent>&);     //  60 0x0053D170
    virtual void AddAction(CCountedPointer<CAction>&);                  //  66 0x0053E180
    virtual void AddActionOnSelected(CCountedPointer<CAction>&);        //  67 0x0053E210
    virtual void AddActionOnBack(CCountedPointer<CAction>&);            //  68 0x0053E330
    virtual void AddPreAction(CCountedPointer<CAction>&);               //  69 0x0053E450
    virtual void MakeUnavailable();                                     //  92 0x0053E0C0
    virtual void MakeUnavailableDynamically();                          //  93 0x0053D000
    virtual void MakeAvailable();                                       //  94 0x0053D060
    virtual void MakeAvailableDynamically();                            //  95 0x0053D0C0
    virtual void OnLeftUnclicked();                                     // 147 0x0053D600
    virtual void OnRightClicked();                                      // 148 0x0053D660
protected:
    virtual void OnObserverRemove();                                    // 109 0x0053D6C0
    virtual void OnHovered();                                           // 143 0x0053D540
    virtual void OnUnhovered();                                         // 144 0x0053D970
public:
#endif
#ifdef FABLE_RETAIL_CMENUENTRY_HP31_DECLS
    // Add-only opt-in (header agent HP31, 2026-11-30, rows 0x0053D130 / 0x0053D140): the CClickable overrides of slots 146 / 149 of the
    // retail vtable 0x0124662C (rtti-vtables-full: each address in that one slot only), Ego_r.pdb / FableWin.pdb
    // ?OnLeftClicked@CMenuEntry@NUISystem@@UAEXXZ / ?OnRightUnclicked@CMenuEntry@NUISystem@@UAEXXZ (public). Declarations only.
    virtual void OnLeftClicked();                                   // slot 146, 0x0053D130
    virtual void OnRightUnclicked();                                // slot 149, 0x0053D140
#endif
#ifdef FABLE_RETAIL_CMENUENTRY_VSLOTS
// agentFAM04 (2026-11-11): retail CComponent override missing here (vtable 0x0124662C slot 64, Ego_r / FableWin ?RemoveChild@CMenuEntry@NUISystem@@UAEXK@Z). Declaration only.
public:
    virtual void RemoveChild(unsigned long);                        // slot 64, 0x0053D120
#endif // FABLE_RETAIL_CMENUENTRY_VSLOTS
#ifdef FABLE_RETAIL_CMENUENTRY_ISCLICKABLE
// agentFAM13 (2026-11-12): retail CComponent slot 132 override (vtable 0x0124662C slot 132 = 0x0053E8A0; Ego_r / FableWin
// ?IsClickable@CMenuEntry@NUISystem@@UBE_NXZ). Declaration only.
public:
    virtual bool IsClickable() const;                               // slot 132, 0x0053E8A0
#endif // FABLE_RETAIL_CMENUENTRY_ISCLICKABLE
#ifdef FABLE_RETAIL_CMENUENTRY_UPDATE
    // Original PDB and native primary vtable slot1,0053d4b0.
    virtual void Update(float tick);
#endif
    void GetDataFromDef();                                          // 0x0053DA30
#ifdef FABLE_RETAIL_CMENUENTRY_ACTION
    // Retail opt-in (chunk 886, row 0x0041E6D3 CManager::Action): FableWin.pdb ?IsMenuEntryAvailable@CMenuEntry@NUISystem@@QBE_NXZ,
    // inline in retail (LOAD_WEAPON_MENU_ENTRY_NAME 0x004242A8 tests +0x198 in place), and ?GSetForceProcessing@CMenuEntry@NUISystem@@SIX_N@Z,
    // inline in retail (WIELD 0x0041E7A6 / SCROLL_PHOTO_UP 0x00426571 store the byte 0x013B8AA8 in place). The static's own name is
    // not in the name sets (GForceProcessing is descriptive). No layout change.
    // (Agent DEF32: it is: Ego_d.pdb ?GForceProcessing@CMenuEntry@NUISystem@@1_NA, a protected static; FABLE_RETAIL_CMENUENTRY_GFORCEPROCESSING
    // below declares it there, and this public declaration stays only for includers that do not define that macro.)
    bool IsMenuEntryAvailable() const { return IsAvailable; }
    static void FABLE_FASTCALL GSetForceProcessing(bool force) { GForceProcessing = force; }
#ifndef FABLE_RETAIL_CMENUENTRY_GFORCEPROCESSING
    static bool GForceProcessing;                                   // 0x013B8AA8
#endif
#endif
#ifdef FABLE_RETAIL_CMENUENTRY_ACTIONPARAMS
    // Retail opt-in (chunk 890, row 0x0056AD40 CTCBoastUI::Activate): the first two virtuals CMenuEntry introduces after CClickable's
    // last slot (149 OnRightUnclicked), in vtable order (rtti-vtables CMenuEntry 0x0124662C: slot 150 0x0053DCD0, 151 0x0053DD50;
    // labels: AddThingActionParam / AddUIActionParam): Ego_r.pdb / FableWin.pdb ?AddThingActionParam@CMenuEntry@NUISystem@@UAEXJ@Z and
    // ?AddUIActionParam@CMenuEntry@NUISystem@@UAEXPAVCActionParam@2@@Z. Activate calls slot 151 as `call [edx+25Ch]` with the entry's
    // own CActionParam base (+0x18, null-checked). Declarations only: no layout change.
    virtual void AddThingActionParam(long param);                   // 150 0x0053DCD0
    virtual void AddUIActionParam(CActionParam* param);             // 151 0x0053DD50
#ifdef FABLE_RETAIL_CMENUENTRY_ACTIONLISTS
    // Nested opt-in (chunk 1002b, rows 0x005C3E91 / 0x005C47D5 CTCInventoryWeapons::FinalConstructWeaponItemEntries(PC)): the next two
    // new virtuals (rtti-vtables CMenuEntry 0x0124662C: slot 152 0x0053E2A0 appends to PActionsOnUnselected +0x1B4, slot 153
    // 0x0053E3C0 to PActionsOnVisible +0x1B8): Ego_r.pdb / FableWin.pdb
    // ?AddActionOnUnselected@CMenuEntry@NUISystem@@UAEXAAV?$CCountedPointer@VCAction@NUISystem@@@@@Z and
    // ?AddActionOnVisible@CMenuEntry@NUISystem@@UAEXAAV?$CCountedPointer@VCAction@NUISystem@@@@@Z; the rows call them as
    // `call [eax+260h]` / `call [eax+264h]`. Declarations only: no layout change.
    virtual void AddActionOnUnselected(CCountedPointer<CAction>& action);   // 152 0x0053E2A0
    virtual void AddActionOnVisible(CCountedPointer<CAction>& action);      // 153 0x0053E3C0
#ifdef FABLE_RETAIL_CMENUENTRY_GETACTIONS
    // Nested opt-in (agent DEF29, row 0x00536C64 CList::RestoreState): the next new virtual, slot 154 of 0x0124662C (0x0053E8B0
    // `mov eax,[ecx+1A4h] ; ret`, PActions), Ego_r.pdb / FableWin.pdb
    // ?GetActions@CMenuEntry@NUISystem@@UAEPAV?$list@V?$CCountedPointer@VCAction@NUISystem@@@@V?$allocator@V?$CCountedPointer@VCAction@NUISystem@@@@@std@@@std@@XZ
    // (public virtual); RestoreState calls it as `call [ebx+268h]` on a UI_TYPE_MENU_ENTRY child. Declaration only: no layout change.
    virtual std::list<CCountedPointer<CAction> >* GetActions();             // 154 0x0053E8B0
#ifdef FABLE_RETAIL_CMENUENTRY_GOFORWARD_BACKWARDS
    // Opt-in (agent DEF30, rows 0x0053D200 CMenuEntry::ProcessEvent / 0x0053DDD0 GoBackwards): the CObserver slot-1 override
    // ?ProcessEvent@CMenuEntry@NUISystem@@UAEXW4EEvent@2@@Z (public; secondary vtable 0x01246604 slot 1 = 0x0053D200) and the last two
    // new virtuals, slots 155 / 156 of 0x0124662C (0x0053D720 / 0x0053DDD0): ?GoForward@CMenuEntry@NUISystem@@MAEXXZ /
    // ?GoBackwards@CMenuEntry@NUISystem@@MAEXXZ (protected), Ego_r.pdb (release\ui_menu_entry.obj 10 / 17 / 22) + FableWin.pdb.
    // ProcessEvent calls them as `call [eax+26Ch]` / `call [edx+270h]`. Declarations only: no layout change.
    virtual void ProcessEvent(EEvent event);
protected:
    virtual void GoForward();                                           // 155 0x0053D720
    virtual void GoBackwards();                                         // 156 0x0053DDD0
public:
#endif
#endif
#endif
#ifdef FABLE_RETAIL_CMENUENTRY_UNSELECTED_VISIBLE
    // Retail opt-in (chunk 1003, row 0x005B6A66 CTCInventoryClothing::ConstructClothingListPC): the next two virtuals CMenuEntry
    // introduces, in vtable order (CMenuEntry 0x0124662C: slot 152 0x0053E2A0, 153 0x0053E3C0; labels AddActionOnUnselected /
    // AddActionOnVisible), Ego_r.pdb ?AddActionOnUnselected@CMenuEntry@NUISystem@@UAEXAAV?$CCountedPointer@VCAction@NUISystem@@@@@Z
    // (donor 0x005B7750) and ?AddActionOnVisible@CMenuEntry@NUISystem@@UAEXAAV?$CCountedPointer@VCAction@NUISystem@@@@@Z (0x005B78D0),
    // the two new members in the PDB order AddAction / AddActionOnSelected / AddActionOnUnselected / AddActionOnBack /
    // AddActionOnVisible / AddPreAction (the base-class ones are overrides). The clothing lists call them as `call [eax+260h]` /
    // `call [eax+264h]` (0x005B6E6F / 0x005B6F02). Declarations only: no layout change. Needs FABLE_RETAIL_CMENUENTRY_ACTIONPARAMS.
#ifndef FABLE_RETAIL_CMENUENTRY_ACTIONPARAMS
#error "FABLE_RETAIL_CMENUENTRY_UNSELECTED_VISIBLE needs FABLE_RETAIL_CMENUENTRY_ACTIONPARAMS"
#endif
    virtual void AddActionOnUnselected(CCountedPointer<CAction>& action);   // 152 0x0053E2A0
    virtual void AddActionOnVisible(CCountedPointer<CAction>& action);      // 153 0x0053E3C0
#endif
#endif
protected:
    float LastInputTime;                                            // +0x194
    bool IsAvailable;                                               // +0x198
    std::list<CActionParam*>* PUIActionParams;                      // +0x19c
    std::list<long>* PThingActionParams;                            // +0x1a0
    std::list<CCountedPointer<CAction> >* PActions;                 // +0x1a4
    std::list<CCountedPointer<CAction> >* PActionsOnSelected;       // +0x1a8
    std::list<CCountedPointer<CAction> >* PActionsOnBack;           // +0x1ac
    std::list<CCountedPointer<CAction> >* PPreActions;              // +0x1b0
    std::list<CCountedPointer<CAction> >* PActionsOnUnselected;     // +0x1b4
    std::list<CCountedPointer<CAction> >* PActionsOnVisible;        // +0x1b8
#ifdef FABLE_RETAIL_CMENUENTRY_GLASTINPUTTIME
    // Opt-in (agent DEF31, rows 0x0053D720 GoForward / 0x0053DDD0 GoBackwards / 0x0053D200 ProcessEvent): the double at 0x013B8AA0,
    // Ego_d.pdb ?GLastInputTime@CMenuEntry@NUISystem@@1NA (protected static; ghidra_out/egod_carved_names.tsv, one PDB), next to the
    // CMenuEntry static GForceProcessing 0x013B8AA8. GoForward / GoBackwards store GFGetTime() there (`fstp qword ptr ds:13B8AA0h`),
    // ProcessEvent waits InputDelay after it. Static: no layout change. (It replaced DEF30's descriptive extern g_MenuTimer, which agent
    // DEF32 removed once no landed row used it.)
    static double GLastInputTime;                                   // 0x013B8AA0
#endif
#ifdef FABLE_RETAIL_CMENUENTRY_GFORCEPROCESSING
    // Opt-in (agent DEF32, rows 0x0041E6D3 CManager::Action / 0x0053D200 CMenuEntry::ProcessEvent): the bool at 0x013B8AA8 with its retail
    // access, Ego_d.pdb ?GForceProcessing@CMenuEntry@NUISystem@@1_NA (protected static; ghidra_out/egod_carved_names.tsv PUB32, one PDB),
    // next to GLastInputTime 0x013B8AA0. ProcessEvent reads it (skips the input delay); non-members store it only through the inline public
    // GSetForceProcessing (FableWin.pdb ?GSetForceProcessing@CMenuEntry@NUISystem@@SIX_N@Z, FABLE_RETAIL_CMENUENTRY_ACTION), which is why
    // the protected access compiles in CManager::Action. Replaces the public declaration in the ACTION block. Static: no layout change.
    static bool GForceProcessing;                                   // 0x013B8AA8
#endif
};
}
FABLE_STATIC_ASSERT_AT(90, sizeof(NUISystem::CMenuEntry) == 0x1bc);
#endif
