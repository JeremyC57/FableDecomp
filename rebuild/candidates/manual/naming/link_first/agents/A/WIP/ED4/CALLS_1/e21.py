import os,sys,re; sys.path.insert(0,os.environ['L']+'/tools'); from edlib import *
p='rebuild/include/engine/CTCVillage.h'; t,n=rd(p); S='FABLE_RETAIL_CTCVILLAGE_CLEAROUTINVALIDTASKS_BODY'
if S not in t:
    i=t.rindex('#endif'); t=t[:i]+'''#ifdef %s
// Nested opt-in (kit E4_CALLS_1, rows 0x0066106D 0x0066107F 0x00661091 0x006610A3 0x006610B5): the body of the member template and the
// predicate of its remove_if (CIsNotValid<T>, Ego_r.pdb). The empty predicate is passed by value: VC7.1 pushes the word of the dead
// argument slot. It is a named object: a temporary `CIsNotValid<T>()` would be zeroed first.
template<class T> class CIsNotValid { public: bool operator()(const CCountedPointer<T>& task) const; };
template<class T> void CTCVillage::ClearOutInvalidTasks(std::list<CCountedPointer<T> >& tasks) const
{
    CIsNotValid<T> is_not_valid;
    tasks.remove_if(is_not_valid);
}
#endif
'''%S+t[i:]; wr(p,t,n)
for a in '0066106d 0066107f 00661091 006610a3 006610b5'.split():
    t,n=rd(path(a)); i=t.index('template <class T> class CIsNotValid'); j=t.index('template void CTCVillage'); t=t[:i]+t[j:]
    t=t.replace('#define FABLE_RETAIL_CTCVILLAGE_CLEAROUTINVALIDTASKS\n','#define FABLE_RETAIL_CTCVILLAGE_CLEAROUTINVALIDTASKS\n#define %s\n'%S)
    t=re.sub(r' The empty predicate is passed by value:.*\n//   dead argument slot\. It is a named object:.*\n','\n',t); wr(path(a),t,n)
