// CPersistContext_TransferableComponent<CRGBColour>::TransferIn(CPersistContext& context, CStringParser& parser) -- parses the colour through a CPersistTraits<CRGBColour> whose DefaultVal is opaque black
// Leaf: ?TransferIn@?$CPersistContext_TransferableComponent@VCRGBColour@@@@EAEXAAVCPersistContext@@AAVCStringParser@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006421C0, 46 bytes, `ret 8`. PDB:
// ?TransferIn@?$CPersistContext_TransferableComponent@VCRGBColour@@@@EAEXAAVCPersistContext@@AAVCStringParser@@@Z.
// Callee: 0x009E8C10 CPersistTraits<CRGBColour>::TransferIn(CPersistContext&, CStringParser&, CRGBColour*) (thiscall,
// `ret 0Ch`); its manifest label `CPersistTraits<NInventory::CItem>::TransferIn` is propagated.
// Persist READ hook (vtable slot 1) of the component wrapper { vptr; T* Object; }. The traits object
// (PDB: { CRGBColour DefaultVal; }, CRGBColour = { uchar B, G, R, A } at +0..+3) lives in the `push ecx` frame slot;
// its inline default constructor stores R, G, B = 0 (`xor al,al` ; +2, +1, +0) and A = 0xFF, which VC schedules
// after the argument pushes (`mov byte ptr [esp+0Fh],0FFh`).
// Shape: the three-channel constructor of the shared CRGBColour (R, G, B, then A = 255, through Initialise), called by the traits' default
// constructor, gives retail's +2/+1/+0 byte stores and the late alpha store.
// NF188 (2026-11-20, q5204): the traits member takes the value by reference, the Ego_r.pdb template member spelling
//   ?TransferIn@?$CPersistTraits@VCRGBColour@@@@QAEXAAVCPersistContext@@AAVCStringParser@@AAVCRGBColour@@@Z (0x009E8C10, the landed self
//   row's Leaf); respelled in place in this row's local traits model (was T*).
class CPersistContext;
class CStringParser;
class CCharString;

#define FABLE_RETAIL_CRGBCOLOUR
#include "engine/CRGBColour.h"                                                     // CRGBColour() 0x004048E0 sets nothing; the three-channel constructor sets A = 255

template <class T> struct CPersistTraits {
    T DefaultVal;
    CPersistTraits() : DefaultVal(0, 0, 0) { }                                 // FableWin.pdb ??0?$CPersistTraits@VCRGBColour@@@@QAE@XZ
    void TransferIn(CPersistContext& context, CStringParser& parser, T& value);   // 0x009E8C10 for CRGBColour
};

// The wrapper from the shared header: private virtual TransferOut / TransferIn (both PDBs, @@EAE), member Object +4.
#include "engine/CPersistContext_TransferableComponent.h"

template <class T>
void CPersistContext_TransferableComponent<T>::TransferIn(CPersistContext& context, CStringParser& parser)
{
    CPersistTraits<T> traits;
    traits.TransferIn(context, parser, *Object);
}

template void CPersistContext_TransferableComponent<CRGBColour>::TransferIn(CPersistContext& context, CStringParser& parser);