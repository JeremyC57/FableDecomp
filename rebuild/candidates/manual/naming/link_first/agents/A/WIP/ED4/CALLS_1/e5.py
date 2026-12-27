import os,sys; sys.path.insert(0,os.environ['L']+'/tools'); from edlib import *
D='''#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCVILLAGE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTCVILLAGE_CLEAROUTINVALIDTASKS
'''
for a,c,o,rm in (('0066106d','Torch','4C','006603A0'),('0066107f','Horn','50','006603DD'),('00661091','Patrol','54','0066041A'),('006610a3','PickCrops','58','00660457'),('006610b5','SecuritySweep','5C','00660494')):
    T='CVillageTask'+c; n='V%s@@'%T
    wr(path(a),'''// CTCVillage::ClearOutInvalidTasks<%s>(std::list<CCountedPointer<%s> >&) const -- remove the tasks of one list whose IsValid() is false
// Leaf: ??$ClearOutInvalidTasks@%s@CTCVillage@@ABEXAAV?$list@V?$CCountedPointer@%s@@V?$allocator@V?$CCountedPointer@%s@@@std@@@std@@@Z
// Retail: Fable.exe @ 0x%s, 18 bytes, `ret 4`; the village in ecx is not used. The name is FableWin.pdb's. The only caller is
//   CTCVillage::ClearOutInvalidTasks() 0x0065BE32, which passes this list's member (+0x%s); the callee is that list's remove_if 0x%s.
// Was the made-up `__stdcall` InvokeOnSelf_%s. The empty predicate is passed by value: VC7.1 pushes the word of the
//   dead argument slot. It is a named object: a temporary `CIsNotValid<T>()` would be zeroed first.
#pragma optimize("s", on)
%s#define FABLE_RETAIL_STLP_LIST_REMOVE_IF_OUTOFLINE
#include "engine/CTCVillage.h"

class %s;
template <class T> class CIsNotValid { public: bool operator()(const CCountedPointer<T>& task) const; };   // the predicate of remove_if (Ego_r.pdb)

template<class T> void CTCVillage::ClearOutInvalidTasks(std::list<CCountedPointer<T> >& tasks) const
{
    CIsNotValid<T> is_not_valid;
    tasks.remove_if(is_not_valid);
}
template void CTCVillage::ClearOutInvalidTasks<%s>(std::list<CCountedPointer<%s> >& tasks) const;
'''%(T,T,n,n,n,a.upper(),o,rm,rm.lower(),D,T,T,T),'\n')
wr(path('0065be32'),'''// CTCVillage::ClearOutInvalidTasks() -- remove the invalid tasks of five task lists
// Leaf: ?ClearOutInvalidTasks@CTCVillage@@AAEXXZ
// Retail: Fable.exe @ 0x0065BE32, 58 bytes; the name is in Ego_r.pdb and FableWin.pdb. Called by CTCVillage::FrameUpdate 0x0065C781.
// Callees: ClearOutInvalidTasks<T> 0x0066106D (TorchTasks +0x4C), 0x0066107F (HornTasks +0x50), 0x00661091 (PatrolTasks +0x54), 0x006610A3
//   (CropTasks +0x58), 0x006610B5 (SecuritySweepTasks +0x5C); declared only here. Was the made-up CGuiControlComboBox_0065be32::ReleaseMembers.
#pragma optimize("s", on)
%s#include "engine/CTCVillage.h"

void CTCVillage::ClearOutInvalidTasks()
{
    ClearOutInvalidTasks(TorchTasks);
    ClearOutInvalidTasks(HornTasks);
    ClearOutInvalidTasks(PatrolTasks);
    ClearOutInvalidTasks(CropTasks);
    ClearOutInvalidTasks(SecuritySweepTasks);
}
'''%D,'\n')
ed('0065c781',('    void ReleaseInvalidTasks();                 // 0x0065BE32\n','    private:\n    void ClearOutInvalidTasks();                // 0x0065BE32\n    public:\n'),('ReleaseInvalidTasks','ClearOutInvalidTasks'))
