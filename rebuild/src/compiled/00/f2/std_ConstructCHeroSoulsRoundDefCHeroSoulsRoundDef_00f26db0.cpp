// std::_Construct<CHeroSoulsRoundDef,CHeroSoulsRoundDef>(destination,value) -- construct one copied script-definition record.
// Leaf: ??$_Construct@VCHeroSoulsRoundDef@@V1@@std@@YIXPAVCHeroSoulsRoundDef@@ABV1@@Z
// Identity: proven; own virtual Transfer slot18 literals NumWaves/Waves, original donor named records/types and PDB class-V/Copy/Transfer/copy-ctor signatures; original CDefClassBase copy ctor0046644c/operator=00431f10, true scalar Transfer<long>(name,long&,const long&)00410be0. Catalog CClanMember/CAbilityTrack labels are propagated and false. STLport _Construct is the genuine placement-copy template matching ECX destination/EDX source.
// Layout: original CIV/CResource/CDefPointee/CDefClassBase packed37, derived scalar+40 and genuine STLport vector+44 giving56. The element class of the vector comes from engine/CHeroSoulsWaveDef.h. Unknown unused definition slots2–17 explicit, actual Transfer18/Copy19. Available shared base headers retained as aliases. Source names anchored by actual record producer/consumer, PDB addresses used only as namesets.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL
#define FABLE_RETAIL_CHEROSOULSROUNDDEF_IMPLICIT_DTOR
#include "engine/CHeroSoulsRoundDef.h"
#include "engine/CHeroSoulsWaveDef.h"

inline CHeroSoulsRoundDef::CHeroSoulsRoundDef(const CHeroSoulsRoundDef& other) : CSubDefClassBase(other), NumWaves(other.NumWaves), Waves(other.Waves) { }

template void FABLE_FASTCALL std::_Construct<CHeroSoulsRoundDef, CHeroSoulsRoundDef>(CHeroSoulsRoundDef*, const CHeroSoulsRoundDef&);
