// CVtable_012bf0c8::CVtable_012bf0c8() -- base constructor (vtable 0x012BF050, lazy global init @ 0x00C74420), then six members cleared in the body before the derived vtable store
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C77440, length 48 bytes.
// Callees: base constructor @ 0x00C74420 (manifest label "CRefCountedObject_AddRef" is wrong: it stores vtable 0x012BF050 and
// initialises a global on first use). Vtable 0x012BF0C8 has no RTTI locator (a no-RTTI module), hence the CVtable_<va> name;
// manifest label "CGameJoystickManager::CGameJoystickManager" is propagated.
// Shape: stores +0x10, +0x04, +0x08, +0x0c, byte +0x14, byte +0x24 in that order (not offset order) = body assignments in
// source order; all before the vtable store.
// TU: the slots are declared, so VC7.1 emits the vftable and the deleting destructor 0x00C77650 here (Option S: that row includes this source).
// Leaf: ??0CVtable_012bf0c8@@QAE@XZ
// Naming wave 31 (family libpk): DECISIONS_W30 D7: class key `class` for CVtable_012bf0c8 (was struct); bare Leaf "??0CVtable_012bf0c8" -> the emitted symbol
#define FABLE_RETAIL_PASS22_FLOATREVERB_CREATE
#define FABLE_RETAIL_CFLOATFILTER_APPLY_PASS23
#include "engine/CReverbDspProcessor.h"               // vtable 0x012BF050; 0x00C74420 / 0x00C74450

class CVtable_012bf0c8 : public CReverbDspProcessor { public:
    virtual ~CVtable_012bf0c8();                                       // slot 0: 0x00C77650 (deleting); body 0x00C775A0
    virtual void SetSettings(const void* settings, bool immediate);    // slot 1: 0x00C774A0
    virtual bool CommitAndProcess_00c774f0(const float* dry, bool active, const float* const* inputs, unsigned long count);   // slot 2
    virtual void Clear();                                              // slot 3: 0x00C77590
    virtual bool Process(const float* dry, bool active, const float* const* inputs, unsigned long count) = 0;   // slot 4
    long m_first;                                   // +0x04
    long m_second;                                  // +0x08
    long m_third;                                   // +0x0c
    long m_count;                                   // +0x10
    bool m_active;                                  // +0x14
    unsigned char _pad15[0xf];                      // +0x15
    bool m_dirty;                                   // +0x24
    CVtable_012bf0c8();
};

CVtable_012bf0c8::CVtable_012bf0c8()
{
    m_count = 0;
    m_first = 0;
    m_second = 0;
    m_third = 0;
    m_active = false;
    m_dirty = false;
}
