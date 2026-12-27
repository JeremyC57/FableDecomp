// CTCVillage::ClearOutInvalidTasks() -- remove the invalid tasks of five task lists
// Leaf: ?ClearOutInvalidTasks@CTCVillage@@AAEXXZ
// Retail: Fable.exe @ 0x0065BE32, 58 bytes; the name is in Ego_r.pdb and FableWin.pdb. Called by CTCVillage::FrameUpdate 0x0065C781.
// Callees: ClearOutInvalidTasks<T> 0x0066106D (TorchTasks +0x4C), 0x0066107F (HornTasks +0x50), 0x00661091 (PatrolTasks +0x54), 0x006610A3
//   (CropTasks +0x58), 0x006610B5 (SecuritySweepTasks +0x5C); declared only here. Was the made-up CGuiControlComboBox_0065be32::ReleaseMembers.
#pragma optimize("s", on)
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCVILLAGE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTCVILLAGE_CLEAROUTINVALIDTASKS
#include "engine/CTCVillage.h"

void CTCVillage::ClearOutInvalidTasks()
{
    ClearOutInvalidTasks(TorchTasks);
    ClearOutInvalidTasks(HornTasks);
    ClearOutInvalidTasks(PatrolTasks);
    ClearOutInvalidTasks(CropTasks);
    ClearOutInvalidTasks(SecuritySweepTasks);
}
