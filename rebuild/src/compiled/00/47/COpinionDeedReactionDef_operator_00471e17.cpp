// COpinionDeedReactionDef::operator=(const COpinionDeedReactionDef& other) -- assign the def base, the attitude list, the animation name word and the dialogue tag
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00471E17, length 45 bytes (`ret 4`, eax = this). Callees:
// CParentDefClassBase::operator= @ 0x00431ED0, the attitude vector's operator= @ 0x00471E44 (manifest
// "CActiveFile_CopyAssign", propagated).
// Layout: the PDB COpinionDeedReactionDef (88 bytes) has Attitudes (vector<EOpinionAttitudeType>) at +0x40, Animation
// (CDefString) +0x50, DialogueTag +0x54 after a 0x40-byte def base; retail reads +0x3C / +0x48 / +0x4C (the def base is
// 0x3C bytes, the vector 12). Vtable 0x012361DC = COpinionDeedReactionDef (rtti-vtables.tsv).
// Shape: a size-optimised module (#pragma optimize("s", on): the two trailing words both go through eax); an explicit
// memberwise operator= (VC7.1 would inline an implicit one at each use).
// Leaf: ??4COpinionDeedReactionDef@@QAEAAV0@ABV0@@Z
#pragma optimize("s", on)
enum EOpinionAttitudeType { OPINION_ATTITUDE_NONE = 0 };

// Layout: CParentDefClassBase is the retail def chain from the shared headers (FABLE_RETAIL_DEF_CLASS_BASE opt-in:
//   vtable 0x01230CBC, 0x39 bytes packed; ctor 0x00430370, ~CParentDefClassBase 0x00430300, copy 0x0046EE98,
//   operator= 0x00431ED0).
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CParentDefClassBase.h"
namespace std { template <class T> class allocator; }
namespace std { template <class T, class A = allocator<T> > class vector; }

namespace std {
// Scaffolding: explicit specialisation; the members are the ones of the shared container.
template <>
class vector<EOpinionAttitudeType> {                            // retail std::vector<EOpinionAttitudeType>, 12 bytes
public:
    EOpinionAttitudeType* m_pFirst;
    EOpinionAttitudeType* m_pLast;
    EOpinionAttitudeType* m_pEnd;
    vector(const vector& other);                       // 0x00471F97
    vector& operator=(const vector& other);            // 0x00471E44
};
}

class COpinionDeedReactionDef : public CParentDefClassBase {             // vtable 0x012361DC
public:
    virtual void v000();
    std::vector<EOpinionAttitudeType> Attitudes;                     // +0x3C (PDB +0x40)
    unsigned long   Animation;                     // +0x48 (CDefString: one word, copied as a word)
    unsigned long   DialogueTag;                   // +0x4C

    COpinionDeedReactionDef(const COpinionDeedReactionDef& other);
    COpinionDeedReactionDef& operator=(const COpinionDeedReactionDef& other);
};
COpinionDeedReactionDef& COpinionDeedReactionDef::operator=(const COpinionDeedReactionDef& other)
{
    CParentDefClassBase::operator=(other);
    Attitudes   = other.Attitudes;
    Animation   = other.Animation;
    DialogueTag = other.DialogueTag;
    return *this;
}