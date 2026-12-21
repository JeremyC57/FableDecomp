// public: __thiscall std::_Rb_tree<class CDateAndTime, struct std::pair<class CDateAndTime const, class CWideString>, struct std::_Select1st<struct std::pair<class CDateAndTime const, class CWideString>
// Leaf: ??1?$_Rb_tree@VCDateAndTime@@U?$pair@$$CBVCDateAndTime@@VCWideString@@@std@@U?$_Select1st@U?$pair@$$CBVCDateAndTime@@VCWideString@@@std@@@3@U?$less@VCDateAndTime@@@3@V?$allocator@U?$pair@$$CBVCDateAndTime@@VCWideString@@@std@@@3@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005940D5; RELOCATION_MATCH, and the COMDAT is identical (bytes, relocation names) to the caller's copy.
// Identity (LF22, LF22_TINST_A1; best evidence, one source): the retail caller 0x0058F9BC (CTCInventory::OpenPCPhotojournal) binds this address under
//   exactly this spelling (census) and emits a pick-any copy of it that is byte-identical to this function; no PDB name
//   set lists this instance (descriptive_names basis one-source:caller-binding).
//   Was the stand-in spelling ?OnReadFinished_15@@YIXPAUCActiveFile@@@Z.
// Model: the caller 0x0058F9BC's own declarations (its directives, forward declarations and type definitions, no function bodies) and one
//   explicit instantiation of the member (FZ2 template-instance generator, LF22 kit tool; generated at 6a7ea7844d).
#pragma optimize("s", on)
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORY
#define FABLE_RETAIL_CTCINVENTORY_OPTIONSMENU
#define FABLE_RETAIL_CTCINVENTORY_OPENPC
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_REVERSE
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_MAP_REVERSE
#define FABLE_RETAIL_CCOUNTEDPOINTER_CALLED_CTOR
#define FABLE_RETAIL_CAFILE
#define FABLE_RETAIL_CAFILE_SCANNEXTFILE
#define FABLE_RETAIL_CAFILE_MODIFIEDTIME
#define FABLE_RETAIL_CAFILE_SPLITPATH_WIDE
#define FABLE_RETAIL_CDATEANDTIME_LESS
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CUSERPROFILEMANAGER_PROFILENAME_MEMBER
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "engine/CDateAndTime.h"
#include "engine/CAFile.h"
#include "engine/CUserProfileManager.h"
#include "engine/CTCInventory.h"
#include "engine/NUISystem_CManager.h"
#include "engine/NUISystem_CComponent.h"
#include "engine/NUISystem_CList.h"
#include "engine/NUISystem_CText.h"
#include "engine/NUISystem_CSprite.h"
#include "engine/NUISystem_CAction.h"
#include "engine/NUISystem_CActionParamString.h"
#include "engine/NUISystem_EActionType.h"
#include "engine/NUISystem_CUIState.h"
#include "engine/CCountedPointer.h"
using NUISystem::CComponent;
using NUISystem::CAction;
CWideString __fastcall GetValidProfileName(const CWideString& name);
namespace NResourceDirectoryNames {
CWideString __fastcall GetPhotojournalDir();
}
template  std::_Rb_tree<CDateAndTime, std::pair<CDateAndTime const, CWideString>, std::_Select1st<std::pair<CDateAndTime const, CWideString> >, std::less<CDateAndTime>, std::allocator<std::pair<CDateAndTime const, CWideString> > >::~_Rb_tree<CDateAndTime, std::pair<CDateAndTime const, CWideString>, std::_Select1st<std::pair<CDateAndTime const, CWideString> >, std::less<CDateAndTime>, std::allocator<std::pair<CDateAndTime const, CWideString> > >();
