// CAIStateGroup_MinionKidGroupTag::IsStillValid() const  @ 0x00934100 -- the tag group still has a tagger
// Leaf: ?IsStillValid@CAIStateGroup_MinionKidGroupTag@@UBE_NXZ
// disasm:
//   mov ecx,[ecx+0x18]; test ecx,ecx; je false; call 0x8138e0;
//   test eax,eax; je false; mov eax,1; ret; false: xor eax,eax; ret
// Respell (agent BEH60, 2026-12-07): was ?IsStillValid@CAIStateGroup_MinionKidGroupTag_Methods@@QAEHXZ (made-up stand-in class, int); the PDB spelling
//   (Ego_r + FableWin) ?IsStillValid@CAIStateGroup_MinionKidGroupTag@@UBE_NXZ at retail vftable 0x0128B35C slot 5. The row moves from the flat header
//   to its retail branch (FABLE_RETAIL_CAISTATEGROUP_MINIONKIDGROUPTAG over the polymorphic CAIStateGroupBase with _MEMBERS) and the add-only opt-in
//   FABLE_RETAIL_CAISTATEGROUP_MINIONKIDGROUPTAG_VIRTUAL_MODEL (public virtual const IsStillValid).
// Shape: the int-valued `&&` returned directly (mov eax,1 / xor eax,eax), as the landed 0x00931200 / 0x00692EC0; an if / return true form gives mov al,1.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUP_MINIONKIDGROUPTAG
#define FABLE_RETAIL_CAISTATEGROUP_MINIONKIDGROUPTAG_ONREPLACE
#define FABLE_RETAIL_CAISTATEGROUP_MINIONKIDGROUPTAG_VIRTUAL_MODEL
#include "engine/CAIStateGroup_MinionKidGroupTag.h"
class CTCCreatureGroupTag { public:
    int CheckValid();    // __thiscall @ 0x8138e0, ecx=this
};

bool CAIStateGroup_MinionKidGroupTag::IsStillValid() const
{
    return PTCGroupTag && PTCGroupTag->CheckValid();
}
