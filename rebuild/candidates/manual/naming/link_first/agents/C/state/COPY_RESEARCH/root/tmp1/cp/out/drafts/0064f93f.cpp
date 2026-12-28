#pragma optimize("s", on)
// NPlayerGui::CDrawQuestInfo::AddTimer(const CTimer&, const CCharString&, float) -- create a timer element with the symbol's sprite, append it through AddElement and return its new ID
// Leaf: AddTimer
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8). Also: the local CCountedPointer members m_pObject->Data, m_pBlock->Info are the header CCountedPointer's (same offsets).
// Identity (naming wave 11): ?AddTimer@CDrawQuestInfo@NPlayerGui@@QAEJABVCTimer@@ABVCCharString@@M@Z (Ego_r.pdb 0x006977CC,
//   FableWin.pdb 0x020EA61D); callees as both PDBs spell them: GetScriptSpriteBySymbol QBE, AddElement private (AAE) taking
//   the global CCountedPointer<CDrawQuestInfo::CQuestInfoElement>, the nested element classes and FableWin's
//   CCountedPointer<CQuestInfoElementTimer> ctor / converting ctor / dtor.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0064F93F, length 104 bytes (catalog label "AddCounter": the body builds a
// 0x24-byte CQuestInfoElementTimer, vtable 0x0125A458, so this is the timer adder; the counter twin is 0x0064F9A7).
// Callees: CDrawQuestInfo::GetScriptSpriteBySymbol(const CCharString&) @ 0x0064A37B, operator new @ 0x00BFEA1A,
// CQuestInfoElementTimer::CQuestInfoElementTimer(const CTimer*, long, float) @ 0x0064A4E9,
// CCountedPointer<CQuestInfoElementTimer>::CCountedPointer(T*) @ 0x006570BC, the converting copy
// CCountedPointer<CQuestInfoElement>(const CCountedPointer<CQuestInfoElementTimer>&) @ 0x00654B7B,
// CDrawQuestInfo::AddElement(CCountedPointer<CQuestInfoElement>) @ 0x0064A3ED, ~CCountedPointer<CQuestInfoElementTimer> @ 0x00654B4F.
// Shape: size TU (`optimize("s",on)`; VC7.1 gives the row its frame pointer by itself, `pop ecx` after operator new); the sprite lookup runs
// before the allocation (a named local), the null-checked placement constructor feeds the counted-pointer local at
// [ebp-8], the by-value base-class counted pointer is converted straight into the argument area (`push ecx ; push ecx ;
// mov ecx,esp`), and the element ID is read through the local before its destructor runs.
class CCharString { public: char* m_pData; };            // one pointer

extern void* __cdecl operator_new_shim(unsigned int);   // (unused; operator new @ 0x00BFEA1A is the global one)

namespace NPlayerGui {

}
// The global counted pointer (Ego_r.pdb / FableWin.pdb ?$CCountedPointer@V..@@ instantiations); bodies out of line in other TUs.
// Name fix (NF383, 2026-11-24): the release this row calls at 0x00654B4F is ReleaseData, not the destructor: retail has no ICF and the
//   44-byte body is jumped to by the 5-byte destructor COMDAT 0x0065536C (`jmp 0x00654B4F`), the CComponent / CAction / CList pattern of
//   engine/CCountedPointer.h (~CCountedPointer() { ReleaseData(); }; FableWin: ~CCountedPointer 17 bytes calls ReleaseData). The opt-in
//   below makes the destructor that inline wrapper, so the call binds ?ReleaseData@ for CCountedPointer<CQuestInfoElementTimer>.
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA_DECL_ONLY   // 0x0043E1C0 is speed code and only called here
#define FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY   // 0x006570BC as in Fable.exe
#include "engine/CCountedPointer.h"
class CTimer;
namespace NPlayerGui {

class CDrawQuestInfo {
public:
    class CQuestInfoElement {                      // retail 0x1c bytes
    public:
        virtual void v00();
        long  ID;                                  // +0x04
        long  ScriptID;                            // +0x08
        float Scale;                               // +0x0c
        void* PrimitiveHandles[3];                 // +0x10 vector<CEnginePrimitiveHandle>
    };
    class CQuestInfoElementTimer : public CQuestInfoElement {   // retail 0x24 bytes, vtable 0x0125A458
    public:
        long TimerIndex;                           // +0x1c
        long Graphic;                              // +0x20
        CQuestInfoElementTimer(const CTimer& timer, long graphic, float scale);   // 0x0064A4E9
    };
    long GetScriptSpriteBySymbol(const CCharString& symbol) const;     // 0x0064A37B
    long AddTimer(const CTimer& timer, const CCharString& symbol, float scale);
private:
    void AddElement(CCountedPointer<CQuestInfoElement> element);       // 0x0064A3ED
};

long CDrawQuestInfo::AddTimer(const CTimer& timer, const CCharString& symbol, float scale)
{
    long graphic = GetScriptSpriteBySymbol(symbol);
    CCountedPointer<CQuestInfoElementTimer> element(new CQuestInfoElementTimer(timer, graphic, scale));
    AddElement(element);
    return element->ID;
}

}