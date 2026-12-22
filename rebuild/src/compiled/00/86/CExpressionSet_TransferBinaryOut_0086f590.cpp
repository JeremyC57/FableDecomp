// CExpressionSet::TransferBinaryOut(CDataOutputStream& stream) const -- write the entry count, the raw 12-byte entries and the end marker
// Leaf: ?TransferBinaryOut@CExpressionSet@@QBEXAAVCDataOutputStream@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0086F590, 100 bytes, thiscall `ret 4`.
// Identity: Ego_r.pdb ?TransferBinaryOut@CExpressionSet@@QBEXAAVCDataOutputStream@@@Z, the spelling the landed caller CCreatureDef::Transfer 0x00675E20 binds.
// Callees: CDataOutputStream::WriteSLONG 0x00993EB0 (x2), CDataOutputStream::Write (virtual slot 4).
// Shape: the count is computed twice (for WriteSLONG, then again for the data block); the data pointer is `count ? first : this`; 0x01AB6D32 is a constant end marker.
//   The same body for 44-, 24- and 40-byte entries is at 0x00757500, 0x0081ACE0 and 0x0081AD50.
// Naming (GEN5, 2026-12-21, hand kit 1): the self was the stand-in ?TransferBinaryOut@?$CRecordVector@USRecord12@@@@QBEXAAVCDataOutputStream@@@Z.
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/CExpressionSet.h"
class CDataOutputStream { public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void Write(const void* data, long bytes);  // slot 4
public:
    void WriteSLONG(long);   // 0x00993EB0
};

void CExpressionSet::TransferBinaryOut(CDataOutputStream& stream) const
{
    stream.WriteSLONG(Expressions.size());
    long count = Expressions.size();
    stream.Write(count ? (const void*)Expressions.begin() : (const void*)&Expressions, count * sizeof(std::pair<EExpressionType, CEntry>));
    stream.WriteSLONG(0x01AB6D32);
}
