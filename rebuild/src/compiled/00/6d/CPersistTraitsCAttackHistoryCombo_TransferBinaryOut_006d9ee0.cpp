// CPersistTraits<CAttackHistoryCombo>::TransferBinaryOut(CDataOutputStream& stream, const CAttackHistoryCombo& value) -- write the combo's attack count, each (attack type, damage attribute) pair, then its multiplier
// Leaf: ?TransferBinaryOut@?$CPersistTraits@VCAttackHistoryCombo@@@@QAEXAAVCDataOutputStream@@ABVCAttackHistoryCombo@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006D9EE0, length 82 bytes, thiscall `ret 8` (`this` = the traits object,
// unused). Single caller: GFSerialiseVectorBinaryOut<CAttackHistoryCombo> 0x006DC550 (__fastcall stream/vector; it
// walks the 16-byte elements and calls this on its frame-local traits object, `lea ecx,[esp+18h]`). The manifest
// labels "GFSerialiseVectorBinaryOut_WritePair" (this) and "GFSerialiseVectorBinaryOut<CMusicEntry>" (the caller)
// are descriptive/propagated.
// Callees: CDataOutputStream::WriteSLONG(long) @ 0x00993EB0, WriteFloat(float) @ 0x00993EE0 (manifest "WriteCBYTE" is
// propagated onto both; landed users name them).
// Layout: CAttackHistoryCombo (Ego_r.pdb; retail 0x10 with the 12-byte STLport vector): AttackCombo
// vector<pair<EAttackHistoryType, EDamageAttribute>> +0, float Multiplier +0xC.
// Shape: the count as `size()` (`sar eax,3`), then an iterator loop with end() re-read every pass, two WriteSLONG per
// pair; the float goes out by value from +0xC.
#define FABLE_RETAIL_CATTACKHISTORYCOMBO
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CPERSISTTRAITS_BINARYOUT_CONSTREF
#include "engine/CDataOutputStream.h"
#include "engine/CAttackHistoryCombo.h"
#include "engine/CPersistTraits.h"

void CPersistTraits<CAttackHistoryCombo>::TransferBinaryOut(CDataOutputStream& stream, const CAttackHistoryCombo& value)
{
    stream.WriteSLONG(value.AttackCombo.size());
    for (std::vector<std::pair<EAttackHistoryType, EDamageAttribute> >::const_iterator it = value.AttackCombo.begin(); it != value.AttackCombo.end(); ++it) {
        stream.WriteSLONG(it->first);
        stream.WriteSLONG(it->second);
    }
    stream.WriteFloat(value.Multiplier);
}
