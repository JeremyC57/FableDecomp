// Leaf: ?IsEventContextSensitiveItemButton@CGamePlayerInterface@@QBE_NABVCInputEvent@@AAJ@Z
// CGamePlayerInterface::IsEventContextSensitiveItemButton(const CInputEvent& event, long& item_index) const -- finds the context-sensitive item button that matches the event (virtual slot 3 on each counted input type), returning its index
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8). Also: the local CCountedPointer members m_pObject->Data, m_pCount->Info are the header CCountedPointer's (same offsets).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00446110, length 93 bytes.
// Name fix (LF1 link-first, 2026-12-19): Ego_r.pdb 0x00443090 + FableWin.pdb 0x01A9B590
//   ?IsEventContextSensitiveItemButton@CGamePlayerInterface@@QBE_NABVCInputEvent@@AAJ@Z (public const; engine/CGamePlayerInterface.h declares it so;
//   its forwarder 0x00687CE0 CInputProcessGameBase::IsEventContextSensitiveItemButton calls it). Was ?...@@QAE_NABVCGameEvent@@PAK@Z
//   (non-const, CGameEvent, pointer out-parameter: same bytes). The row-local class view is kept as landed.
// Callees: CInputTypeBase virtual slot 3 (+0xc), `bool (const CInputEvent&) const`.
// Layout: ContextSensitiveItemButtons is a retail 12-byte std::vector<CCountedPointer<const CInputTypeBase>> whose begin/end sit at
// +0x7d0/+0x7d4 (the PDB puts it at +0x7dc with 16-byte vectors; engine/CGamePlayerInterface.h follows the PDB).
// Shape: size = (end - begin) >> 3 (signed pointer difference) re-read every iteration, compared unsigned against the index;
// the element's data pointer is `[begin+i*8]`; the event reference is hoisted into ebx; `mov al,1` / `xor al,al` = bool.
class CInputEvent;
struct SCountBlock;

class CInputTypeBase { public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual bool IsButtonEvent(const CInputEvent& event) const;    // slot 3
};

#include "engine/CCountedPointer.h"

template <class T>
struct CRetailVector {                              // retail std::vector: begin / end / end-of-storage
    T* m_pBegin;
    T* m_pEnd;
    T* m_pEndOfStorage;
    unsigned long Size() const { return (unsigned long)(m_pEnd - m_pBegin); }
    const T& operator[](unsigned long i) const { return m_pBegin[i]; }
};

class CGamePlayerInterface { public:
    unsigned char _pad[0x7d0];
    CRetailVector< CCountedPointer<const CInputTypeBase> > ContextSensitiveItemButtons;   // +0x7d0
    bool IsEventContextSensitiveItemButton(const CInputEvent& event, long& item_index) const;
};

bool CGamePlayerInterface::IsEventContextSensitiveItemButton(const CInputEvent& event, long& item_index) const
{
    for (unsigned long i = 0; i < ContextSensitiveItemButtons.Size(); ++i) {
        if (ContextSensitiveItemButtons[i].Data->IsButtonEvent(event)) {
            item_index = (long)i;
            return true;
        }
    }
    return false;
}