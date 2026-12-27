// 006859f0 CPersistTraits<COpinionTransientOffset>::TransferOut
// Flags: /O2 /Oy /Gr
// Leaf: ?TransferOut@?$CPersistTraits@VCOpinionTransientOffset@@@@QAEXAAVCPersistContext@@AAVCCharString@@ABVCOpinionTransientOffset@@@Z
// Layout: retail opinion record24 has int+0,float+4,int+8,int+12,float+16,int+20; punctuation literals at0122e020/24/28.
class CCharString { public:void* data;CCharString():data(0){} CCharString(const CCharString&);~CCharString();const CCharString& operator+=(const char*);const CCharString& operator+=(const CCharString&);};
class CPersistContext;
// Naming (DEF76): 0x009E2560 ?TransferOut@CPersistTraitsSLONG@@SIXAAVCPersistContext@@AAVCCharString@@ABJ@Z (Ego_r.pdb + FableWin.pdb; static __fastcall: context ecx, out edx,
//   the value pushed by reference). Was the free stand-in `AppendIntegerText_009e2560`; bytes unchanged.
#define FABLE_RETAIL_CPERSISTTRAITS_SLONG_ONLY
#define FABLE_RETAIL_CPERSISTTRAITS_TRANSFEROUT
#include "engine/CPersistTraits.h"
CCharString __fastcall GFFloatToCharString(double n,long precision); // 0x009A08B0: Ego_r.pdb + FableWin.pdb ?GFFloatToCharString@@YI?AVCCharString@@NJ@Z (NF94, q11248)
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCCREATUREOPINIONOFHERO
#define FABLE_RETAIL_CTCCREATUREOPINIONOFHERO_SERIALISE
#include "engine/CTCCreatureOpinionOfHero.h"

template<class T>struct CPersistTraits{void TransferOut(CPersistContext&,CCharString&,const T&);};
template<class T>void CPersistTraits<T>::TransferOut(CPersistContext& context,CCharString& text,const T& value){
 text.operator+=("(");{long number=value.Opinion;CPersistTraitsSLONG::TransferOut(context, text, number);}
 text.operator+=(",");text.operator+=(GFFloatToCharString(value.OffsetPerFrameRunIn,6));
 text.operator+=(",");{long number=value.FramesToRunIn;CPersistTraitsSLONG::TransferOut(context, text, number);}
 text.operator+=(",");{long number=value.FramesOfCappedPeak;CPersistTraitsSLONG::TransferOut(context, text, number);}
 text.operator+=(",");text.operator+=(GFFloatToCharString(value.OffsetPerFrameRunOut,6));
 text.operator+=(",");{long number=value.FramesToRunOut;CPersistTraitsSLONG::TransferOut(context, text, number);}text.operator+=(")");
}
template void CPersistTraits<COpinionTransientOffset>::TransferOut(CPersistContext&,CCharString&,const COpinionTransientOffset&);