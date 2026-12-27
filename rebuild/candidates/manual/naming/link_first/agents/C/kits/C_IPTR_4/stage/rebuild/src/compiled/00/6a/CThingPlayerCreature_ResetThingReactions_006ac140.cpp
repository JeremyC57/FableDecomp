// Leaf: ?ResetThingReactions@CThingPlayerCreature@@IAEXXZ
// CThingPlayerCreature::ResetThingReactions() -- collect every leaf thing of the search tools' list, clear the intelligent pointer each one keeps at +0xf4, then free the temporary list
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006AC140, length 182 bytes (192 with padding).
// Callees: malloc @ 0x00BFEA0E / free @ 0x00BFEA14 (the STLport list nodes), CThing::GetThingSearchTools @ 0x004C7A50
// (`mov ecx,[0x013B8A1C] ; jmp 0x0051E490`; manifest label "_Cons_val<...>" is propagated),
// CThingSearchTools::GetAllLeafThings<CThing, list<CThing*>, CThingFilter_None> @ 0x006AE830 (manifest: the vector
// instantiation, but the body appends 12-byte list nodes), CBaseIntelligentPointer ctor @ 0x00A01B10, SetPItem
// @ 0x00A01B90, GetPItem @ 0x00A01B50, dtor @ 0x00A01C10. CIntelligentPointer<CThingCreatureBase> vtable 0x0123E7D8.
// Shape: the STLport list built in a local node then stored; CThingCreatureBase::ClearAttackedByCreature (0x006691C0, expanded) per
// element: PLastAttackedByCreature = 0 through a CIntelligentPointer<CThingCreatureBase> temporary; the inline STLport clear and node
// free at the end.
#define FABLE_RETAIL_TARGET_CREATURE_POINTER_OWNER_PASS32
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_MANAGERACCESS
#define FABLE_RETAIL_CTHING_SCANINCLUSION_ISALIVE
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_ATTACKEDBY
#define FABLE_RETAIL_CTHINGCREATUREBASE_CLEARATTACKEDBY_BODY
extern "C" void* __cdecl malloc(unsigned int size);         // 0x00BFEA0E
extern "C" void __cdecl free(void* p);                      // 0x00BFEA14

#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE_RESETTHINGREACTIONS
#include "engine/CThingPlayerCreature.h"

struct SThingNode {                                         // STLport list<CThing*> node, 12 bytes
    SThingNode* _M_next;
    SThingNode* _M_prev;
    CThing*     _M_data;
};
struct CThingList {                                         // STLport list<CThing*>: the head node pointer
    SThingNode* _M_node;
    CThingList()
    {
        SThingNode* node = (SThingNode*)malloc(sizeof(SThingNode));
        node->_M_next = node;
        node->_M_prev = node;
        _M_node = node;
    }
    ~CThingList()
    {
        clear();
        free(_M_node);
    }
    void clear()
    {
        SThingNode* cur = _M_node->_M_next;
        while (cur != _M_node) {
            SThingNode* tmp = cur;
            cur = cur->_M_next;
            free(tmp);
        }
        _M_node->_M_next = _M_node;
        _M_node->_M_prev = _M_node;
    }
};

class CThingFilter_None { public: CThingFilter_None() { } };
class CThingSearchTools { public:
    CThingList* GetThingList(long type);                    // 0x0049C780
    void GetAllLeafThings(const CThingFilter_None& filter, CThingList& out);   // 0x006AE830
};

#pragma auto_inline(off)
void CThingSearchTools::GetAllLeafThings(const CThingFilter_None&, CThingList& out)   // 0x006AE830 (the real body)
{
    CThingList* all = GetThingList(1);
    for (SThingNode* n = all->_M_node->_M_next; n != all->_M_node; n = n->_M_next) {
        CThing* thing = n->_M_data;
        if (thing->IsIncludedInThingScans()) {
            SThingNode* pos = out._M_node;
            SThingNode* node = (SThingNode*)malloc(sizeof(SThingNode));
            new (&node->_M_data) CThing*(thing);
            SThingNode* prev = pos->_M_prev;
            node->_M_next = pos;
            node->_M_prev = prev;
            prev->_M_next = node;
            pos->_M_prev = node;
        }
    }
}
#pragma auto_inline(on)

void CThingPlayerCreature::ResetThingReactions()
{
    CThingList things;
    GetThingSearchTools().GetAllLeafThings(CThingFilter_None(), things);
    for (SThingNode* node = things._M_node->_M_next; node != things._M_node; node = node->_M_next) {
        CThingCreatureBase* creature = static_cast<CThingCreatureBase*>(node->_M_data);
        creature->ClearAttackedByCreature();
    }
}