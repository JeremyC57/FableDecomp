// CPersistContext_TransferableComponent<C2DVector>::TransferIn(CPersistContext& context, CStringParser& parser) -- parses a 2D vector through a CPersistTraits<C2DVector> whose DefaultVal is (0, 0)
// Leaf: ?TransferIn@?$CPersistContext_TransferableComponent@VC2DVector@@@@EAEXAAVCPersistContext@@AAVCStringParser@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00800400, 48 bytes, `ret 8`.
// Callee: 0x009E81E0 CPersistTraits<C2DVector>::TransferIn(CPersistContext&, CStringParser&, C2DVector*) (thiscall,
// `ret 0Ch`; its manifest label `CPersistTraits<CBrainBehaviour>::TransferIn` is propagated -- the write twin
// 0x009E7F00 called from slot 0 of the same vtable is the C2DVector writer).
// Persist READ hook (vtable 0x01272208 slot 1; slot 0 is TransferOut 0x00800430) of the component wrapper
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
void CPersistContext_TransferableComponent<T>::TransferIn(CPersistContext& context, CStringParser& parser)
{
    CPersistTraits<T> traits;
    traits.TransferIn(context, parser, *Object);
}

template void CPersistContext_TransferableComponent<C2DVector>::TransferIn(CPersistContext& context, CStringParser& parser);