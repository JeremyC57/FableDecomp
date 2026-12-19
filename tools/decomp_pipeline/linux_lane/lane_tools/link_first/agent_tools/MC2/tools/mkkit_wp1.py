import os,hashlib,shutil,sys,subprocess
S=os.environ['S']; W=os.environ['W']; WK=os.environ['FABLE_P5_WORK']
KN='MC2_WP_1'; K=f'{S}/missing_code/kits/{KN}'; PEND=f'rebuild/candidates/manual/pending/2026-12-18_autoport/{KN}'
shutil.rmtree(K,ignore_errors=True); os.makedirs(K+'/logs')
sys.path.insert(0,S+'/missing_code/tools'); from xdis import rd
R=W+'/rebuild/candidates/manual/pending/2026-12-15_advisor_work/r14'
for f in 'BOUNDS CATALOG_EDITS DESCRIPTIVE EXPECTED_MOVES GAPS MANIFEST_RELABEL OPTION_S ORACLE_EDITS OWNERS RENAMED RESIDUAL_OK TABLE_CHANGES VT_ACCEPT LABELS'.split():
    open(f'{K}/{f}.tsv','w').write(open(f'{R}/{f}.tsv').readline())
for f in 'BOOK_EXTRA.txt HDR_AS_HEAD.txt OWNER_DEFINERS.txt HEAD_LEAF.tsv DEFINERS.txt'.split(): open(f'{K}/{f}','w').close()
shutil.copy(W+'/tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/land_check.stub.sh',K+'/land_check.sh')
ROWS=[
 ('009a5b60','CSystemManager','WinProcedure',1382,'CSystemManager_WinProcedure','',
  '?WinProcedure@CSystemManager@@CGJPAUHWND__@@IIJ@Z','RELOCATION_MATCH',
  'the window class procedure InitWindow 0x009A64B0 registers (lpfnWndProc); Ego_r.pdb + FableWin.pdb; three switch tables to 0x009A60C6'),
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
# replaced files: the three shared headers get guarded add-only opt-ins, applied to the HEAD text
P={}
P['rebuild/include/engine/CSystemManager.h']=('#ifdef FABLE_RETAIL_CSYSTEMMANAGER_PROFILEMANAGER\npublic:','before',"""#ifdef FABLE_RETAIL_CSYSTEMMANAGER_WINPROCEDURE
private:
 // Opt-in (row 0x009A5B60 CSystemManager::WinProcedure, the window class procedure InitWindow 0x009A64B0 registers):
 // Ego_r.pdb / FableWin.pdb ?WinProcedure@CSystemManager@@CGJPAUHWND__@@IIJ@Z (private static __stdcall) and the private
 // members it calls out of line: ?ActivateWindow@CSystemManager@@CIXPAV1@_N@Z 0x009A5A50, ?SetHasInputFocus@CSystemManager@@AAEX_N@Z
 // 0x009A5A30, ?SetAsActive@CSystemManager@@AAEX_N@Z 0x009A5270. Declarations only; no layout change.
 static long __stdcall WinProcedure(HWND hWnd, unsigned int msg, unsigned int wParam, long lParam);   // 0x009A5B60
 static void __fastcall ActivateWindow(CSystemManager* manager, bool active);                          // 0x009A5A50
 void SetHasInputFocus(bool focus);                                                                    // 0x009A5A30
 void SetAsActive(bool active);                                                                        // 0x009A5270
public:
#endif
""")
P['rebuild/include/engine/CInkeyBuffer.h']=('    bool GetChar(wchar_t*,bool*);\n','after',"""#ifdef FABLE_RETAIL_CINKEYBUFFER_ADDCHAR
    // Opt-in (row 0x009A5B60 CSystemManager::WinProcedure, WM_CHAR): FableWin.pdb ?AddChar@CInkeyBuffer@@QAEX_W_N@Z, out of line at
    // 0x00A5FA70 (`push pressed ; push char ; mov ecx,offset GInkeyBuffer`). Declaration only; the lane's wchar_t mangles `G`.
    void AddChar(wchar_t character, bool pressed);                       // 0x00A5FA70
#endif
""")
P['rebuild/include/engine/CDisplayManager.h']=(' bool SwapScreens();                                                    // 0x009BEEB0 ?SwapScreens@CDisplayManager@@QAE_NXZ\n','after',"""#ifdef FABLE_RETAIL_CDISPLAYMANAGER_GETGAMMA
 // Opt-in (row 0x009A5B60 CSystemManager::WinProcedure): FableWin.pdb ?GetGamma@CDisplayManager@@QBEMXZ, inline in retail
 // (WinProcedure reads Gamma +0x2C4 in place: `mov edx,[ecx+2C4h]`). Body descriptive. No layout change.
 float GetGamma() const { return Gamma; }
#endif
""")
for p,(anc,where,add) in P.items():
    t=head(p).decode()
    assert t.count(anc)==1,p
    t=t.replace(anc,(add+anc) if where=='before' else (anc+add))
    open(f'{WK}/hdr_wp/'+os.path.basename(p),'w',newline='\n').write(t)
    stage(p,t,'replace',sha(head(p)))
w=lambda f,hdr,L,mode='a': open(f'{K}/{f}',mode).write(((hdr+'\n') if hdr else '')+''.join('\t'.join(r)+'\n' for r in L))
w('FILES.tsv','staged_path\tsha1\tlines\tscratch_location\tkind\thead_sha1',files,'w')
w('NEW_ROWS.tsv','address\tmodule\tname\tlength\tbytes\tsource\ttest\tpass\tflags\tcompiler\tmanifest',nr,'w')
w('BOUNDS.tsv',None,bounds); w('SELF_SYMBOLS.tsv',None,ss,'w')
open(f'{K}/ROWS.txt','w').write('\n'.join(rl)+'\n'); shutil.copy(f'{K}/ROWS.txt',f'{K}/rows.txt')
open(f"{K}/EXPECTED_MOVES.tsv","a").write("009a5b60\tagree_unverified\tsplit_fixable\n")
open(f'{K}/NAME_FIXES.tsv','w').write('address\tlanded_spelling\tproven_spelling\tbinder\tnote\n'
 '009a5b60\t?SystemManagerWndProc@@YGJPAXIIJ@Z\t?WinProcedure@CSystemManager@@CGJPAUHWND__@@IIJ@Z\t009a64b0\tCSystemManager::InitWindow 0x009A64B0 stores its stand-in free-function spelling into WinClass.lpfnWndProc (reloc_bindings); Ego_r.pdb + FableWin.pdb name the private static member\n'
 '009a5a30\t?CSystemManager_SetHasInputFocus@@YIXPAVCSystemManager@@H_N@Z\t?SetHasInputFocus@CSystemManager@@AAEX_N@Z\t009a5a30\tthe landed self row is a free __fastcall stand-in (dummy edx); Ego_d.pdb / FableWin.pdb ?SetHasInputFocus@CSystemManager@@AAEX_N@Z (thiscall, `ret 4`); this kit binds the PDB spelling\n'
 '00a5fa70\t?AddChar@CInkeyBuffer@@QAEXGE@Z\t?AddChar@CInkeyBuffer@@QAEXG_N@Z\t00a5fa70\tthe landed self row spells (unsigned short, unsigned char); FableWin.pdb ?AddChar@CInkeyBuffer@@QAEX_W_N@Z is (wchar_t, bool), which the lane (no /Zc:wchar_t) mangles G_N (same wchar_t case as descriptive_names 00540320); this kit binds G_N\n')
print('built',K)
