// CAmbientTrigger::PlaceAt(CAmbientSource* source) -- when the trigger plays (handle not negative), set its voice to the owner position plus the trigger's offset, through slot 27 (+0x6C) of the event table
// Leaf: ?PlaceAt@CAmbientTrigger@@QAEXPAVCAmbientSource@@@Z
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C62460, length 96 bytes.
// The chunk label "CItem::GetItemThings" is propagated; named by its effect. Shape: a 0x18-byte frame (the sum temporary at +8, the named position at +0x14), `ret 4`.
// Identity: the only caller is slot 0 0x00C46F70 of the visitor that CAmbientSource::UpdateTriggers 0x00C47260 sends over the trigger list; sibling of CAmbientTrigger::UpdateVolume 0x00C624C0 (same +0x08 handle and +0x0C offset).
#include "engine/C3DVector.h"
#include "libpk/CAmbientTrigger.h"

C3DVector __fastcall operator+(const C3DVector& a, const C3DVector& b);   // 0x00C257E0
class CHandleTable { public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08();
    virtual void v09(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26();
    virtual void SetPosition(long handle, const C3DVector* position);   // slot 27 (+0x6C)
};
struct CAmbientOwner_00c62530 {
    unsigned char _pad[0x14];
    C3DVector     m_position;                      // +0x14
};
class CAmbientSource { public:
    CAmbientOwner_00c62530* m_pOwner;              // +0x00
};

void CAmbientTrigger::PlaceAt(CAmbientSource* source)
{
    if (m_handle >= 0) {
        C3DVector sum = operator+(*reinterpret_cast<const C3DVector*>(m_offset), source->m_pOwner->m_position);   // the free operator, not the class's member
        C3DVector position(sum);                   // the sum then its copy (both on the frame)
        GetHandleTable(source)->SetPosition(m_handle, &position);
    }
}
