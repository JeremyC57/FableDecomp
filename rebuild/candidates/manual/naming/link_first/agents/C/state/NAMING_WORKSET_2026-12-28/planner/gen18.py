"""gen18.py: rows that a landed edit left incomplete (tc/FAULTS.tsv): one list of changes per row, each list a candidate. Proof: compile."""
from gen8 import *
def df(*s):return('^','\n'.join('#define '+x for x in s)+'\n')                      # defines in front of the first directive
T_={}
def m(a,*C):T_.setdefault(a,[]).extend(C)
SP='FABLE_RETAIL_CTCSOUNDPLAYER_ENABLECRITERIASOUNDS'
for a in('0066a9e0','0066b370','0066bc10'):m(a,[df(SP)])
m('0088f620',[df(SP),('#include "engine/CTCSoundPlayer.h"','#define FABLE_RETAIL_CCHARSTRING\n#include "fable_string.h"\n#include "engine/CTCSoundPlayer.h"'),('EnableCriteriaSounds = 1','EnableCriteriaSounds = true'),('EnableCriteriaSounds = 0','EnableCriteriaSounds = false')],
             [df('FABLE_RETAIL_CCHARSTRING',SP),('#define FABLE_RETAIL_NSCRIPT\n','#define FABLE_RETAIL_NSCRIPT\n#include "fable_string.h"\n'),('EnableCriteriaSounds = 1','EnableCriteriaSounds = true'),('EnableCriteriaSounds = 0','EnableCriteriaSounds = false')],
             [df(SP),('#include "engine/CTCSoundPlayer.h"','#include "fable_string.h"\n#include "engine/CTCSoundPlayer.h"')])
m('00731be0',[df('FABLE_RETAIL_CTCSPOTLIGHT_FLAT_SETANGLE')])
m('007ea2b0',[df('FABLE_RETAIL_CTCTARGETED_FLAT_RETURNTODEFAULTTARGETINGFLAGS')])
m('0082cf40',[df('FABLE_RETAIL_CTCDOOR_FLAT_ISCLOSED'),('\n    //\n','\n')])
m('0088e500',[df('FABLE_RETAIL_CACTIONTALKBASE_GLOBALUSECAMERATAGS')])
m('007fde60',[df('FABLE_RETAIL_CTCAISUMMON_GETNUMBERMYSUMMONLIMIT')])
m('009d5630',[df('FABLE_RETAIL_CTHREADEDFILE_SETOBJECTPRIORITY')])
m('00c2a340',[('struct CGridCellKey {','struct CSequenceTrack;\nstruct CGridCellKey {'),('virtual long Lookup(','virtual CSequenceTrack* Lookup(')])
m('00c31970',[('class PKSerialiseCParser {','struct IDataStream;\nclass PKSerialiseCParser {'),('Target(target)','Target(stream)'),('    void* Target; ','    IDataStream* Target; ')],
             [('class PKSerialiseCParser {','struct IDataStream;\nclass PKSerialiseCParser {'),('Target(target)','Target(stream)')])
m('00c3baa0',[('m_pKey(key)','m_pKey(number)'),('    void*          m_pKey;  ','    unsigned long  m_pKey;  ')])
m('00c2a3d0',[('CSoundResource(CResourceRegistry* table, void* key);','CSoundResource(CResourceRegistry* table, unsigned long key);'),('    void*              m_key; ','    unsigned long      m_key; ')])
m('00c5dd70',[('presence.QueryDWORD(','presence.QueryDWord(')])
for a in('00aa98b0','00ab9ea0','00abff70'):m(a,[('RegisterNewChunk(C3DMeshFileChunk* chunk)','RegisterNewChunk(CChunkedFileSuperChunk* chunk)')])
for a in('009239c0','0096cfc0'):m(a,[('class CTCTavernTable { public:','class CThingObject;\nclass CTCTavernTable { public:')])
m('009239c0',[('class CTCTavernTable { public:','class CThingObject;\nclass CTCTavernTable { public:'),('class CTCTavernTable { public: void FreeServingPoint(long); };\n',''),('RE',r'(    void SetFood\(long seat, CThingObject\* food\);[^\n]*\n)',r'\1    void FreeServingPoint(long);                // 0x007B9090'+'\n'),('reinterpret_cast<CTCTavernTable*>(table)','table')])
m('0096cfc0',[('class CTCTavernTable { public:','class CThingObject;\nclass CTCTavernTable { public:'),('class CTCTavernTable { public: void FreeSeat(long, long); };\n',''),('RE',r'(    void SetFood\(long seat, CThingObject\* food\);[^\n]*\n)',r'\1    void FreeSeat(long, long);                  // 0x007B8AA0'+'\n'),('reinterpret_cast<CTCTavernTable*>(table)','table')])
for a in('0061a2c0','0077d400'):m(a,[('namespace std { struct random_access_iterator_tag { random_access_iterator_tag() {} }; }\n','')])
m('008260c0',[(' (all three places)',''),('_Rb_tree<_Key, _Value, _Compare>::_M_copy','_Rb_tree<_Key, _Value, _KeyOfValue, _Compare, _Alloc>::_M_copy')])
m('00c10dd0',*[[('SetRolloffCurve(curve);',q)] for q in('SetRolloffCurve(*reinterpret_cast<const float*>(&curve));','SetRolloffCurve((const float&)curve);','SetRolloffCurve(float(curve));')])
def sec(d,acc,back):return(d,'%s:\n%s\n%s:\n'%(acc,d.rstrip('\n'),back))
L_='    static long DefaultCameraTagIndex;                                          // 0x01380C34 (descriptive; -1 initially)\n'
m('00716b30',*[[sec(L_,'private',b)] for b in('protected','public')]);m('00716de0',*[[sec(L_,'private',b)] for b in('protected','public')])
m('007b2db0',[sec('    void _M_initialize_map(unsigned int numElements);   // 0x007B4420\n','protected','public')])
m('007d78a0',[sec('    void _M_insert_overflow(_Tp* __position, const _Tp& __x, const __true_type&, unsigned int __fill_len, bool __atend = false);   // 0x007D5D60\n','protected','public')])
m('00762010',[('template <class _Tp> struct allocator;','template <class _Tp> class allocator;')])
m('007d2740',[('template <class T> class vector {','template <class T> class allocator;\ntemplate <class T, class A = allocator<T> > class vector {')],
             [('template <class T> class vector {','template <class T> class allocator;\ntemplate <class T, class A = allocator<T> > class vector {'),('CPersistContext::TransferVectorOfSubComponents(vector<T>& value)','CPersistContext::TransferVectorOfSubComponents(vector<T, std::allocator<T> >& value)')])
m('009f5d70',[('template <> std::vector<CInputEvent>::~vector();   // 0x009F6A70\n',''),('    CInputEventPackage(CAFile& file); ','    ~CInputEventPackage();                         // 0x009F6A70\n    CInputEventPackage(CAFile& file); ')])
m('00c49650',[('CODA_IsSourcePlaying','CODA_SourceIsPlaying')])
m('004b1110',[('    T& operator[](unsigned long n) { return *(begin() + n); }\n','    const T* begin() const { return _M_start; }\n    T& operator[](unsigned long n) { return *(begin() + n); }\n    const T& operator[](unsigned long n) const { return *(begin() + n); }\n')])
m('009af480',*[[('RE',r"class CAFile \{ public: class CFileScanInfo \{ long _body\[2\]; \};\n[^\n]*StartFileScan[^\n]*\n[^\n]*ScanNextFile[^\n]*\n",'')]+x for x in([],[df('FABLE_RETAIL_CAFILE_INSTALLERPATHS')],[df('FABLE_RETAIL_CAFILE','FABLE_RETAIL_CAFILE_INSTALLERPATHS'),('#include "engine/CDiskFileWin32.h"','#include "engine/CAFile.h"\n#include "engine/CDiskFileWin32.h"')])])
def main():
    H=how();CD={}
    for a,C in T_.items():
        f=SXF[a];x=current(f)[0]
        if x is None:x=Q.wt(f)
        H.setdefault(f,[('-','fault','an edit is incomplete')]);O=[]
        for c_ in C:
            y=x;ok=0
            for e_ in c_:
                if e_[0]=='RE':
                    z=re.sub(e_[1],e_[2],y);ok+=z!=y;y=z;continue
                p,q=e_
                if p=='^':
                    if q.split('\n')[0] in y:continue
                    y=re.sub(r'(?m)^(?=[ \t]*#)',lambda m_:q,y,count=1);ok+=1
                elif p in y:y=y.replace(p,q,1) if p.startswith('class CTCTavernTable { public:') else y.replace(p,q);ok+=1
                else:print('no place',a,p[:60])
            if y!=x:O.append(('the edit completed (gen18.py)',y))
        if O:CD[f]=O
        if '-v' in ARGV:
            R=run({a+'':y for _,y in O[:1]});r=R.get(a);print(a,r if isinstance(r,str) else r and (r['own'],r['size'],r['wrong'],r['unused']))
    print(len(CD),'files',sum(map(len,CD.values())),'texts');return H,CD
if __name__=='__main__':
    putsrc();H,CD=main()
    if '-v' not in ARGV:L=improve(CD,H,'incomplete edits',3);pickle.dump(dict(L),open(BD+'log18.pkl','wb'));tally(H)
