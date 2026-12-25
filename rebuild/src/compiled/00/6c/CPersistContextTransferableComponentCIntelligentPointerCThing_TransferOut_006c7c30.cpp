// CPersistContext_TransferableComponent<CIntelligentPointer<CThing> >::TransferOut(CPersistContext& context, CCharString& out) -- write the referenced thing's 64-bit unique ID (0 for none) through a default CPersistTraits<CIntelligentPointer<CThing> >
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006C7C30, length 104 bytes (112 with int3 padding).
// Leaf: ?TransferOut@?$CPersistContext_TransferableComponent@V?$CIntelligentPointer@VCThing@@@@@@EAEXAAVCPersistContext@@AAVCCharString@@@Z
// Callees: CBaseIntelligentPointer::CBaseIntelligentPointer @ 0x00A01B10 (the traits' DefaultVal), GetPItem
// @ 0x00A01B50 (twice), GFUHUGEToCharString(unsigned __int64) @ 0x0099F930, CCharString::operator+= @ 0x0099F0A0,
// CCharString::~CCharString @ 0x0099EAE0, ~CBaseIntelligentPointer @ 0x00A01C10. Vtable 0x01238C6C =
// CIntelligentPointer<CThing>.
// Name: slot 0 (the persist WRITE hook) of the component vtable 0x0125E9D0 (slot 1 is the TransferIn 0x006C9B30);
// FableWin.pdb ?TransferOut@?$CPersistContext_TransferableComponent@V?$CIntelligentPointer@VCThing@@@@@@EAEXAAVCPersistContext@@AAVCCharString@@@Z.
// Shape: the generic component body (`CPersistTraits<T> traits; traits.TransferOut(context, out, *Object);`,
// as the landed CRGBColour rows) with the traits' TransferOut inlined -- the out-of-line copy is 0x006C7B00: the
// ID zeroed into edi/ebx before the GetPItem test, the CCharString temporary below the traits in the frame, then the
// string and the traits' DefaultVal destroyed (the pointer class declares no destructor, so the base one runs).
class CPersistContext;
class CStringParser;

class CCharString { public:
    struct SBlock* m_pBlock;
    ~CCharString();                                              // 0x0099EAE0
    const CCharString& operator+=(const CCharString& other);           // 0x0099F0A0
};
// Naming (NF183, 2026-11-20, q4628): 0x0099F930 is the free __fastcall GFUHUGEToCharString (Ego_r.pdb + FableWin.pdb
//   ?GFUHUGEToCharString@@YI?AVCCharString@@_K@Z, the spelling the landed 0x004FB990 / 0x004B5EE0 / 0x008304A0 bind), was a stand-in
//   CCharString(unsigned __int64) constructor (same registers: hidden result in ecx, the value on the stack).
CCharString __fastcall GFUHUGEToCharString(unsigned __int64 value);   // 0x0099F930

#define FABLE_RETAIL_BASE_OBJECT
#include "engine/CBaseObject.h"
class CThing : public CBaseObject {
public:
    unsigned char    _pad08[0x10];
    unsigned __int64 UniqueID;                                   // +0x18
};

#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"

template <class T> struct CPersistTraits {
    T DefaultVal;
    void TransferOut(CPersistContext& context, CCharString& out, T& value)
    {
        unsigned __int64 uid = 0;
        if (value.Get())
            uid = value.Get()->UniqueID;
        out += GFUHUGEToCharString(uid);
    }
};

#include "engine/CPersistContext_TransferableComponent.h"   // vtable 0x0125E9D0, private virtual functions as in both PDBs

template <class T>
void CPersistContext_TransferableComponent<T>::TransferOut(CPersistContext& context, CCharString& out)
{
    CPersistTraits<T> traits;
    traits.TransferOut(context, out, *Object);
}

template void CPersistContext_TransferableComponent<CIntelligentPointer<CThing> >::TransferOut(CPersistContext& context, CCharString& out);