// public: __thiscall std::_List_base<struct std::pair<class CWideString, long>, class std::allocator<struct std::pair<class CWideString, long>>>::_List_base<struct std::pair<class CWideString, long>, cl
// Leaf: ??0?$_List_base@U?$pair@VCWideString@@J@std@@V?$allocator@U?$pair@VCWideString@@J@std@@@2@@std@@QAE@ABV?$allocator@U?$pair@VCWideString@@J@std@@@1@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005D84B6; RELOCATION_MATCH, and the COMDAT is identical (bytes, relocation names) to the caller's copy.
// Identity (LF22, LF22_TINST_A1; best evidence, one source): the retail caller 0x005CE0E6 (CTCInventoryStats::ConstructPersonalityList) binds this address under
//   exactly this spelling (census) and emits a pick-any copy of it that is byte-identical to this function; no PDB name
//   set lists this instance (descriptive_names basis one-source:caller-binding).
//   Was the stand-in spelling ?DoublyLinkedList_InitSentinelNode@@YIPAPAXPAPAXPAX1@Z.
// Model: the caller 0x005CE0E6's own declarations (its directives, forward declarations and type definitions, no function bodies) and one
//   explicit instantiation of the member (FZ2 template-instance generator, LF22 kit tool; generated at 6a7ea7844d).
#define FABLE_RETAIL_CACTIONPARAMSTATE_INLINE_DTOR
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#pragma optimize("s", on)
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_CONCAT_STRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CWIDESTRING_FORCEINLINE_EQ
#define FABLE_RETAIL_CWIDESTRING_NULLSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_BUILDINGTHING
#define FABLE_RETAIL_CTCINVENTORYSTATS
#define FABLE_RETAIL_CTCINVENTORYSTATS_PERSONALITY
#define FABLE_RETAIL_CTCINVENTORYSTATS_TIMESPENT
#define FABLE_RETAIL_CTCINVENTORYEXPERIENCE
#define FABLE_RETAIL_CTCINVENTORY
#define FABLE_RETAIL_CTCINVENTORY_QUICKACCESS
#define FABLE_RETAIL_CTCINVENTORYITEM
#define FABLE_RETAIL_CTCINVENTORYITEM_ISTROPHY
#define FABLE_RETAIL_CTCHEROSTATS
#define FABLE_RETAIL_CTCHEROSTATS_SERIALISE
#define FABLE_RETAIL_CTCHEROSTATS_PERSONALITY
#define FABLE_RETAIL_GFROUNDFLOATNEAR_GROUP_QUOTIENT
#define FABLE_RETAIL_CTCHEROSTATS_AGE
#define FABLE_RETAIL_CTCHEROSTATS_TROPHYWITNESSES
#define FABLE_RETAIL_CTCHEROMORPH_TATTOONAMES
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCHERO_TITLE
#define FABLE_RETAIL_CTCHERO_TITLEGUITEXT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_STLP_BITSET_TEST_DECL
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CMANAGER
#define FABLE_RETAIL_CMANAGER_STATICSLIDERBIDIRECTIONAL
#define FABLE_RETAIL_CRGBFLOATCOLOUR
#define FABLE_RETAIL_CCOUNTEDPOINTER_CALLED_CTOR
#define FABLE_RETAIL_CACTIONPARAMSTATE
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_TEXTBANK
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CGAMETIMEMANAGER
#define FABLE_RETAIL_COPINIONREACTIONMANAGER_HEROSTATS
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
enum EOpinion { OPINION_MORALITY, OPINION_RENOWN, OPINION_SCARINESS, OPINION_AGREEABLENESS, OPINION_ATTRACTIVENESS };
#include "engine/CTCInventoryStats.h"
#include "engine/CTCInventoryExperience.h"
#include "engine/CTCInventory.h"
#include "engine/CTCInventoryItem.h"
#include "engine/CTCHeroStats.h"
#include "engine/CTCHeroMorph.h"
#include "engine/CTCHero.h"
#include "engine/C2DCoordI.h"
#include "engine/CRGBFloatColour.h"
#include "engine/NUISystem_CManager.h"
#include "engine/NUISystem_CAction.h"
#include "engine/NUISystem_CActionParamState.h"
#include "engine/CCountedPointer.h"
#include "engine/CMainGameComponent.h"
#include "engine/NGameText_CDataBank.h"
#include "engine/CWorld.h"
#include "engine/CGameTimeManager.h"
#include "engine/COpinionReactionManager.h"
#include "engine/GFFloatToLongNear.h"
#include "engine/GFFloatToLongFloor.h"
#include "engine/GFPackFloat.h"
using NUISystem::CComponent;
using NUISystem::CAction;
using NUISystem::CActionParamState;
CWideString FABLE_FASTCALL operator+(const CWideString& left, const CWideString& right);
CWideString FABLE_FASTCALL operator+(const CWideString& left, const unsigned short* right);
CWideString FABLE_FASTCALL GFIntToWideString(long value);
CWideString FABLE_FASTCALL GFFloatToWideString(double value);
namespace NGameText {
bool FABLE_FASTCALL ConstructString(CWideString& text, const std::vector<CWideString>& arguments);
}
template  std::_List_base<std::pair<CWideString, long>, std::allocator<std::pair<CWideString, long> > >::_List_base<std::pair<CWideString, long>, std::allocator<std::pair<CWideString, long> > >(std::allocator<std::pair<CWideString, long> > const &);
