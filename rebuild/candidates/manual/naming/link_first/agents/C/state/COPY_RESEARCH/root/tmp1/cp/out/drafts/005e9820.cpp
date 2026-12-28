// CPersistContext_TransferableVector<unsigned long>::Resize(long) -- resizes the transferred vector of unsigned long to the given count, filling with unsigned long()
// Leaf: ?Resize@?$CPersistContext_TransferableVector@K@@EAEXJ@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005E9820, thiscall, `ret 4`.
// Identity (agentFAM03 proof, re-verified by agentFAM05): slot 1 of CPersistContext_TransferableVector<unsigned long>'s vtable 0x01255884 (the slot holds this body in 1 vtable(s), owner CPersistContext_TransferableVector<unsigned long>); the Xbox 360 Test PDB virtual order (third source) aligned on 2 TLC-named slots of that vtable puts Resize(long) at this slot [gap kind GS]; Ego_r/FableWin name set: ?Resize@?$CPersistContext_TransferableVector@K@@EAEXJ@Z; `ret` matches the signature.
// Was: CPersistContext_TransferableVector<unsigned_long>::vfunc_1 (rebuild/src/compiled/00/5e/vectorEWeaponClass_UmoveEWeaponClass_005e9820.cpp).
// No shared header for the CPersistContext_TransferableVector<T> template: minimal local definition on its base
// CPersistContext_TransferableVectorGenericType (shared header; slots 0..3 Size / Resize / TransferOut / TransferIn, private
// overrides as Ego_r.pdb mangles them, EAE), with the Ego_r.pdb member TransVector (+0x04). The vector's resize is STLport's,
// called out of line here as in retail (the callee address is shared by several identical instances, COMDAT folding).
#define FABLE_RETAIL_STLP_VECTOR_ULONG_ERASE_COPY_PASS27           // needed by the next line
#define FABLE_RETAIL_STLP_VECTOR_ULONG_RESIZE_ERASE_SIZE_OWNERS   // size bodies as in Fable.exe: resize 0x00464931, erase 0x0046496F
#include "fable_compiler.h"
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_OUTOFLINE
#include "stlport/fable_containers.h"
#include "engine/CPersistContext_TransferableVectorGenericType.h"
template<class T> class CPersistContext_TransferableVector : public CPersistContext_TransferableVectorGenericType {
public:
    CPersistContext_TransferableVector(std::vector<T>& vector) : TransVector(&vector) {}
private:
    virtual long Size();                                                    // slot 0
    virtual void Resize(long);                                              // slot 1
    virtual void TransferOut(CPersistContext&, CCharString&, long);         // slot 2
    virtual void TransferIn(CPersistContext&, CStringParser&, long);        // slot 3
    std::vector<T>* TransVector;                                            // +0x04
};
template<class T> void CPersistContext_TransferableVector<T>::Resize(long size)
{
    TransVector->resize(size, T());
}
template void CPersistContext_TransferableVector<unsigned long>::Resize(long);
