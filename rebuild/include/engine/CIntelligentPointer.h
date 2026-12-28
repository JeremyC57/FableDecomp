// Retail opt-in (Codex pass21): FABLE_RETAIL_CTCTARGETINGPLAYER_UPDATE_LIST exposes original targeting helpers; row00804020 retains both-PDB/donor/native proof.
#ifndef FABLE_ENGINE_CINTELLIGENTPOINTER_H
#define FABLE_ENGINE_CINTELLIGENTPOINTER_H
#ifdef FABLE_RETAIL_CINTELLIGENTPOINTER_FORCEINLINE_CTOR
#include "fable_compiler.h"
#endif
#ifdef FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN_FORCEINLINE
#include "fable_compiler.h"
#endif
#include "rebuild_abi.h"
#ifdef FABLE_RETAIL_CINTELLIGENTPOINTER_ARROW_ASSERTED_BODY
#include "fable_assert.h"   // operator->'s release ASSERT (below)
#endif
class CBaseObject;
class CBaseObjectPointer;
#ifdef FABLE_RETAIL_CINTELLIGENTPOINTER
// Retail opt-in (2026-11-03): the intelligent-pointer classes are byte-packed (alignment 1), so a member of these types sits at
// an odd offset inside a naturally aligned owner. Evidence: retail CTCTavernGame::FrameUpdate 0x005EB9E0 reads the interface-0x33
// CTCOwnedEntity::POwner (CIntelligentPointer<CThing>) at +0x0D (`lea edi,[eax+0Dh]` at 0x005EBACD, then `call 0x00A01B50`
// GetPItem), which Ego_r.pdb also puts at +0x0D (struct_layouts_egor.tsv: SwitchableNavigationTCAdded bool +0x0C, POwner +0x0D,
// OwnerUID unsigned __int64 +0x18); OwnerUID at +0x18 (not +0x15) shows the owner itself is not packed. Ego_r.pdb has 60 of its
// 648 CIntelligentPointer<...> members at offsets that are not multiples of 4 (e.g. CAtmosProcess +0x06, CTCInventoryWeapons
// +0x159, CTCVillage +0x149, CEventVillagerInteraction +0x09), so the packing is a property of the pointer classes. Lionhead's
// own header packed them: the owner convention for engine classes is `#pragma pack(push, 1)` / `#pragma pack(pop)` in the
// class's own header (GOTCHAS 2026-11-02 owner; <pshpack1.h> is for SDK structs).
// Members: Ego_r.pdb / FableWin.pdb ??0CBaseIntelligentPointer@@QAE@XZ (0x00A01B10), ??1..UAE@XZ (0x00A01C10),
// ?GetPItem@..QBEPAVCBaseObject@@XZ (0x00A01B50), ?SetPItem@..QAEXPAVCBaseObject@@@Z (0x00A01B90); PData at +4 behind the vptr.
#pragma pack(push, 1)
class CBaseIntelligentPointer {
public:
    CBaseIntelligentPointer();                                           // 0x00A01B10
    virtual ~CBaseIntelligentPointer();                                  // 0x00A01C10
    CBaseObject* GetPItem() const;                                       // 0x00A01B50
    void SetPItem(CBaseObject* item);                                    // 0x00A01B90
private:
#ifdef FABLE_RETAIL_GUARD_FRAMEUPDATE_PASS29
    void ClearData() const;
    mutable CBaseObjectPointer* PData;
#else
    CBaseObjectPointer* PData;                                           // +0x04
#endif
};
template<class T> class CIntelligentPointer : public CBaseIntelligentPointer {
public:
    // Header wave 2026-11-03 (Codex pass 12 row 0x008EDFF0 constructs PCreature(&creature) inline, SetPItem 0x00A01B90 call):
    // FableWin ??0?$CIntelligentPointer@VCThing@@@@QAE@XZ / QAE@PAVCThing@@@Z, ?Set@..QAEXPAVCThing@@@Z and the private
    // ?SetPointer@?$CIntelligentPointer@$$CBVCThing@@@@AAEXPBVCThing@@@Z.
    CIntelligentPointer() { }
#ifdef FABLE_RETAIL_CINTELLIGENTPOINTER_CONVERT_MUTABLE
    // Original debug02511d30 uses nonconst template source and Get/SetPointer.
    template<class U> CIntelligentPointer(CIntelligentPointer<U>& other) { SetPointer(other.Get()); }
#endif
#ifdef FABLE_RETAIL_CINTELLIGENTPOINTER_CONVERT_MUTABLE_OUTOFLINE
    // Retail opt-in (chunk 2026, row 0x0094E7B0 CAIStateGroup_EarthTroll::Update): the FableWin.pdb converting constructor from a non-const
    // source, ??$?0VCThingCreatureBase@@@?$CIntelligentPointer@$$CBVCThing@@@@QAE@AAV?$CIntelligentPointer@VCThingCreatureBase@@@@@Z, called out of
    // line at 0x0091F990 (base ctor 0x00A01B10, vptr 0x01237F1C, GetPItem on the source, SetPItem; `ret 4`) to build the by-value
    // CIntelligentPointer<const CThing> argument of AIAction_LookAtThing in its stack slot (0x0094EC84 `sub esp,8 ; mov ecx,esp ; push ebx`).
    // Declaration only (the CONVERT_MUTABLE opt-in above is the same member with its inline body).
    template<class U> CIntelligentPointer(CIntelligentPointer<U>& other);
#endif
#ifdef FABLE_RETAIL_CINTELLIGENTPOINTER_CTOR_OUTOFLINE
    // Retail opt-in (chunk 867, row 0x0064BFBA NPlayerGui::CDrawHighlightingTargetingCursor::Draw): the (T*) constructor called out of
    // line (0x004A96F0 for CThing, FableWin ??0?$CIntelligentPointer@VCThing@@@@QAE@PAVCThing@@@Z) for the temporary of
    // `PTargetedThing = targeting->GetPTargetedThing();`. Declaration only.
    CIntelligentPointer(T* pointer);
#else
#ifdef FABLE_RETAIL_CINTELLIGENTPOINTER_FORCEINLINE_CTOR
    // Per-TU inline opt-in (wf13, row 0x009341C0 CAIStateGroup_MinionKidGroupTag::TagTarget): that TU expands this constructor at
    // both by-value argument sites (0x0093420A, 0x009342AF: base ctor, vtable store 0x01237F1C, SetPItem) past VC7.1's caller-size
    // inline budget, which calls a plain-inline copy at the second site.
    FABLE_FORCEINLINE
#endif
    CIntelligentPointer(T* pointer) { SetPointer(pointer); }
#endif
#ifdef FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN_OUTOFLINE
    // Same row: ??4?$CIntelligentPointer@VCThing@@@@QAEAAV0@ABV0@@Z called out of line (0x004A9760, the ASSIGN branch's body as a COMDAT).
    CIntelligentPointer& operator=(const CIntelligentPointer& other);
#endif
    void Set(T* pointer) { SetPointer(pointer); }
#ifdef FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
    T& operator*()const{return *GetPointer();}
#endif
#ifdef FABLE_RETAIL_CINTELLIGENTPOINTER_GET_ORIGINAL_CHAIN
    // Retail opt-in (Codex pass18): original018f05d0/018f3510/01ca3ac0.
    T* Get() const { return GetPointer(); }
    T* operator->()const { return GetPointer(); }
#else
#ifdef FABLE_RETAIL_CINTELLIGENTPOINTER_POINTEE_OPAQUE
    T* Get() const { return (T*)GetPItem(); }
#else
    T* Get() const { return static_cast<T*>(GetPItem()); }             // FableWin ?Get@?$CIntelligentPointer@..@@QBEPAV..@XZ
#endif
#ifdef FABLE_RETAIL_CINTELLIGENTPOINTER_ARROW_ASSERTED_BODY
    // Opt-in (agentR w22, 2026-11-15, row 0x00652FA4 NPlayerGui::CDrawQuickAccessIcons::Draw; replaces the FITTED ARROW_CHECKED_LOCALS
    // text there): the debug body with its one assert. FableWin.pdb ??C?$CIntelligentPointer@..@@QBEPAV..@XZ is 336 bytes / 92 instructions
    // at /Od in 25 instances (319 / 91 in two), Get() / GetPointer() 19 / 9 (54; 17 / 8 in 12). VC7.1 /Od (calibrated: it gives Get / GetPointer
    // exactly 19 / 9) puts a body with ONE Lionhead ASSERT at 249..263 bytes / 73..77 instructions and one with two at 446 / 130, so the
    // debug operator-> holds exactly one assert. In the release build the assert compiles away (FABLE_RETAIL_ASSERT, fable_assert.h:
    // nothing, or the dead arm under FABLE_RETAIL_ASSERT_DEAD_ARM; Draw grades the same either way). What stays are the two named
    // locals: every Draw spelling with fewer (`return Get();`, one local, the cast or Get() inside the assert) grades DIFFER(4653v4653).
    // Same bytes as `return Get();` wherever c2's record numbering does not matter.
    T* operator->() const { CBaseObject* item = GetPItem(); T* pointer = static_cast<T*>(item); FABLE_RETAIL_ASSERT(pointer); return pointer; }
#elif defined(FABLE_RETAIL_CINTELLIGENTPOINTER_ARROW_CHECKED_LOCALS)
    // Opt-in (agentC44, row 0x00652FA4 NPlayerGui::CDrawQuickAccessIcons::Draw; FITTED text, flagged): FableWin.pdb
    // ??C?$CIntelligentPointer@..@@QBEPAV..@XZ is 336 bytes / 92 instructions at /Od in all 17 instances (Get() is 19 / 9): operator->
    // is not `return Get();` but a body with asserts. The asserts compile away in retail; what stays are its named locals, which
    // show in the row as c2 symbol records: with one local `this` gets retail's register (priority tie with def), with these two
    // the x87 operand orders of the flash / d-pad sums (0x0065409E, 0x0065414B) are retail's too. Same bytes as `return Get();`.
    T* operator->() const { CBaseObject* item = GetPItem(); T* pointer = static_cast<T*>(item); return pointer; }
#else
    T* operator->() const { return Get(); }                             // FableWin ??C?$CIntelligentPointer@..@@QBEPAV..@XZ
#endif
#endif
#ifdef FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
    // Chunk 754 (row 0x00945BD0 `PCookingPot = pot;`): FableWin.pdb ??4?$CIntelligentPointer@VCThing@@@@QAEAAV0@ABV0@@Z, inline in
    // retail: the item read into a local, then SetPItem (0x00A01B50 then 0x00A01B90; the destination is formed after the read,
    // rows 0x00943C20 / 0x00945BD0), not the implicit member-wise copy of PData.
#if (defined(FABLE_RETAIL_CTCTARGETINGPLAYER_UPDATE_LIST) && (defined(FABLE_RETAIL_CTCTARGETINGAI_ATTACK) || defined(FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN_ORIGINAL_CHAIN))) || (!defined(FABLE_RETAIL_CTCTARGETINGPLAYER_UPDATE_LIST) && (defined(FABLE_RETAIL_CTCTARGETINGAI_ATTACK)))
    CIntelligentPointer& operator=(const CIntelligentPointer& other){SetPointer(other.GetPointer());return *this;}
#else
#ifdef FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN_DIRECT
    // Nested opt-in (wfE9-7, row 0x00931390 CAIStateGroup_MinionReactToCriminal::Update): the same body with the item passed straight
    // to SetPItem, no named local (identical bytes out of line: 0x004A9760 = GetPItem on the source, SetPItem, `ret 4`; the argument is
    // read before the destination either way). The local is a c2 candidate: in that row it raises the marker-pick block's K and with it
    // the markers._M_finish local's priority over `result` (ebx); without it the row's `!empty()` test, threading and dtor are retail's.
    CIntelligentPointer& operator=(const CIntelligentPointer& other) { SetPItem(other.GetPItem()); return *this; }
#else
#ifdef FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN_FORCEINLINE
    // Per-TU opt-in (wf18 row 0x0094F180 CAIStateGroup_BalverineCornered::IsRunnable): that TU expands both `PX = target` assignments
    // in place (0x0094F41E / 0x0094F443: GetPItem on the temporary, SetPItem) past VC7.1's caller-size inline budget.
    FABLE_FORCEINLINE
#endif
    CIntelligentPointer& operator=(const CIntelligentPointer& other) { CBaseObject* item = other.GetPItem(); SetPItem(item); return *this; }
#endif
#endif
    // Chunk 755 row 0x00729F60 (OnInitialActivate, 0x0072A061..0x0072A06E) also uses this form; some TUs keep an out-of-line
    // copy (0x004A9760).
#endif
#ifdef FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
    // Chunk 754 (row 0x0082A890 CMiniMapDisplay::AddMarker): FableWin.pdb ??0?$CIntelligentPointer@$$CBVCThing@@@@QAE@ABV0@@Z, inline in
    // retail: the base ctor 0x00A01B10, the vptr, then GetPItem on the source 0x00A01B50 and SetPItem 0x00A01B90 (the list node's copy
    // in the inline push_back), not the implicit member-wise copy of PData.
#ifdef FABLE_RETAIL_CINTELLIGENTPOINTER_COPY_ORIGINAL_CHAIN
    CIntelligentPointer(const CIntelligentPointer& item) {SetPointer(item.GetPointer());}
#else
#ifdef FABLE_RETAIL_AI_SPEECH_COPY_INLINE_PASS29
    // Inline-budget: all four by-value look targets expand this copy, including 00980e30.
    FABLE_FORCEINLINE
#endif
#ifdef FABLE_RETAIL_SHOP_POINTER_COPY_LOCAL
    // The const-CThing shop heap copies the pointee through a local. Retail 00926690
    // uses this form throughout its by-value comparisons and assignments.
    CIntelligentPointer(const CIntelligentPointer& other) {
        CBaseObject* item = other.GetPItem();
        SetPItem(item);
    }
#else
    CIntelligentPointer(const CIntelligentPointer& other) { SetPItem(other.GetPItem()); }
#endif
#endif
#endif
#ifdef FABLE_RETAIL_CINTELLIGENTPOINTER_COPY_OUTOFLINE
    // Retail opt-in (chunk 801, row 0x00960120 CAIStateGroup_DeedReactionRoot::Update): FableWin.pdb
    // ??0?$CIntelligentPointer@$$CBVCThing@@@@QAE@ABV0@@Z called out of line in retail (0x00654D58: the base ctor 0x00A01B10, the vptr
    // 0x01237F1C, GetPItem on the source, SetPItem -- the COPY branch's body), for the by-value argument of
    // AIAction_PerformActionTargetFaceAndWait at 0x00960646. Declaration only: callers call the COMDAT.
    CIntelligentPointer(const CIntelligentPointer& other);
#endif
#ifdef FABLE_RETAIL_CINTELLIGENTPOINTER_CONVERT_INLINE
    // Opt-in (wf11, row 0x009810B0 AIAction_FindAGuardAndGiveMessage): the converting constructor from another instantiation INLINE
    // (0x0098117E..0x009811A1: base ctor 0x00A01B10, vptr 0x0125AAEC, GetPItem 0x00A01B50 on the source, SetPItem 0x00A01B90 --
    // the same body as the out-of-line COMDAT of the CONVERT branch).
    template<class U> CIntelligentPointer(const CIntelligentPointer<U>& other) { SetPItem(other.GetPItem()); }
#endif
#ifdef FABLE_RETAIL_CINTELLIGENTPOINTER_CONVERT
    // Retail opt-in (chunk 795, row 0x0092FAB0): the converting constructor from another instantiation, out of line in retail
    // (0x00930D20 CIntelligentPointer<const CThing> from CIntelligentPointer<CThingPlayerCreature>: the base ctor 0x00A01B10, the
    // vptr 0x01237F1C, GetPItem on the source, SetPItem; the landed row's body). Declaration only: callers call the COMDAT.
    template<class U> CIntelligentPointer(const CIntelligentPointer<U>& other);
#endif
private:
#if defined(FABLE_RETAIL_CINTELLIGENTPOINTER_GET_ORIGINAL_CHAIN) || defined(FABLE_RETAIL_CINTELLIGENTPOINTER_COPY_ORIGINAL_CHAIN) || defined(FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE)
    T* GetPointer()const{return static_cast<T*>(GetPItem());}
#endif
#ifdef FABLE_RETAIL_CINTELLIGENTPOINTER_POINTEE_OPAQUE
    // Opt-in for TUs in which T is only declared or is a row model without its bases: CBaseObject is the first base of every pointee
    // (offset 0), so the conversion is the same address as the static_cast below. Same bytes; no layout change.
    void SetPointer(const T* pointer) { SetPItem((CBaseObject*)pointer); }
#elif defined(FABLE_RETAIL_CTCTARGETINGAI_ATTACK) || defined(FABLE_RETAIL_CINTELLIGENTPOINTER_ORIGINAL_SETPTR_PASS22)
#ifdef FABLE_RETAIL_GROUP_ACTION_FACING
    void SetPointer(T* pointer) {
        SetPItem(const_cast<CBaseObject*>(static_cast<const CBaseObject*>(pointer)));
    }
#else
    void SetPointer(T* pointer){SetPItem(pointer);}
#endif
#else
#ifdef FABLE_RETAIL_CTCTARGETINGPLAYER_UPDATE_LIST
    void SetPointer(T* pointer) { SetPItem(const_cast<CBaseObject*>(static_cast<const CBaseObject*>(pointer))); }
#else
    void SetPointer(const T* pointer) { SetPItem(const_cast<CBaseObject*>(static_cast<const CBaseObject*>(pointer))); }
#endif
#endif
};
#ifdef FABLE_RETAIL_VILLAGER_INTERACTION_POINTER_OWNERS
class CThing; class CThingAICreature;
template<> inline CIntelligentPointer<const CThing>::CIntelligentPointer(const CThing* pointer);
template<> inline CIntelligentPointer<CThingAICreature>::CIntelligentPointer(CThingAICreature* pointer);

#endif

#pragma pack(pop)
FABLE_STATIC_ASSERT_AT(144, sizeof(CBaseIntelligentPointer)==8);
// Retail opt-in (Codex pass 17): FableWin 01CD9DD0 original pointer/int
// comparison used by IS_THING_ALIVE; the debug-only nonzero-int assertion is absent in retail.
#ifdef FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
template<class T> inline bool FABLE_FASTCALL operator==(const CIntelligentPointer<T>& pointer,int) { return pointer.Get()==0; }
template<class T> inline bool FABLE_FASTCALL operator!=(const CIntelligentPointer<T>& pointer,int) {
    return pointer.Get()!=0;
}
#endif
#if (defined(FABLE_RETAIL_CTCTARGETINGPLAYER_UPDATE_LIST) && (defined(FABLE_RETAIL_CTCTARGETINGAI_ATTACK) || defined(FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_RAW_NOT_EQUAL))) || (!defined(FABLE_RETAIL_CTCTARGETINGPLAYER_UPDATE_LIST) && (defined(FABLE_RETAIL_CTCTARGETINGAI_ATTACK)))
// Original FableWin025370d0 calls GetPItem then compares the raw object.
template<class T> inline bool FABLE_FASTCALL operator!=(const CIntelligentPointer<T>& pointer,const CBaseObject* item){return pointer.GetPItem()!=item;}
#endif
#if defined(FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_ITEM_NE) && !((defined(FABLE_RETAIL_CTCTARGETINGPLAYER_UPDATE_LIST) && (defined(FABLE_RETAIL_CTCTARGETINGAI_ATTACK) || defined(FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_RAW_NOT_EQUAL))) || (!defined(FABLE_RETAIL_CTCTARGETINGPLAYER_UPDATE_LIST) && (defined(FABLE_RETAIL_CTCTARGETINGAI_ATTACK))))
// Retail opt-in (wfE9-9, row 0x00931390 CAIStateGroup_MinionReactToCriminal::Update): the same FableWin025370d0 text as the block above,
// on its own switch. FableWin.pdb instantiates ??$?9VCThingBuilding@@@@YI_NABV?$CIntelligentPointer@VCThingBuilding@@@@PBVCBaseObject@@@Z
// in that TU right after Update's std::sort; retail evaluates the raw item first, then GetPItem, cmp (0x00931A53..0x00931A64).
template<class T> inline bool FABLE_FASTCALL operator!=(const CIntelligentPointer<T>& pointer,const CBaseObject* item){return pointer.GetPItem()!=item;}
#endif
#ifdef FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_ITEM_EQ
// Retail opt-in (row 0x006E5790 CScriptConversation::AddPersonToConversation): the equality twin of _COMPARE_ITEM_NE, used by
// the STLport __find<CIntelligentPointer<CThing>*,CThing*> body 0x006E66E0 (GetPItem, then the raw compare).
template<class T> inline bool FABLE_FASTCALL operator==(const CIntelligentPointer<T>& pointer,const CBaseObject* item){return pointer.GetPItem()==item;}
#endif
#ifdef FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE
// Retail opt-in (chunk 867, row 0x0064BFBA): the free comparison of a raw item with an intelligent pointer, FableWin.pdb
// ??$?9VCThing@@@@YI_NPBVCBaseObject@@ABV?$CIntelligentPointer@VCThing@@@@@Z, out of line at 0x005CBDD2 (`mov ecx,<thing> ;
// lea edx,<pointer> ; call`). Declaration only.
template<class T> bool FABLE_FASTCALL operator!=(const CBaseObject* item, const CIntelligentPointer<T>& pointer);
#endif
#else
// Ego_r TPI CBaseIntelligentPointer: independent polymorphic class, PData +4;
// retail GetPItem 00a01b50 receives this+0 and reads PData +4.
class CBaseIntelligentPointer {
public:
    virtual ~CBaseIntelligentPointer();
    CBaseObject* GetPItem() const;
private:
    CBaseObjectPointer* PData;
};
template<class T> class CIntelligentPointer : public CBaseIntelligentPointer {
public:
    T* Get() const { return static_cast<T*>(GetPItem()); }
    T* operator->() const { return Get(); }
};
FABLE_STATIC_ASSERT_AT(178, sizeof(CBaseIntelligentPointer)==8);
#endif
#ifdef FABLE_RETAIL_CTCTARGETINGPLAYER_UPDATE_LIST
// Original FableWin02179d3e: compare the two base GetPItem results.
template<class T> inline bool FABLE_FASTCALL operator==(const CIntelligentPointer<T>& first,const CIntelligentPointer<T>& second){return first.GetPItem()==second.GetPItem();}
#endif
#ifdef FABLE_RETAIL_VILLAGER_INTERACTION_EVENT
template<class T> inline bool FABLE_FASTCALL operator!=(const CBaseObject* item,const CIntelligentPointer<T>& pointer){return item!=pointer.GetPItem();}
#endif
#ifdef FABLE_RETAIL_CINTELLIGENTPOINTER_EQUAL_MIXED
// wf15 row 0x007BF510: __find 0x007C2980 compares a CIntelligentPointer<const CThing> element with a CIntelligentPointer<CThing>
// value by their two GetPItem results (0x00A01B50 twice).
template<class T,class U> inline bool FABLE_FASTCALL operator==(const CIntelligentPointer<T>& first,const CIntelligentPointer<U>& second){return first.GetPItem()==second.GetPItem();}
#endif
#ifdef FABLE_RETAIL_CINTELLIGENTPOINTER_EQUAL_RAW
// FableWin01cfe990, exact free comparison: pointer first, raw base item second.
template<class T> inline bool FABLE_FASTCALL operator==(const CIntelligentPointer<T>& pointer,const CBaseObject* item) { return pointer.GetPItem()==item; }
#endif
#ifdef FABLE_RETAIL_CINTELLIGENTPOINTER_EQUAL_RAW_ITEM_FIRST
// HP37 header-lane opt-in (F564-4, rows 0x00933250 / 0x00932990): FableWin.pdb
// ??$?8VCThingPlayerCreature@@@@YI_NPBVCBaseObject@@ABV?$CIntelligentPointer@VCThingPlayerCreature@@@@@Z, the free comparison with the raw item
// first (retail 0x00933250, 21 bytes, out of line: 0x00932990 calls it with ecx = the item, edx = the pointer). Declaration only; the body
// under _BODY for the owner row (NF564 overlay probe: leaf raw-equal 21 / 21, 0 of 10 instructions differ).
#ifdef FABLE_RETAIL_CINTELLIGENTPOINTER_EQUAL_RAW_ITEM_FIRST_BODY
template<class T> bool FABLE_FASTCALL operator==(const CBaseObject* item,const CIntelligentPointer<T>& pointer) { return item==pointer.GetPItem(); }
#else
template<class T> bool FABLE_FASTCALL operator==(const CBaseObject* item,const CIntelligentPointer<T>& pointer);
#endif
#endif
#ifdef FABLE_RETAIL_TAVERN_TABLE_POINTER_OWNER_PASS33
// The deleting destructor uses the size setting of the 0065d7ba owner.
// Preserve the ordinary destructor at the command-line optimization level.
class CThingObject;
template<> inline CIntelligentPointer<CThingObject>::~CIntelligentPointer() {}
template<> inline CIntelligentPointer<CThingObject>::CIntelligentPointer();
#ifdef _MSC_VER
#pragma optimize("s",on)
#endif
template<> inline CIntelligentPointer<CThingObject>::CIntelligentPointer() {}
FABLE_STATIC_ASSERT_AT(33094, sizeof(CIntelligentPointer<CThingObject>)==8);
#ifdef _MSC_VER
#pragma optimize("",on)
#endif
#endif
#ifdef FABLE_RETAIL_WELL_POINTER_CTOR_OWNER_PASS29
// Fidelity: scaffolding, not retail. Size owner 0065E133 sets optimize("s",on).
// The restore below uses optimize("",on); include this header before any TU-specific modes.
class CThingObject;
#ifdef _MSC_VER
#pragma optimize("s",on)
#endif
template<> inline CIntelligentPointer<CThingObject>::CIntelligentPointer(CThingObject* pointer) { SetPointer(pointer); }
#ifdef _MSC_VER
#pragma optimize("",on)
#endif
#endif
#ifdef FABLE_RETAIL_TARGET_CREATURE_POINTER_OWNER_PASS32
// Fidelity: scaffolding, not retail. The 004D6915 scalar deleting destructor is
// compiled for size. The ordinary destructor and the surrounding methods use speed.
class CThingCreatureBase;
template<> inline CIntelligentPointer<CThingCreatureBase>::~CIntelligentPointer() {}
template<> inline CIntelligentPointer<CThingCreatureBase>::CIntelligentPointer();
#ifdef _MSC_VER
#pragma optimize("s",on)
#endif
template<> inline CIntelligentPointer<CThingCreatureBase>::CIntelligentPointer() {}
FABLE_STATIC_ASSERT_AT(32282, sizeof(CIntelligentPointer<CThingCreatureBase>) == 8);
#ifdef _MSC_VER
#pragma optimize("",on)
#endif
#endif
#ifdef FABLE_RETAIL_TRESPASSER_CREATURE_POINTER_OWNER_PASS32
// Fidelity: scaffolding, not retail. The scalar owner at 004D6931 sets optimize("s",on).
// Its default constructor is the original empty specialization (native 004D67E3).
// VC7.1 assigns the generated scalar's mode when it reads the next declaration.
// The source restores optimize("",on); include before any row-head optimize pragma.
class CThingAICreature;
// Keep the ordinary destructor in its original speed-optimized code section.
template<> inline CIntelligentPointer<CThingAICreature>::~CIntelligentPointer() {}
template<> inline CIntelligentPointer<CThingAICreature>::CIntelligentPointer();
#ifdef _MSC_VER
#pragma optimize("s",on)
#endif
template<> inline CIntelligentPointer<CThingAICreature>::CIntelligentPointer() {}
FABLE_STATIC_ASSERT_AT(32281, sizeof(CIntelligentPointer<CThingAICreature>) == 8);
#ifdef _MSC_VER
#pragma optimize("",on)
#endif
#endif
#ifdef FABLE_RETAIL_CINTELLIGENTPOINTER_CTHING_DTOR_FORCEINLINE
// Inline-budget: rows 0x007A0D90 and 0x007A16F0 (one source file). Retail expands this destructor there (a direct call of the base destructor
// 0x00A01C10) at a scope end where it calls ~CCountedPointer 0x007A3200; the row spells that call with inline_depth(0) at the brace.
#include "fable_compiler.h"
class CThing;
template<> FABLE_FORCEINLINE CIntelligentPointer<CThing>::~CIntelligentPointer() {}
#endif
#ifdef FABLE_RETAIL_CINTELLIGENTPOINTER_CTHINGDEADCREATURE_SIZE_BODY
// Fidelity: scaffolding, not retail. The scalar deleting destructor at 008FEA41 is compiled for size; same form as the
// CThingAICreature block above. Include before any row-head optimize pragma (the restore uses optimize("",on)).
class CThingDeadCreature;
template<> inline CIntelligentPointer<CThingDeadCreature>::~CIntelligentPointer() {}
template<> inline CIntelligentPointer<CThingDeadCreature>::CIntelligentPointer();
#ifdef _MSC_VER
#pragma optimize("s",on)
#endif
template<> inline CIntelligentPointer<CThingDeadCreature>::CIntelligentPointer() {}
FABLE_STATIC_ASSERT_AT(8000, sizeof(CIntelligentPointer<CThingDeadCreature>) == 8);
#ifdef _MSC_VER
#pragma optimize("",on)
#endif
#endif
// Speed deleting destructors. Fidelity: scaffolding, not retail. The home of each scalar deleting destructor below is compiled for speed; a TU that sets
// optimize("s",on) after this header would emit it for size. VC7.1 assigns the generated function's mode when it reads the next declaration.
// Include before any row-head optimize pragma.
#ifdef FABLE_RETAIL_CINTELLIGENTPOINTER_CTHING_SPEED_DELETE   // home 0x004A9710
class CThing;
template<> inline CIntelligentPointer<CThing>::CIntelligentPointer() {}
FABLE_STATIC_ASSERT_AT(8101, sizeof(CIntelligentPointer<CThing>) == 8);
#endif
#ifdef FABLE_RETAIL_CINTELLIGENTPOINTER_CTHING_CONST_SPEED_DELETE   // home 0x0048A4F0
class CThing;
template<> inline CIntelligentPointer<const CThing>::CIntelligentPointer() {}
FABLE_STATIC_ASSERT_AT(8102, sizeof(CIntelligentPointer<const CThing>) == 8);
#endif
#ifdef FABLE_RETAIL_CINTELLIGENTPOINTER_CTHINGPLAYERCREATURE_SPEED_DELETE   // home 0x0044AA60
class CThingPlayerCreature;
template<> inline CIntelligentPointer<CThingPlayerCreature>::CIntelligentPointer() {}
FABLE_STATIC_ASSERT_AT(8103, sizeof(CIntelligentPointer<CThingPlayerCreature>) == 8);
#endif
#ifdef FABLE_RETAIL_CINTELLIGENTPOINTER_CTHINGBUILDING_SPEED_DELETE   // home 0x0050F3A0
class CThingBuilding;
template<> inline CIntelligentPointer<CThingBuilding>::CIntelligentPointer() {}
FABLE_STATIC_ASSERT_AT(8104, sizeof(CIntelligentPointer<CThingBuilding>) == 8);
#endif
#ifdef FABLE_RETAIL_CINTELLIGENTPOINTER_CVILLAGETASKTORCH_SIZE_DELETE   // home 0x008FEA5D, compiled for size
class CVillageTaskTorch;
template<> inline CIntelligentPointer<CVillageTaskTorch>::CIntelligentPointer();
#ifdef _MSC_VER
#pragma optimize("s",on)
#endif
template<> inline CIntelligentPointer<CVillageTaskTorch>::CIntelligentPointer() {}
FABLE_STATIC_ASSERT_AT(8105, sizeof(CIntelligentPointer<CVillageTaskTorch>) == 8);
#ifdef _MSC_VER
#pragma optimize("",on)
#endif
#endif
// end of the speed deleting destructors
#endif
