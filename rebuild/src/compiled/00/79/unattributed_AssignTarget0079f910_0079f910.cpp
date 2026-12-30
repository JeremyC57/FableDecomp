// CTCWillLightning::SetTargetOverride(CThing&) -- sets PTargetOverride (+0x88) to the target through a temporary CIntelligentPointer<CThing>
// Leaf: ?SetTargetOverride@CTCWillLightning@@QAEXAAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0079F910, oracle length 74 bytes.
// The temporary (class table 0x01238C6C) is made with the inlined constructor (base constructor 0x00A01B10, SetPItem 0x00A01B90), its item is
// read back with GetPItem 0x00A01B50 into the member, and it is destroyed with 0x00A01C10.
// Name and signature: Ego_r.pdb and FableWin.pdb. The class and its member come from the shared header.
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTCWILLLIGHTNING_CLASS
#define FABLE_RETAIL_CTCWILLLIGHTNING_SETTARGETOVERRIDE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThing.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CTCWillLightning.h"

void CTCWillLightning::SetTargetOverride(CThing& target)
{
    PTargetOverride = &target;
}
