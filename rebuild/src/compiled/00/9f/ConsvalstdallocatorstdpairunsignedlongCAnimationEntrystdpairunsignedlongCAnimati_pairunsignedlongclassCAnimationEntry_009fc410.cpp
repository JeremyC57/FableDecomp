// CResourceBank::ProcessLoadingQueue(use_time_limit, end_time) -- hands the call to the bank's loading queue
// Leaf: ?ProcessLoadingQueue@CResourceBank@@QAEX_NN@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x009FC410, `ret 0Ch`.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callee: CResourceList::ProcessLoadingQueue 0x009FC250.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCELIST_PROCESSLOADINGQUEUE
#include "engine/CResourceBank.h"

void CResourceBank::ProcessLoadingQueue(bool use_time_limit, double end_time)
{
    LoadingQueue.ProcessLoadingQueue(use_time_limit, end_time);
}
