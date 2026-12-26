// CPersistContext_TransferableComponent<COpinionTransientOffset>::TransferOut(CPersistContext& context, CCharString& out) -- writes the transient opinion offset as text through a default CPersistTraits<COpinionTransientOffset>
// Leaf: ?TransferOut@?$CPersistContext_TransferableComponent@VCOpinionTransientOffset@@@@EAEXAAVCPersistContext@@AAVCCharString@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006859B0, 57 bytes (+7 int3 padding), `ret 8`.
// Callee: 0x006859F0 CPersistTraits<COpinionTransientOffset>::TransferOut(CPersistContext&, CCharString&,
// COpinionTransientOffset*) (thiscall, `ret 0Ch`, landed).
// Persist WRITE hook (vtable 0x0125BAB0 slot 0; slot 1 is TransferIn 0x00686200) of the component wrapper
// { vptr; T* Object; } (PDB CPersistContext_TransferableComponent<COpinionTransientOffset>, 8 bytes).
// The manifest label `CPersistContext_TransferableComponent<float>::TransferIn` is propagated: the 24-byte
// traits frame and the callee name the type. The traits object (PDB: { COpinionTransientOffset DefaultVal; },
// 24 bytes) lives in the `sub esp,18h` frame; COpinionTransientOffset's inline default constructor zeroes its
// members in the order Opinion, OffsetPerFrameRunIn, FramesToRunIn, OffsetPerFrameRunOut, FramesToRunOut,
// FramesOfCappedPeak (retail stores +0,+4,+8,+10,+14,+0C through one `xor eax,eax`).
// Class (account C, 2026-12-26): the shared engine/CPersistContext_TransferableComponent.h in place of a local copy; TransferOut and TransferIn are private there, as in the PDBs.
class CPersistContext;
class CStringParser;
class CCharString;

#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCCREATUREOPINIONOFHERO
#define FABLE_RETAIL_CTCCREATUREOPINIONOFHERO_SERIALISE
#include "engine/CTCCreatureOpinionOfHero.h"

template <class T> struct CPersistTraits {
    T DefaultVal;
    void TransferOut(CPersistContext& context, CCharString& out, const T& value);       // 0x006859F0 for COpinionTransientOffset
    void TransferIn(CPersistContext& context, CStringParser& parser, T& value);   // 0x00686240 for COpinionTransientOffset
};

#include "engine/CPersistContext_TransferableComponent.h"

template <class T>
void CPersistContext_TransferableComponent<T>::TransferOut(CPersistContext& context, CCharString& out)
{
    CPersistTraits<T> traits;
    traits.TransferOut(context, out, *Object);
}

template void CPersistContext_TransferableComponent<COpinionTransientOffset>::TransferOut(CPersistContext& context, CCharString& out);