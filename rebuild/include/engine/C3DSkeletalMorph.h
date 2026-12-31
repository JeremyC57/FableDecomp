#ifndef FABLE_ENGINE_C3DSKELETALMORPH_H
#define FABLE_ENGINE_C3DSKELETALMORPH_H
// New header (wfA5, rows 0x00AA0FA0 / 0x00AA2110): C3DSkeletalMorph and C3DSkeletalMorphTarget (no repo header; the landed rows
// 0x00A45260 PeekCombinedMorph / 0x00A44CD0 GetBoneScaling model them locally). Declarations only, layouts not modelled.
// Ego_r.pdb / FableWin.pdb: ?PeekCombinedMorph@C3DSkeletalMorph@@QBE?AV?$CCountedPointer@$$CBVC3DSkeletalMorphTarget@@@@XZ (0x00A45260),
// ?GetBoneScaling@C3DSkeletalMorphTarget@@QBEXAAVC3DVector@@K@Z (0x00A44CD0).
#include "engine/CCountedPointer.h"
class C3DVector;
#ifdef FABLE_RETAIL_SKELETAL_MORPH_FILE_PASS30
#include "engine/C3DVector.h"
#include "engine/CArray.h"
// Both engine PDBs identify the element. The target copies five 32-bit words.
class C3DSkeletalBoneMorph {
public:
    C3DSkeletalBoneMorph(const CCharString& bone_name, const C3DVector& scaling);
    const CCharString& GetName() const { return BoneName; }
    const C3DVector& GetScaling() const { return Scaling; }
    static bool FABLE_FASTCALL CompareCRCs(const C3DSkeletalBoneMorph& lhs, const C3DSkeletalBoneMorph& rhs);
private:
    CCharString BoneName;
    unsigned long BoneNameCRC;
    C3DVector Scaling;
};
#ifndef FABLE_RETAIL_C3DSKELETALMORPHPARAMETER_CSHARED   // ~CShared 0x00A46D90 has the element loop in place
// Retail ends each live CArray through its vector base's destructor at 006C39A0.
namespace std {
template<> vector<C3DSkeletalBoneMorph>::~vector();
}
#endif
#endif
class C3DSkeletalMorphTarget {
public:
#ifdef FABLE_RETAIL_SKELETAL_MORPH_FILE_PASS30
    void Initialise(const CCharString& name, const CArray<C3DSkeletalBoneMorph>& morph_list);
#ifndef FABLE_RETAIL_C3DSKELETALMORPHTARGET_LAYOUT
    const CArray<C3DSkeletalBoneMorph>& GetBoneMorphs() const { return BoneMorphs; }
private:
    CCharString Name;
    CArray<C3DSkeletalBoneMorph> BoneMorphs;
public:
#endif
#endif
    void GetBoneScaling(C3DVector& scaling, unsigned long bone_name_crc) const;      // 0x00A44CD0
#ifdef FABLE_RETAIL_C3DSKELETALMORPHTARGET_LAYOUT
    // NF62 opt-in (2026-11-17, row 0x006C3620 CSkeletalMorphResourceManager::GetMorphTarget, `push 10h ; call new`): Ego_r.pdb / FableWin.pdb
    // ??0C3DSkeletalMorphTarget@@QAE@XZ (out of line at 0x00A44E60) and the Ego_r.pdb members Name +0x00 / BoneMorphs +0x04 at their retail
    // sizes (sizeof 0x10; the Xbox CArray is 4 bytes larger). BoneMorphs stays opaque. Declaration and layout only.
    C3DSkeletalMorphTarget();                                                         // 0x00A44E60
    CCharString Name;                                                                 // +0x00
    unsigned char BoneMorphs[12];                                                     // +0x04 CArray<C3DSkeletalBoneMorph>
#endif
};
#ifdef FABLE_RETAIL_C3DSKELETALMORPH_PARAMETER_CALLS
// Opt-in (row 0x00786700): what CTCSkeletalMorph calls of the two classes. Signatures: Ego_r.pdb, FableWin.pdb and Ego_d.pdb. Members of
// C3DSkeletalMorphParameter: Ego_r.pdb; 0x14 bytes in Fable.exe too (`push 14h ; call new` in 0x00786700).
#include "engine/CBaseClassNonCopyable.h"
class C3DSkeletalMorph;
class C3DSkeletalMorphParameter : public CBaseClassNonCopyable {
public:
    class CShared;
    C3DSkeletalMorphParameter(const C3DSkeletalMorphTarget& target);                   // 0x00A455A0
#ifdef FABLE_RETAIL_C3DSKELETALMORPHPARAMETER_POSITIVE_NEGATIVE_CTOR_ONE
    C3DSkeletalMorphParameter(const C3DSkeletalMorphTarget& positive, const C3DSkeletalMorphTarget& negative);   // 0x00A454F0; Ego_r.pdb and FableWin.pdb
#endif
#ifndef FABLE_RETAIL_C3DSKELETALMORPHPARAMETER_IMPLICIT_DTOR_ONE   // off: declared; on: the compiler writes it, as in the constructors 0x00A454F0 / 0x00A455A0 (home of the deleting form 0x00A46420)
    virtual ~C3DSkeletalMorphParameter();
#endif
    void SetCurrentValue(float value);                                                // 0x00A45370
private:
    float CurrentValue;                                                               // +0x04
    C3DSkeletalMorph* SkeletalMorph;                                                  // +0x08
    CCountedPointer<CShared> SharedData;                                              // +0x0C
};
#elif defined(FABLE_RETAIL_C3DSKELETALMORPHPARAMETER_CSHARED)
// NE2_LINK_1 opt-in (rows 0x00A46D90 / 0x00A46FA0; needs FABLE_RETAIL_SKELETAL_MORPH_FILE_PASS30 for the target's members): Ego_r.pdb C3DSkeletalMorphParameter::CShared
// {PositiveTarget, NegativeTarget, SignedFlag}, retail 0x24 bytes (the `new` in 0x00A454F0). FableWin.pdb ??1CShared@C3DSkeletalMorphParameter@@QAE@XZ is out of line at
// 0x00A46D90. Only the nested class is modelled here; C3DSkeletalMorphParameter's own members are not.
class C3DSkeletalMorphParameter {
public:
    class CShared {
    public:
        ~CShared();                                                                   // 0x00A46D90
        C3DSkeletalMorphTarget PositiveTarget;                                        // +0x00
        C3DSkeletalMorphTarget NegativeTarget;                                        // +0x10
        bool SignedFlag;                                                              // +0x20
    };
};
#endif
#ifdef FABLE_RETAIL_TC_SKELETAL_MORPH_LIFETIME_PASS33
#include "engine/CArray.h"
#include "engine/CBaseClassNonCopyable.h"
class C3DSkeletalMorphParameter;
class C3DSkeletalMorph : public CBaseClassNonCopyable {
    CArray<CCountedPointer<C3DSkeletalMorphParameter> > MorphParameters;
    CCountedPointer<C3DSkeletalMorphTarget> CombinedMorph;
public:
    C3DSkeletalMorph();
    virtual ~C3DSkeletalMorph();
#else
class C3DSkeletalMorph {
#endif
public:
    CCountedPointer<const C3DSkeletalMorphTarget> PeekCombinedMorph() const;           // 0x00A45260
#ifdef FABLE_RETAIL_C3DSKELETALMORPH_PARAMETER_CALLS
    void Reset();                                                                     // 0x00A45410
    void AddMorphParameter(const CCountedPointer<C3DSkeletalMorphParameter>& parameter);   // 0x00A45470
    void NotifyParamUpdate();                                                         // 0x00A45330
#endif
};
#endif
