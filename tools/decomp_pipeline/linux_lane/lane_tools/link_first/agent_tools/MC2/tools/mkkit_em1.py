import os,hashlib,shutil,sys,subprocess
S=os.environ['S']; W=os.environ['W']; WK=os.environ['FABLE_P5_WORK']
KN='MC2_EM_1'; K=f'{S}/missing_code/kits/{KN}'; PEND=f'rebuild/candidates/manual/pending/2026-12-18_autoport/{KN}'
shutil.rmtree(K,ignore_errors=True); os.makedirs(K+'/logs')
sys.path.insert(0,S+'/missing_code/tools'); from xdis import rd
R=W+'/rebuild/candidates/manual/pending/2026-12-15_advisor_work/r14'
for f in 'BOUNDS CATALOG_EDITS DESCRIPTIVE EXPECTED_MOVES GAPS MANIFEST_RELABEL OPTION_S ORACLE_EDITS OWNERS RENAMED RESIDUAL_OK TABLE_CHANGES VT_ACCEPT LABELS'.split():
    open(f'{K}/{f}.tsv','w').write(open(f'{R}/{f}.tsv').readline())
for f in 'BOOK_EXTRA.txt HDR_AS_HEAD.txt OWNER_DEFINERS.txt HEAD_LEAF.tsv DEFINERS.txt'.split(): open(f'{K}/{f}','w').close()
shutil.copy(W+'/tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/land_check.stub.sh',K+'/land_check.sh')
ROWS=[
 ('00b11c70','NParticleEngine::CPSCEmitterGeneric','Update',1603,'NParticleEngineCPSCEmitterGeneric_Update','',
  '?Update@CPSCEmitterGeneric@NParticleEngine@@UAEXAAVCParticleSystem@2@ABV?$CParticleUpdateParameters@KK@2@AA_N@Z','RELOCATION_MATCH',
  'the CPSCBase::Update slot of the CPSCEmitterGeneric vtable (ptr 0x012A0050); FableWin.pdb + Ego_r.pdb'),
]
def sha(b): return hashlib.sha1(b).hexdigest()
def head(p): return subprocess.run(['git','-C',W,'show','HEAD:'+p],capture_output=True).stdout
files=[];nr=[];bounds=[];ss=[];rl=[]
def stage(p,txt,kind,old=''):
    os.makedirs(os.path.dirname(f'{K}/stage/{p}'),exist_ok=True); open(f'{K}/stage/{p}','w',newline='\n').write(txt)
    files.append([p,sha(txt.encode()),str(txt.count('\n')),f'{PEND}/stage/{p}',kind,old])
for a,mod,name,n,fb,fl,leaf,g,ev in ROWS:
    D=f'{a[:2]}/{a[2:4]}'; base=f'{fb}_{a}'
    stage(f'rebuild/src/compiled/{D}/{base}.cpp',open(f'{WK}/src3/{a}.cpp').read(),'new row source')
    stage(f'rebuild/tests/{D}/{base}_test.cpp',open(f'{WK}/tests/{a}_test.cpp').read(),'new row test')
    nr.append([a,mod,name,str(n),rd(int(a,16),n).hex(),f'{D}/{base}.cpp',f'{D}/{base}_test.cpp',f'{a}_TEST PASS',fl,'','add'])
    bounds.append([a,str(n),f'{mod}::{name}',f'{KN}: {ev}; manifest gap of the previous row; extent = ret + int3 padding to the next start'])
    ss.append([a,leaf,g,leaf]); rl.append(a)
# replaced files: three shared headers get guarded add-only opt-ins (HEAD text), and the landed 0x00B10220 row is respelt
P={}
P['rebuild/include/engine/CPSCEmitterGeneric.h']=("""    void GenerateParticle(CParticleSystem& system, const CParticleUpdateParameters<unsigned long, unsigned long>& params, float creationTime);
#endif
""",'after',"""#ifdef FABLE_RETAIL_CPSCEMITTERGENERIC_UPDATE
 // Opt-in (MC2, row 0x00B11C70): FableWin.pdb / Ego_r.pdb
 // ?Update@CPSCEmitterGeneric@NParticleEngine@@UAEXAAVCParticleSystem@2@ABV?$CParticleUpdateParameters@KK@2@AA_N@Z (the CPSCBase slot)
 // and the private ?CalcIsFinishedGeneratingParticles@CPSCEmitterGeneric@NParticleEngine@@ABE_NXZ (out of line, 0x00B10220).
 // Declarations only: no layout change.
public:
    virtual void Update(CParticleSystem& system, const CParticleUpdateParameters<unsigned long, unsigned long>& params, bool& alive);
private:
    bool CalcIsFinishedGeneratingParticles() const;                                    // 0x00B10220
#endif
""")
P['rebuild/include/engine/CParticleUpdateParameters.h']=(" CVectorMap<K,C3DVector,CParticleUpdateCCompareVector<K> > VectorParams;\n",'before',"""#ifdef FABLE_RETAIL_CPARTICLEUPDATEPARAMETERS_GETUPDATEPARAMDESC
 // Opt-in (MC2, row 0x00B11C70 CPSCEmitterGeneric::Update): FableWin.pdb / Ego_r.pdb
 // ?GetUpdateParamDesc@?$CParticleUpdateParameters@KK@NParticleEngine@@QBE_NAAV?$CParticleUpdateParamDesc@KK@2@ABK@Z (out of line,
 // 0x00B15B50). Declaration only: no layout change.
 bool GetUpdateParamDesc(CParticleUpdateParamDesc<K,V>& desc,const K& key)const;
#endif
""")
P['rebuild/include/engine/CParticleEmitter.h']=(" void Kill();                                                          // 0x00AEE8C0\n#endif\n",'after',"""#ifdef FABLE_RETAIL_CPARTICLEEMITTER_ISPARTICLECREATIONDISABLED
 // Opt-in (MC2, row 0x00B11C70 CPSCEmitterGeneric::Update): FableWin.pdb / Ego_r.pdb
 // ?IsParticleCreationDisabled@CParticleEmitter@NParticleEngine@@QBE_NXZ (inline in retail: bit 6 of the +0x40 word,
 // `mov al,[edx+40h] ; shr al,6 ; test al,1` at 0x00B1218B). No layout change.
 bool IsParticleCreationDisabled() const { return ParticleCreationDisabled; }
#endif
""")
for p,(anc,where,add) in P.items():
    t=head(p).decode()
    assert t.count(anc)==1,p
    t=t.replace(anc,(add+anc) if where=='before' else (anc+add))
    open(f'{WK}/hdr_em/'+os.path.basename(p),'w',newline='\n').write(t)
    stage(p,t,'replace',sha(head(p)))
CF='rebuild/src/compiled/00/b1/CPSCEmitterGeneric_CalcIsFinishedGeneratingParticles_00b10220.cpp'
assert head(CF)
stage(CF,open(f'{WK}/src3/00b10220.cpp').read(),'replace',sha(head(CF)))
CT='rebuild/tests/00/b1/CPSCEmitterGeneric_CalcIsFinishedGeneratingParticles_00b10220_test.cpp'
assert head(CT)
stage(CT,open(f'{WK}/tests/00b10220_test.cpp').read(),'replace',sha(head(CT)))
NEWLEAF='?CalcIsFinishedGeneratingParticles@CPSCEmitterGeneric@NParticleEngine@@ABE_NXZ'
ss.append(['00b10220',NEWLEAF,'RELOCATION_MATCH',NEWLEAF])
open(f'{K}/OWNERS.tsv','a').write(f'00b10220\t{NEWLEAF}\n')
open(f'{K}/RENAMED.tsv','a').write('?CalcIsFinishedGeneratingParticles@CPSCEmitterGeneric@@QBE_NXZ\t00b10220\n')
open(f'{K}/HEAD_LEAF.tsv','a').write('00b10220\t?CalcIsFinishedGeneratingParticles@CPSCEmitterGeneric@@QBE_NXZ\n')
w=lambda f,hdr,L,mode='a': open(f'{K}/{f}',mode).write(((hdr+'\n') if hdr else '')+''.join('\t'.join(r)+'\n' for r in L))
w('FILES.tsv','staged_path\tsha1\tlines\tscratch_location\tkind\thead_sha1',files,'w')
w('NEW_ROWS.tsv','address\tmodule\tname\tlength\tbytes\tsource\ttest\tpass\tflags\tcompiler\tmanifest',nr,'w')
w('BOUNDS.tsv',None,bounds); w('SELF_SYMBOLS.tsv',None,ss,'w')
open(f'{K}/ROWS.txt','w').write('\n'.join(rl)+'\n'); shutil.copy(f'{K}/ROWS.txt',f'{K}/rows.txt')
open(f"{K}/EXPECTED_MOVES.tsv","a").write("00b10220\tagree_unverified\tagree_pdb\n00b11c70\t-\tagree_pdb\n")
print('built',K)
