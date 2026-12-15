// NPlayerGui::CDrawQuestInfo::AddCounter(const CCharString& sprite, long count, float scale) -- add a CQuestInfoElementCounter for the script sprite to the quest-info panel and return its element ID
// Leaf: ?AddCounter@CDrawQuestInfo@NPlayerGui@@QAEJABVCCharString@@JM@Z
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Retail: Fable.exe (TLC, VC7.1) @ 0x0064FA0F, 104 bytes, thiscall, `ret 0Ch`, ebp frame.
// Identity (proven): Ego_r.pdb ?AddCounter@CDrawQuestInfo@NPlayerGui@@QAEJABVCCharString@@JM@Z; it news a 0x2C-byte CQuestInfoElementCounter
//   (ctor 0x00656BD8, Ego_r.pdb ??0CQuestInfoElementCounter@CDrawQuestInfo@NPlayerGui@@QAE@JJM@Z) and holds it in CCountedPointer<CQuestInfoElementCounter>
//   (0x006570FA); its caller is CGameScriptInterface::AddQuestInfoCounter 0x00891B40 (tail jump). The manifest's "CDrawQuestInfo::AddCounter" is propagated across byte-identical bodies.
// Callees: CDrawQuestInfo::GetScriptSpriteBySymbol(const CCharString&) 0x0064A37B, operator new 0x00BFEA1A, the element ctor
//   0x00656BD8, CCountedPointer<CQuestInfoElementCounter>(CQuestInfoElementCounter*) 0x006570FA, the converting CCountedPointer<CQuestInfoElement>(const
//   CCountedPointer<CQuestInfoElementCounter>&) 0x00654BC0 (built in the by-value argument slot), CDrawQuestInfo::AddElement 0x0064A3ED,
//   ~CCountedPointer<CQuestInfoElementCounter> 0x00654B94.
// Shape (family M177, representative 0x0064FA0F): the ID is read through the counted pointer before its destructor.
//   `optimize("y", off)` + `optimize("s", on)`.
#pragma optimize("y", off)
#pragma optimize("s", on)
class CCharString;
void* __cdecl operator new(unsigned int size);            // 0x00BFEA1A
// Name fix (NF383, 2026-11-24): the release this row calls at 0x00654B94 is ReleaseData, not the destructor: retail has no ICF and the
//   44-byte body is jumped to by the 5-byte destructor COMDAT 0x00655371 (`jmp 0x00654B94`), the CComponent / CAction / CList pattern of
//   engine/CCountedPointer.h (~CCountedPointer() { ReleaseData(); }; FableWin: ~CCountedPointer 17 bytes calls ReleaseData). The opt-in
//   below makes the destructor that inline wrapper, so the call binds ?ReleaseData@ for CCountedPointer<CQuestInfoElementCounter>.
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#include "engine/CCountedPointer.h"
namespace NPlayerGui {
class CDrawQuestInfo {
public:
    class CQuestInfoElement {
    public:
        virtual ~CQuestInfoElement();
        long ID;                                          // +0x04
        long ScriptID;                                    // +0x08
        float Scale;                                      // +0x0c
        unsigned long PrimitiveHandles[3];                // +0x10 vector<CEnginePrimitiveHandle>
    };
    class CQuestInfoElementCounter : public CQuestInfoElement {
    public:
        CQuestInfoElementCounter(long sprite, long count, float scale);   // 0x00656BD8
        unsigned char _body[0x2C - 0x1c];
    };
    long GetScriptSpriteBySymbol(const CCharString& symbol) const;   // 0x0064A37B   // naming step 3: ?GetScriptSpriteBySymbol@CDrawQuestInfo@NPlayerGui@@QBEJABVCCharString@@@Z (PDB access/const)
    long AddCounter(const CCharString& sprite, long count, float scale);
private:
    void AddElement(CCountedPointer<CQuestInfoElement> element);   // 0x0064A3ED
};
long CDrawQuestInfo::AddCounter(const CCharString& sprite, long count, float scale)
{
    long spriteIndex = GetScriptSpriteBySymbol(sprite);
    CCountedPointer<CQuestInfoElementCounter> element(new CQuestInfoElementCounter(spriteIndex, count, scale));
    AddElement(element);
    return element->ID;
}
}