// _global::GFSerialiseMapBinaryOut(CDataOutputStream& stream, const map<EObjectAugmentationType, CObjectAugmentationParticleSet>& value) -- write the element count, then every augmentation key and its particle set in key order
// Leaf: ??$GFSerialiseMapBinaryOut@VCObjectAugmentationParticleSet@@W4EObjectAugmentationType@@U?$less@W4EObjectAugmentationType@@@std@@@@YIXAAVCDataOutputStream@@ABV?$map@W4EObjectAugmentationType@@VCObjectAugmentationParticleSet@@U?$less@W4EObjectAugmentationType@@@std@@V?$allocator@U?$pair@$$CBW4EObjectAugmentationType@@VCObjectAugmentationParticleSet@@@std@@@4@@std@@@Z
// Naming (PLAN5 P4A_MIX16): CPersistTraits<CObjectAugmentationParticleSet>::TransferBinaryOut takes its PDB spelling (Ego_r.pdb / FableWin.pdb
//   ?TransferBinaryOut@?$CPersistTraits@VCObjectAugmentationParticleSet@@@@QAEXAAVCDataOutputStream@@ABVCObjectAugmentationParticleSet@@@Z, home 0x004E959D).
// Retail: Fable.exe (TLC, VC7.1) @ 0x004EC85A, 104 bytes, `ret` (__fastcall: the stream in ecx, the map in edx).
// Identity: the save arm of the CPersistContext map transfer at 0x004EC843; its load arm is GFSerialiseMapBinaryIn
//   <CObjectAugmentationParticleSet, EObjectAugmentationType> 0x004EC8C2 (whose default pair is the landed 0x004EC9B5).
// Label correction: the catalog's "Shadow_WriteAugmentationParticles" is descriptive; this is the generic map writer of the
//   landed 0x00469309 / 0x004E910F.
// Callees: CDataOutputStream::WriteSLONG @ 0x00993EB0 (the count and each key), CPersistTraits<CObjectAugmentationParticleSet>::
//   TransferBinaryOut @ 0x004E959D (landed; out of line, thiscall on the traits), `_Rb_global<bool>::_M_increment` @ 0x004292C0,
//   ~CObjectAugmentationParticleSet @ 0x004E25F1 (the traits' DefaultVal; catalogued under a propagated renderer name).
// Shape: `CPersistTraits<K> keyTraits; CPersistTraits<V> valueTraits; WriteSLONG(size()); for (it = begin(); it != end();
//   ++it) { keyTraits.TransferBinaryOut(stream, it->first); valueTraits.TransferBinaryOut(stream, it->second); }` -- the value
//   traits hold a DefaultVal CObjectAugmentationParticleSet built inline (PeriodSecs 0.0 by `fldz ; fstp`, the two empty
//   CArray<CDefString> vectors as six zero stores from one register; the four effect indices left alone, as in 0x004EC9B5)
//   and destroyed out of line at the end; the enum key traits are inline (WriteSLONG). Frame-pointer size TU:
//   `optimize("y", off)` + `("s", on)`.
// Model: engine/CDataOutputStream.h + a methods-only writer adapter; CObjectAugmentationParticleSet per Ego_r.pdb with the
//   retail 12-byte STLport CArray (local model as in 0x004EC9B5); STLport map/tree iterator as in 0x00469309.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFSTRING
#define FABLE_RETAIL_COBJECTAUGMENTATIONPARTICLESET_INLINE_CTOR
#define FABLE_RETAIL_CPERSISTTRAITS
#define FABLE_RETAIL_CPERSISTTRAITS_BINARYOUT_CONSTREF
#define FABLE_RETAIL_GFSERIALISEMAPBINARYOUT
#include "engine/CArray.h"
#include "engine/CDefString.h"
#include "stlport/fable_map.h"
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
#include "engine/CObjectAugmentationParticleSet.h"
#include "engine/CDataOutputStream.h"
#include "engine/CPersistTraits.h"
#pragma optimize("y", off)
#pragma optimize("s", on)
enum EObjectAugmentationType { OBJECT_AUGMENTATION_NONE = 0, OBJECT_AUGMENTATION_FORCE_DWORD = 0x7fffffff };
extern template std::_Rb_tree_node_base* __cdecl std::_Rb_global<bool>::_M_increment(std::_Rb_tree_node_base*);   // 0x004292C0
template <> FABLE_FORCEINLINE void CPersistTraits<EObjectAugmentationType>::TransferBinaryOut(CDataOutputStream& stream, const EObjectAugmentationType& value)
{
    stream.WriteSLONG((long)value);
}
template void __fastcall GFSerialiseMapBinaryOut<CObjectAugmentationParticleSet, EObjectAugmentationType, std::less<EObjectAugmentationType> >(
    CDataOutputStream&, const std::map<EObjectAugmentationType, CObjectAugmentationParticleSet>&);
