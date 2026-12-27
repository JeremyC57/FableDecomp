// CPersistContext_TransferableComponent<COpinionTransientOffset>::TransferIn(CPersistContext& context, CStringParser& parser) -- parses the transient opinion offset through a default CPersistTraits<COpinionTransientOffset>
// Leaf: ?TransferIn@?$CPersistContext_TransferableComponent@VCOpinionTransientOffset@@@@EAEXAAVCPersistContext@@AAVCStringParser@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00686200, 57 bytes (+7 int3 padding), `ret 8`.
// Callee: 0x00686240 CPersistTraits<COpinionTransientOffset>::TransferIn(CPersistContext&, CStringParser&,
// COpinionTransientOffset*) (thiscall, `ret 0Ch`; its manifest label `CPersistTraits<CAppearanceModifierGraphics>`
// is propagated -- it is only referenced from here).
// Persist READ hook (vtable 0x0125BAB0 slot 1; slot 0 is TransferOut 0x006859B0) of the component wrapper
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
void CPersistContext_TransferableComponent<T>::TransferIn(CPersistContext& context, CStringParser& parser)
{
    CPersistTraits<T> traits;
    traits.TransferIn(context, parser, *Object);
}

template void CPersistContext_TransferableComponent<COpinionTransientOffset>::TransferIn(CPersistContext& context, CStringParser& parser);