# mkspawn.py N: in/C_SPAWNEDHDR_N: one `#define FABLE_RETAIL_CSPAWNEDFUNCBASE_PREDICATE_DTOR_DECL_ONLY` line per row of uc/spawned_N.txt, after the row's FABLE_RETAIL_SUSPENDABLE_PROCESS line; N=1 also the header edit
import os,sys,re,glob,difflib,shutil
n=sys.argv[1]; L=os.environ['L']; os.chdir(os.environ['W']); I=f'{L}/in/C_SPAWNEDHDR_{n}'; shutil.rmtree(I,ignore_errors=True); os.makedirs(I+'/p'); SW='FABLE_RETAIL_CSPAWNEDFUNCBASE_PREDICATE_DTOR_DECL_ONLY'
def rd(p): return open(p,encoding='utf-8',errors='surrogateescape',newline='').read()
def diff(p,a,b,out):
    d=[]
    for l in difflib.unified_diff(a.splitlines(True),b.splitlines(True),'a/'+p,'b/'+p,n=3): d.append(l if l.endswith('\n') else l+'\n\\ No newline at end of file\n')
    open(out,'w',encoding='utf-8',errors='surrogateescape',newline='').write(''.join(d))
E=[]; R=open(f'{L}/uc/spawned_{n}.txt').read().split(); odd=[]
if n=='1':
    p='rebuild/include/engine/CSpawnedFuncBase.h'; t=rd(p); nl='\r\n' if '\r\n' in t else '\n'; a='class CSpawnedFuncBase : public CSuspendableProcessMicrothread {'; assert t.count(a)==1
    s=[f'#ifdef {SW}',
'// Per-TU add-only opt-in: the destructor of PPredicate declared only. Retail\'s ~CSpawnedFuncBase 0x00CDD4C0 calls it out of line (0x00CDD4F0);',
'// with the inline body VC7.1 expands it into the implicit ~CSpawnedFuncBase copy of a script object (76 bytes, retail\'s has 35). The name stands in',
'// FableWin.pdb and is landed at that address. For rows whose own function does not expand that destructor.',
'template <> CCountedPointer<const NScript::CPredicateBase>::~CCountedPointer();   // 0x00CDD4F0','#endif','']
    diff(p,t,t.replace(a,nl.join(s)+a),I+'/p/header.diff'); HD=(R[0],'HEADER',I+'/p/header.diff'); E.append(HD)
for r in R:
    p=glob.glob(f'rebuild/src/compiled/*/*/*_{r}.cpp')[0]; t=rd(p); nl='\r\n' if '\r\n' in t else '\n'; m=list(re.finditer(r'^#define FABLE_RETAIL_SUSPENDABLE_PROCESS\b[^\n]*\n',t,re.M))
    if len(m)!=1 or SW in t: odd.append((r,len(m))); continue
    i=m[0].end(); diff(p,t,t[:i]+f'#define {SW}{nl}'+t[i:],f'{I}/p/{r}.sw.diff'); E.append((r,'SWITCH',f'{I}/p/{r}.sw.diff'))
rows=[e[0] for e in E if e[1]!='HEADER']; w=lambda f,h,x: open(f'{I}/{f}','w').write(h+'\n'+''.join('\t'.join(y)+'\n' for y in x))
w('EDITS.tsv','row\tedit\tfile',E); w('HAND.tsv','owner\told\tnew\ttarget',[]); w('MODEL.tsv','row',[(r,) for r in rows]); shutil.copy(L+'/in/C_TABSWITCH_1/KIT.tsv',I+'/KIT.tsv'); open(I+'/rows.txt','w').write('\n'.join(rows)+'\n')
if n=='1': open(I+'/HEADERS','w')
print(n,len(R),'rows',len(rows),'edits, not made:',odd)
