#ifndef FABLE_ENGINE_CASOUNDBANK_H
#define FABLE_ENGINE_CASOUNDBANK_H
#include "engine/CBaseClassNonCopyable.h"
class CWideString;
class CCharString;
class CCRCSymbolMap;
class CASoundBankSoundData;
template <class T> class CCountedPointer;
#ifdef FABLE_RETAIL_CASOUNDBANK_SYMBOLMAP
#include "engine/CCountedPointer.h"
#endif
// Virtual slots 1..10: names, order and prototypes of the class record (LF_FIELDLIST) in Ego_r.pdb, FableWin.pdb and Ego_d.pdb; they agree with the
// table 0x0129C9AC (slots 1..8 pure, 9 and 10 with a body). The destructor and the constructor are compiler-generated in the PDBs.
class CASoundBank : public CBaseClassNonCopyable {
public:
#ifdef FABLE_RETAIL_SOUND_BANK_REGISTER_PASS32
    void InitSymbols(const CWideString& fileName); // FableWin and retail 00A01950.
#endif
#ifndef FABLE_RETAIL_CASOUNDBANK_SYMBOLMAP
    virtual ~CASoundBank();
#endif
#ifdef FABLE_RETAIL_CASOUNDBANK_CTOR
    // Opt-in (rows 0x00A0BD00, 0x00A0BAC0): the default constructor, compiler-generated in Ego_r.pdb, written out inline (scaffolding).
    CASoundBank() { }                                                                          // 0x00A0BD00
#endif
    virtual void Open(const CWideString& fileName) = 0;                                        // slot 1
    virtual void Close() = 0;                                                                  // slot 2
    virtual void SetBinaryLocation(const CWideString& location) = 0;                           // slot 3
    virtual CCountedPointer<const CASoundBankSoundData> GetSoundData(long sound, bool wait) const = 0;   // slot 4 (the parameter names are descriptive)
    virtual bool IsSoundDataLoaded(long sound, bool wait) const = 0;                           // slot 5
    virtual float GetSoundDuration(long sound) const = 0;                                      // slot 6
    virtual void SetAtmosVolume(float volume) = 0;                                             // slot 7
    virtual void SetAsAtmosBank() = 0;                                                         // slot 8
    virtual bool IsCriteriaRegistered(const CCharString& criteria) const;                      // slot 9  0x00A0BD20
    virtual bool IsAtmosBank() const;                                                          // slot 10 0x00A0BD30
#ifdef FABLE_RETAIL_CASOUNDBANK_SOUNDINDEX
    // Opt-in (agentSND, 2026-11-10, rows 0x005F64DD / 0x005F6793): FableWin.pdb ?GetSoundIndexFromSymbol@CASoundBank@@QBEJABVCCharString@@@Z
    // (and the Fable Anniversary 360 PDB public of the same name, lib_sound_bank_base.cpp), out of line in retail at 0x00A01920.
    long GetSoundIndexFromSymbol(const CCharString& symbol) const;          // 0x00A01920
#endif
#ifdef FABLE_RETAIL_CASOUNDBANK_SYMBOLMAP
    // Opt-in (row 0x00A0BAC0 and the rest of the CSoundBankLH unit): the only member with its type (all three PDBs, protected, +4).
protected:
    CCountedPointer<CCRCSymbolMap> PSymbolMap;                                                 // +0x04
#else
private:
    // Native constructor00a0bd00 zeros both owned-handle words; native dtor00a0bd40 releases them.
    unsigned char ResourceHandle[8];
#endif
};
FABLE_STATIC_ASSERT_AT(27, sizeof(CASoundBank)==12);
#endif
