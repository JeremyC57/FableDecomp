// Leaf: ??_GCTCSkeletalMorph@@UAEPAXI@Z
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_TC_SKELETAL_MORPH_LIFETIME_PASS33
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_CCOUNTEDPOINTER_DTOR_DECL_ONLY
#define FABLE_RETAIL_CCOUNTEDPOINTER_RESET_CAMERA_DECL
#include "engine/CTCSkeletalMorph.h"
#include "engine/C3DSkeletalMorph.h"

#include "fable_string.h"

class CTCSkeletalMorph::CSkeletalMorph {
    long ID;
    CCharString Name;
    float Strength;
};

FABLE_STATIC_ASSERT_AT(83, sizeof(C3DSkeletalMorph)==0x18);

inline CTCSkeletalMorph::~CTCSkeletalMorph()
{
}

CTCSkeletalMorph::CTCSkeletalMorph(CThing& thing)
    : CTCBase(thing), Changed(false)
{
    PSkeletalMorph.Reset(new C3DSkeletalMorph);
}
