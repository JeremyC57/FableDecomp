"""mk4.py : $L/kit_C_ONE_LEFT4 (kit table, HAND, MODEL, edits.patch, extra/*) from the stage $L/w/L4"""
import sys; sys.path.insert(0,__file__.rsplit('/',1)[0]); from lib7 import *; import glob
K='C_ONE_LEFT4'; st=L7+'w/L4/'; D=L7+'kit_%s/'%K; E=D+'extra/'; os.makedirs(E,exist_ok=True); EP='LHA::CEventPlayOptions'
GETR='CIntelligentPointer<CThingAICreature>'
# address: new, old, module, name, evidence, binders
R={'006d4d00':('?Get@?$CIntelligentPointer@VCThingAICreature@@@@QBEPAVCThingAICreature@@XZ','?FUN_006d4d00@CIntelligentPointer_CThing@@QBEPAVCThing@@XZ',GETR,'Get','class proven by the neighbours 0x006D4CE0 and 0x006D4D10 in tc_followed.obj and the RTTI of table 0x0123E7E0; the member is best evidence (?Get@, ??C and the private ?GetPointer@ of this class are in the PDBs and compile to the same jump)',()),
'00c2d0c0':('??0CAtmosLimits@@QAE@JJ@Z','?StoreMembersReturnThis_00c2d0c0@T@@QAEPAU1@HH@Z','CAtmosLimits','CAtmosLimits','constructor; its only caller 0x00C14E40 builds the member at +0x70 of the atmosphere system with it; the class name is descriptive (libpk/CSoundAtmos.h)',()),
'00a0ccd0':('?ReadAsStringUntilCharacter@CWStringParser@@QAE?AVCWideString@@G@Z','?ReadAsStringUntilCharacter@CWStringParser@@QAE?AVCWideString@@_W@Z','CWStringParser','ReadAsStringUntilCharacter',None,()),}
TR='type records of Ego_r.pdb, Ego_d.pdb and FableWin.pdb (method list of the class, its order and parameter types; bits and members agree)'
for a,n,o,c in(('00c0a860','OverrideLoopCount','SetLoopCount','H@Z'),('00c0a880','OverrideInterruptable','SetInterruptable','_N@Z'),('00c0a8a0','OverrideGainFaderSend','SetFlag16','I_N@Z'),('00c0a8c0','OverridePitchFaderSend','SetFlag','I_N@Z')):
    R[a]=('?%s@CEventPlayOptions@LHA@@QAEX%s'%(n,c),'?%s@CEventPlayOptions@LHA@@QAEX%s'%(o,c.replace('I_N','K_N')),EP,n,TR,('00aabf60',) if '8a0'>a[-3:] and a[-3:] in('860','880') else('00aabd50','00aabf60'))
UA,MA='?OnAnimationLoaded@CCombatActionBase@@UAEXXZ','?OnAnimationLoaded@CCombatActionBase@@MAEXXZ'; OA=('0062f3b0','0062f6f0','00867a70','008b8050','008b8700','008b8840')
w=lambda p,L: open(p,'w',newline='').write('\n'.join('\t'.join(l) for l in L)+'\n')
w(D+K+'.tsv',[('address','family','kind','side','route','target_spelling','owner_rows','flags')]+[(a,K,'self','self','hand_port',r[0],','.join((a,)+r[5]),'') for a,r in R.items()]+[('00859ef0',K,'binder','binder','hand_port',MA,','.join(OA),'')])
w(D+'HAND.tsv',[('owner','old','new','target')]+[(o,r[1],r[0],a) for a,r in R.items() for o in(a,)+r[5]]+[(a,UA,MA,'00859ef0') for a in OA])
w(D+'MODEL.tsv',[('row','edit')]+[(a,'the shared STL class (stlport/fable_map.h) in place of the local one; no name of the row changes') for a in('00a96e40','00ad3a10')]+[(a,'the local constant TWO_PI goes, the plain value stands in the expression; no name of the row changes') for a in open(st+'rowsx').read().split()]+[(a,'its file reads engine/CombatActionTurningPredicate.inl, where the local constant TWO_PI goes and the plain value stands in the expression; no name of the row changes') for a in open(st+'unitrows').read().split()])
rd_=lambda p:{q[0].lower():q for q in(l.rstrip('\n').split('\t') for l in open(W+p,encoding='utf-8',errors='replace')) if len(q)>1}
aut=rd_('rebuild/oracles/auto-re-candidates.tsv'); man=rd_('rebuild/manifest/functions.tsv'); H=rd_('rebuild/oracles/descriptive_names.tsv')
ca=[('address','field','old','new')]; oe=ca[:]; mr=[('address','module','name','manifest_name_now','manifest_module_now')]; lb=[('address','name','evidence')]; de=[('action','address','symbol','basis','note')]
for a,r in R.items():
    m,n=r[2],r[3]; q=C()[a]['Module']
    if q!=m: ca.append((a,'Module',q,m))
    if aut[a][1]!=m+'::'+n: oe.append((a,'name',aut[a][1],m+'::'+n))
    if (man[a][1],man[a][2])!=(n,m): mr.append((a,m,n,man[a][1],man[a][2]))
    if r[4]: lb.append((a,m+'::'+n,r[4]+'; the compiled name of the row is '+r[0]))
    if a.startswith('00c0a8'): de.append(('replace',a,r[0],'best-evidence:pdb-type-record','%s is a member of LHA::CEventPlayOptions in the %s was:%s'%(n,TR,r[1])))
assert '00c2d0c0' in H and '006d4d00' not in H and '00a0ccd0' not in H
de+=[('add','006d4d00',R['006d4d00'][0],'best-evidence:pdb-class-member',R['006d4d00'][4]),
('replace','00c2d0c0',R['00c2d0c0'][0],'style','constructor of the member at +0x70 of the libpk atmosphere system (two counters, 0 and the limit); libpk is in no PDB name set and has no RTTI; class name as libpk/CSoundAtmos.h declares it and 0x00C14E40 uses it was:'+R['00c2d0c0'][1]),
('add','00a0ccd0',R['00a0ccd0'][0],H['00a0cbb0'][2],'PDB name [Ego_r] '+R['00a0ccd0'][1]+" in VC7.1's default wchar_t mangling: the PDB spells native wchar_t `_W`, the lane builds `unsigned short` `G`")]
for f,x in(('CATALOG_EDITS',ca),('ORACLE_EDITS',oe),('MANIFEST_RELABEL',mr),('LABELS',lb),('DESCRIPTIVE',de)): w(E+f+'.tsv',x); print(f,len(x)-1)
w(E+'NOHOME_BOOK.tsv',[('symbol','shape','source','note'),('??1?$list@PAVCObserver@NUISystem@@V?$allocator@PAVCObserver@NUISystem@@@std@@@std@@QAE@XZ','addr:0042b702',K,'0x0042B702 is `jmp 0x0042AC25`, the destructor of std::list<NUISystem::CObserver*>; no row has it as its own function, six rows hold a copy')])
w(E+'LEFT.tsv',[('owner','target','X','P','reason'),('00bfeed8','00bfeed8','-','-','library function whose compiler-made name cannot be written in C++ (docs/pipeline/LIBRARY_SIGNATURES.md); the row stays genuine, its callers and the table line use ??_M@YGXPAXIHP6EX0@Z@Z'),('004a97c0','004a97c0','-','-','no landed row: 5 bytes, jmp 0x00A01B50, one of two copies for CIntelligentPointer<CThing>'),('004a97d0','004a97d0','-','-','no landed row: 5 bytes, jmp 0x00A01B50, one of two copies for CIntelligentPointer<CThing>')])
P=[]
for p in sorted(glob.glob(st+'rebuild/**/*.*',recursive=True)):
    q=p[len(st):]
    if open(W+q,'rb').read()!=open(p,'rb').read() or 1:
        r=subprocess.run(['git','diff','--no-index','--binary','--full-index','--',W+q,os.path.abspath(p)],capture_output=True,cwd=W).stdout; 
        if r: P.append(r.replace(('a'+W+q).encode(),('a/'+q).encode()).replace(('b'+os.path.abspath(p)).encode(),('b/'+q).encode()))
open(D+'edits.patch','wb').write(b''.join(P)); print('patch files',len(P))
