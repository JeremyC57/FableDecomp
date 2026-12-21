// public: __thiscall std::list<class CCharString, class std::allocator<class CCharString>>::list<class CCharString, class std::allocator<class CCharString>>(class std::allocator<class CCharString> const
// Leaf: ??0?$list@VCCharString@@V?$allocator@VCCharString@@@std@@@std@@QAE@ABV?$allocator@VCCharString@@@1@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0075F560; RELOCATION_MATCH, and the COMDAT is identical (bytes, relocation names) to the caller's copy.
// Identity (LF22, LF22_TINST_A1; best evidence, one source): the retail caller 0x00CDDCB0 (NScript::CPersonalScriptMainScript::Main) binds this address under
//   exactly this spelling (census) and emits a pick-any copy of it that is byte-identical to this function; no PDB name
//   set lists this instance (descriptive_names basis one-source:caller-binding).
//   Was the stand-in spelling ?DoublyLinkedList_Init@@YIPAPAXPAPAXPAX1@Z.
// Model: the caller 0x00CDDCB0's own declarations (its directives, forward declarations and type definitions, no function bodies) and one
//   explicit instantiation of the member (FZ2 template-instance generator, LF22 kit tool; generated at 6a7ea7844d).
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_PERSONALSCRIPT_MAIN_PASS26
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFPOINTER_RELEASE_SELFDELETING_POINTEE
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_ORIGINAL_SCOPES_PASS22
#define FABLE_RETAIL_CDEFPOINTER_ORIGINAL_DIRECT_DEREF_PASS26
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_CONCAT_STRING
#define FABLE_RETAIL_CCHARSTRING_GETASUPPERCASE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_STLP_LIST_DEFAULT_CTOR_NOINLINE
#define FABLE_RETAIL_STLP_LIST_CLEAR_NOINLINE
#define FABLE_RETAIL_STLP_LIST_DTOR_IN_LIST
#define FABLE_RETAIL_PERSONAL_SCRIPT_LIST_DTOR_PASS26
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/NScript_CPersonalScriptMainScript.h"
#include "engine/CRegionScriptDef.h"
#include "engine/CDefPointer.h"
#include "engine/CScriptDefinitionManager.h"
#include "engine/TRetVoid.h"
template <class T> inline T* CLevelScriptBase<T>::GetMasterData() {return &MasterScriptData;}
template  std::list<CCharString, std::allocator<CCharString> >::list<CCharString, std::allocator<CCharString> >(std::allocator<CCharString> const &);
