// CAnimComponentFollowingOnAnimFilter::Alloc() -- virtual factory: a fresh default-constructed component (ref count 1), or null when the allocation fails
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005DF890, vtable slot 4 of CAnimComponentFollowingOnAnimFilter (0x012557D8).
// Callees: operator new @ 0x00BFEA1A (returns null on failure: the `test eax,eax` is the `new`
// expression's own null guard around the inlined constructor chain).
// Shape: `return new CAnimComponentFollowingOnAnimFilter;` (0xc bytes). The ref-count store (1 at +4) precedes the
// derived vtable store because it belongs to the root base CIVCountedPointeeBase, whose own vtable
// store is dead and dropped; the intermediate CAnimComponentBase adds only virtuals.
// Member from engine/CAnimComponentFollowingOnAnimFilter.h (PDB name); the -1 store after the vtable is
// the CDefString member default constructor.
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_CTOR
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CAnimComponentBase.h"
class CAnimComponentBase; class CCharString; class CDataOutputStream; class CMemoryDataInputStream; class CPersistContext; enum EAnimComponent;
class CDefString { public: long TablePos; CDefString() : TablePos(-1) { } };
class CPersistContext; class CCharString; class CDataInputStream; class CDataOutputStream;



class CAnimComponentFollowingOnAnimFilter : public CAnimComponentBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual EAnimComponent GetType() const;
    virtual CAnimComponentBase *Alloc() const;
    virtual void SetDefaultValue();
    virtual bool Initialise(CPersistContext &, const CCharString &);
    virtual CAnimComponentBase *Clone() const;
    virtual void TransferBinaryIn(CMemoryDataInputStream &);
    virtual void TransferBinaryOut(CDataOutputStream &) const;
 public:                // vtable 0x012557D8
    CDefString NextFilter;                      // +0x08 TablePos = -1 (CDefString default constructor, inlined)
    CAnimComponentFollowingOnAnimFilter() { }
};

CAnimComponentBase* CAnimComponentFollowingOnAnimFilter::Alloc() const
{
    return new CAnimComponentFollowingOnAnimFilter;
}