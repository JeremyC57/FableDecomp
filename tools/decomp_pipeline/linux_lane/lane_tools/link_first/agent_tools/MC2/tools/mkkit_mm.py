import os,re,hashlib,shutil,sys,subprocess
S=os.environ['S']; W=os.environ['W']; WK=os.environ['FABLE_P5_WORK']
KN='MC2_MMVEC_1'; K=f'{S}/missing_code/kits/{KN}'; PEND=f'rebuild/candidates/manual/pending/2026-12-18_autoport/{KN}'
shutil.rmtree(K,ignore_errors=True); os.makedirs(K+'/logs')
sys.path.insert(0,S+'/missing_code/tools'); from xdis import rd
R=W+'/rebuild/candidates/manual/pending/2026-12-15_advisor_work/r14'
for f in 'BOUNDS CATALOG_EDITS DESCRIPTIVE EXPECTED_MOVES GAPS MANIFEST_RELABEL OPTION_S ORACLE_EDITS OWNERS RENAMED RESIDUAL_OK TABLE_CHANGES VT_ACCEPT LABELS'.split():
    open(f'{K}/{f}.tsv','w').write(open(f'{R}/{f}.tsv').readline())
for f in 'BOOK_EXTRA.txt HDR_AS_HEAD.txt OWNER_DEFINERS.txt HEAD_LEAF.tsv DEFINERS.txt'.split(): open(f'{K}/{f}','w').close()
shutil.copy(W+'/tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/land_check.stub.sh',K+'/land_check.sh')
T='std::vector<CMinimapData::MinimapTheme>'
# addr, module, name, len, file base, draft, leaf, callers, comment
ROWS=[
 ('006436c0',T,'_M_fill_insert',272,'stdvector_Mfillinsert','mm/6436c0.b.cpp',
  '?_M_fill_insert@?$vector@W4MinimapTheme@CMinimapData@@V?$allocator@W4MinimapTheme@CMinimapData@@@std@@@std@@QAEXPAW4MinimapTheme@CMinimapData@@IABW434@@Z',
  'the landed resize 0x00643890 (call 0x006438D2) binds this spelling',
  'STLport 4.6 _M_fill_insert; the counted copy-backward loop is expanded inline (0x00643736..0x00643742, /Gr), and the free helpers are\n//   the out-of-line __fastcall COMDATs retail calls: __uninitialized_copy 0x006433D0 (twice), fill 0x006431E0 (twice), uninitialized_fill_n\n//   0x00643430; _M_insert_overflow 0x006435A0 is its own row (FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY).'),
 ('006435a0',T,'_M_insert_overflow',227,'stdvector_Minsertoverflow','mm/6435a0.A.cpp',
  '?_M_insert_overflow@?$vector@W4MinimapTheme@CMinimapData@@V?$allocator@W4MinimapTheme@CMinimapData@@@std@@@std@@IAEXPAW4MinimapTheme@CMinimapData@@ABW434@ABU__false_type@2@I_N@Z',
  'called only from _M_fill_insert 0x006436C0 (0x006437C7, `push 0` = atend false)',
  'STLport 4.6 _M_insert_overflow(__false_type): malloc 0x00BFEA0E / free 0x00BFEA14, the copy and fill loops expanded inline\n//   (FABLE_RETAIL_STLP_VECTOR alone, as the overflow row of the CThingMapCell unit 0x0085E2F0).'),
 ('006431e0','std','fill',31,'std_fillMinimapTheme','mm/6431e0.b.cpp',
  '??$fill@PAW4MinimapTheme@CMinimapData@@W412@@std@@YIXPAW4MinimapTheme@CMinimapData@@0ABW412@@Z',
  'called only from _M_fill_insert 0x006436C0 (0x0064374D, 0x006437A7)','the __fastcall fill COMDAT (FABLE_RETAIL_STLP_FILL_NOINLINE), `ret 4`.'),
 ('00643430','std','uninitialized_fill_n',34,'std_uninitializedfilln','mm/643430.b.cpp',
  '??$uninitialized_fill_n@PAW4MinimapTheme@CMinimapData@@IW412@@std@@YIPAW4MinimapTheme@CMinimapData@@PAW412@IABW412@@Z',
  'called from _M_fill_insert 0x006436C0 (0x00643766)','the __fastcall uninitialized_fill_n COMDAT (FABLE_RETAIL_STLP_UNINITIALIZED_FILL_N_NOINLINE), `ret 4`.'),
 ('006433d0','std','__uninitialized_copy',38,'std_uninitializedcopyMinimapTheme','mm/6433d0.b.cpp',
  '??$__uninitialized_copy@PAW4MinimapTheme@CMinimapData@@PAW412@@std@@YIPAW4MinimapTheme@CMinimapData@@PAW412@00ABU__false_type@0@@Z',
  'called only from _M_fill_insert 0x006436C0 (0x00643718, 0x00643786)','the __fastcall __uninitialized_copy(__false_type) COMDAT (FABLE_STLP_OUTOFLINE_UNINIT_COPY), `ret 8`.'),
]
files=[];nr=[];bounds=[];ss=[];rl=[];labels=[]
for a,mod,name,n,fb,draft,leaf,callers,shape in ROWS:
    body=open(f'{WK}/{draft}').read()
    hdr=f'''// {mod}::{name} 0x{a.upper()} (missing-code kit {KN}; new manifest row)
// Leaf: {leaf}
// Flags: /O2 /Oy /W3 /Gr
// Retail: Fable.exe @ 0x{a.upper()}, {n} bytes (+ int3 padding).
// Identity (element type proven): {callers}. The unit is vector<CMinimapData::MinimapTheme> (Ego_r.pdb
//   CMinimapData::MinimapThemeList, the class's only vector of that element; FableWin.pdb names its resize
//   ?resize@?$vector@W4MinimapTheme@CMinimapData@@...); retail has no ICF, so this address is that one instantiation.
// Shape: {shape}
// Model: the shared STLport 4.6 vector (stlport/fable_containers.h) with the opt-ins of the landed /Gr vector<NThingMap::CThingMapCell>
//   unit (0x0085E6C0 / 0x0085D6C0 / 0x0085DC30 / 0x0085DBD0 / 0x0085E2F0), over engine/CMinimapData.h's MinimapTheme (its PASS31
//   view and the prerequisite opt-ins of the landed 0x00642AA0 CMinimapData::PopulateMinimapThemeList). /Gr: every free helper of the
//   unit is __fastcall in retail (ecx / edx), and only under /Gr does VC7.1 expand __copy_backward_ptrs inside _M_fill_insert (253 v 272).
'''
    src=hdr+body
    D=f'{a[:2]}/{a[2:4]}'; base=f'{fb}_{a}'
    sp=f'rebuild/src/compiled/{D}/{base}.cpp'; tp=f'rebuild/tests/{D}/{base}_test.cpp'
    for p,txt,kind in [(sp,src,'new row source'),(tp,open(f'{WK}/mmt/{a}_test.cpp').read(),'new row test')]:
        os.makedirs(os.path.dirname(f'{K}/stage/{p}'),exist_ok=True); open(f'{K}/stage/{p}','w',newline='\n').write(txt)
        files.append([p,hashlib.sha1(txt.encode()).hexdigest(),str(txt.count('\n')),f'{PEND}/stage/{p}',kind,''])
    nr.append([a,mod,name,str(n),rd(int(a,16),n).hex(),f'{D}/{base}.cpp',f'{D}/{base}_test.cpp',f'{a}_TEST PASS','/Gr','','add'])
    bounds.append([a,str(n),f'{mod}::{name}',f'{KN}: {callers}; inside the manifest gap of the previous row; extent = ret + int3 padding to the next start'])
    g='RELOCATION_MATCH' if a in ('006436c0','006435a0') else 'MATCH'
    ss.append([a,leaf,g,leaf]); rl.append(a)
w=lambda f,hdr,L,mode='a': open(f'{K}/{f}',mode).write(((hdr+'\n') if hdr else '')+''.join('\t'.join(r)+'\n' for r in L))
w('FILES.tsv','staged_path\tsha1\tlines\tscratch_location\tkind\thead_sha1',files,'w')
w('NEW_ROWS.tsv','address\tmodule\tname\tlength\tbytes\tsource\ttest\tpass\tflags\tcompiler\tmanifest',nr,'w')
w('BOUNDS.tsv',None,bounds); w('SELF_SYMBOLS.tsv',None,ss,'w')
open(f'{K}/ROWS.txt','w').write('\n'.join(rl)+'\n'); shutil.copy(f'{K}/ROWS.txt',f'{K}/rows.txt')
open(f'{K}/EXPECTED_MOVES.tsv','a').write(''.join(f'{a}\t-\tagree_std\n' for a in ['006435a0','006431e0','00643430','006433d0']))
print('built',K)
