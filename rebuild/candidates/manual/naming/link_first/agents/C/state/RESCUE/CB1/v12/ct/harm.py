"""harm.py OBJDIR: runs the emulator on the unused copy of PeekTC<const CTCCarrying> in 0x008039A0 and writes k/C_CTCLIST_1/harm. Every number comes from the program's output."""
import os,re,subprocess,sys,shutil
L=os.environ['L']; S=os.environ['S']; O=sys.argv[1]; D=L+'/v12/ct/harm/'; K=L+'/k/C_CTCLIST_1/harm/'; C=S+'/wt_coord'; HC=C+'/tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/harmless_copy.py'
P=S+'/research/venv/bin/python3'; os.makedirs(K+'logs/control',exist_ok=True); h,r='0059422b','008039a0'; s='??$PeekTC@$$CBVCTCCarrying@@@CThing@@QBE_NPAPBVCTCCarrying@@@Z'
why='the bitset test is expanded, the home calls it at 0x00410DE0; nothing in the object refers to the copy. Cures tried: README'
cu=('a specialization of the function compiled for size with the text of engine/CThing.h (the row equals Fable.exe, the copy has 56 bytes and calls HasTC, the home does not), the same with FABLE_RETAIL_CTHING_HASTC_FORCEINLINE '
    '(the row equals Fable.exe, the copy has 59 bytes and still differs), the same with FABLE_RETAIL_STLP_BITSET_TEST_DECL (the row no longer equals Fable.exe: it calls the bitset test where Fable.exe expands it), a specialization with the text of '
    'the home (the copy is equal, the row no longer equals Fable.exe), the size setting at the end of the file (the row equals Fable.exe, but the copies of GetSubDef and Find that it uses then differ from their homes).')
ln={l.split()[0]:i for i,l in enumerate(open(C+'/rebuild/oracles/link_order.txt'),1) if l.strip()}; o=O+'/%s.obj'%r
t=subprocess.run([P,D+'emu_peektc.py','--exe',os.environ['FABLE_EXE'],'--repo',C,o],capture_output=True,text=True); assert t.returncode==0,t.stderr
m=re.search(r'(\d+)/(\d+)  same  (\d+) runs  blocks home (\S+) copy (\S+) ',t.stdout); f=re.search(r'mistakes found (\d+) of (\d+)',t.stdout); assert m and f and f[1]==f[2] and all(x.split('/')[0]==x.split('/')[1] for x in (m[4],m[5])),t.stdout
q=subprocess.run([sys.executable,HC,'hash',s,o],capture_output=True,text=True).stdout.strip(); assert re.fullmatch('[0-9a-f]{40}',q); assert ln[h]<ln[r]
open(K+'DIFFCOPY_REF.tsv','w').write('home\trow\tsymbol\treason\n'+'\t'.join((h,r,s,why))+'\n')
open(K+'DIFFCOPY_OK.txt','w').write("Copies that nothing in the row's object refers to (owner's decision of 2026-12-23), one line per row and function. Program and output: logs/control (emu_peektc.py, emu_valid.py, emu.txt).\n"
 '- home 0x%s %s (%s bytes, link_order.txt line %d); copy in 0x%s (%s bytes, line %d). Same behaviour: %s runs, blocks run in home and copy %s %s, mistakes found %s / %s. Copy sha1 %s.\n'%(h.upper(),s,m[2],ln[h],r.upper(),m[1],ln[r],m[3],m[4],m[5],f[1],f[2],q))
open(K+'README.md','w').write('- Cures tried for 0x%s 0x%s: %s\n'%(r.upper(),h.upper(),cu)); open(K+'logs/control/emu.txt','w').write(t.stdout)
for x in ('emu_peektc.py','emu_valid.py'): shutil.copy(D+x,K+'logs/control/')
