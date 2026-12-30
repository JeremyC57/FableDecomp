"""mkinput.py KIT STAGE OBJDIR OUT : the kit's input folder (src, tests, hdr, tables) as the pre-check (lanes/ahead) and the packer read it, from the stage and STAGE/tab. Tables that are written by hand stay (EXPECTED_ADD, LABELS, MANIFEST_RELABEL, CATALOG_EDITS, README)."""
import sys,shutil,hashlib,glob,re
from base import *
kit,st,od,out=sys.argv[1:5]; st+='/'; out+='/'; rows=open(st+'rows').read().split(); T=st+'tab/'; g2=open(st+'g2').read().split()
for d in('src','tests','hdr'): shutil.rmtree(out+d,ignore_errors=True); os.makedirs(out+d)
n=0
for a in rows:
    p=st+'rebuild/src/compiled/'+ent[a]['Source']; b=open(p,'rb').read(); assert b!=open(W+'rebuild/src/compiled/'+ent[a]['Source'],'rb').read(),('equal to HEAD',a); open(out+'src/%s.cpp'%a,'wb').write(b)
    q=st+'rebuild/tests/'+ent[a]['TestSource']
    if os.path.exists(q): shutil.copyfile(q,out+'tests/%s.cpp'%a); n+=1
H=sorted(glob.glob(st+'rebuild/include/**/*.h',recursive=True)); [shutil.copyfile(h,out+'hdr/'+os.path.basename(h)) for h in H]
w=lambda f,L: open(out+f,'w',encoding='latin1',newline='').write(''.join(l.rstrip('\n')+'\n' for l in L))
w('rows.txt',rows); w('HDRPATH.tsv',['%s\t%s'%(os.path.basename(h),h[len(st):]) for h in H]); NEWH=[h for h in H if not os.path.exists(W+h[len(st):])]; w('NEW',[h[len(st):] for h in NEWH])
for f in('HAND.tsv','KIT.tsv','TABLE_ADD.tsv'): shutil.copyfile(T+f,out+f)
if os.path.exists(T+'TABLE_HELD.tsv'): open(out+'TABLE_ADD.tsv','a').write(open(T+'TABLE_HELD.tsv').read())      # deletes that respell_batch holds back for a row without a census entry
L=[l.replace('\tLOOK: ','\t') for l in open(T+'DESCRIPTIVE.tsv',encoding='latin1')]; HL={l.split('\t')[0]:l.split('\t')[1] for l in open(W+'rebuild/oracles/descriptive_names.tsv',encoding='latin1') if l.count('\t')>1}
L=[('replace'+l[3:].rstrip('\n')+' was:'+HL[l.split('\t')[1]] if l.startswith('add\t') and HL.get(l.split('\t')[1],l.split('\t')[2])!=l.split('\t')[2] else l) for l in L]      # a line that HEAD has under the old name is replaced
NN=lambda x: re.sub(r'\?A0x[0-9a-f]{8}','?A0x',x); seen=set(); L0=L; L=[]
for l in L0:                                                   # one line per address; a line that HEAD has already (but for the number of an unnamed namespace) stays as it is
    q=l.split('\t')
    if len(q)>2 and re.fullmatch('[0-9a-f]{8}',q[1]):
        if q[1] in seen or NN(HL.get(q[1],''))==NN(q[2]): continue
        seen.add(q[1])
    L.append(re.sub(r' R1_\w+\.patch( \(R1 plan\))? holds[^.]*\.| R1_\w+\.patch compiled the bool form equal\.','',l))
SDK={'?SetError@CCodaContext@@QAEXH@Z','?ReadyToProcess@CSalPlatform@@QAE_NXZ','?ProcessOutput@CSalPlatform@@QAEHXZ','?Process@CCodaEnvironment@@QAEXXZ','?sal_gainToLevel@@YAHM@Z','?SetPlayCursor@CCodaSource@@QAEXI@Z','?CalcPitchLFO@CSalBaseVoice@@IAEXPBU_CPITCHLFO@@@Z',
 '?CalcMultiFuncLFO@CSalSwBaseVoice@@AAEXPBU_CMULTIFUNCLFO@@@Z','?Create@CFloatReverbParameterTranslator@@QAEXPAVCFloatReverbConstants@@@Z','?CODA_Error@@3HA'}   # whole symbols found in the SDK's CODAApi.lib
L.append('add\t00c334f0\t_CODA_Release@4\tone-source:gamecoda-sdk\tGameCODA SDK 2.10, whole symbol in CODAApi.lib; the wrapper stands after CODA_Create 00c334d0 and the destructor of CAudioResources releases the context with it')
L.append('add\t00c2a150\t?Release@PKCSemaphore@@QAEXXZ\tbest-evidence\tclass from the trace file string PKCSemaphore.cpp of the body, member name of the landed home row and its caller 00c1a9c0 (no PDB, no RTTI)')
HB={}                                                             # ?A0x names: the number that the head's readers have, else that of the first row of the kit (the builder puts in the numbers of the built objects)
for l in open(W+'rebuild/oracles/reloc_bindings.tsv',encoding='latin1'):
    q=l.split('\t')
    if '?A0x' in q[0]: HB.setdefault((q[1],NN(q[0])),q[0])
for l in sorted(open(T+'HAND.tsv')):
    q=l.rstrip('\n').split('\t')
    if '?A0x' in q[2]: HB.setdefault((q[3],NN(q[2])),q[2])
for i,l in enumerate(L):
    q=l.rstrip('\n').split('\t')
    if q[2] in SDK: q[3]='one-source:gamecoda-sdk'
    if '?A0x' in q[2]: q[2]=HB[q[1],NN(q[2])]
    L[i]='\t'.join(q)
w('DESCRIPTIVE.tsv',L)
tp={l.split('\t')[0]:l.split('\t')[1] for l in open(od+'/tests.tsv')}; two={l.split('\t')[0]:l.rstrip('\n').split('\t')[2] for l in open(T+'MODEL_TESTS_2.tsv')}
M=['address\ttest\twhy']
for a in rows:
    if tp[a]!='PASS alone': continue
    M.append('%s\trebuild/tests/%s\t%s'%(a,ent[a]['TestSource'],two[a] if a in g2 else 'names only: the object is HEAD\'s byte for byte, only symbol names differ; the test holds its own copy of the function'))
w('MODEL_TESTS.tsv',M)
w('BASE.tsv',sorted('/%s\t%s'%(p,hashlib.sha1(open(W+p,'rb').read()).hexdigest()) for p in ['rebuild/src/compiled/'+ent[a]['Source'] for a in rows]+[h[len(st):] for h in H if h not in NEWH]))
w('STATE.txt',['PREPARED, NOT BUILT. Base of the texts: '+os.popen('git -C %s rev-parse HEAD'%W).read().strip()])
print('src',len(rows),'tests',n,'hdr',len(H),'MODEL_TESTS lines',len(M)-1,'of these grade 2',sum(a in g2 and tp[a]=='PASS alone' for a in rows))
