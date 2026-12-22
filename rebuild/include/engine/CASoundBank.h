#ifndef FABLE_ENGINE_CASOUNDBANK_H
#define FABLE_ENGINE_CASOUNDBANK_H
#include "engine/CBaseClassNonCopyable.h"
class CWideString;
#if defined(FABLE_RETAIL_CASOUNDBANK_SOUNDINDEX) || defined(FABLE_RETAIL_CASOUNDBANK_ATMOS_QUERIES)
class CCharString;
#endif
// Audio module has no PDB method names. Native bank vtable0129c9ac has destructor and abstract slots1..4;
// InitSound calls slot3 with the source .lug path. Method names below are explicitly descriptive.
class CASoundBank : public CBaseClassNonCopyable {
public:
#ifdef FABLE_RETAIL_SOUND_BANK_REGISTER_PASS32
    void InitSymbols(const CWideString& fileName); // FableWin and retail 00A01950.
#endif
    virtual ~CASoundBank();
    // CSoundBankLH slot1 00a0b630 opens the compiled file through its backend (ret4).
    virtual void LoadCompiledBank(const CWideString&)=0;
    // Slot2 00a0b6c0 closes that backend handle and clears it.
    virtual void UnloadCompiledBank()=0;
    virtual void SetSourceLugPath(const CWideString&)=0;
#ifdef FABLE_RETAIL_SOUND_BANK_ATMOS_FLAG_PASS32
    // These intervening abstract slots preserve the order in the TLC base vtable.
    // Only slot 8 is used by RegisterAtmosSoundBank. The TLC PDBs omit this interface.
    virtual class CUnprovenValue_00a0ba20 UnprovenSlot04_00a0ba20(long, long) = 0;
    virtual bool vfunc_5(long, long) = 0;
    virtual float GetSampleLength(long sample) = 0;
    virtual void vfunc_7(long) = 0;
    virtual void SetAtmos() = 0; // Descriptive: CSoundBankLH slot 8 sets its atmosphere flag.
#ifdef FABLE_RETAIL_CASOUNDBANK_ATMOS_QUERIES
    // Opt-in (rows 0x00A0BD20, 0x00A0BD30; CSoundBankLH's overrides 0x00A0BA40, 0x00A0BDE0): slots 9 and 10, not pure in the base (both return
    // false). Descriptive names; the return type follows the landed slot 9. No layout change.
    virtual unsigned char IsSoundEventValid(const CCharString& name);        // 9 0x00A0BD20
    virtual unsigned char IsAtmos();                                         // 10 0x00A0BD30
#endif
#endif
#ifdef FABLE_RETAIL_CASOUNDBANK_SOUNDINDEX
    // Opt-in (agentSND, 2026-11-10, rows 0x005F64DD / 0x005F6793): FableWin.pdb ?GetSoundIndexFromSymbol@CASoundBank@@QBEJABVCCharString@@@Z
    // (and the Fable Anniversary 360 PDB public of the same name, lib_sound_bank_base.cpp), out of line in retail at 0x00A01920.
    long GetSoundIndexFromSymbol(const CCharString& symbol) const;          // 0x00A01920
#endif
private:
    // Native constructor00a0bd00 zeros both owned-handle words; native dtor00a0bd40 releases them.
    unsigned char ResourceHandle[8];
};
FABLE_STATIC_ASSERT_AT(27, sizeof(CASoundBank)==12);
#endif
