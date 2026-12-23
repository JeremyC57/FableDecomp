// CAnimComponentCombatHandedness::Alloc() -- virtual factory: a fresh default-constructed component (ref count 1), or null when the allocation fails
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005DF690, vtable slot 4 of CAnimComponentCombatHandedness (0x012556C0).
// Callees: operator new @ 0x00BFEA1A (returns null on failure: the `test eax,eax` is the `new`
// expression's own null guard around the inlined constructor chain).
// Shape: `return new CAnimComponentCombatHandedness;` (0x10 bytes). The ref-count store (1 at +4) precedes the
// derived vtable store because it belongs to the root base CIVCountedPointeeBase, whose own vtable
// store is dead and dropped; the intermediate CAnimComponentBase adds only virtuals.
// Members from engine/CAnimComponentCombatHandedness.h (PDB names); the header has no virtuals so the
// class is modelled here with the real vtable layout (rtti-vtables.tsv slots 2..8).
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_CTOR
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CAnimComponentBase.h"
class CAnimComponentBase; class CCharString; class CDataOutputStream; class CMemoryDataInputStream; class CPersistContext; enum EAnimComponent;
class CPersistContext; class CCharString; class CDataInputStream; class CDataOutputStream;



class CAnimComponentCombatHandedness : public CAnimComponentBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual EAnimComponent GetType() const;
    virtual CAnimComponentBase *Alloc() const;
    virtual void SetDefaultValue();
    virtual bool Initialise(CPersistContext &, const CCharString &);
    virtual CAnimComponentBase *Clone() const;
    virtual void TransferBinaryIn(CMemoryDataInputStream &);
    virtual void TransferBinaryOut(CDataOutputStream &) const;
 public:                // vtable 0x012556C0
    long StartHandedness;                       // +0x08 ECombatAnimationHandedness (left uninitialised)
    long EndHandedness;                         // +0x0c
    CAnimComponentCombatHandedness() { }
};

CAnimComponentBase* CAnimComponentCombatHandedness::Alloc() const
{
    return new CAnimComponentCombatHandedness;
}