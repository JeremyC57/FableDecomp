// NScript::CV_HauntedHouseScript::CM_UndeadHere::Init() -- clear Counter
// Leaf: ?Init@CM_UndeadHere@CV_HauntedHouseScript@NScript@@EAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00E95740, 8 bytes.
// Name: slot 2 of the class table 0x012ECCBC, whose slot 0 is the deleting destructor 0x00E95750 and slot 1 Main 0x00E95770; FableWin.pdb lists the private virtual function. Counter +0x1C (Ego_r.pdb).
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CENTITYSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CV_HAUNTEDHOUSE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CV_HAUNTEDHOUSE_DECLS
#define FABLE_RETAIL_CM_UNDEADHERE_MAIN
#define FABLE_RETAIL_CM_QUESTCONTROL_MAIN_PASS26
#define FABLE_RETAIL_CHHUNDEAD_MEMBERS
#define FABLE_RETAIL_CM_HEROINSIDEHOUSE_MEMBERS
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CV_HauntedHouseScript.h"

void NScript::CV_HauntedHouseScript::CM_UndeadHere::Init()
{
    Counter = 0;
}
