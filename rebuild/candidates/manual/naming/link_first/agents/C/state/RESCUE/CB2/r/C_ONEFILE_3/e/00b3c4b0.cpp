// Leaf: ?BuildHWStipplePatterns@CEngineResourceManager@@AAEXABV?$CArray@E@@@Z
// CEngineResourceManager::BuildHWStipplePatterns(const CArray<unsigned char>& stipple) -- build the 256 hardware stipple masks: for every fade level, each of the 32 rows of the 32x32 threshold pattern becomes a 32-bit mask (bit 31 - column set where the threshold is <= level + 1), byte-swapped and stored bottom row first
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B3C4B0, length 288 bytes (`ret 4`).
// Callees: CArray<unsigned long>::resize(unsigned long, const unsigned long&) @ 0x00464931 (manifest label "push_back" is wrong;
// as the landed CMirroredTextureHighlightsChunk::ReadFromFile 0x00AC5080).
// Layout: the retail HWInverseStipplePatterns CArray<unsigned long> (begin/end/capacity) sits at +0x2ab4; the PDB header
// (engine/CEngineResourceManager.h) puts it at +0x39ec (its shader-bank arrays are wider), so `this` is modelled locally.
// Shape: `resize(0x2000, 0)` (the zero temporary and the array address in the frame); the column loop, written counting UP over
// `stipple[row * 32 + column]` with `1 << (31 - column)`, is unrolled by four (a pointer walk with a down-counting bit stays rolled)
// by VC7.1 (bit index counting down), the level loop is strength-reduced into the output offset (level*32 + 31) * 4;
// the byte swap is the explicit two-half shift/mask form.
// NF48 (round 7): CArray<unsigned long> is the shared engine/CArray.h (a public STLport 4.6.2 std::vector<unsigned long>,
// a local begin/end/capacity model before); resize(n, const unsigned long&) is vector<unsigned long>::resize 0x00464931
// (?resize@?$vector@KV?$allocator@K@std@@@std@@QAEXIABK@Z), kept out of line by FABLE_RETAIL_STLP_VECTOR_RESIZE_OUTOFLINE.
#include "../src/compiled/00/b3/CEngineResourceManager_BuildAlphaStippleTexture_00b3be10.cpp"
