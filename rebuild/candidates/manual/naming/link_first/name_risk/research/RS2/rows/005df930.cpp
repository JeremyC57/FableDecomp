// CAnimComponentStrikeResponseAnim::Alloc() -- virtual factory: a fresh default-constructed component (ref count 1), or null when the allocation fails
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005DF930, vtable slot 4 of CAnimComponentStrikeResponseAnim (0x01255828).
// Callees: operator new @ 0x00BFEA1A (returns null on failure: the `test eax,eax` is the `new`
// expression's own null guard around the inlined constructor chain).
// Shape: `return new CAnimComponentStrikeResponseAnim;` (0xc bytes). The ref-count store (1 at +4) precedes the
// derived vtable store because it belongs to the root base CIVCountedPointeeBase, whose own vtable
// store is dead and dropped; the intermediate CAnimComponentBase adds only virtuals.
// Member from engine/CAnimComponentStrikeResponseAnim.h (PDB name); CCharString::CCharString() @ 0x0099E4B0.
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_CTOR
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CAnimComponentBase.h"
class CAnimComponentBase; class CCharString; class CDataOutputStream; class CMemoryDataInputStream; class CPersistContext; enum EAnimComponent;
class CCharString { public: void* PStringData; CCharString(); };   // 0x0099E4B0
class CPersistContext; class CCharString; class CDataInputStream; class CDataOutputStream;



class CAnimComponentStrikeResponseAnim : public CAnimComponentBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual EAnimComponent GetType() const;
    virtual CAnimComponentBase *Alloc() const;
    virtual void SetDefaultValue();
    virtual bool Initialise(CPersistContext &, const CCharString &);
    virtual CAnimComponentBase *Clone() const;
    virtual void TransferBinaryIn(CMemoryDataInputStream &);
    virtual void TransferBinaryOut(CDataOutputStream &) const;
 public:                // vtable 0x01255828
    CCharString ResponseAnimName;               // +0x08 default-constructed out of line @ 0x0099E4B0 (the pointer survives the call in esi)
    CAnimComponentStrikeResponseAnim() { }
};

CAnimComponentBase* CAnimComponentStrikeResponseAnim::Alloc() const
{
    return new CAnimComponentStrikeResponseAnim;
}