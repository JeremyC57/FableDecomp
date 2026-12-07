// CPersistContext::Transfer<CSpecialEffectsStringMap>(CSpecialEffectsStringMap& value) -- binary persist of the special-effects name map: CRC-check the empty key, then load (mode 2) or save (mode 3) its containment map, with a CPersistTraits<CSpecialEffectsStringMap> local alive across the switch
// Leaf: ??$Transfer@VCSpecialEffectsStringMap@@@CPersistContext@@QAEXAAVCSpecialEffectsStringMap@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0045C8D3, 74 bytes, `ret 4`; y-off + size TU (frame pointer, `leave`), the def module of
//         its only caller CSpecialEffectsDef::Transfer 0x0045C8C3 (landed; it passes SpecialEffectsMap at +0x28).
// Port (DEF48, PRIORITY def48 / R47-4): was a row-local model (made-up CULongLongMap / GFSerialiseMap*_ULongLong spellings, and the
//   wrapper's FableWin name bound at map() 0x004533C5); now the shared headers. The traits' DefaultVal is CSpecialEffectsStringMap, whose
//   implicit constructor and destructor expand to map() and ~_Rb_tree.
// Callees: CPersistContext::CheckCRC 0x00404500 (key "" 0x0122D70E); std::map<unsigned long, long>::map() 0x004533C5 (FableWin.pdb, landed);
//   std::_Rb_tree<unsigned long, ..>::~_Rb_tree() 0x004518E1 (landed, STLport template structure); GFSerialiseMapBinaryOut<long, unsigned long,
//   less<unsigned long> > 0x0045C91D and GFSerialiseMapBinaryIn<..> 0x0045C95A (Ego_r.pdb / FableWin.pdb spellings, already bound by the
//   landed 0x005D8978; __fastcall (stream, map)).
// Identity: Ego_r.pdb / FableWin.pdb name only the named forms ??$Transfer@VCSpecialEffectsStringMap@@@CPersistContext@@QAEXPBD..@Z; the retail
//   body takes just the value and checks the empty key, the one-argument family of engine/CPersistContext.h `Transfer(T&)` (landed
//   0x004F9B63 precedent). The self spelling is unchanged (descriptive; DESCRIPTIVE_NAMES). PDB CPersistTraits<CSpecialEffectsStringMap> is
//   { CSpecialEffectsStringMap DefaultVal; }; its TransferBinaryIn / TransferBinaryOut (FableWin 0x019CEAF3 / 0x019CEB0E, inline in retail)
//   hand the stream (ecx) and the map (edx) to the serialisers.
// Shape: the same two-case binary switch as the landed 0x004F9B63 (CheckCRC, traits local, Mode 2 / Mode 3). The frame-pointer
//   setting (`optimize("y", off)`) covers only this function: the size-optimised STLport COMDATs this TU also emits (map(), the tree
//   constructors, ~_Rb_tree, clear, _M_erase, CSpecialEffectsStringMap()) keep retail's frame-pointer-omitted /Os bodies (all EQ at
//   0x004533C5 / 0x004518B7 / 0x0045106F / 0x004518E1 / 0x00451046 / 0x004507A1 / 0x00453888; R41-1).
#pragma optimize("s", on)   // the def module is size-optimised
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CPERSISTCONTEXT
#define FABLE_RETAIL_CPERSISTTRAITS
#define FABLE_RETAIL_CPERSISTTRAITS_BINARYOUT_CONSTREF
#define FABLE_RETAIL_GFSERIALISEMAPBINARY_DECL
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_MAP_CTOR_NOINLINE
#define FABLE_RETAIL_STLP_TREE_CTOR_DTOR_OUTOFLINE
#include "fable_compiler.h"
#include "stlport/fable_map.h"
#include "engine/CSpecialEffectsDef.h"
#include "engine/CDataOutputStream.h"
#include "engine/CPersistContext.h"
#include "engine/CPersistTraits.h"

template <> inline void CPersistTraits<CSpecialEffectsStringMap>::TransferBinaryIn(CMemoryDataInputStream& stream, CSpecialEffectsStringMap& value)
{
    GFSerialiseMapBinaryIn(stream, value.ContainmentMap);
}

template <> inline void CPersistTraits<CSpecialEffectsStringMap>::TransferBinaryOut(CDataOutputStream& stream, const CSpecialEffectsStringMap& value)
{
    GFSerialiseMapBinaryOut(stream, value.ContainmentMap);
}

#pragma optimize("y", off)
template <> void CPersistContext::Transfer<CSpecialEffectsStringMap>(CSpecialEffectsStringMap& value)
{
    CheckCRC("");
    CPersistTraits<CSpecialEffectsStringMap> traits;
    switch (Mode) {
    case MODE_LOAD_BINARY:
        traits.TransferBinaryIn(*PLoadStream, value);
        break;
    case MODE_SAVE_BINARY:
        traits.TransferBinaryOut(*PSaveStream, value);
        break;
    }
}
#pragma optimize("y", on)
