// NCreatureMode::CModeSitChairSleeping::CModeSitChairSleeping(CThing& thing) -- Initialise the sitting mode and its two animation groups.
// Leaf: ??0CModeSitChairSleeping@NCreatureMode@@QAE@AAVCThing@@@Z
// Identity: retail RTTI01292398 proves owner; strings and CModeSitBase008d7ca0/SetGroups0073e040 prove construction.
// Layout: no active mode/filter/string shared headers exist. CModeSitBase is44bytes; Filter+44 is CAnimFilterOf2Groups20bytes. PDB fields and retail ctor stores agree.
class CThing;
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CANIMFILTERBASE_SIZE_PASS27   // the base deleting destructor 0x0041CCE4 is compiled for size
#define FABLE_RETAIL_CANIMFILTEROF2GROUPS_CTOR_BODY
#include "engine/CAnimFilterOf2Groups.h"
namespace NCreatureMode {
class CModeSitBase {public:virtual ~CModeSitBase();unsigned char BaseState[40];CModeSitBase(CThing&);};
class CModeSitChairSleeping:public CModeSitBase {public:CAnimFilterOf2Groups Filter;CModeSitChairSleeping(CThing&);};
CModeSitChairSleeping::CModeSitChairSleeping(CThing& thing):CModeSitBase(thing),Filter("SIT_CHAIR","SIT_CHAIR_SLEEPING"){}
}