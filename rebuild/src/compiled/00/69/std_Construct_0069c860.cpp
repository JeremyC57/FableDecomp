// void __fastcall std::_Construct<class CGameCameraManager::CQuake, class CGameCameraManager::CQuake>(class CGameCameraManager::CQuake *, class CGameCameraManager::CQuake const &)
// Leaf: ??$_Construct@VCQuake@CGameCameraManager@@V12@@std@@YIXPAVCQuake@CGameCameraManager@@ABV12@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0069C860; MATCH, and the COMDAT is identical (bytes, relocation names) to the caller's copy.
// Identity (LF22, LF22_TINST_A1; best evidence, one source): the retail caller 0x00699560 (CGameCameraManager::SetEarthquakeAt) binds this address under
//   exactly this spelling (census) and emits a pick-any copy of it that is byte-identical to this function; no PDB name
//   set lists this instance (descriptive_names basis one-source:caller-binding).
//   Was the stand-in spelling ?_Construct@N0069c860@@YIXPAUCQuake@1@ABU21@@Z.
// Model: the caller 0x00699560's own declarations (its directives, forward declarations and type definitions, no function bodies) and one
//   explicit instantiation of the member (FZ2 template-instance generator, LF22 kit tool; generated at 6a7ea7844d).
#define FABLE_RETAIL_EARTHQUAKE_PASS33
#define FABLE_RETAIL_CGAMECAMERAMANAGER_FULL
#define FABLE_RETAIL_CAIGAMECAMERABASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCAMERA_CTORS
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CGAMECAMERAMANAGER_CONST_ACCESSORS
#define FABLE_RETAIL_CCAMERA_FOV
#define FABLE_RETAIL_CCAMERA_UP_DIRECTION
#define FABLE_RETAIL_NCAMERAMODES_CTOOLS_CTOR
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL
#include "engine/CGameCameraManager.h"
#include "engine/CWorld.h"
#include "engine/GFFloatRandom.h"
long FABLE_FASTCALL GFROR13(unsigned long);
template void __fastcall std::_Construct<CGameCameraManager::CQuake, CGameCameraManager::CQuake>(CGameCameraManager::CQuake *, CGameCameraManager::CQuake const &);
