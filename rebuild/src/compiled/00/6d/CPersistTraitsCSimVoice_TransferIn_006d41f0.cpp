// CPersistTraits<std::pair<CCharString,long> >::TransferIn(CPersistContext&, CStringParser&, std::pair<CCharString,long>&) -- text load of a {string, long} pair "(first,second)" (catalog CPersistTraits<CSimVoice> is wrong, PDB CSimVoice is 28B)
// Name (kit LF10_PERSISTVEC_3, link-first): self respelt to ?TransferIn@?$CPersistTraits@U?$pair@VCCharString@@J@std@@@@QAEXAAVCPersistContext@@AAVCStringParser@@AAU?$pair@VCCharString@@J@std@@@Z (Ego_r.pdb 0x00708E10 + FableWin.pdb, as engine/CPersistTraits.h declares it; the caller 0x006D4180 (CPersistContext_TransferableVector<pair<CCharString,long> >::TransferIn) calls it; was the local N006d41f0::CPersistTraits<Element> template with pointer parameters. The row's string models stay local (reinterpret casts at the boundary, as before)). Reference parameters: the same ABI and bytes.
// Flags: /O2 /Oy /W3
// Leaf: ?TransferIn@?$CPersistTraits@U?$pair@VCCharString@@J@std@@@@QAEXAAVCPersistContext@@AAVCStringParser@@AAU?$pair@VCCharString@@J@std@@@Z
// Layout:40e510 ret12 with ECX pointing at local CCharString default proves StringTraits member; CStringParser shared header; parenthesis/comma token literals and output +0/+4 assignments are retail evidence.
// Name (2026-10-31, hand621 NAME_FIXES): the element-string reader 0x0040E510 is the global
//   ?TransferIn@?$CPersistTraits@VCCharString@@@@QAEXAAVCPersistContext@@AAVCStringParser@@AAVCCharString@@@Z (Ego_r.pdb
//   0x0040C1F0 / FableWin.pdb 0x0189E580), so StringTraits is that global specialization (was N006d41f0::StringTraits with
//   pointer parameters); the context and string are passed through reference casts. Bytes unchanged.
// NF144 (2026-11-20, q5199 / q5220): the free stand-in N006d41f0::ReadInteger(CPersistContext*, Parser*, unsigned int*) replaced by the
//   shared engine/CPersistTraits.h CPersistTraitsSLONG (NF136 partial mode FABLE_RETAIL_CPERSISTTRAITS_SLONG_ONLY): 0x009E2590 now binds the
//   Ego_r.pdb / FableWin.pdb static __fastcall ?TransferIn@CPersistTraitsSLONG@@SIXAAVCPersistContext@@AAVCStringParser@@AAJ@Z (the landed
//   self spelling), the context through the reference cast the string reader already uses, the long by reference.
#include "fable_compiler.h"
#include "engine/CStringParser.h"
#define FABLE_RETAIL_CPERSISTTRAITS_SLONG_ONLY
#include "engine/CPersistTraits.h"
namespace N006d41f0 {

extern "C" int __cdecl strcmp(const char*,const char*);
#pragma intrinsic(strcmp)
int __fastcall Compare(const char*,const char*);
struct CBasicString {const char* Data;bool Equal(const char*) const;};
struct CCharString {CBasicString* Data;CCharString();CCharString(const CCharString&);~CCharString(); FABLE_FORCEINLINE bool Equal(const char* s) const {if(!Data)return strcmp(s,"")==0;return Data->Equal(s);} FABLE_FORCEINLINE bool CompareEqual(const char* s)const{if(!Data)return strcmp(s,"")==0;return Compare(Data->Data,s)==0;}};
struct Parser:CStringParser {::N006d41f0::CCharString ReadAsString();};
struct CPersistContext {unsigned int State;};
}
class CCharString;
class CPersistContext;
template<class T> struct CPersistTraits;
template<> struct CPersistTraits<CCharString> {N006d41f0::CCharString Default;void TransferIn(CPersistContext& context,CStringParser& parser,CCharString& value);};   // 0x0040E510
namespace std { template <class T1, class T2> struct pair; }
namespace N006d41f0 {
typedef ::CPersistTraits< ::CCharString> StringTraits;
struct Element {CCharString first;unsigned int second;};   // the std::pair<CCharString,long> element (8 bytes) as the row's string model sees it
}
template<> struct CPersistTraits<std::pair< ::CCharString,long> > {void TransferIn(::CPersistContext& context,CStringParser& parser,std::pair< ::CCharString,long>& value);};
void CPersistTraits<std::pair< ::CCharString,long> >::TransferIn(::CPersistContext& context,CStringParser& parser,std::pair< ::CCharString,long>& value) {
 N006d41f0::Parser& p=static_cast<N006d41f0::Parser&>(parser);
 N006d41f0::Element& out=reinterpret_cast<N006d41f0::Element&>(value);
 N006d41f0::StringTraits tag;
 if(!p.ReadAsString().CompareEqual("(")) return;
 tag.TransferIn(context,p,reinterpret_cast< ::CCharString&>(out.first));
 if(p.ReadAsString().Equal(",")) {
  { long second;CPersistTraitsSLONG::TransferIn(context,p,second);out.second=second; }
  if(p.ReadAsString().Equal(")")) return;
 }
}
