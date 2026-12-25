// CPersistContext_TransferableComponent<CIntelligentPointer<CThing> >::TransferIn(CPersistContext& context, CStringParser& parser) -- read the referenced thing (by unique ID) through a default CPersistTraits<CIntelligentPointer<CThing> >
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006C9B30, length 62 bytes (64 with int3 padding).
// Leaf: ?TransferIn@?$CPersistContext_TransferableComponent@V?$CIntelligentPointer@VCThing@@@@@@EAEXAAVCPersistContext@@AAVCStringParser@@@Z
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Callees: CBaseIntelligentPointer::CBaseIntelligentPointer @ 0x00A01B10 (the traits' DefaultVal),
// CPersistTraits<CIntelligentPointer<CThing> >::TransferIn(CPersistContext&, CStringParser&, CIntelligentPointer<CThing>&)
// @ 0x006C9900 (thiscall on the traits, `ret 0xc`; manifest-named), ~CBaseIntelligentPointer @ 0x00A01C10.
// Vtable 0x01238C6C = CIntelligentPointer<CThing>.
// Name: slot 1 (the persist READ hook) of the component vtable 0x0125E9D0 (slot 0 is the TransferOut 0x006C7C30);
// FableWin.pdb ?TransferIn@?$CPersistContext_TransferableComponent@V?$CIntelligentPointer@VCThing@@@@@@EAEXAAVCPersistContext@@AAVCStringParser@@@Z.
// Shape: the generic component body (as the landed CRGBColour TransferIn 0x006421C0): the traits object in the
// 8-byte frame, its pointer's vtable store scheduled after the argument pushes, the out-of-line traits call, then
// the traits' DefaultVal destroyed through the base destructor.
class CPersistContext;
class CStringParser;
class CBaseObject;

class CCharString;
class CThing;

class CBaseObjectPointer;
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"

template <class T> struct CPersistTraits {
    T DefaultVal;
    void TransferIn(CPersistContext& context, CStringParser& parser, T& value);   // 0x006C9900 for CIntelligentPointer<CThing>
};

class CPersistContext_TransferableComponentGenericType { public:
    virtual void TransferOut(CPersistContext& context, CCharString& out) = 0;
    virtual void TransferIn(CPersistContext& context, CStringParser& parser) = 0;
};

template <class T> struct CPersistContext_TransferableComponent : CPersistContext_TransferableComponentGenericType {
    T* TransferableValue;                              // +0x4
private:
    virtual void TransferOut(CPersistContext& context, CCharString& out);
    virtual void TransferIn(CPersistContext& context, CStringParser& parser);
};

template <class T>
void CPersistContext_TransferableComponent<T>::TransferIn(CPersistContext& context, CStringParser& parser)
{
    CPersistTraits<T> traits;
    traits.TransferIn(context, parser, *TransferableValue);
}

template void CPersistContext_TransferableComponent<CIntelligentPointer<CThing> >::TransferIn(CPersistContext& context, CStringParser& parser);