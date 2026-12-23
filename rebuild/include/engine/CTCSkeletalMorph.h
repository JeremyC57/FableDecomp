#ifndef FABLE_ENGINE_CTCSKELETALMORPH_H
#define FABLE_ENGINE_CTCSKELETALMORPH_H
#include "engine/CTCBase.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CArray.h"
#include "engine/CCountedPointer.h"
#ifdef FABLE_RETAIL_CTCSKELETALMORPH_ELEMENT
#include "fable_string.h"
#endif

class C3DSkeletalMorph;

// Ego_d class record 0x2C6DD and Ego_r class layout. The STLport array
// places PSkeletalMorph at +0x1C, as native 0x00786870 confirms.
class CTCSkeletalMorph : public CTCBase
{
public:
    virtual ~CTCSkeletalMorph();
#ifdef FABLE_RETAIL_TC_SKELETAL_MORPH_LIFETIME_PASS33
    CTCSkeletalMorph(CThing& thing);
    virtual void OnCreate();
    virtual void Copy(const CTCBase&);
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
#endif
    static ETCInterfaceType FABLE_FASTCALL StatGetInterfaceType()
    {
        return TCI_SKELETAL_MORPH;
    }
    const CCountedPointer<C3DSkeletalMorph> GetPSkeletalMorph() const;
#ifdef FABLE_RETAIL_CTCSKELETALMORPH_RANDOM_PASS26
    void ClearSkeletalMorphs(long id);
    void AddSkeletalMorph(long id,const CCharString& name,float strength);
#endif
private:
#ifdef FABLE_RETAIL_CTCSKELETALMORPH_ELEMENT
public:
    // Opt-in (row 0x00787120 std::_Destroy<CSkeletalMorph*>): the element type, Ego_r.pdb CTCSkeletalMorph::CSkeletalMorph, 12 bytes; public here
    // because a free template instance names it. Off by default; the class layout does not change.
    class CSkeletalMorph {
    public:
        long        ID;                                     // +0x0
        CCharString Name;                                   // +0x4
        float       Strength;                               // +0x8
    };
private:
#else
    class CSkeletalMorph;
#endif
#ifdef FABLE_RETAIL_CTCSKELETALMORPH_GETTER_PASS32
    // The const getter at 00786870 clears this flag after recalculating.
    void CalculateSkeletalMorph() const;
    mutable bool Changed;
#else
    bool Changed;
#endif
    CArray<CSkeletalMorph> Morphs;
    CCountedPointer<C3DSkeletalMorph> PSkeletalMorph;
};
FABLE_STATIC_ASSERT_AT(27, sizeof(CTCSkeletalMorph) == 0x24);
#endif
