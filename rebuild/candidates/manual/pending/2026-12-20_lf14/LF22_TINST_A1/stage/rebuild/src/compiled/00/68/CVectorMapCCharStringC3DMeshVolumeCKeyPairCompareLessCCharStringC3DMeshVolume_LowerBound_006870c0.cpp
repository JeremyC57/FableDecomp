// public: struct std::pair<class CCharString, class CTCBase::CRegisteredTCInfo> * __thiscall CVectorMap<class CCharString, class CTCBase::CRegisteredTCInfo, class CKeyPairCompareLess<class CCharString, 
// Leaf: ?LowerBound@?$CVectorMap@VCCharString@@VCRegisteredTCInfo@CTCBase@@V?$CKeyPairCompareLess@VCCharString@@VCRegisteredTCInfo@CTCBase@@@@@@QAEPAU?$pair@VCCharString@@VCRegisteredTCInfo@CTCBase@@@std@@ABVCCharString@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006870C0; RELOCATION_MATCH, and the COMDAT is identical (bytes, relocation names) to the caller's copy.
// Identity (LF22, LF22_TINST_A1; best evidence, one source): the retail caller 0x00686F10 (CTCBase::AllocateTC) binds this address under
//   exactly this spelling (census) and emits a pick-any copy of it that is byte-identical to this function; no PDB name
//   set lists this instance (descriptive_names basis one-source:caller-binding).
//   Was the stand-in spelling ?LowerBound@?$CVectorMap@VCCharString@@VC3DMeshVolume@@V?$CKeyPairCompareLess@VCCharString@@VC3DMeshVolume@@@@....
// Model: the caller 0x00686F10's own declarations (its directives, forward declarations and type definitions, no function bodies) and one
//   explicit instantiation of the member (FZ2 template-instance generator, LF22 kit tool; generated at 6a7ea7844d).
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCBASE_REGISTRY
#define FABLE_RETAIL_CTCBASE_REGISTRY_LOOKUP
#define FABLE_RETAIL_CTCBASE_ALLOCATETC_BODY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_LESS_INLINE
#define FABLE_RETAIL_CBASICSTRING_LESS_BODY
#include "fable_string.h"
#include "engine/CTCBase.h"
template std::pair<CCharString, CTCBase::CRegisteredTCInfo> * CVectorMap<CCharString, CTCBase::CRegisteredTCInfo, CKeyPairCompareLess<CCharString, CTCBase::CRegisteredTCInfo> >::LowerBound(CCharString const &);
