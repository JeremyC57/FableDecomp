// public: __thiscall std::_Vector_base<class CWideString, class std::allocator<class CWideString>>::_Vector_base<class CWideString, class std::allocator<class CWideString>>(class std::allocator<class CW
// Leaf: ??0?$_Vector_base@VCWideString@@V?$allocator@VCWideString@@@std@@@std@@QAE@ABV?$allocator@VCWideString@@@1@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00430004; MATCH, and the COMDAT is identical (bytes, relocation names) to the caller's copy.
// Identity (LF22, LF22_TINST_A1; best evidence, one source): the retail caller 0x00E7FD50 (NScript::CV_FishingCompetitionScript::GenerateSignText) binds this address under
//   exactly this spelling (census) and emits a pick-any copy of it that is byte-identical to this function; no PDB name
//   set lists this instance (descriptive_names basis one-source:caller-binding).
//   Was the stand-in spelling ?Init@T@@QAEPAU1@H@Z.
// Model: the caller 0x00E7FD50's own declarations (its directives, forward declarations and type definitions, no function bodies) and one
//   explicit instantiation of the member (FZ2 template-instance generator, LF22 kit tool; generated at 6a7ea7844d).
// Size mode: 0x00430004 is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_FALSE_TAG_POD
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CBASICSTRING_TEXT_EQ_COMPARE_ZERO
#define FABLE_RETAIL_BEARDY_ORIGINAL_TEXT_COMPARISON_PASS27
#define FABLE_RETAIL_CBASICSTRING_COMPARE_BODY
#define FABLE_RETAIL_FISHING_SIGN_PASS29
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#include <string.h>
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CLevelScriptBase.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/GFPackFloat.h"
inline CScriptThing::~CScriptThing() {}
CWideString __fastcall GFFloatToWideString(double value);
#include "engine/CScriptDef.h"
#include "engine/CDefPointer.h"
#include "engine/NScript_CV_FishingCompetitionScript.h"
extern CDefPointer<const CScriptDef> pGlobalScriptDef;
namespace std {
template<> inline void _Destroy(CWideString* p) {
#ifdef _MSC_VER
 
#pragma inline_depth(5)
#endif
 p->~CWideString();
#ifdef _MSC_VER
#pragma inline_depth()
#endif
}
}
namespace std {
template<>
#ifdef _MSC_VER
__declspec(noinline)
#endif
inline _Vector_base<CWideString,allocator<CWideString> >::_Vector_base(const allocator<CWideString>& a): _M_start(0), _M_finish(0), _M_end_of_storage(a,0) {}
}
namespace std {
template<> FABLE_FORCEINLINE void vector<CWideString>::push_back(const CWideString& x)
{
#ifdef _MSC_VER
#pragma inline_depth(1)
#endif
 if(this->_M_finish!=this->_M_end_of_storage._M_data){
  _Construct(this->_M_finish,x);
  ++this->_M_finish;
 } else {
     const _IsPODType tag = _IsPODType();
     _M_insert_overflow(this->_M_finish, x, tag, 1, true);
 }
#ifdef _MSC_VER
#pragma inline_depth()
#endif
}
}
namespace std {
template<> inline vector<CWideString>::~vector() {
 _Destroy(this->_M_start,this->_M_finish);
#ifdef _MSC_VER
#pragma inline_depth(1)
#endif
}
#ifdef _MSC_VER
#pragma inline_depth()
#endif
}
namespace NScript {
inline float CV_FishingCompetitionScript::GetNextPrizeCategoryWeight()
{
    long next = PrizeNumber + 1;
    if (PrizeNumber == -1)
        ++next;
    return pGlobalScriptDef->FishPrizeWeights[next];
}
}
template  std::_Vector_base<CWideString, std::allocator<CWideString> >::_Vector_base<CWideString, std::allocator<CWideString> >(std::allocator<CWideString> const &);
