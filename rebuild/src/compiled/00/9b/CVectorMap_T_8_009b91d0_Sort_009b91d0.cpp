// public: void __thiscall CVectorMap<class CCharString, unsigned long, class CKeyPairCompareLess<class CCharString, unsigned long>>::Sort(void)
// Leaf: ?Sort@?$CVectorMap@VCCharString@@KV?$CKeyPairCompareLess@VCCharString@@K@@@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009B91D0; RELOCATION_MATCH.
// Name (PDB name set; NR1 name research, reviewed 2026-12-22): unconditional CVectorMap::Sort calling std::sort 0x009B8EF0; T from CDefinitionManager::CheckDependencies 0x009B05F0 (P1, landed) and CParticleProgram::ReadFromFile
//   0x00AE3C30 (P1); landed binding from 0x00AE3C30 is sort<pair<CCharString,ulong>*>; in a PDB name set.
//   Was the stand-in spelling ?Sort@CVectorMap_T_8_009b91d0@@QAEXXZ.
// Model: the compile context of the landed row 0x00AE3C30 (its preprocessor lines) and one explicit instantiation of the member from engine/CVectorMap.h
//   (LF23 cvmgen2; generated at aef4a587e3). No header is changed.
#define FABLE_RETAIL_CPARTICLEPROGRAM_READ_PASS24
#define FABLE_RETAIL_CPARTICLEPROGRAM_TEXCOORDACCESS
#define FABLE_RETAIL_CPARTICLEPROGRAM_PASS22_CLEARGROUPS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAINPUTSTREAM_ORIGINAL_READ_SCOPE
#define FABLE_RETAIL_CDATAINPUTSTREAM_COPYTO
#define FABLE_RETAIL_CMEMORYDATAOUTPUTSTREAM_RESERVE
#define FABLE_RETAIL_CPARTICLEPROGRAM
#define FABLE_RETAIL_CPARTICLEPROGRAM_RENDERACCESS
#define FABLE_RETAIL_C3DCLOTHRENDERVERTEX_DEFAULT_CTOR_PASS24
#define FABLE_RETAIL_CPARTICLESIMULATION
#define FABLE_RETAIL_CPARTICLESIMULATION_READFROMFILE
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CARRAY_GETBYTESIZE
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CVECTORMAP_CTOR
#define FABLE_RETAIL_CVECTORMAP_INSERT_KEYVALUE
#define FABLE_RETAIL_CVECTORMAP_SORT
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CDataInputStream.h"
#include "engine/CParticleProgram.h"
#include "engine/CVectorMap.h"
template void CVectorMap<CCharString, unsigned long, CKeyPairCompareLess<CCharString, unsigned long> >::Sort();
