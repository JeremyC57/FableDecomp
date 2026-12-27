#ifndef FABLE_ENGINE_NENTITYEVENTS_CEVENTEXPRESSIONPERFORMEDTO_H
#define FABLE_ENGINE_NENTITYEVENTS_CEVENTEXPRESSIONPERFORMEDTO_H
// NEntityEvents::CEventExpressionPerformedTo (new, chunk 2015, row 0x0097FEA0). Layout: Ego_r.pdb struct_layouts_egor.tsv (32 bytes):
// CEventBase { vptr, WorldFrame }, PerformedBy (CIntelligentPointer<CThingCreatureBase>) +0x08, PExpressionDef
// (CDefPointer<const CExpressionDef>) +0x10, DurationInFrames +0x14, ExtraData1 +0x18, ExtraData2 +0x1C (no container member:
// retail offsets = PDB; retail reads PExpressionDef at +0x10, 0x009801BF). Names (FableWin.pdb): the inline accessor
// ?GetPExpressionDef@CEventExpressionPerformedTo@NEntityEvents@@QBE?AV?$CDefPointer@$$CBVCExpressionDef@@@@XZ (by value: the caller
// add-refs the copy, 0x009801C6) and ?StatGetType@CEventExpressionPerformedTo@NEntityEvents@@SI?AW4EEventType@2@XZ (inline: the
// `cmp eax,3` after the slot-1 GetType call, 0x009801BA). EEventType is a forward enum; 3 is this class's type number (read
// from the retail compare). Needs FABLE_RETAIL_CINTELLIGENTPOINTER / FABLE_RETAIL_DEF_CLASS_BASE.
#include "rebuild_abi.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CDefPointer.h"
class CThingCreatureBase;
class CExpressionDef;
class CTCEntityEvents;
namespace NEntityEvents {
enum EEventType;                                                         // MS forward enum
#ifndef FABLE_ENGINE_NENTITYEVENTS_CEVENTBASE_DEFINED
#define FABLE_ENGINE_NENTITYEVENTS_CEVENTBASE_DEFINED
// NEntityEvents::CEventBase (Ego_r.pdb: vptr +0, WorldFrame +4); slots 0..4 as the landed GetEvent rows (0x007AFB90) declare them.
#if defined(_MSC_VER) && defined(FABLE_RETAIL_SCRIPTEDTHING_STOP_INLINE_SIZE)
#pragma optimize("s",on)
#endif
class CEventBase {
public:
#if defined(FABLE_RETAIL_GUARD_FRAMEUPDATE_PASS29) || defined(FABLE_RETAIL_SCRIPTEDTHING_ACTION_OWNERS)
    CEventBase() : WorldFrame(0) {}
    virtual ~CEventBase() {}
    virtual EEventType GetType() const = 0;
#else
#ifdef FABLE_RETAIL_SCRIPTEDTHING_ACTION_OWNERS
    CEventBase() : WorldFrame(0) { }
#endif
    virtual ~CEventBase();                                               // slot 0
    virtual EEventType GetType() const;                                  // slot 1
#endif
    virtual void OnAdd(const CTCEntityEvents& events);                   // slot 2
    virtual long GetLifeTime() const;                                    // slot 3
    virtual bool IsReadyToDie() const;                                   // slot 4
#ifdef FABLE_RETAIL_GUARD_FRAMEUPDATE_PASS29
protected:
#endif
    long WorldFrame;                                                     // +0x04
};
#if defined(_MSC_VER) && defined(FABLE_RETAIL_SCRIPTEDTHING_STOP_INLINE_SIZE)
#pragma optimize("",on)
#endif
#endif
class CEventExpressionPerformedTo : public CEventBase {
public:
#ifdef FABLE_RETAIL_CEVENTEXPRESSIONPERFORMEDTO_GETLIFETIME
    // Opt-in (rows 0x0084B010 / 0x009041A0): slot 3 of the class table 0x01274240 is the class's own function, 0x00810EE0 (Ego_r.pdb and FableWin.pdb).
    virtual long GetLifeTime() const;
#endif
#ifdef FABLE_RETAIL_SCRIPTEDTHING_ACTION_OWNERS
    CEventExpressionPerformedTo(CThingCreatureBase*, long, const CDefPointer<const CExpressionDef>&, long, long);
    virtual EEventType GetType() const;
#endif
#ifdef FABLE_RETAIL_GUARD_FRAMEUPDATE_PASS29
    static EEventType FABLE_FASTCALL StatGetType() { return EVENT_EXPRESSION_PERFORMED_TO; }
#else
    static EEventType __fastcall StatGetType() { return (EEventType)3; }
#endif
    CDefPointer<const CExpressionDef> GetPExpressionDef() const { return PExpressionDef; }
#ifdef FABLE_RETAIL_CEVENTEXPRESSIONPERFORMEDTO_GETTERS
    // NF67 opt-in (round 7, rows 0x00921440 / 0x00966290): FableWin.pdb ?GetPPerformedBy@CEventExpressionPerformedTo@NEntityEvents@@QBEPAVCThingCreatureBase@@XZ,
    // ?GetExtraData1@..@@QBEJXZ, ?GetExtraData2@..@@QBEJXZ, ?GetDurationInFrames@..@@QBEJXZ, inline in retail (0x00921571 `lea ecx,[ebp+8]` +
    // GetPItem 0x00A01B50; 0x0092159E `mov eax,[ebp+18h]`; 0x009215B1 `mov eax,[ebp+1Ch]`). Bodies only (needs CThingCreatureBase complete
    // for the Get() cast); no layout change.
    CThingCreatureBase* GetPPerformedBy() const { return PerformedBy.Get(); }
    long GetDurationInFrames() const { return DurationInFrames; }
    long GetExtraData1() const { return ExtraData1; }
    long GetExtraData2() const { return ExtraData2; }
#endif
private:
    CIntelligentPointer<CThingCreatureBase> PerformedBy;                 // +0x08
    CDefPointer<const CExpressionDef> PExpressionDef;                    // +0x10
    long DurationInFrames;                                               // +0x14
    long ExtraData1;                                                     // +0x18
    long ExtraData2;                                                     // +0x1c
};
#ifdef FABLE_RETAIL_CEVENTEXPRESSIONPERFORMEDTO_CTOR_BODY
// Opt-in (row 0x008954A0): the constructor body (retail 0x0084B010) visible but called out of line. Seeing that it does not keep the
// address of the def pointer, VC7.1 releases the caller's CDefPointer in place (`dec dword ptr [ecx+4]`, 0x0089558F); a declaration
// alone gives 286 v 274 bytes. Needs CThingCreatureBase complete and FABLE_RETAIL_SCRIPTEDTHING_ACTION_OWNERS. The home must be the same
// pick-any body, landed together with the row.
#ifdef _MSC_VER
__declspec(noinline)
#endif
inline CEventExpressionPerformedTo::CEventExpressionPerformedTo(CThingCreatureBase* performed_by, long duration_in_frames,
    const CDefPointer<const CExpressionDef>& expression_def, long extra_data1, long extra_data2)
    : PerformedBy(performed_by), PExpressionDef(expression_def), DurationInFrames(duration_in_frames), ExtraData1(extra_data1),
      ExtraData2(extra_data2)
{
}
#endif
} // namespace NEntityEvents
#endif
