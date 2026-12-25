// CAIStateGroup_JackOfBladesStage1::CAIStateGroup_JackOfBladesStage1() -- construct the state group and its two tracked things.
// Flags: /Os
// Leaf: ??0CAIStateGroup_JackOfBladesStage1@@QAE@XZ
// Identity: proven; own RTTI 0128D6B4 and exact PDB default ctor; original CAIStateGroup_JackOfBladesBase chain; tracked members PObstruction/PShieldThing and own template vtables; Stage1 member donor92/100->retail84/92 after two base vectors shrink8.
// Layout: generated state-group headers flatten CBaseClass polymorphism and tracked members, so local original inheritance and typed members retain real virtual construction. Base20 unchanged; Jack base76 after vector contraction, unaccessed base tail modeled as an external-constructor prefix. Stage1 primitives intentionally uninitialized. No CThing/creature object fields or sizes used.
// NF469 (r467a, ruling r469a): retail's ~CAIStateGroupBase is the implicit one, kept once at 0x008FD288 (Ego_r / FableWin flag it
//   compiler-generated). This local model's implicit copy was not retail's (a lone jmp ~CBaseClass: the model gives Name (+0x0C) no destructor), so the destructor is declared here and the
//   object references 0x008FD288's ??1CAIStateGroupBase@@UAE@XZ like the 640 landed local models; the row's own bytes are unchanged.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CAISTATEGROUP_JACKOFBLADESBASE
#define FABLE_RETAIL_JACK_SETUPARENA_PASS23
#define FABLE_RETAIL_JACK_STAGE1_UPDATE
#define FABLE_RETAIL_JACK_STAGE1_ONACTIVATE
#define FABLE_RETAIL_JACK_STAGE1_ISRUNNABLE
#define FABLE_RETAIL_CAISTATEGROUP_JACKOFBLADESSTAGE1_ALLOC_DECLS
class CThing; class CWorld; class CThingAICreature; class C3DVector; class CThingCreatureBase;
#include "engine/CAIStateGroup_JackOfBladesStage1.h"

CAIStateGroup_JackOfBladesStage1::CAIStateGroup_JackOfBladesStage1()
{
}
