#include "rebuild_abi.h"

// ~CGlobalDef (0x00458a4f): destroy embedded sub-objects at fixed offsets,
// Leaf: @CGlobalDef_dtor@4
// then tail-call the base-class destructor. Modeled instruction-for-instruction:
// each member dtor is a this-only member (free __fastcall), and the final base
// dtor is a tail jump.

// Layout: CParentDefClassBase is the retail def chain from the shared headers (FABLE_RETAIL_DEF_CLASS_BASE opt-in:
//   vtable 0x01230CBC, 0x39 bytes packed; ctor 0x00430370, ~CParentDefClassBase 0x00430300, copy 0x0046EE98,
//   operator= 0x00431ED0).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#include "fable_string.h"
#include "engine/CParentDefClassBase.h"
#include "engine/NSpeechGainManager.h"
#include "stlport/fable_map.h"
class CGlobalDef;
typedef std::vector<NSpeechGainManager::CDialogueLayerDef> CDialogueLayerVector;   // ~vector 0x0045322C
typedef std::vector<CCharString> CStringVector;                                      // ~vector 0x00414EA0
typedef std::pair<const long, CCharString> CLongStringPair;
typedef std::_Rb_tree<long, CLongStringPair, std::_Select1st<CLongStringPair>, std::less<long>, std::allocator<CLongStringPair> > CLongStringTree;   // ~_Rb_tree 0x004543AF

// Member sub-object destructors (distinct callees).
// ~CCharString 0x0099EAE0 for +0xAC, +0x98, +0x94, +0x90

// Base-class destructor (tail-called).

extern "C" void __fastcall CGlobalDef_dtor(CGlobalDef* thisptr)
{
    unsigned char* esi = reinterpret_cast<unsigned char*>(thisptr);

    ((CDialogueLayerVector*)(esi + 0x10c))->CDialogueLayerVector::~vector();
    ((CStringVector*)(esi + 0x100))->CStringVector::~vector();
    ((CLongStringTree*)(esi + 0xf4))->~CLongStringTree();          // ConversationCameras
    ((CCharString*)(esi + 0xac))->~CCharString();
    ((CCharString*)(esi + 0x98))->~CCharString();
    ((CCharString*)(esi + 0x94))->~CCharString();
    ((CCharString*)(esi + 0x90))->~CCharString();

    // mov ecx, esi ; jmp base_dtor  (tail call)
    ((CParentDefClassBase*)(esi))->CParentDefClassBase::~CParentDefClassBase();
}