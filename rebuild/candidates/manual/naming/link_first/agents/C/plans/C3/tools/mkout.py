"""mkout.py: writes the hand-back files from tmp/ (final.tsv, fuses.tsv, thin.tsv, edits.tsv, held.tsv, decide.py, blast.tsv). Every count comes from status.entry()."""
import sys,os,re,json,collections,difflib,subprocess,shutil,hashlib
sys.dont_write_bytecode=True; H=os.path.dirname(os.path.abspath(__file__)); sys.path[:0]=[H]
import status as S, decide as DE, hdrs as HD, handrows as HR, ov
from work import T,ent,src,RD,tsv,W
W=os.environ['FABLE_ROOT']
F=S.F; NM={}; EV={}
for e in F:
    n,ev=DE.name(e); NM[e['i']]=n; EV[e['i']]=ev
FAM=[('G01','base class destructors and constructors (CBaseClass, CBaseClassNonCopyable, CBaseObject, CInitBaseClass)',r'^\?\?(1|0|4|_G)(CBase(Class|Object)|CInitBaseClass)|Validate@CBaseObject'),
('G02','CCharString / CWideString / CBasicString',r'@(CCharString|CWideString)@@|\?\?[01B](CCharString|CWideString)|\?\?(H@YI|9)|CBasicString|_String_base|basic_string'),
('G03','shaders: CShaderBase, CShaderRenderManager, constant layouts',r'CShaderBase|CShaderRenderManager|CVertexShader|VC4DVector|CIndexedArray'),
('G04','CBankFile and its CompareDataOffset sorts',r'@CBankFile@@|CDefStringTable|CDefString|CompareDataOffset@CBankFile|CRuntimeData@CBankFile|CSmallVector'),
('G05','CBankFileAsync, async entries, micro threads, loading',r'CBankFileAsync|MicroThread|CMovableResource|CLoadingMemory|DisableVTune'),
('G06','data streams and files (CDataInputStream, CDataOutputStream, CAFile, CDiskFileWin32)',r'DataInputStream|DataOutputStream|@CAFile@@|CDiskFileWin32'),
('G07','CKeyPairCompareLess sorts and their pairs',r'CKeyPairCompareLess|__(unguarded|insertion|final|introsort|linear|copy|push_heap|pop_heap|destroy_aux|unin).*pair|\?\$sort@'),
('G08','CDefinitionManager, CArray / vector of its records, CPersistContext, CStringParser',r'CDefinitionManager|CPersistContext|CStringParser|CArray@|CDefPointer|CWideString.*__un'),
('G09','CThreadedFile, CThreadedFileManager, CFileInstaller, CCompressorZlib',r'CThreadedFile|CFileInstaller|CCompressorZlib'),
('G10','NGameText',r'NGameText'),
('G11','CDisplayManager, CRenderManager2D, CSystemManager, fonts, CXMVPlayer',r'CDisplayManager|CRenderManager2D|CSystemManager|CStreamingFontBank|CXMVPlayer|CSubTitle|DisplayModeDesc|ESurfaceMultisample'),
('G12','CBankFileManager, CRetailBank, CASoundManager pointer',r'CBankFileManager|NBankFileManager|CASoundManager'),
('G13','AI state groups, creature actions, entity events',r'CAIStateGroup|CCreatureAction|NEntityEvents|CAIFilter'),
('G14','STLport trees and lists of strings and the rest',r'.')]
def fam(i):
    n=NM[i] or F[i]['P']
    return next(g for g,_,r in FAM if re.search(r,n))
HIN={i:h for h,o,n,I in HD.H for i in I}
inr=lambda a: 0x00980000<=int(a,16)<0x00C00000 or 0x00CD0000<=int(a,16)<0x00F40000
HW={r[0]:r[1] for r in RD('hdrwarn.tsv') if r[1]!='-'}; HF={r[0] for r in RD('hdrfix.tsv') if r[1]=='PROVEN'}; HN={r[0]:r[1]+': '+re.sub(r'Z:\S*\\','',r[2])[:160] for r in RD('hdrfix.tsv')}
GS={a for a in HW if a not in HF}      # proven text that the gate's shared-header policy (hdr_gate.py) would stop
def gate(L): return [(a,d,'hand','PROVEN text in patches/%s.patch, but the gate stops its local model (%s). Model it on the shared header; tried: %s'%(a,HW[a][:120],HN.get(a,'-'))) if s in('proven','thin') and a in GS else (a,d,s,n) for a,d,s,n in L]
CL={}
for e in F:
    L=gate(S.entry(e)); s={x[2] for x in L}-{'none'}
    if NM[e['i']] is None: k='open'
    elif s=={'held'}: k='for_others'
    elif s and s<={'proven','thin','held'}: k='auto'
    else: k='hand'
    CL[e['i']]=(k,L)
cnt=collections.Counter(v[0] for v in CL.values()); assert sum(cnt.values())==570==len(F),cnt
FIN={r[0]:r for r in RD('final.tsv')}; FU=collections.defaultdict(list)
for r in RD('fuses.tsv'): FU[r[0]].append(r)
TH={r[0]:r for r in RD('thin.tsv') if r[1]=='PROVEN'}; ED=collections.defaultdict(list)
for r in RD('edits.tsv')[1:]: ED[r[0]].append(r)
HE=[r for r in RD('held.tsv')]
shutil.rmtree(T+'/patches',ignore_errors=True); os.makedirs(T+'/patches'); shutil.rmtree(T+'/blocks',ignore_errors=True); os.makedirs(T+'/blocks')
rel=lambda a:'rebuild/src/compiled/'+ent[a]['Source'].replace('\\','/')
def patch(path,new,out):
    raw=open(W+'/'+path,encoding='latin1',newline='').read(); cr='\r\n' in raw; new=new.replace('\r\n','\n')
    if cr: new=new.replace('\n','\r\n')
    d=list(difflib.unified_diff(raw.splitlines(True),new.splitlines(True),'a/'+path,'b/'+path))
    d=[l if l.endswith('\n') else l+'\n\\ No newline at end of file\n' for l in d]
    if d: open(out,'w',encoding='latin1',newline='').write(''.join(d))
    return bool(d)
MOD=re.compile(r'^\s*(?:template\s*<[^>]*>\s*)?(?:class|struct)\s+(\w+)[^;{()]*\{',re.M)
strip=lambda t: re.sub(r'//[^\n]*|/\*.*?\*/','',t,flags=re.S)
rows={}
patch(rel('00712000'),open(T+'/tmp/fin/'+os.path.basename(src(ent,'00712000')),encoding='latin1',newline='').read(),T+'/patches/00712000.patch')
for a,v in FIN.items():
    if a in TH or v[1]!='PROVEN': continue
    p=T+('/tmp/fin2/' if a in HF else '/tmp/fin/')+os.path.basename(src(ent,a)); new=open(p,encoding='latin1',newline='').read(); old=open(W+'/'+rel(a),encoding='latin1',newline='').read()
    has=patch(rel(a),new,T+'/patches/%s.patch'%a)
    nm=set(MOD.findall(strip(new)))-set(MOD.findall(strip(old)))
    ent_ok=sorted({int(u[1]) for u in FU[a] if u[3]=='edited'}); left=sorted({int(u[1]) for u in FU[a] if u[3]=='no script'})
    rows[a]=dict(kind='edit',patch=has,ok=ent_ok,left=left,models=sorted(nm),note=v[2])
for a,v in TH.items():
    new=open(T+'/tmp/fin/thin_%s.cpp'%a,encoding='latin1',newline='').read()
    has=patch(rel(a),new,T+'/patches/%s.patch'%a)
    rows[a]=dict(kind='thin',patch=has,ok=sorted({int(r[1]) for r in ED[a]}),left=[],models=[],note='compiler-made ??_G through its constructor row '+v[2]+'; '+v[4])
# headers
hh=collections.OrderedDict()
for h,o,n,I in HD.H: hh.setdefault(h,set()).update(I)
for h in hh: patch('rebuild/include/'+h,open(HD.O+h,encoding='latin1',newline='').read(),T+'/blocks/%s.patch'%os.path.basename(h)[:-2])
import incl
INC={h:set(incl.includers(h)) for h in hh}
HE_rows={(r[0],int(r[1])) for r in HE}
# order of groups: a row goes to the first group (in FAM order by yield) that needs it
order=[g for g,_,_ in FAM]; need=collections.defaultdict(set)
for i,(k,L) in CL.items():
    if k=='auto':
        for a,d,s,nt in L:
            if s in('proven','thin'): need[i].add(a)
own={}; left=set(i for i in need); seq=[]
def cost(g): 
    R=set().union(*[need[i] for i in left if fam(i)==g] or [set()])-set(own); c=[i for i in left if fam(i)==g]; return (len(c),len(c)/max(1,len(R))) if c else (0,0)
gs=[g for g in order]
while gs:
    g=max(gs,key=cost); gs.remove(g); seq.append(g)
    for a in sorted(set().union(*[need[i] for i in left if fam(i)==g] or [set()])): own.setdefault(a,g)
    for a in rows:
        if a not in own and any(fam(i)==g for i in rows[a]['ok']) : own[a]=g
    left={i for i in left if fam(i)!=g}
for a in rows:
    if a in GS: own[a]='HAND'
    own.setdefault(a,'G14')
done=set(); G=[]; closed=set()
NEEDH=lambda a: [os.path.basename(h) for h in hh if a in INC[h] and set(rows[a]['ok'])&hh[h]]
names=dict((g,t) for g,t,_ in FAM)
with open(T+'/RESULTS.tsv','w') as f:
    f.write('row\tsource\tpatch\tkind\tverdict\tgroup\tentries_done_in_this_row\tentries_left_in_this_row\tclaim_needed\theader_first\tgate_header_stop\tnote\thead_blob\n')
    for a in sorted(rows):
        r=rows[a]; b=subprocess.run(['git','-C',W,'hash-object',rel(a)],capture_output=True,text=True).stdout.strip()[:12]
        f.write('\t'.join(['0x'+a.upper(),rel(a),'patches/%s.patch'%a if r['patch'] else 'none (the shared header alone changes it)',r['kind'],'PROVEN',own[a],','.join(map(str,r['ok'])),','.join(map(str,r['left'])) or '-','' if inr(a) else 'outside C range',','.join(NEEDH(a)) or '-',HW[a] if a in GS else '-',re.sub(r'\t','',r['note']),b])+'\n')
    for a,v in sorted(FIN.items()):
        if v[1] not in('PROVEN','no edit') and a not in TH: f.write('\t'.join(['0x'+a.upper(),rel(a),'-','edit','NOT PROVEN: '+v[1],'-','-',','.join(sorted({u[1] for u in FU[a]},key=int)),'' if inr(a) else 'outside C range','-','-',re.sub(r'Z:\S*\\','',v[2])[:300],''])+'\n')
E=open(T+'/EDITS.tsv','w'); E.write('group\tmethod\tfile_or_row\told\tnew\tretail_address\tevidence\tcloses\n')
UN={(int(l.split('\t')[0]),l.split('\t')[1],l.split('\t')[2]):l.rstrip('\n').split('\t')[4] for l in open(T+'/tmp/st.txt')}
XNr={(r[0],int(r[1]),r[2]):(r[3],r[4]) for r in RD('edits.tsv')[1:]}
GX=lambda i:fam(i)
for h in hh:
    cl_=[i for i in hh[h] if CL[i][0]=='auto']; E.write('\t'.join([GX(min(hh[h])),'auto_header','rebuild/include/'+h,'(see the - lines)','blocks/%s.patch'%os.path.basename(h)[:-2],','.join(sorted({'0x'+F[i]['t'].upper() for i in hh[h]})),'; '.join(sorted({EV[i] for i in hh[h]})),','.join(map(str,sorted(cl_))) or '- (part of %s)'%','.join(map(str,sorted(hh[h])))])+'\n')
ndone=0
for a in sorted(rows):
    s=set()
    for i in rows[a]['ok']:
        for d in('self','use','puse'):
            z=XNr.get((a,i,d)); u=[q for q in FU[a] if int(q[1])==i and q[2]==d]
            if not z or (rows[a]['kind']=='edit' and not (u and u[0][3]=='edited')) or (z,i) in s: continue
            s.add((z,i)); E.write('\t'.join([own[a],'auto_respell' if a not in GS else 'hand','0x'+a.upper(),z[0],z[1],'0x'+F[i]['t'].upper(),(EV[i] or '')+('; own name of the row' if d=='self' else ''),str(i) if CL[i][0]=='auto' else '- (part of hand entry %d)'%i if CL[i][0]=='hand' else '-'])+'\n')
for i,(k,L) in sorted(CL.items()):
    if k!='hand': continue
    todo=[(a,d,s,nt) for a,d,s,nt in L if s in('hand','fail','missing') and not (a in GS and nt.startswith('PROVEN'))]
    if not todo and any(a in GS for a,*_ in L): continue
    if not todo: todo=[(F[i]['t'],'self','hand','no use found that spells it: check the binding table line')]
    for a,d,s,nt in todo:
        z=XNr.get((a,i,d),(F[i]['X'],NM[i])); E.write('\t'.join([fam(i),'hand','0x'+a.upper(),z[0],z[1],'0x'+F[i]['t'].upper(),EV[i] or '',str(i)])+'\t'+re.sub(r'Z:\S*\\','',nt)[:260]+'\n')
E.close()
t=open(T+'/EDITS.tsv').read().split('\n'); t[0]+='\twhat_to_do (hand only)'; open(T+'/EDITS.tsv','w').write('\n'.join(t))
# groups
with open(T+'/GROUPS.tsv','w') as f:
    f.write('order\tgroup\ttitle\tcloses\tcloses_so_far\trows_in_C_range\trows_outside_C_range_to_claim\tthin_rows\tshared_headers\tmust_come_first\trisk\n'); have=set(); n=0
    for g in seq:
        R=[a for a in sorted(rows) if own[a]==g]; have|=set(R)
        c=[i for i in need if i not in closed and need[i]<=have]; closed|=set(c); 
        if not R: continue
        hs=[h for h in hh if any(fam(i)==g for i in hh[h])]; first=sorted({h for a in R for h in NEEDH(a)}-{os.path.basename(h) for h in hs})
        n+=1; f.write('\t'.join([str(n),g,names[g],'%d: %s'%(len(c),','.join(map(str,sorted(c)))),str(len(closed)),'%d: %s'%(len([a for a in R if inr(a)]),' '.join(a for a in R if inr(a))),'%d: %s'%(len([a for a in R if not inr(a)]),' '.join(a for a in R if not inr(a))),' '.join(a for a in R if rows[a]['kind']=='thin') or '-',' '.join(hs) or '-','0x0099A300 (held by B) must lose three lines in the same kit; companion rows 00712000 and 007e7280 (patches there) too' if g=='G01' else ('header(s) '+','.join(first)) if first else 'the host tests in patches/tests lose their GetDebugName lines in the same kit' if g=='G03' else '-',
          '; '.join(filter(None,['own name changes too (self_symbols, catalog): '+' '.join(a for a in R if 'OWN NAME ALSO' in rows[a]['note'] or any((a,i,'self') in XNr for i in rows[a]['ok'])),'pick-any copy appears: '+' '.join(a for a in R if '+copy' in rows[a]['note']) if any('+copy' in rows[a]['note'] for a in R) else '']))])+'\n')
print(cnt,'auto closed by groups',len(closed)); print([ (g,) for g in seq])
with open(T+'/OPEN.tsv','w') as f:
    f.write('entry\tlanded_row\tused_name\tlanded_name\twhy_open\n')
    for i,(k,L) in sorted(CL.items()):
        if k=='open': f.write('\t'.join([str(i),'0x'+F[i]['t'].upper(),F[i]['X'],F[i]['P'],EV[i]])+'\n')
with open(T+'/FOR_OTHERS.tsv','w') as f:
    f.write('row\taccount\tfinding\tretail_address\tentry\tentry_closed_by_this_line_alone\n')
    for r in HE:
        i=int(r[1]); f.write('\t'.join(['0x'+r[0].upper(),r[5],('own name ' if r[2]=='self' else 'call ')+r[3]+' -> '+r[4],'0x'+F[i]['t'].upper(),str(i),'yes' if CL[i][0]=='for_others' else 'no: '+CL[i][0]])+'\n')
    X2=lambda *q: f.write('\t'.join(q)+'\n')
    X2('0x0099A300','B','when blocks/CTCScriptedControl, NTCScriptedControl_CActionDropGenericBox and ..TurnToFacePosition land, this row must lose its three lines that define ~CActionBase, ~CActionDropGenericBox and ~CActionTurnToFacePosition (the declarations go); fold_list.tsv lines of ??1CActionBase@CTCScriptedControl, ??1CActionTurnToFacePosition and ??1CAFile at 0x0099A300 lose their use with it','0x0099A300','119,120,121,122','no: must land in the same kit')
    X2('0x00669DF0','B','byte twin of the landed 0x0066A1C0 (~_List_base<CCountedPointer<CCreatureActionBase> >) at a LOWER address, now list_T_00669df0. The corrected order rule would make 0x00669DF0 ~_List_base and 0x0066A1C0 ~list, if both lie in one unit; the note in 0x0066A1C0 (a 5-byte jmp ~list stands behind the list constructor) says the reverse. The order and the caller evidence disagree: please settle it with the 21 pairs','0x0066A1C0','137','no: hand')
    X2('0x009AACE0','B','map<CCharString,CCharString>::clear against its twin 0x009EF320 (_Rb_tree::clear): the two lie in different units, so the order decides nothing; the landed name rests on twelve script calls of map.clear() out of line. I left it as it stands','0x009AACE0','348,349','no: name kept')
# letters-only KIT.tsv
from decor import parse
K=collections.defaultdict(list)
for a in rows:
    if rows[a]['kind']!='edit': continue
    for i in rows[a]['ok']:
        z=XNr.get((a,i,'use'))
        if not z: continue
        try: x,n=parse(z[0]),parse(z[1])
        except Exception: continue
        if x and n and x['l']!=n['l'] and x['l'] in 'AIQ' and n['l'] in 'AIQ' and re.sub(r'@@%s'%x['l'],'@@'+n['l'],z[0],1)==z[1]: K[(F[i]['t'],z[1])].append(a)
with open(T+'/KIT.tsv','w') as f:
    f.write('address\tfamily\tkind\tside\troute\ttarget_spelling\towner_rows\tflags\n')
    for (t_,n),R in sorted(K.items()): f.write('\t'.join(['0x'+t_.upper(),'access','respell','callee','',n,','.join('0x'+a.upper() for a in sorted(set(R))),''])+'\n')
import subprocess as _s; print(_s.run([sys.executable,H+'/testpatch.py'],capture_output=True,text=True).stdout)
print('KIT lines',len(K),'patches',len(os.listdir(T+'/patches')),'rows',len(rows),'models',sum(1 for a in rows if rows[a]['models']))
g=sum(1 for i,(k,L) in CL.items() if k=='hand' and all(s in('proven','thin','held','none') or nt.startswith('PROVEN text') for a,d,s,nt in L)); print('hand entries whose text is proven and only the header policy stops:',g)
print('auto entries with held rows too:',sum(1 for i,(k,L) in CL.items() if k=='auto' and any(s=='held' for *_,s,_ in L)),' rows outside C range in groups:',sum(1 for a in rows if own[a]!='HAND' and not inr(a)),'in',sum(1 for a in rows if own[a]!='HAND' and inr(a)))
# entries whose used name stands: closed by the landed row's own rename, filed above under a sister entry
seen=set()
for l in open(T+'/EDITS.tsv').read().split('\n')[1:]:
    if l: seen|={int(x) for x in re.findall(r'\d+',l.split('\t')[7])}
for fn,c in(('OPEN.tsv',0),('FOR_OTHERS.tsv',4)):
    for l in open(T+'/'+fn).read().split('\n')[1:]:
        if l: seen|={int(x) for x in l.split('\t')[c].split(',')}
for i in sorted(set(range(570))-seen):
    k,L=CL[i]; t_=F[i]['t']; old,new=next((r[3],r[5]) for r in RD('decide.tsv')[1:] if r[1]=='self' and r[2]==t_)
    if k=='for_others': open(T+'/FOR_OTHERS.tsv','a').write('\t'.join(['0x'+t_.upper(),L[0][3],'own name %s -> %s (the callers spell the new name already)'%(old,new),'0x'+t_.upper(),str(i),'yes'])+'\n')
    else: open(T+'/EDITS.tsv','a').write(('' if open(T+'/EDITS.tsv').read().endswith('\n') else '\n')+'\t'.join([own.get(t_,fam(i)) ,'auto_respell' if k=='auto' else 'hand','0x'+t_.upper(),old,new,'0x'+t_.upper(),(EV[i] or '')+'; own name of the row, the callers spell it already',str(i),'' if k=='auto' else L[0][3][:260]])+'\n')
    seen.add(i)
print('entries named in the files:',len(seen))
