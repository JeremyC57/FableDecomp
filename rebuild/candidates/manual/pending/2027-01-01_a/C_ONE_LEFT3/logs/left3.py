"""left3.py : follow-up lines in LEFT.tsv of C_ONE_LEFT3 (owner target X P reason) and, without the reread list, in keep/ED6/LEFTOVERS3.tsv; repeatable"""
import os,sys,glob
S=os.environ['S']; K=S+'/keep/ED6/'; N=S+'/lanes/ED2/n1/'; sys.argv=['x']; src=open(K+'cmp3.py').read(); exec(src[:src.index('\nimport re')])
def sym(d,a,*w): return next(k for k in funcs(d+'/%s.obj'%a) if all(x in k for x in w))
H1=N+'w/h1/on/obj'; P5=S+'/lanes/LK2/lp5/obj'; R=[]; T3='00afcc30 00b03ca0 00b1f200'.split(); I='by resize only, with the end as position, so its word loops run over 0 elements. '
for s,h,w in (('_M_fill_insert@?$vector@V','00afe7c0','used, 795 bytes, home 308. New elements get the copy constructor written out, as in Fable.exe; where existing elements move or are filled the copy takes the three words of a CArray<long>, Fable.exe calls vector<long>::operator= 0x00454886 (in 0x00AFE530 and 0x00AFE660). WRONG CODE: two arrays would share one block. Reached '+I),
 ('?resize@?$vector@V?$CArray','00afe910','used, 165 bytes, home 98. The shrink path has erase written out with a word copy (Fable.exe: 0x00AF7910, 0x00AF72D0, 0x00454886). WRONG CODE, but the erased range always ends at the end: 0 elements move. '),
 ('_M_insert_overflow@?$vector@V?$CArray','00afe6f0','used, 617 bytes, home 203. All copy constructors written out; does the same as the home (read). '),('_M_fill_insert@?$vector@J','00440f00','used, 481 bytes, home 276. Longs, moved with memmove; nothing can be shared. ')):
    x=sym(H1,'00b1f200',s); z=' Next kit: C_CARRAY_1. Measured: with switches of fable_containers.h and inline_depth(0) round x_copy, _Construct and _M_clear every copy is right but _M_insert_overflow (201 v 203: it calls _Construct, the home expands it).' if h=='00afe6f0' else ''
    R+=[(a,h,x,x,w+'Read from both listings, not run. In Fable.exe the two direct callers of 0x00AFE7C0 and the eight of 0x00AF7910 pass the end as well.'+z) for a in T3]
L=[l.rstrip('\n') for l in open(K+'L3/left12_landed.txt')]; G={}
for l in L:
    p=[x.strip() for x in l.split('|')]; a,u,z,_,h=p[0].split(); G.setdefault((u!='USED',h,z,p[2]),[]).append(a)
W={'006e7b80':'the copy calls ~CCountedPointer 0x006E7AB0, the home has it in place. At 4fdec938f6 78 rows hold it, 42 reach it. Plan in keep/ED6/STATE_ED6.md','0042d1b7':'map operator[]','005b3076':'map operator[]','005b3100':'map operator[]'}
A=[]
for (un,h,z,s),v in sorted(G.items()):
    x=sym(N+'w/q2/on/obj',v[0],s); ad=('CURED in C_ONE_LEFT3. ' if h in('0040f020','004365b0') else '')+(W[h]+'. ' if h in W else '')+('Declared only it changes the own function of 0x005A04F7. ' if h in('0042d1b7','005b3076','005b3100') else '')
    A+=[(a,h,x,x,'%s copy of %s bytes in another form than its home; there before C_ONE_LEFT1 and C_ONE_LEFT2. %sFound when both kits were read again (at 4fdec938f6) with a reader that also takes homes from reloc_bindings.tsv'%('unused' if un else 'USED',z,ad)) for a in v]
A=[q for q in A if q[0]!='007a3bc0']; R+=[q for q in A if q[4].startswith('USED')]; U=[q for q in A if not q[4].startswith('USED')]
M='CUIState'
R+=[(a,'005ff190','map<unsigned long, NUISystem::CUIState>','map<unsigned long, NUISystem::CUIState>','its member chain has other forms than the homes (operator[] 137, insert_unique 180, _M_insert 202, copy of CUIState 99, Reset 103, operator++ 62 bytes); has to be cured as one chain. In 0x005FF190 a right operator++ alone gives insert_unique a new form of 614 bytes, and operator[] declared only changes the own function'+('' if a=='005ff190' else '. Seen in the older object set of 4390cc42b0, not at this head')) for a in '005ff190 005331a0 0060c900 0060eeb0 0061b610'.split()]
R+=[(a,'01375550','?g_%sramesPerSecond@@3JA'%c,'?ConstantFPS@CMainGameComponent@@1JA','second name of the address, declared in the text of this row; all three PDBs and the landed class engine/CMainGameComponent.h have the other one') for a,c in (('00639a90','f'),('006d6ea0','F'),('008af780','f'),('008afc40','f'),('00919440','F'),('00919510','F'))]
ty='?GetPlayer@CPlayerManager@@QAE%sVCPlayer@@J@Z'
T=sorted(f[-17:-9] for f in os.popen('grep -rl "CPlayer\\* *GetPlayer(long" %s/wt_ed2/rebuild/tests'%S).read().split()); T=[a for a in T if a not in '0066fc90 00449d90 00449f90 0083c800 0083ca90'.split()]; assert len(T)==17,len(T)
R+=[(a,'004498c0',ty%'PA',ty%'AA','only the test: its own copy of CPlayerManager::GetPlayer returns a pointer, the function returns a reference') for a in T]
v='checked, nothing to cure: '
R+=[('00ab3b10','00a5e900',sym(N+'w/q2/on/obj','00ab3b10','??$_Destroy@VCStreamInfo'),'same',v+'32 bytes against 12 in other rows is the same text with ~CVertexStreamFormat in place. With the destructor declared only it gets 12 bytes, but then the right 55-byte __destroy_aux 0x00A5E900 and the right ~CVertexStreamFormat 0x00A5E650 go (the same holds for 0x00AB4690)'),
 ('00af5090','00440260',sym(N+'w/q2/on/obj','00af5090','??$__copy_ptrs@PAVCEnginePrimitiveHandle'),'same',v+'28 bytes that call the right 129-byte __copy 0x00440260 (the same in 0x00AF5430)'),
 ('004a3740','00440260','__copy<CEnginePrimitiveHandle*>, 47 bytes','same',v+'the form with a raw copy of the word at +4 came from an old local class of this row; its text at this head has it no more')]
op=sym(N+'w/u0/on/obj','005ff190','??E?$_Rb_tree_iterator','CUIState')
R+=[('00429cfb','00429cfb',op,'?Fixup@T@@QAEPAU1@XZ','was in C_ONE_LEFT3 and left it: with its right name it is the home of this function, and the own function of 0x005FF190 reaches a 62-byte copy of it through operator[] and insert_unique. That copy is only another form, no fault: in the emulator it does the same as Fable.exe in 296 of 296 runs over 24 trees, all 22 mistakes put into it are found (logs/emu_increment.py, .log). The other members of the chain were not run. Next kit: C_UISTATE_1, the whole chain of map<unsigned long, NUISystem::CUIState>. Text and test are ready (keep/ED6: L3, e/tLEFT3.py, e/vLEFT3.py)'),
 ('00429cfb','004292c0','?_M_increment@?$_Rb_global@_N@std@@SAPAU_Rb_tree_node_base@2@PAU32@@Z','_Helper','second name of the address in the text of 0x00429CFB; waits for it')]
c='??0COpinionSet@@QAE@ABV0@@Z'; ca='??0?$CArray@M@@QAE@ABV0@@Z'
R+=[('0067bf90','0067bf90',c,'same','no row yet. 19 bytes, calls 0x00477428, nothing calls or stores it. The choice between this address and 0x0067BCA0 is inferred (README of C_ONE_LEFT3, Names). Its table line comes with C_ONE_LEFT3'),
 ('0067bca0','0067bca0',ca,'same','no row and no table line yet. The other function of the same 19 bytes; by the same inference CArray<float>\'s copy constructor'),
 ('0045702e','0067bf90',c,'same','comments only: engine/CTCCreatureOpinionOfHero.h (two lines at FABLE_RETAIL_COPINIONSET_COPY_DECL_ONLY) and engine/CReactionMatch_Sphere.h (one line) give 0x00477428 for this constructor; that is vector<float>\'s, which it calls')]
KD=S+'/codex_review/kits/C_ONE_LEFT3/'; p=KD+'LEFT.tsv'
f=lambda Q:''.join('\t'.join(q)+'\n' for q in Q)
open(K+'LEFTOVERS3.tsv','w').write('owner\ttarget\tX\tP\treason\n'+f(R))
if os.path.exists(p):
    t=open(p,encoding='latin1').read(); t=t if t.strip() else 'owner\ttarget\tX\tP\treason\n'; have=set(t.split('\n')); open(p,'w',encoding='latin1').write(t.rstrip('\n')+'\n'+f(q for q in R+U if '\t'.join(q) not in have))
print('LEFT lines',len(R),'+ unused',len(U))
