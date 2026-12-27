// C3DSkeletalMorph::~C3DSkeletalMorph() -- takes itself out of every parameter, then the combined morph, the parameter list and the base class end
// Leaf: ??1C3DSkeletalMorph@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A44EB0, 138 bytes; class table 0x0129D498.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callees: the release function in the count block of CombinedMorph, operator delete 0x00BFE9BC, std::__destroy_aux 0x00A464E0 (releases each counted pointer of the list), free 0x00BFEA14,
//   ~CBaseClassNonCopyable 0x0099A300.
// Layout: Ego_r.pdb. A parameter keeps its morph at +8; MorphParameters +0x04 is a CArray of counted pointers (8 bytes each), CombinedMorph stands at +0x10.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL           // std::__destroy_aux 0x00A464E0 takes its first two arguments in ecx and edx
#define FABLE_RETAIL_TC_SKELETAL_MORPH_LIFETIME_PASS33
#include "fable_string.h"
#include "engine/C3DSkeletalMorph.h"
class C3DSkeletalMorphParameter : public CBaseClassNonCopyable {   // Ego_r.pdb: the first two members
public:
    virtual ~C3DSkeletalMorphParameter();
    float             CurrentValue;                                // +0x04
    C3DSkeletalMorph* SkeletalMorph;                               // +0x08
};

C3DSkeletalMorph::~C3DSkeletalMorph()
{
    for (unsigned long i = 0; i < MorphParameters.size(); ++i)
        MorphParameters[i]->SkeletalMorph = 0;
}
