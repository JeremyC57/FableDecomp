// CWoundMorphs::TransferBinaryOut(CDataOutputStream& stream) -- write the element count, the raw 44-byte elements and the end marker
// Leaf: ?TransferBinaryOut@CWoundMorphs@@QBEXAAVCDataOutputStream@@@Z
// Identity: ?TransferBinaryOut@CWoundMorphs@@QBEXAAVCDataOutputStream@@@Z in Ego_r.pdb and FableWin.pdb; the landed caller CCreatureDef::Transfer 0x00675E20 binds it. The 44-byte element is that class's entry.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00757500, 99 bytes (+ int3 padding).
// Callees: CDataOutputStream::WriteSLONG @ 0x00993EB0 (x2; the manifest "WriteCBYTE" writes 4 bytes),
//          CDataOutputStream::Write(const void*, long) virtual slot 4 (`call [edx+10h]`).
// Layout: `this` is a three-pointer vector (first +0, last +4); the elements are 44 bytes
//   (the 0x2E8BA2E9 / sar 3 reciprocal multiply is a signed divide by 44).
// Shape: the element count is computed twice -- once for the leading WriteLong and once (re-reading both pointers
//   after the call) for the data block; the data pointer is the CSmallVector-style `count ? first : this` select
//   written into the dead this-register; 0x01AB6CEE (outside the image) is a constant end marker, not an address.
//   The same template body is instantiated for 24-, 40- and 12-byte elements at 0x0081ACE0 (24), 0x0081AD50 (40), 0x0086F590 (12).
class CDataOutputStream { public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void Write(const void* data, long bytes);  // slot 4
public:
    void WriteSLONG(long);   // 0x00993EB0
};

#include "engine/CWoundMorphs.h"

void CWoundMorphs::TransferBinaryOut(CDataOutputStream& stream) const
{
    stream.WriteSLONG(Morphs.size());
    long count = Morphs.size();
    stream.Write(count ? (const void*)Morphs.begin() : (const void*)&Morphs, count * 44);
    stream.WriteSLONG(0x01AB6CEE);
}
