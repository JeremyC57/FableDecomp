#ifndef FABLE_LIBPK_CCONSTRAINTREPEAT_00C38470_H
#define FABLE_LIBPK_CCONSTRAINTREPEAT_00C38470_H
// The LHA::CChannel implementation with the class table 0x012B53B0 (0x00C38410, 0x00C38600, 0x00C38400, 0x00C38680). The class name is not
// known (libpk has no PDB or RTTI), so it carries the address of its destructor 0x00C38470. Constructor 0x00C38570.
#define FABLE_RETAIL_RAMPED_PARAM_SET_TARGET_PASS29
#define FABLE_RETAIL_CRAMPEDPARAM_DEFAULT_CTOR
#define FABLE_RETAIL_LIBPK_EVENT_SCRIPT_CTOR_PASS23
#include "libpk/CFader.h"                          // CRampedParam
#include "libpk/CEventScript.h"                    // CFlagOverride
#include "libpk/LHA_CChannel.h"
struct CConstraintRepeat_00c38470;
struct CRegistry_00c38470 {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void Remove(CConstraintRepeat_00c38470* constraint);   // slot 8
    virtual void Add(CConstraintRepeat_00c38470* constraint);      // slot 9
};
struct CProgramOwner_00c38470 {
    unsigned char _pad[0x40];
    CRegistry_00c38470 m_constraints;      // +0x40
};
struct CProgram_00c38470 {
    unsigned char _pad[4];
    CProgramOwner_00c38470* m_pOwner;      // +4
    CRegistry_00c38470 m_updates;          // +8
};
struct CConstraintRepeat_00c38470 : LHA::CChannel {   // vtable 0x012B53B0
    CProgram_00c38470* m_pProgram;         // +4
    void* m_pTarget;                       // +8
    CRampedParam m_value;                  // +0xc
    CFlagOverride m_slot;                  // +0x40
    CConstraintRepeat_00c38470(CProgram_00c38470* program, void* target, float value);   // 0x00C38570
    virtual void DeleteMe();                               // slot 0 0x00C38410
    virtual void SetGain(float gain, float time);          // slot 1 0x00C38600
    virtual void* GetMixerConfiguration();                 // slot 2 0x00C38400
    virtual ~CConstraintRepeat_00c38470();                 // 0x00C38470; slot 3 0x00C38680
};
#endif
