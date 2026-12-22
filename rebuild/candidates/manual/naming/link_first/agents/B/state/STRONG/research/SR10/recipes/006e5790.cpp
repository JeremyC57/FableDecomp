// CScriptConversation::AddPersonToConversation(CThing& person) -- append an intelligent pointer to the person unless the conversation already holds one
// Retail: Fable.exe (TLC, VC7.1) @ 0x006E5790, 100 bytes (112 with padding).
// Leaf: AddPersonToConversation
// Label correction: the catalog "CConversation::AddPersonToConversation" (forge-autoname) has the wrong class and parameter.
// Ego_r.pdb names `?AddPersonToConversation@CScriptConversation@@QAEXAAVCThing@@@Z` (the person by reference), and the
// PDB CScriptConversation keeps PeopleInConversation (vector<CIntelligentPointer<CThing>>) at +8, as retail does.
// Layout: the shared engine/CScriptConversation.h gives PeopleInConversation the PDB's 16-byte Dinkumware vector. Retail's
// is the 12-byte STLport one: its push_back 0x004AD520 tests [this+4] (finish) against [this+8] (end of storage), and
// this function passes `lea edi,[ecx+8]` as that `this`. So the class is modelled locally up to the vector.
// Callees: SGI/STLport __find(first, last, CThing* const&, const random_access_iterator_tag&) 0x006E66E0
//          (/Gr __fastcall, unrolled by four over 8-byte elements), CBaseIntelligentPointer::CBaseIntelligentPointer
//          0x00A01B10, ::SetPItem 0x00A01B90, ::~CBaseIntelligentPointer 0x00A01C10, the people vector's
//          push_back(const CIntelligentPointer<CThing>&) 0x004AD520. CIntelligentPointer<CThing> vtable 0x01238C6C.
//
// Shape: end() is read once into a local before the find and compared with its result. `&person` is an rvalue, so
// binding it to find's `CThing* const&` makes a temporary. VC7.1 homes that temporary in the reference argument's own
// slot: it stores ebx back to [esp+20h], and the empty iterator tag shares the slot. This needs __find and push_back as
// same-TU noinline stand-ins (both take addresses by const reference) that forward to the retail addresses. Without
// them the tag gets its own frame word. The pushed element is a temporary CIntelligentPointer built as in the landed
// CThingGameObject::OnCreate (base constructor, derived vtable, SetPItem), destroyed through the base.
// Name fix (agentNF23): SetPItem takes the PDB CBaseObject* (Ego_r.pdb / FableWin.pdb ?SetPItem@CBaseIntelligentPointer@@QAEXPAVCBaseObject@@@Z, 0x00A01B90); the argument is cast to CBaseObject* as CIntelligentPointer<T>::SetPointer does.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_ITEM_EQ
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_FIND_RANDOM_DISPATCH
#define FABLE_RETAIL_STLP_FIND_NOINLINE_BODY
#define FABLE_RETAIL_STLP_VECTOR_PUSHBACK_OUTOFLINE
class CBaseObject { };   // empty: the local CThing model below keeps its layout
class CThing : public CBaseObject { };

#include "fable_compiler.h"
#include "stlport/fable_containers.h"
#include "engine/CIntelligentPointer.h"


#include "stlport/fable_algorithm.h"



class CScriptConversationManager;

class CScriptConversation { public:
    CScriptConversationManager* Manager;            // +0x00
    long                        ConversationIndex;  // +0x04
    std::vector<CIntelligentPointer<CThing> >               PeopleInConversation;   // +0x08 (retail STLport, 12 bytes)
    void AddPersonToConversation(CThing& person);
};

void CScriptConversation::AddPersonToConversation(CThing& person)
{
    CIntelligentPointer<CThing>* end = PeopleInConversation.end();
    if (std::find(PeopleInConversation.begin(), end, &person) == end)
        PeopleInConversation.push_back(CIntelligentPointer<CThing>(&person));
}