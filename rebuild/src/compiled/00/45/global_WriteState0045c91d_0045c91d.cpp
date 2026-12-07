// GFSerialiseMapBinaryOut<long, unsigned long, std::less<unsigned long> >(CDataOutputStream& stream, const map<unsigned long, long>& value)
//   -- writes the element count, then every (key, value) pair in order, each as an SLONG through CDataOutputStream::WriteSLONG
//   0x00993EB0; the iterator's ++ is the out-of-line STLport _Rb_tree increment 0x004292C0.
// Leaf: ??$GFSerialiseMapBinaryOut@JKU?$less@K@std@@@@YIXAAVCDataOutputStream@@ABV?$map@KJU?$less@K@std@@V?$allocator@U?$pair@$$CBKJ@std@@@2@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0045C91D, 61 bytes, __fastcall (stream in ecx, map in edx), `ret`; /Os (`pop ecx` after the cdecl
//   increment). Called out of line by the landed TransferMap<long, unsigned long> 0x005D8978 (MODE_SAVE_BINARY).
// Name (DEF50, NAME_FIXES def48 F48-3 / def49): FableWin.pdb ??$GFSerialiseMapBinaryOut@JKU?$less@K@std@@@@YI..@Z (one PDB; Ego_r.pdb has
//   the <long, long> and other instances, not this one), already
//   bound at 0x0045C91D by 0x005D8978's relocation. Was the made-up ?WriteState_0045c91d@@YIXPAVCDataOutputStream@@PAUSTree@@@Z on a
//   row-local tree model. Body: the landed shared-template form of 0x006DC350 (GFSerialiseMapBinaryOut<CComboMultiplierData, long>),
//   whose key / value traits here are the primary CPersistTraits<T>::TransferBinaryOut (WriteSLONG of the value).
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CPERSISTTRAITS
#define FABLE_RETAIL_STLP_TREE_MERASE_NOINLINE
#include "engine/CDataOutputStream.h"
#include "stlport/fable_map.h"
#include "engine/CPersistTraits.h"
#pragma optimize("s", on)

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
template void __fastcall GFSerialiseMapBinaryOut<long, unsigned long, std::less<unsigned long> >(
    CDataOutputStream& stream, const std::map<unsigned long, long, std::less<unsigned long> >& value);
