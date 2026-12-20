// std::multimap<CCharString, float>::multimap() -- STLport 4.6 _multimap.h default constructor: the member _Rb_tree built with _Compare() and
//   allocator_type() (header node allocated, red, self-linked)
// Leaf: ??0?$multimap@VCCharString@@MU?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@M@std@@@3@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A54E10, 54 bytes, speed TU; unreferenced (no call or address reference in Fable.exe; /OPT:NOREF).
// Identity (B1c, B_RTREEDTOR_14_FIX, A batch-3 ruling (2)): the container over the _Rb_tree<CCharString, pair<const CCharString, float> > whose
//   _M_erase is 0x00A54240 is multimap<CCharString, float>, C3DAnimationStats::TimingEvents (Ego_r.pdb layout); FableWin.pdb names ??0 / ??1 / ??4
//   ?$multimap over it, and no PDB name set or layout holds a map<CCharString, float>. The tree's members fit a multimap (insert_equal 0x00A54B50,
//   no insert_unique). A map and a multimap default constructor are byte-identical, so the bytes cannot tell; the PDB evidence does.
//   One PDB set (FableWin) spells this name.
// Was ??0?$map<CCharString, float> (an auto-RE label, "Types: map<CCharString, float> proven: 00a54240 seed/bind") over a row-local STLport copy;
//   now the explicit instantiation of the shared stlport/fable_map.h multimap (no row-local class model).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_MAP
#include "fable_string.h"
#include "stlport/fable_map.h"

template std::multimap<CCharString, float>::multimap();
