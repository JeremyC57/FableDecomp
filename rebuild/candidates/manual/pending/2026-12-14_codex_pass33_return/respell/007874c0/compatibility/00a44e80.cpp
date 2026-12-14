// Leaf: ??0C3DSkeletalMorph@@QAE@XZ
#define FABLE_RETAIL_TC_SKELETAL_MORPH_LIFETIME_PASS33
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#include "engine/C3DSkeletalMorph.h"

class C3DSkeletalMorphParameter : public CBaseClassNonCopyable {
    friend class C3DSkeletalMorph;
    class CShared;
    float CurrentValue;
    C3DSkeletalMorph* SkeletalMorph;
    CCountedPointer<CShared> SharedData;
};

C3DSkeletalMorph::C3DSkeletalMorph() {}
C3DSkeletalMorph::~C3DSkeletalMorph()
{
    for (unsigned long i = 0; i < MorphParameters.size(); ++i)
        MorphParameters[i]->SkeletalMorph = 0;
}
