# gen_v.py: texts of the village task rows on the shared headers
import re,os
X='SCRATCH/lanes/CB3/ne1/'
T={'Torch':'0065DA52','Horn':'0065DB2A','Patrol':'0065DB43','PickCrops':'0065DB5C','SecuritySweep':'0065DB75','CarryCrate':'0065DB8E'}
def st(r):return open(X+'st/src/%s.cpp'%r).read()
def leaf(r):return re.search(r'^// Leaf: *(\S+)',st(r),re.M)[1]
def task(r):return re.search(r'CVillageTask(Torch|Horn|Patrol|PickCrops|SecuritySweep|CarryCrate)@',leaf(r))[1]
def cls(t):return 'CVillageTask'+t
def LI(t):return 'std::list<CCountedPointer<CVillageTask%s> >'%t
B='''#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA_DECL_ONLY   // the destructor is { ReleaseData(); } inline, ReleaseData is called
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CINTELLIGENTPOINTER
'''
V='''#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCVILLAGE
'''
def ext(t):return ""
def task_h(t):return '#define FABLE_RETAIL_CVILLAGETASK%s\n#include "engine/CVillageTask%s.h"\n'%(t.upper(),t)
W={}
CALL={'Torch':('0065F9E0','00660AE2','+0x4C','TorchTasks'),'Horn':('0065FA0A','00660B5D','+0x50','HornTasks'),'Patrol':('0065FA34','00660BD8','+0x54','PatrolTasks'),'PickCrops':('0065FA5E','00660C53','+0x58','CropTasks'),'SecuritySweep':('0065FA88','00660CCE','+0x5C','SecuritySweepTasks'),'CarryCrate':('0065FAB2','00660D49','+0x60','CrateTasks')}
for r in '0065ead6 0065eb30 0065eb8a 0065ebe4 0065ec3e 0065ec98'.split():
    t=task(r);f,c,o,m=CALL[t]
    W[r]='''// std::__find_if<list<CCountedPointer<CVillageTask%s> >::iterator, CIsTask>(first, last, pred, const input_iterator_tag&) -- STLport 4.6: the first task the predicate accepts, or last
// Leaf: %s
// Retail: Fable.exe (TLC, VC7.1) @ 0x%s, 90 bytes, __fastcall `ret 0Ch` (hidden result pointer in ecx, the tag reference in edx, both iterators and
//   the 4-byte CIsTask by value on the stack); size TU with an ebp frame.
// Identity: its only caller is the find_if 0x%s, called only by CTCVillage::RemoveThingFromTask<CVillageTask%s> 0x%s, which works on
//   CTCVillage::%s (retail %s).
// Callees: CCountedPointer<CVillageTaskBase>'s converting copy from CCountedPointer<CVillageTask%s> 0x%s (the argument of CIsTask's operator()),
//   CCountedPointer<CVillageTaskBase>::ReleaseData 0x0065DA6B (its inline destructor).
// Shape: `while (first != last && !pred(*first)) ++first;`: the converted temporary lives only in the right operand of `&&`, hence the flag at [ebp-4].
'''%(t,leaf(r),r.upper(),f,t,c,m,o,t,T[t])+B+'''#define FABLE_RETAIL_STLP_FIND_IF_INPUT
#define FABLE_RETAIL_STLP_LIST
#include "engine/CIsTask.h"
'''+task_h(t)+'''#include "stlport/fable_algorithm.h"
'''+ext(t)+'''#pragma optimize("s", on)
template %s::iterator FABLE_FASTCALL std::__find_if(%s::iterator, %s::iterator, CIsTask, const std::input_iterator_tag&);
'''%(LI(t),LI(t),LI(t))
for r in '00660141 0066016b 00660195'.split():
    t=task(r);h=st(r);rt=re.search(r'dtor|0x0065D5\w\w|0x0065D6\w\w',h)
    rel=re.search(r'~CCountedPointer\(\) (0x[0-9A-F]{8})',h)[1];call=re.search(r'evidence: its callers are ([^;]*?);',h.replace('\n//  ',' '))
    W[r]='''// std::list<CCountedPointer<CVillageTask%s> >::erase(iterator position) -- STLport 4.6 single-node erase: unlink the node, release its counted pointer, free the node and return the iterator to the following node
// Leaf: %s
// Retail: Fable.exe (TLC, VC7.1) @ 0x%s, 42 bytes, thiscall, `ret 8` (hidden iterator result and the iterator by value); size TU.
// Name: FableWin.pdb has this list's erase; the retail iterator is STLport's _List_iterator<T, _Nonconst_traits<T> >.
// Callees: CCountedPointer<CVillageTask%s>::ReleaseData %s (the element's inline destructor), free 0x00BFEA14.
'''%(t,leaf(r),r.upper(),t,rel)+B+'''#define FABLE_RETAIL_STLP_LIST
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
class CVillageTask%s;
#pragma optimize("s", on)
template %s::iterator %s::erase(%s::iterator);
'''%(t,LI(t),LI(t),LI(t))
for r in '00660240 00660298 006602f0 00660348'.split():
    t=task(r);er=re.search(r'erase\(iterator\) (0x[0-9A-Fa-f]{8})',st(r))[1]
    W[r]='''// std::list<CCountedPointer<CVillageTask%s> >::remove_if<CIsTask>(CIsTask pred) -- STLport 4.6: erase every task the predicate matches
// Leaf: %s
// Retail: Fable.exe (TLC, VC7.1) @ 0x%s, 88 bytes, thiscall, `ret 4`; size TU with an ebp frame.
// Callees: CCountedPointer<CVillageTaskBase>'s converting copy from CCountedPointer<CVillageTask%s> 0x%s, CCountedPointer<CVillageTaskBase>::ReleaseData
//   0x0065DA6B (its inline destructor), list<CCountedPointer<CVillageTask%s> >::erase(iterator) %s.
// Shape: _list.c remove_if; each element is converted into a temporary, compared (`sete` into a frame byte) and released; erase's iterator is built
//   in its argument slot.
'''%(t,leaf(r),r.upper(),t,T[t],t,er)+B+'''#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_REMOVE_IF_NOINLINE
#include "engine/CIsTask.h"
'''+task_h(t)+ext(t)+'''extern template %s::iterator %s::erase(%s::iterator);   // %s, called out of line
#pragma optimize("s", on)
template void %s::remove_if(CIsTask);
'''%(LI(t),LI(t),LI(t),er,LI(t))
for r in '00660787 00660894 0066090a 00660980 006609f6 00660a6c'.split():
    t=task(r);h=st(r);er=re.search(r'erase\(iterator\) (0x[0-9A-Fa-f]{8})',h)[1]
    W[r]='''// CTCVillage::RemoveThingFromTaskList<CVillageTask%s>(const CThing& thing, std::list<CCountedPointer<CVillageTask%s> >& tasks) const -- drop the thing from every task of the list that involves it, erasing each task that asks to be removed
// Leaf: %s
// Retail: Fable.exe (TLC, VC7.1) @ 0x%s, 118 bytes, private const member template, `ret 8`; `this` is never read; size TU with an ebp frame.
// Name: Ego_r.pdb and FableWin.pdb. Works on CTCVillage::%s (retail %s).
// Callees: CCountedPointer<CVillageTaskBase>'s converting copy from CCountedPointer<CVillageTask%s> 0x%s, CCountedPointer<CVillageTaskBase>::ReleaseData
//   0x0065DA6B (its inline destructor), list<CCountedPointer<CVillageTask%s> >::erase(iterator) %s; the task's virtuals IsThingInvolvedWithTask
//   (slot 5, +0x14) and RemoveThingFromTask (slot 6, +0x18).
// Shape: the body stands once in engine/CTCVillage.h, for the six task lists.
'''%(t,t,leaf(r),r.upper(),CALL[t][3],CALL[t][2],t,T[t],t,er)+B+V+'''#define FABLE_RETAIL_CTCVILLAGE_TASKLIST_MEMBERS
#define FABLE_RETAIL_CTCVILLAGE_REMOVETHINGFROMTASKLIST_BODY
#define FABLE_RETAIL_STLP_LIST
#include "engine/CTCVillage.h"
'''+task_h(t)+ext(t)+'''extern template %s::iterator %s::erase(%s::iterator);   // %s, called out of line
#pragma optimize("s", on)
template void CTCVillage::RemoveThingFromTaskList<CVillageTask%s>(const CThing&, %s&) const;
'''%(LI(t),LI(t),LI(t),er,t,LI(t))
for r,t in W.items():open(X+'src/%s.cpp'%r,'w').write(t)
print(len(W),'texts');TT='std::list<CCountedPointer<CVillageTaskTorch> >'
def w(r,t):open(X+'src/%s.cpp'%r,'w').write(t);W[r]=t
IT='U?$_List_iterator@V?$CCountedPointer@VCVillageTaskTorch@@@@U?$_Nonconst_traits@V?$CCountedPointer@VCVillageTaskTorch@@@@@std@@@'
w('0065ea75','''// std::__find_if<list<CCountedPointer<CVillageTaskTorch> >::iterator, CIsThingInvolvedWithTask>(first, last, pred, const input_iterator_tag&) -- STLport 4.6: the first torch task the thing is involved with, or last
// Leaf: ??$__find_if@'''+IT+'''std@@VCIsThingInvolvedWithTask@@@std@@YI?AU?$_List_iterator@V?$CCountedPointer@VCVillageTaskTorch@@@@U?$_Nonconst_traits@V?$CCountedPointer@VCVillageTaskTorch@@@@@std@@@0@U10@0VCIsThingInvolvedWithTask@@ABUinput_iterator_tag@0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0065EA75, 97 bytes, __fastcall `ret 0Ch` (hidden result pointer in ecx, the tag reference in edx, both iterators and
//   the 4-byte predicate by value on the stack); size TU with an ebp frame. Only caller: std::find_if 0x0065F943.
// Callees: CCountedPointer<CVillageTaskBase>'s converting copy from CCountedPointer<CVillageTaskTorch> 0x0065DA52 (the argument of the predicate's
//   operator()), the task's virtual IsThingInvolvedWithTask (slot 5, +0x14), CCountedPointer<CVillageTaskBase>::ReleaseData 0x0065DA6B (its inline destructor).
// Shape: `while (first != last && !pred(*first)) ++first;`: the converted temporary lives only in the right operand of `&&`, hence the flag at [ebp-4].
'''+B+'''#define FABLE_RETAIL_STLP_FIND_IF_INPUT
#define FABLE_RETAIL_STLP_LIST
#include "engine/CIsThingInvolvedWithTask.h"
'''+task_h('Torch')+'''#include "stlport/fable_algorithm.h"
#pragma optimize("s", on)
template %s::iterator FABLE_FASTCALL std::__find_if(%s::iterator, %s::iterator, CIsThingInvolvedWithTask, const std::input_iterator_tag&);
'''%(TT,TT,TT))
w('0065f943','''// std::find_if<list<CCountedPointer<CVillageTaskTorch> >::iterator, CIsThingInvolvedWithTask>(first, last, pred) -- STLport 4.6 _algo.h: forwards to the input-iterator __find_if 0x0065EA75 with an iterator-category tag
'''+st('0065f943').split('\n')[2]+'''
// Retail: Fable.exe (TLC, VC7.1) @ 0x0065F943, 42 bytes, __fastcall `ret 0Ch` (hidden result pointer in ecx, both iterators and the 4-byte predicate by
//   value on the stack); the tag lives in the high byte of the predicate's slot (`lea edx,[ebp+13h]`); frame-pointer size TU.
// Identity: called by CTCVillage::IsThingInTaskList<CVillageTaskTorch> 0x0065FF5E and CTCVillage::IsTaskTaken<CVillageTaskTorch> 0x0065FF8E.
// Name: STLport's _List_iterator<T, _Nonconst_traits<T> > on the element and predicate that Ego_r.pdb and FableWin.pdb name; in no PDB.
'''+B+'''#define FABLE_RETAIL_STLP_FIND_IF_INPUT
#define FABLE_RETAIL_STLP_LIST
#include "engine/CIsThingInvolvedWithTask.h"
'''+task_h('Torch')+'''#include "stlport/fable_algorithm.h"
extern template %s::iterator FABLE_FASTCALL std::__find_if(%s::iterator, %s::iterator, CIsThingInvolvedWithTask, const std::input_iterator_tag&);   // 0x0065EA75, called out of line
#pragma optimize("y", off)
#pragma optimize("s", on)
template %s::iterator FABLE_FASTCALL std::find_if(%s::iterator, %s::iterator, CIsThingInvolvedWithTask);
'''%((TT,)*6))
C=B+V+'''#define FABLE_RETAIL_CTCVILLAGE_TASKLIST_MEMBERS
#define FABLE_RETAIL_STLP_FIND_IF_INPUT
#define FABLE_RETAIL_STLP_FIND_IF_CALLED_PASS23   // find_if is the row 0x0065F943
#define FABLE_RETAIL_STLP_LIST
#include "engine/CTCVillage.h"
#include "engine/CIsThingInvolvedWithTask.h"
'''
w('0065ff5e','''// CTCVillage::IsThingInTaskList<CVillageTaskTorch>(const CThing& thing, std::list<CCountedPointer<CVillageTaskTorch> >& tasks) const -- whether a task of the list involves the thing
'''+st('0065ff5e').split('\n')[1]+'''
// Retail: Fable.exe (TLC, VC7.1) @ 0x0065FF5E, 48 bytes, private const member template, `ret 8`; `this` is never read; frame-pointer size TU.
// Name: Ego_r.pdb and FableWin.pdb.
// Callee: std::find_if(first, last, CIsThingInvolvedWithTask) 0x0065F943; its result is compared with the end of the list.
'''+C+task_h('Torch')+'''#include "stlport/fable_algorithm.h"
#pragma optimize("y", off)
#pragma optimize("s", on)
template<class T> bool CTCVillage::IsThingInTaskList(const CThing& thing, std::list<CCountedPointer<T> >& tasks) const
{
    return std::find_if(tasks.begin(), tasks.end(), CIsThingInvolvedWithTask(thing)) != tasks.end();
}
template bool CTCVillage::IsThingInTaskList<CVillageTaskTorch>(const CThing&, %s&) const;
'''%TT)
w('0065ff8e','''// CTCVillage::IsTaskTaken<CVillageTaskTorch>(const CThing& thing, std::list<CCountedPointer<CVillageTaskTorch> >& tasks) const -- whether the task of the list that involves the thing has a creature assigned to it
'''+st('0065ff8e').split('\n')[1]+'''
// Retail: Fable.exe (TLC, VC7.1) @ 0x0065FF8E, 60 bytes, private const member template, `ret 8`; `this` is never read; frame-pointer size TU.
// Name: Ego_r.pdb and FableWin.pdb.
// Callees: std::find_if(first, last, CIsThingInvolvedWithTask) 0x0065F943, then the task's virtual IsAnyCreatureAssignedToTask (slot 9, +0x24 of the
//   class table 0x0125A8AC).
'''+C+'#define FABLE_RETAIL_CVILLAGETASKTORCH_VIRTUAL_ISANY\n'+task_h('Torch')+'''#include "stlport/fable_algorithm.h"
#pragma optimize("y", off)
#pragma optimize("s", on)
template<class T> bool CTCVillage::IsTaskTaken(const CThing& thing, std::list<CCountedPointer<T> >& tasks) const
{
    typename std::list<CCountedPointer<T> >::iterator it = std::find_if(tasks.begin(), tasks.end(), CIsThingInvolvedWithTask(thing));
    if (it == tasks.end())
        return false;
    return (*it)->IsAnyCreatureAssignedToTask();
}
template bool CTCVillage::IsTaskTaken<CVillageTaskTorch>(const CThing&, %s&) const;
'''%TT)

for r in '00660ae2 00660cce 00660d49'.split():
    t=task(r);h=st(r);f,c,o,m=CALL[t]
    er={'00660ae2': '660117', '00660cce': '6601bf', '00660d49': '6601e9'}[r]
    w(r,'''// CTCVillage::RemoveThingFromTask<CVillageTask%s>(CIntelligentPointer<CVillageTaskBase> task, const CThing& thing, std::list<CCountedPointer<CVillageTask%s> >& task_list) const -- takes the thing out of the task and erases the task from the list when it asks for that
// Leaf: %s
// Retail: Fable.exe (TLC, VC7.1) @ 0x%s, 123 bytes, private const member template, `ret 10h`; size TU.
// Name: Ego_r.pdb and FableWin.pdb. Works on CTCVillage::%s (retail %s).
// Callees: std::find_if(first, last, CIsTask) 0x%s, list<CCountedPointer<CVillageTask%s> >::erase(iterator) 0x00%s.
// Shape: the body stands once in engine/CTCVillage.h, for the six task lists.
'''%(t,t,leaf(r),r.upper(),m,o,f,t,er.upper())+B.replace('_RELEASEDATA_DECL_ONLY   // the destructor is { ReleaseData(); } inline, ReleaseData is called','_RELEASEDATA   // the destructor is { ReleaseData(); }: ReleaseData is what Fable.exe calls')+V+'''#define FABLE_RETAIL_CTCVILLAGE_REMOVE_TASK
#define FABLE_RETAIL_CTCVILLAGE_REMOVE_TASK_BODY
#define FABLE_RETAIL_STLP_FIND_IF_INPUT
#define FABLE_RETAIL_STLP_LIST
#include "engine/CTCVillage.h"
'''+task_h(t)+'''#pragma optimize("s", on)
template void CTCVillage::RemoveThingFromTask<CVillageTask%s>(CIntelligentPointer<CVillageTaskBase>, const CThing&, %s&) const;
'''%(t,LI(t)))
open(X+'gv.rows','w').write('\n'.join(W)+'\n')
REL={'0065d507':('Patrol','0x0065E1D6 and 0x0065F92F'),'0065d533':('PickCrops','0x0065E219 and 0x0065F934'),'0065d5a0':('Horn','0x0065E2DB and 0x0065F92A'),'0065da6b':('Base','0x0065E684')}
for r,(t,j) in REL.items():
    w(r,'''// CCountedPointer<CVillageTask%s>::ReleaseData() -- drop one reference: at zero the block's DeleteFunc runs on its Data and the block is freed; then Data and Info are cleared
// Leaf: ?ReleaseData@?$CCountedPointer@VCVillageTask%s@@@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x%s, 44 bytes; size TU.
// Name: Ego_r.pdb, Ego_d.pdb and FableWin.pdb. The destructor is `{ ReleaseData(); }`: 5 bytes, a `jmp` here, at %s.
// Callees: the count block's DeleteFunc (indirect, __fastcall), operator delete 0x00BFE9BC.
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#include "engine/CCountedPointer.h"
class CVillageTask%s;
#pragma optimize("s", on)
template void CCountedPointer<CVillageTask%s>::ReleaseData();
'''%(t,t,r.upper(),j,t,t))
for r,(t,d) in {'0065e935':('Horn','0065D5A0'),'0065e951':('Patrol','0065D507'),'0065e96d':('PickCrops','0065D533')}.items():
    w(r,'''// CCountedPointer<CVillageTask%s>::`scalar deleting destructor'(unsigned int flags) -- destroy, free the block when bit 0 of the flags is set, return this
// Leaf: ??_G?$CCountedPointer@VCVillageTask%s@@@@QAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x%s, 28 bytes, thiscall `ret 4`; size TU. Nothing in Fable.exe calls it.
// Name: written by the compiler for a class with a non-virtual destructor; the PDBs hold this member for other T (FableWin.pdb
//   ??_G?$CCountedPointer@VCComponent@NUISystem@@@@QAEPAXI@Z). T comes from the callee.
// Callees: CCountedPointer<CVillageTask%s>::ReleaseData 0x%s (the inline destructor), operator delete 0x00BFE9BC.
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA_DECL_ONLY   // the destructor is { ReleaseData(); } inline, ReleaseData is called
#include "engine/CCountedPointer.h"
class CVillageTask%s;
#pragma optimize("s", on)
namespace {
// Fidelity: scaffolding, not retail: a delete-expression of the header class makes VC7.1 write its scalar deleting destructor (as for
// 0x00AD79C0). Internal to this unit; never called.
void EmitDeletingDestructor(CCountedPointer<CVillageTask%s>* pointer)
{
    delete pointer;
}
}
'''%(t,t,r.upper(),t,d,t,t))
for r,(t,d) in {'0065fe69':('Horn','0065D5A0'),'0065fe9a':('Patrol','0065D507'),'0065fecb':('PickCrops','0065D533')}.items():
    w(r,'''// std::_List_base<CCountedPointer<CVillageTask%s> >::clear() -- STLport 4.6: destroy every node's counted pointer, free the node, link the head to itself
// Leaf: %s
// Retail: Fable.exe (TLC, VC7.1) @ 0x%s, 49 bytes; size TU. The cursor steps on before the node is destroyed; the head is read again per pass.
// Callees: CCountedPointer<CVillageTask%s>::ReleaseData 0x%s (the element's inline destructor), free 0x00BFEA14.
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA_DECL_ONLY   // the destructor is { ReleaseData(); } inline, ReleaseData is called
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
class CVillageTask%s;
#pragma optimize("s", on)
template void std::_List_base<CCountedPointer<CVillageTask%s>, std::allocator<CCountedPointer<CVillageTask%s> > >::clear();
'''%(t,leaf(r),r.upper(),t,d,t,t,t))
open(X+'gv.rows','w').write('\n'.join(W)+'\n')
