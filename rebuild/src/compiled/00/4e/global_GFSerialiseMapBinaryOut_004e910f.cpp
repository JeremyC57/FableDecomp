// _global::GFSerialiseMapBinaryOut(CDataOutputStream& stream, const map<EObjectAugmentationType, CWeaponTrailGraphicSet>& value) -- write the element count, then every augmentation key and its weapon-trail graphic set (Attack, Knockdown) in key order
// Leaf: ??$GFSerialiseMapBinaryOut@VCWeaponTrailGraphicSet@@W4EObjectAugmentationType@@U?$less@W4EObjectAugmentationType@@@std@@@@YIXAAVCDataOutputStream@@ABV?$map@W4EObjectAugmentationType@@VCWeaponTrailGraphicSet@@U?$less@W4EObjectAugmentationType@@@std@@V?$allocator@U?$pair@$$CBW4EObjectAugmentationType@@VCWeaponTrailGraphicSet@@@std@@@4@@std@@@Z
// Naming (R1, 2026-12-24): the self was ??$GFSerialiseMapBinaryOut@VCWeaponTrailGraphicSet@@W4EObjectAugmentationType@@U?$less@W4EObjectAugmentationType@@@std@@@@YIXAAUCDataOutputStreamWriter@@ABV?$map@W4EObjectAugmentationType@@VCWeaponTrailGraphicSet@@U?$less@W4EObjectAugmentationType@@@std@@@std@@@Z.
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E910F, 71 bytes, `ret` (__fastcall: the stream in ecx, the map in edx).
// Identity: the writer twin of the landed GFSerialiseMapBinaryIn<CWeaponTrailGraphicSet, EObjectAugmentationType> @ 0x004E9156
//   (same TU); the caller 0x004E90DA is the CPersistContext map transfer switch (its save arm passes the context's output
//   stream [esi+28h] in ecx and the map in edx). The catalog's "WriteAllocatedAreasDataWithThreeFields" is descriptive.
// Callees: CDataOutputStream::WriteSLONG @ 0x00993EB0 (the count, each key, Attack and Knockdown),
//   `_Rb_global<bool>::_M_increment(node)` @ 0x004292C0 (STLport's out-of-line successor step, __cdecl, `pop ecx`).
// Shape: the generic map writer of the landed 0x00469309 with both traits inlined: the enum key's traits write it as a long
//   (`push [esi+10h]`), CPersistTraits<CWeaponTrailGraphicSet>::TransferBinaryOut writes its two longs (Ego_r.pdb
//   CWeaponTrailGraphicSet {long Attack, long Knockdown}: `push [esi+14h]`, `push [esi+18h]`); end() re-reads the header.
//   Size TU without a frame pointer: `#pragma optimize("s", on)`; the set's two-call TransferBinaryOut must be
//   `__forceinline` (the size TU otherwise calls it out of line through a frame word, `push ecx` prologue).
// Model: engine/CDataOutputStream.h + a methods-only writer adapter; the map is the one of stlport/fable_map.h;
//   node = {colour, parent, left, right, pair<const EObjectAugmentationType, CWeaponTrailGraphicSet>} (value at +0x10).
#include "fable_compiler.h"
#define CDataOutputStream CDataOutputStreamLayout
#include "engine/CDataOutputStream.h"
#undef CDataOutputStream

class CDataOutputStream : public CDataOutputStreamLayout
{
public:
    void WriteSLONG(long);   // 0x00993EB0
};

enum EObjectAugmentationType { OBJECT_AUGMENTATION_NONE = 0, OBJECT_AUGMENTATION_FORCE_DWORD = 0x7fffffff };
class CWeaponTrailGraphicSet {
public:
    long Attack;                                            // +0x00
    long Knockdown;                                         // +0x04
};
#define FABLE_RETAIL_INVENTORY_ITER_CALL_PASS29   // std::_Rb_global<bool>::_M_increment declared only (0x004292C0)
#include "stlport/fable_map.h"
#pragma optimize("s", on)
template <class T> struct CPersistTraits;
template <> struct CPersistTraits<EObjectAugmentationType> {
    void TransferBinaryOut(CDataOutputStream& stream, const EObjectAugmentationType& value) const { stream.WriteSLONG((long)value); }
};
template <> struct CPersistTraits<CWeaponTrailGraphicSet> {
    FABLE_FORCEINLINE void TransferBinaryOut(CDataOutputStream& stream, const CWeaponTrailGraphicSet& value) const
    {
        stream.WriteSLONG(value.Attack);
        stream.WriteSLONG(value.Knockdown);
    }
};
template <class V, class K, class C>
void __fastcall GFSerialiseMapBinaryOut(CDataOutputStream& stream, const std::map<K, V, C>& value)
{
    CPersistTraits<K> keyTraits;
    CPersistTraits<V> valueTraits;
    stream.WriteSLONG(value.size());
    for (typename std::map<K, V, C>::const_iterator it = value.begin(); it != value.end(); ++it) {
        keyTraits.TransferBinaryOut(stream, it->first);
        valueTraits.TransferBinaryOut(stream, it->second);
    }
}
template void __fastcall GFSerialiseMapBinaryOut<CWeaponTrailGraphicSet, EObjectAugmentationType, std::less<EObjectAugmentationType> >(
    CDataOutputStream& stream, const std::map<EObjectAugmentationType, CWeaponTrailGraphicSet, std::less<EObjectAugmentationType> >& value);