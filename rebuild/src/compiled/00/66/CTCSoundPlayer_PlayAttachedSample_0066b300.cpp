// CTCSoundPlayer::PlayAttachedSample(CASoundBank* bank, const CSoundPair* pair, CSoundInit* init, bool a, bool b, bool c) -- play a random sample index from the pair's [min, max] range attached to the owner
// Leaf: ?PlayAttachedSample@CTCSoundPlayer@@QAEKAAVCASoundBank@@ABVCSoundPair@@ABVCSoundInit@@_N33@Z
// NF543 (2026-11-30; item 2, NF542 screen: a text definer of the new self, see the compiled census): the self ?PlayAttachedSample@CTCSoundPlayer@@QAEKPAVCASoundBank@@PBVCSoundPair@@PAVCSoundInit@@_N33@Z respelled to the Ego_r.pdb /
//   FableWin.pdb spelling ?PlayAttachedSample@CTCSoundPlayer@@QAEKAAVCASoundBank@@ABVCSoundPair@@ABVCSoundInit@@_N33@Z (the three pointers -> references, init const; R489-3: never null-tested,
//   dereferenced into the callee's references); engine/CTCSoundPlayer.h declares it so. Old spelling bound by this row only (tracker rec).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0066B300, length 112 bytes (`ret 18h`).
// Callees: CTCBase accessor @ 0x00686D60 (`[[0x13B8A1C]+0x1C]`, the game object that owns a random generator at +0x16140; manifest label
// "CViewBase::GetDisplayEngine" is a byte twin), GFROR13 @ 0x00497890 (`__fastcall`), CTCSoundPlayer::InternalPlayAttachedSample @ 0x0066B080
// (bank, index, init and the three flags; manifest "Sound_PlayAttached").
// Layout: CSoundPair {Min +0, Max +4} (sample index range); the generator's seed is its only word.
// Shape: the generator step `seed = GFROR13(seed * 0x24A1 + 0x24DF)` and `n ? r % n : 0` inlined (as the landed 0x008EE720); the generator
// is a named reference fetched first; the index is a named local computed before the argument pushes (min re-read after the divide).
#include "fable_compiler.h"
class CASoundBank;
class CSoundInit;
class CSoundPair { public:
    long Min;                                   // +0x00
    long Max;                                   // +0x04
};
long __fastcall GFROR13(unsigned long value);            // 0x00497890 ?GFROR13@@YIJK@Z
struct CRandomGenerator {
    unsigned long Seed;
    FABLE_FORCEINLINE unsigned long Next() { Seed = Seed * 0x24a1 + 0x24df; Seed = GFROR13(Seed); return Seed; }
    FABLE_FORCEINLINE unsigned long Random(unsigned long n) { unsigned long r = Next(); return n ? r % n : 0; }
};
class CMainGameComponent { public:
    unsigned char _pad00[0x16140];
    CRandomGenerator Random;                    // +0x16140
};
class CTCBase { public:
    virtual void v00();
    void* ParentThing;                          // +0x04
protected:
    const CMainGameComponent& PeekComponent() const;   // 0x00686D60 Ego_r.pdb ?PeekComponent@CTCBase@@IBEABVCMainGameComponent@@XZ
public:
};
class CTCSoundPlayer : public CTCBase { public:
private: unsigned long InternalPlayAttachedSample(CASoundBank& bank, long index, const CSoundInit& init, bool a, bool b, bool c); public:   // 0x0066B080 (NF306: Ego_r + FableWin AAE; was PlayAttachedSampleIndex(CASoundBank*, long, CSoundInit*, ...))
    unsigned long PlayAttachedSample(CASoundBank& bank, const CSoundPair& pair, const CSoundInit& init, bool a, bool b, bool c);
};

unsigned long CTCSoundPlayer::PlayAttachedSample(CASoundBank& bank, const CSoundPair& pair, const CSoundInit& init, bool a, bool b, bool c)
{
    CRandomGenerator& rng = const_cast<CMainGameComponent&>(PeekComponent()).Random;
    long index = pair.Min + rng.Random(pair.Max - pair.Min + 1);
    return InternalPlayAttachedSample(bank, index, init, a, b, c);
}