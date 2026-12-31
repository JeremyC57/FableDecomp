"""h1.py : guarded header additions for the reworked 06A, from HEAD's headers -> w/lm/rebuild/include"""
import os
W=os.environ['W']+'/rebuild/include/'; D='w/lm/rebuild/include/'
def add(h,*P):
    t=open(W+h,encoding='latin1',newline='').read(); nl='\r\n' if '\r\n' in t else '\n'
    for a,b in P:
        a=a.replace('\n',nl); assert t.count(a)==1,(h,t.count(a),a[:50]); t=t.replace(a,b.replace('\n',nl))
    os.makedirs(os.path.dirname(D+h),exist_ok=True); open(D+h,'w',encoding='latin1',newline='').write(t)
P1='    pair(const _T1& a,const _T2& b):first(a),second(b) { }\n    pair(const pair& p)'
P2='template<class _T1,class _T2> inline pair<_T1,_T2> __cdecl make_pair(const _T1& a,const _T2& b) { return pair<_T1,_T2>(a,b); }\n'
add('stlport/fable_containers.h',(P1,'''#ifdef FABLE_RETAIL_STLP_PAIR_VALUE_FORCEINLINE
    // Opt-in (rows 0x0047ED0A / 0x005957D9 VerifySignatureCached). Inline-budget: those size units of Fable.exe expand make_pair and this
    // constructor (the CWideString copy constructor called in place), where the plain members are called.
    FABLE_FORCEINLINE
#endif
'''+P1),(P2,'''#ifdef FABLE_RETAIL_STLP_PAIR_VALUE_FORCEINLINE
template<class _T1,class _T2> FABLE_FORCEINLINE pair<_T1,_T2> __cdecl make_pair(const _T1& a,const _T2& b) { return pair<_T1,_T2>(a,b); }
#else
'''+P2+'#endif\n'))
add('engine/CHeroLogBook.h',('''    void AddEntry(const CWideString&,const CWideString&,const CWideString&,CHeroLogBookEntry::ECategory,bool);
''','''    void AddEntry(const CWideString&,const CWideString&,const CWideString&,CHeroLogBookEntry::ECategory,bool);
#ifdef FABLE_RETAIL_CHEROLOGBOOK_ADDOBJECTIVETOQUEST
    // Opt-in (row 0x0047A8E0): ?AddObjectiveToQuest@CHeroLogBook@@QAE_NKKABVCCharString@@@Z of the PDB name sets. Declaration only: no layout change.
    bool AddObjectiveToQuest(unsigned long quest_id,unsigned long objective_id,const CCharString& description);   // 0x0047A8E0
#endif
'''))
