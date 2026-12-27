// CPersistContext_TransferableComponent<C2DVector>::TransferOut(CPersistContext& context, CCharString& out) -- writes a 2D vector as text through a CPersistTraits<C2DVector> whose DefaultVal is (0, 0)
// Leaf: ?TransferOut@?$CPersistContext_TransferableComponent@VC2DVector@@@@EAEXAAVCPersistContext@@AAVCCharString@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00800430, 48 bytes, `ret 8`.
// Callee: 0x009E7F00 CPersistTraits<C2DVector>::TransferOut(CPersistContext&, CCharString&, C2DVector*) (thiscall,
// `ret 0Ch`; writes "(x,y)").
// Persist WRITE hook (vtable 0x01272208 slot 0; slot 1 is TransferIn 0x00800400) of the component wrapper
// { vptr; T* Object; } (PDB CPersistContext_TransferableComponent<C2DVector>, 8 bytes). The manifest
// label `CPersistContext_TransferableComponent<float>` is propagated: the 8-byte traits frame and the callee name
// the type. The traits object (PDB: { C2DVector DefaultVal; }) lives in the `sub esp,8` frame; C2DVector's inline
// constructor stores X = Y = 0.0f as immediates, which VC schedules after the argument pushes.
// Class (account C, 2026-12-26): the shared engine/CPersistContext_TransferableComponent.h in place of a local copy; TransferOut and TransferIn are private there, as in the PDBs.
class CPersistContext;
class CStringParser;
class CCharString;

#define FABLE_RETAIL_C2DVECTOR
#include "engine/C2DVector.h"

template <class T> struct CPersistTraits {
    T DefaultVal;
    CPersistTraits() : DefaultVal(0.0f, 0.0f) { }
    void TransferOut(CPersistContext& context, CCharString& out, T& value);       // 0x009E7F00 for C2DVector
    void TransferIn(CPersistContext& context, CStringParser& parser, T& value);   // 0x009E81E0 for C2DVector
};

#include "engine/CPersistContext_TransferableComponent.h"

template <class T>
void CPersistContext_TransferableComponent<T>::TransferOut(CPersistContext& context, CCharString& out)
{
    CPersistTraits<T> traits;
    traits.TransferOut(context, out, *Object);
}

template void CPersistContext_TransferableComponent<C2DVector>::TransferOut(CPersistContext& context, CCharString& out);