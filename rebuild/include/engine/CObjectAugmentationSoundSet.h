#ifndef FABLE_ENGINE_COBJECTAUGMENTATIONSOUNDSET_H
#define FABLE_ENGINE_COBJECTAUGMENTATIONSOUNDSET_H
#include "fable_string.h"
// Layout: complete original Ego_r/FableWin member records; native STLport containers are twelve bytes.
class CObjectAugmentationSoundSet{
public:
#ifndef FABLE_RETAIL_COBJECTAUGMENTATIONSOUNDSET_IMPLICIT_COPY
 CObjectAugmentationSoundSet(const CObjectAugmentationSoundSet & p0);
#else
 // NF57 opt-in (q10438, rows 0x00769980 / 0x0076A110): retail copies the sound set inline, memberwise (Played byte, the
 // CCharString copy ctor 0x0099EC30, Handle dword) inside STLport's _M_create_node; the out-of-line declaration above would
 // make it a call. The copy constructor is the implicit one in those TUs.
#endif
#ifndef FABLE_RETAIL_COBJECTAUGMENTATIONSOUNDSET_CTOR_INLINE
 CObjectAugmentationSoundSet();
#else
 // Opt-in (rows 0x00765CC0 / 0x007688E0 / 0x00768FA0): FableWin.pdb has the constructor on line 16 of tc_object_augmentations.hpp. Retail keeps it at 0x00765CC0
 // and expands it in std::__default_constructed 0x00768FA0 and std::__default_constructed_aux 0x007688E0.
 CObjectAugmentationSoundSet() : Played(false), Sound("", -1), Handle(0xFFFFFFFF) { }
#endif
 bool Played;
 CCharString Sound;
 unsigned long Handle;
#ifndef FABLE_RETAIL_COBJECTAUGMENTATIONSOUNDSET_IMPLICIT_DTOR
 ~CObjectAugmentationSoundSet();
#else
 // LF15 opt-in (rows 0x0076A6B0 / 0x0076AD30): retail destroys the sound set inline (its Sound string, ~CCharString 0x0099EAE0 at
 // +4) inside STLport's _M_erase 0x00769650; the out-of-line declaration above would make it a call (FableWin.pdb alone holds an
 // out-of-line ??1CObjectAugmentationSoundSet@@QAE@XZ; no Fable.exe census self holds one). The destructor is the implicit one here.
#endif
 CObjectAugmentationSoundSet & operator=(const CObjectAugmentationSoundSet & p0);
};
FABLE_STATIC_ASSERT_AT(15, sizeof(CObjectAugmentationSoundSet)==12);
#endif
