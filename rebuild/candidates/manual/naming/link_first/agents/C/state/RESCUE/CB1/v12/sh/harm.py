"""harm.py OBJDIR: runs the emulator on the unused copies of C_SHOTTAB_1 and writes k/C_SHOTTAB_1/harm (DIFFCOPY_REF.tsv, DIFFCOPY_OK.txt, README.md, logs/control). Every number comes from the program's output."""
import os,re,subprocess,sys,shutil
L=os.environ['L']; S=os.environ['S']; O=sys.argv[1]; D=L+'/v12/sh/harm/'; K=L+'/k/C_SHOTTAB_1/harm/'; C=S+'/wt_coord'; HC=C+'/tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/harmless_copy.py'
P=S+'/research/venv/bin/python3'; EXE=os.environ['FABLE_EXE']; os.makedirs(K+'logs/control',exist_ok=True)
T='?HasTC@CThing@@QBE_NW4ETCInterfaceType@@@Z'; V='??1?$vector@V?$CIntelligentPointer@$$CBVCThing@@@@V?$allocator@V?$CIntelligentPointer@$$CBVCThing@@@@@std@@@std@@QAE@XZ'
cu='FABLE_RETAIL_CTHING_HASTC_SPEED_OWNER_PASS27 (the row no longer equals Fable.exe: it calls HasTC where Fable.exe expands it), FABLE_RETAIL_CTHING_HASTC_FORCEINLINE (the row equals Fable.exe, the copy stays as it is).'
cv='FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE (the row no longer equals Fable.exe: it calls the destructor where Fable.exe expands it); an explicit instantiation under optimize("s"); the headers of the vector and of the pointer read under optimize("s"), each with the switches of the element loop (the row equals Fable.exe, the copy stays as it is).'
R=[('004118c0',r,T,'the range-checked bitset test 0x00410DE0 is reached by a jump, Fable.exe expands it; nothing in the object refers to the copy. Cures tried: README',cu) for r in '007bdb66 007bdcfc 007bde31 007be0f9'.split()]+[('004df88a','007bf2b0',V,'compiled for speed: the loop over the elements is expanded, Fable.exe calls it at 0x004DA5A1; nothing in the object refers to the copy. Cures tried: README',cv)]
ln={l.split()[0]:i for i,l in enumerate(open(C+'/rebuild/oracles/link_order.txt'),1) if l.strip()}
log=''; ref=['home\trow\tsymbol\treason']; ok=["Copies that nothing in the row's object refers to (owner's decision of 2026-12-23), one line per row and function. Programs and output: logs/control (emu_hastc.py and emu_valid.py, emu.txt)."]; rd=[]
for h,r,s,why,cure in R:
    o=O+'/%s.obj'%r; a=[P,D+('emu_hastc.py' if s==T else 'emu_valid.py'),'--exe',EXE,'--repo',C]+([o] if s==T else ['--mem','vec:8','--name',s,'--mut',o,h])
    t=subprocess.run(a,capture_output=True,text=True); assert t.returncode==0,t.stderr
    log+=t.stdout if s==T else '== %s.obj (emu_valid.py --mem vec:8 --mut)\n'%r+t.stdout
    m=re.search(r'(\d+)/(\d+)  same  (\d+) runs  blocks home (\S+) copy (\S+) ',t.stdout); f=re.search(r'mistakes found (\d+) of (\d+)',t.stdout); assert m and f,t.stdout; assert f[1]==f[2] and all(x.split('/')[0]==x.split('/')[1] for x in (m[4],m[5]))
    q=subprocess.run([sys.executable,HC,'hash',s,o],capture_output=True,text=True).stdout.strip(); assert re.fullmatch('[0-9a-f]{40}',q)
    ref.append('\t'.join((h,r,s,why)))
    ok.append('- home 0x%s %s (%s bytes, link_order.txt line %d); copy in 0x%s (%s bytes, line %d). Same behaviour: %s runs, blocks run in home and copy %s %s, mistakes found %s / %s. Copy sha1 %s.'%(h.upper(),s,m[2],ln[h],r.upper(),m[1],ln[r],m[3],m[4],m[5],f[1],f[2],q))
    rd.append('- Cures tried for 0x%s 0x%s: %s'%(r.upper(),h.upper(),cure))
open(K+'DIFFCOPY_REF.tsv','w').write('\n'.join(ref)+'\n'); open(K+'DIFFCOPY_OK.txt','w').write('\n'.join(ok)+'\n'); open(K+'README.md','w').write('\n'.join(rd)+'\n'); open(K+'logs/control/emu.txt','w').write(log)
for f in ('emu_hastc.py','emu_valid.py'): shutil.copy(D+f,K+'logs/control/')
