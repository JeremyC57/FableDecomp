// CCountedPointer<CTCWillLightning::CLightningBeam>::DeleteData(void* data) -- the counted pointer's per-type deleter for a lightning beam: destroy it and free it
// Leaf: ?DeleteData@?$CCountedPointer@VCLightningBeam@CTCWillLightning@@@@SIXPAX@Z
// Retail 0x007A4120, 23 bytes (+ int3 padding to 32), plain `ret` (static __fastcall: the object in ecx).
// Name: Ego_r.pdb 0x007A93A0 and FableWin.pdb 0x026B9600 `?DeleteData@?$CCountedPointer@VCLightningBeam@CTCWillLightning@@@@SIXPAX@Z`.
//   Each PDB has only this one name at that address; the body is the only retail one that null-tests, calls ~CLightningBeam 0x007A0770 and
//   frees (0x007A0770's other caller is the scalar deleting destructor 0x007A40B0): not an ICF fold of another DeleteData<T>.
//   NFB7 (2026-12-08) respelt the made-up `?OnDie@@YIXPAVCTCMapwho@@@Z` (a local CTCMapwho stand-in) to this name.
// Identity: its retail references are `mov dword ptr [eax+4], 0x007A4120` in the CCountedPointer<CLightningBeam>(T*) constructor 0x007A4210
//   (0x007A4236) and the same store expanded in CTCWillLightning::MakeRandomBeam 0x007A1870 (0x007A18FC): the count block's DeleteFunc.
// Shape: the shared CCountedPointer<T>::DeleteData body `delete static_cast<T*>(data)` with T = CTCWillLightning::CLightningBeam
//   (engine/CTCWillLightning.h; FABLE_RETAIL_CTCWILLLIGHTNING_BEAM_DTOR_DECL declares ??1CLightningBeam@CTCWillLightning@@QAE@XZ out of line,
//   so it is called, then operator delete 0x00BFE9BC); explicit instantiation of the member alone (the landed 0x00443500 / 0x006BAA70 form).
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTCWILLLIGHTNING_CLASS
#define FABLE_RETAIL_CTCWILLLIGHTNING_BEAM_DTOR_DECL
#include "engine/CCountedPointer.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CTCWillLightning.h"

template void FABLE_FASTCALL CCountedPointer<CTCWillLightning::CLightningBeam>::DeleteData(void*);
