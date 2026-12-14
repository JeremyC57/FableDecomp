#ifndef FABLE_ENGINE_CTCSKELETALMORPH_H
#define FABLE_ENGINE_CTCSKELETALMORPH_H
#include "engine/CTCBase.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CArray.h"
#include "engine/CCountedPointer.h"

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
    class CSkeletalMorph;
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
