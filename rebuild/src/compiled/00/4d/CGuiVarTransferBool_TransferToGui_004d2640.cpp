// public: void __thiscall CVectorMap<float, class CSubtitledMessage::CCameraTag, class CKeyPairCompareLess<float, class CSubtitledMessage::CCameraTag>>::Sort(void)
// Leaf: ?Sort@?$CVectorMap@MVCCameraTag@CSubtitledMessage@@V?$CKeyPairCompareLess@MVCCameraTag@CSubtitledMessage@@@@@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004D2640; RELOCATION_MATCH.
// Name (PDB name set; NR1 name research, reviewed 2026-12-22): body is the CVectorMap Sort shape (sort of first..last, then Dirty=0 at +0xD); it calls std::sort instance 0x004D2570, which fixes T; T from CSubtitledMessage ctor
//   0x004CE550. landed binding of 0x004D2570 there is sort<pair<float,CCameraTag>*>; its callees 0x004D2330 / 0x004D1AE0 carry the same pair; exact spelling is in a PDB name
//   set.
//   Was the stand-in spelling ?CGuiVarTransferBool_TransferToGui@@YIXPAVCGuiVarTransferBool@@@Z.
// Model: the compile context of the landed row 0x004CE550 (its preprocessor lines) and one explicit instantiation of the member from engine/CVectorMap.h
//   (LF23 cvmgen2; generated at aef4a587e3). No header is changed.
#define FABLE_RETAIL_CVECTORMAP_SORT
#define FABLE_RETAIL_CSUBTITLEDMESSAGE_PASS29
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_NAME_INLINE
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CDEFPOINTER_RELEASE_SELFDELETING_POINTEE
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_ORIGINAL_SCOPES_PASS22
#define FABLE_RETAIL_SUBTITLED_MESSAGE_PASS29
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_STRING_MEMTRACKING_PASS26
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CRESOURCE_SETRESOURCESIZE
#define FABLE_RETAIL_NGAMETEXT_GETPTEXTENTRY
#define FABLE_RETAIL_NGAMETEXT_DATABANK_GROUPTEXT
#define FABLE_RETAIL_NGAMETEXT_TEXTENTRY_READ_PASS26
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CDATAINPUTSTREAM_LOADGAME_PASS24
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAINPUTSTREAM_ORIGINAL_READ_SCOPE
#define FABLE_RETAIL_CARRAY_ORIGINAL_INDEX_VECTOR_CHAIN_PASS22
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_ONE_DECL
#define FABLE_RETAIL_CCHARSTRING_STARTSWITH
#define FABLE_RETAIL_CCHARSTRING_SUBSTRING
#define FABLE_RETAIL_CSTRINGPARSER
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CASOUNDMANAGER_BANKLOOKUP
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_CVECTORMAP_CTOR
#define FABLE_RETAIL_CVECTORMAP_INSERT
#define FABLE_RETAIL_CVECTORMAP_INSERT_KEYVALUE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CVECTORMAP_INSERT_VALUE_TYPE
#include "fable_string.h"
#include "engine/NGameText_CDataBank.h"
#include "engine/CStringParser.h"
#include "engine/CGlobalDef.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CASoundManager.h"
#include "engine/CVectorMap.h"
#include "engine/CSubtitledMessage.h"
#include "engine/CCRCSymbolMap.h"
#include "engine/CVectorMap.h"
template void CVectorMap<float, CSubtitledMessage::CCameraTag, CKeyPairCompareLess<float, CSubtitledMessage::CCameraTag> >::Sort();
