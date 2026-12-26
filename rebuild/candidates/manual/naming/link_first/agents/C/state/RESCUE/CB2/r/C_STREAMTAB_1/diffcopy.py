"""diffcopy.py : DIFFCOPY_REF.tsv, DIFFCOPY_OK.txt (extra/C_STREAMTAB_1) and the README lines "Cures tried" (cures.txt), one line per kit row whose object is that of 0x00993B50.
Run after the last change of the unit's text: the hash is taken from e/00993b50.obj."""
import os,subprocess
S='/tmp/claude-0/s/912842151751/scratchpad'; L=S+'/lanes/CB2'; R=L+'/r/C_STREAMTAB_1/'; X=L+'/extra/C_STREAMTAB_1/'; Y='??_GCMemoryDataInputStream@@UAEPAXI@Z'
if os.path.exists(R+'no_ctors'):
    for f in ('DIFFCOPY_REF.tsv','DIFFCOPY_OK.txt'):
        if os.path.exists(X+f): os.remove(X+f)
    open(R+'cures.txt','w').write(''); raise SystemExit('no constructors, no copy')
h=subprocess.run(['python3','-B',S+'/wt_cb2_g/tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/harmless_copy.py','hash',Y,R+'e/00993b50.obj'],capture_output=True,text=True,env=dict(os.environ,FABLE_ROOT=S+'/wt_cb2_g')).stdout.strip()
assert len(h)==40
rows=[a for a in open(R+'in.txt').read().split() if a=='00993b50' or '_00993b50.cpp"' in open(R+'e/%s.cpp'%a).read()]
rows+=[a for a in open(L+'/tmp/thin993b50.txt').read().split() if a not in rows and a not in open(R+'in.txt').read().split()]   # landed thin rows of 0x00993B50 outside the kit: their objects hold the copy too
u=lambda a:'0x'+a.upper()
ref=['home\trow\tsymbol\treason']; ok=['One used copy of the deleting destructor of CMemoryDataInputStream in the file of 0x00993B50, and the same copy in the objects of the kit\'s thin rows of that file, one line per row. It is new in this kit. It is OPEN work, not accepted (EXTRA_RULES, "Copies that nobody can fix yet"; A, log 26 Dec 19:57 UTC). Run with logs/control/emu_stream.py; output in logs/control/CMemoryDataInputStream_G.emu_valid.txt.']; cu=[]
for a in rows:
    ref.append(f"00485420\t{a}\t{Y}\tthe copy (36 bytes) has ~CDataStream 0x00993B10 expanded, whose body stands in the file of 0x00993B50, the home (30 bytes) calls it; used by the class table 0x0123675C of the object, which the three constructors store; new in this kit. Open work. Cures tried: README")
    ok.append(f"- home 0x00485420 {Y} (30 bytes, link_order.txt line 3850); copy in {u(a)} (36 bytes, {'line 33135' if a=='00993b50' else 'thin row of 0x00993B50, line 33135'}). Same behaviour: 60 runs, blocks run in home and copy 3/3 3/3, mistakes found 4 / 4. Copy sha1 {h}.")
    cu.append(f"- Cures tried for {u(a)} 0x00485420: "+("the three constructors in a file of their own, where the copy is equal but the file holds pick-any copies beside five strong homes of 0x00993B50 and two other copies that differ (0x00996EA0, 0x00996ED0); inline_depth(2) at the end of the file, which changes eight other functions and leaves the copy as it is." if a=='00993b50' else "this row is a thin row of 0x00993B50 and has no object of its own in the link; the same tries, with the same result."))
os.makedirs(X,exist_ok=True); open(X+'DIFFCOPY_REF.tsv','w').write('\n'.join(ref)+'\n'); open(X+'DIFFCOPY_OK.txt','w').write('\n'.join(ok)+'\n'); open(R+'cures.txt','w').write('\n'.join(cu)+'\n'); open(X+'README.md','w').write('\n'.join(cu)+'\n'); print(len(rows),'rows',h)
