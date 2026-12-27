R='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_COPYHOMES_1/'
t=open(R+'v/fc_new.h',newline='').read(); nl='\r\n' if '\r\n' in t else '\n'
def rep(t,a,b):
    a=a.replace('\n',nl); b=b.replace('\n',nl); assert t.count(a)==1,(t.count(a),a[:60]); return t.replace(a,b)
SW='FABLE_RETAIL_STLP_VECTOR_DTOR_IMPLICIT_NO_ELEMENT_DTOR'
def cut(t,first,n,lines):
    # n comment lines from the one that starts with `first` become `lines`; the text of the comment stays
    L=t.split(nl); i=[k for k,x in enumerate(L) if x.startswith(first)]; assert len(i)==1,(first,len(i)); i=i[0]
    old=L[i:i+n]; assert all(x.lstrip().startswith('//') for x in old),old
    ind=old[0][:len(old[0])-len(old[0].lstrip())]
    one=ind+' '.join([old[0].strip()]+[x.strip()[2:].strip() for x in old[1:]])
    return nl.join(L[:i]+[one]+L[i+n:]), n-1
t,n1=cut(t,'// (also FABLE_RETAIL_STLP_SORT_INTERNALS, chunk 892: iter_swap below swaps through it)',4,None); assert n1==3
a='// _vector.h / _vector.c'
t=rep(t,a+'\n',"#ifdef "+SW+"   // see ~vector: a union member may have no constructor or destructor (C2621); a pair is checked by its members\n"
 "template<class _T1,class _T2> struct pair; template<class _Tp> struct _FableNoElementDtor { union _Element { _Tp _M_element; }; enum { _Size=sizeof(_Element) }; }; template<class _T1,class _T2> struct _FableNoElementDtor<pair<_T1,_T2> > { enum { _Size=_FableNoElementDtor<_T1>::_Size+_FableNoElementDtor<_T2>::_Size }; };\n#endif\n"+a+'\n')
t,n2=cut(t,'    // NF399 opt-in (2026-11-25, row 0x004DF54F ~vector<const CSteeringAgent*>',4,None); assert n2==3
t=rep(t,"""    ~_Vector_base() {
        if (_M_start != 0)
""","""    ~_Vector_base() {
#ifdef """+SW+"""
        enum { _FableGuard=_FableNoElementDtor<_Tp>::_Size };
#endif
        if (_M_start != 0)
""")
t,n3=cut(t,"    // CActiveEntity::~CActiveEntity 0x00CB5B90 expands",1,None)
t,n3=cut(t,"    // Per-TU inline control (NF48 round 7; like FABLE_RETAIL_CARRAY_SIZE_CTOR_FORCEINLINE",3,None); assert n3==2
t=rep(t,"""    FABLE_FORCEINLINE ~vector() { _Destroy(this->_M_start,this->_M_finish); }
#else
""","""    FABLE_FORCEINLINE ~vector() { _Destroy(this->_M_start,this->_M_finish); }
#elif defined("""+SW+""")
    // Per-TU opt-in (account C, 2026-12-24, the CBlurredAttitudesDef and COpinionDeedReactionDef rows; ~vector<EOpinionAttitudeType>, home 0x00472033): where the elements have no destructor, _Destroy does nothing and the implicit destructor (it runs ~_Vector_base) does the same. VC7.1 emits a copy of an implicit destructor only where it is called, so a row that expands it carries no copy. ~_Vector_base refuses any other element type at compile time (_FableNoElementDtor above).
#else
""")
assert t.count('\n')==open(R+'v/fc_new.h',newline='').read().count('\n')
open(R+'inc/stlport/fable_containers.h','w',newline='').write(t)
for r in "0047955b 0067c370 0067c520 0067c6d0 0067c720 0067c7e0 0067c8b0 0067c9f0 0067ca70 0067cb20 0067d6b0".split():
    s=open(R+'head/'+r+'.cpp',newline='').read(); n='\r\n' if '\r\n' in s else '\n'
    k=min(x for x in (s.index('#include'),s.find('#define')) if x>=0)
    s=s[:k]+"#define FABLE_RETAIL_STLP_VECTOR_DTOR_IMPLICIT_NO_ELEMENT_DTOR   // no copy of ~vector<EOpinionAttitudeType> (home 0x00472033)"+n+s[k:]
    open(R+'e/'+r+'.cpp','w',newline='').write(s)
