// CTCHeroOpinionDeedLog::~CTCHeroOpinionDeedLog() -- delete every COpinionDeed held in OpinionDeedMap, then the members die in reverse order (DeedReactions' animation strings, VillageForCrimes, the witness-search list, the deed map) and ~CTCBase runs
// Leaf: ??1CTCHeroOpinionDeedLog@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x006C5D70, 284 bytes, thiscall, no frame; ends `jmp ~CTCBase` (0x00686830).
// Identity (proven): the first store is vtable 0x0125EA44 (RTTI .?AVCTCHeroOpinionDeedLog@@ : CTCBase : CBaseClassNonCopyable :
//   CBaseClass), the sole caller is that vtable's slot-0 ??_G 0x006C9C30 (call, `test [esp+8],1`, operator delete), and Ego_r.pdb
//   has ??1CTCHeroOpinionDeedLog@@UAE@XZ (user-declared: the store stays). The member walk is Ego_r's CTCHeroOpinionDeedLog at
//   STLport sizes (Ego_r is Dinkumware: map 16 -> 12, list 12 -> 4, so DeedReactions 0xF4 -> 0xE8, 92 x 0x90 ending at 0x34A8 =
//   Ego_r sizeof 0x34B4 - 0xC): COpinionDeed::PTarget +0x18, CWitnessesSearchingDeed::Recipient at node +0x10 (data +8),
//   COpinionDeedReaction::Animations = CCharString[18] at +0. The catalog label LTextTreeWalkThrough_Destructor is propagated.
// Callees: ~CBaseIntelligentPointer 0x00A01C10 (virtual, called directly by the implicit ~CIntelligentPointer<T>), operator
//   delete 0x00BFE9BC, `vector destructor iterator' 0x00401400 (??_I, the implicit ~COpinionDeedReaction per element, with
//   ~CCharString 0x0099EAE0), the map's _Rb_tree::_M_erase 0x006C4F80 (out of line, stl/_tree.c), free 0x00BFEA14 (STLport
//   node allocator), ~CTCBase 0x00686830.
// Shape: the body is only `delete it->second` over the map; end() is held in a local before the loop (retail keeps the header
//   in ebp across the deletes; `it != OpinionDeedMap.end()` reloads it each pass, 300v284). _Rb_global::_M_increment expands
//   inline from the real stl/_tree.c text; STLport ~_List_base (clear inline, free per node) and ~_Rb_tree (clear: _M_erase +
//   header reset, then header free) are the real 4.6 text, as chunk 664's ~CNavigatorAStar.
// Classes: engine/CTCHeroOpinionDeedLog.h, COpinionDeed.h, COpinionDeedReaction.h and the shared STLport headers (account C, 2026-12-27), with the switches of the
//   constructor 0x006C5A80. The class table 0x0125EA44 comes out with all 28 slots. The tree's _M_erase stays a call, as in Fable.exe (0x006C5E5B).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCHEROOPINIONDEEDLOG
#define FABLE_RETAIL_CTCHEROOPINIONDEEDLOG_DEEDS
#define FABLE_RETAIL_CTCHEROOPINIONDEEDLOG_COMPLETE
#define FABLE_RETAIL_CTCHEROOPINIONDEEDLOG_DEEDREACTIONS
#define FABLE_RETAIL_CTCHEROOPINIONDEEDLOG_VSLOTS
#define FABLE_RETAIL_CTCHEROOPINIONDEEDLOG_ONSERIALISE
#define FABLE_RETAIL_CTCHEROOPINIONDEEDLOG_CTOR_PASS27
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_MERASE_NOINLINE
#define FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27   // the copy of the tree step function as at 0x004292C0
#include "fable_string.h"
#include "engine/CThing.h"
#include "stlport/fable_map.h"
#include "engine/EOpinionAttitudeType.h"
#include "engine/COpinionDeed.h"
#include "engine/COpinionDeedReaction.h"
#include "engine/CTCHeroOpinionDeedLog.h"

CTCHeroOpinionDeedLog::~CTCHeroOpinionDeedLog()
{
    std::map<long, COpinionDeed*>::iterator end = OpinionDeedMap.end();
    for (std::map<long, COpinionDeed*>::iterator it = OpinionDeedMap.begin(); it != end; ++it)
        delete it->second;
}
