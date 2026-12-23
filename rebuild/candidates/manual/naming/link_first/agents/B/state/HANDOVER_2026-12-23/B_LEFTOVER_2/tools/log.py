"""log.py : in k_l2; DIFFCOPY_REF.tsv, DIFFCOPY_OK.txt (Transfer lines) and ev/EMU_VALID.txt from the emulator output of ev/spec.tsv (ev/spec.out) and the kit's object of 00675e20"""
import subprocess,sys,re,glob
H=subprocess.run(['git','-C','../w2','--no-optional-locks','rev-parse','--short=10','origin/FullDecomp'],capture_output=True,text=True).stdout.strip()
HC=glob.glob('../w2/tools/decomp_pipeline/linux_lane/lane_tools/**/harmless_copy.py',recursive=True)[0]
L=[l.rstrip('\n').split('\t') for l in open('ev/spec.out')][1:]; assert len(L)==12 and all(x[3]=='same' for x in L),len(L)
CAL={'00431020':('0x0040F8A0','unsigned long'),'00431102':('0x0040FE60','long'),'0043314a':('0x00403EB0','bool')}
R=[];O=[]
for x in L:
    h=x[0];a=x[1][4:12];s=x[9];c,h_=x[2].split('/');b1,b2=x[5].split();f,t=x[6].split('/');cal,ty=CAL[h]
    why=[]
    for q in x[7].split(' ; '):
        m=re.fullmatch(r'constant \+([0-9a-f]+) (.*)',q); assert m,q
        ins=m[2].replace('dword ptr ','')
        why.append('+%s %s: %s'%(m[1],ins,'the address of the traits object, and the callee %s loads ecx from the stack before any use'%cal if ins.startswith('lea ecx') else 'the first argument, the address of the value, the same argument as in the home'))
    kit=a=='00675e20'
    if kit: sha=subprocess.run(['python3',HC,'hash',s,'ev/obj/%s.obj'%a],capture_output=True,text=True); sha=re.search(r'[0-9a-f]{40}',sha.stdout+sha.stderr)[0]
    O.append('- home 0x%s %s (CPersistContext::Transfer<%s>); copy in 0x%s (%s), %s / %s bytes (copy / home), unused%s. Same behaviour: %s runs, blocks run in home and copy %s %s, mistakes found %s / %s.%s Not found, and why it changes nothing: %s.'%(h.upper(),s,ty,a.upper(),'a row of the kit, pick-any' if kit else 'outside the kit',c,h_,'; the home also stores a zero in the traits object, which nothing reads' if kit else ', as at HEAD',x[4],b1,b2,f,t,' Copy sha1 %s.'%sha if kit else '','; '.join(why)))
    R.append('\t'.join((h,a,s,('size mode without the stored zero of the traits object (retail\'s function 0x00675E20 has none), %s-byte copy, not used in its object; same behaviour, DIFFCOPY_OK.txt'%c) if kit else 'same source text in the speed setting (the home is size code), %s-byte copy, not used in its object, at HEAD unchanged; same behaviour, DIFFCOPY_OK.txt'%c)))
old=[l for l in open('harm/DIFFCOPY_REF.tsv').read().split('\n') if l.startswith('0043e1c0')]; assert len(old)==3
open('DIFFCOPY_REF.tsv','w').write('home\trow\tsymbol\treason\n'+'\n'.join(R+old)+'\n')
ok=[l for l in open('harm/DIFFCOPY_OK.txt').read().split('\n') if l.startswith('- home 0x0043E1C0')]; assert len(ok)==3
open('DIFFCOPY_OK.txt','w').write('''12 copies outside the kit and three in 0x00675E20 differ in their bytes from the landed function of the same name and do the same (owner decision of 2026-12-23, harmless copies). None of them is used in its object.
The copies of 0x00431020, 0x00431102 and 0x0043314A were shown by a directed test: home and copy run in an emulator on the same memory; compared are the calls, the memory written and the result. The control puts one mistake at every place of the copy that can take one. The three of 0x0043E1C0 are one instruction and were read.

'''+'\n'.join(O+ok)+'\n')
t='''The copies that differ from their home (DIFFCOPY_REF.tsv, %d lines) and the proof that each does the same.
Tool: rebuild/candidates/manual/naming/link_first/agents/B/state/emu_valid.py (in the repository; its head describes the options and how to read the output).
Run in the root of the repository. Fable.exe is the retail program, only read. obj/<address>.obj is the object of the landed row, compiled from its source at %s with its catalogue flags
(the kit does not change these rows); obj/00675e20.obj is the kit's object. The columns mistakes_found_tried and not_found are the control: one deliberate mistake at every branch, constant and call of the copy.

== 1. The three functions CPersistContext::Transfer ==

$ python3 rebuild/candidates/manual/naming/link_first/agents/B/state/emu_valid.py --exe Fable.exe --repo . --spec spec.tsv
'''%(len(R)+3,H)+open('ev/spec.out').read()+'exit 0\n\nspec.tsv (home, object, memory, symbol):\n'+open('ev/spec.tsv').read()+'\n== 2. The destructor 0x0043E1C0 ==\n\nThe copies are one `jmp` to ReleaseData in the same object, so there is no place for a mistake; the emulator follows the jump.\n\n'
o=open('ev/EMU_VALID_old.txt').read(); i=o.index('$ python3',o.index('00675e20.obj')); t+=o[i:]
open('ev/EMU_VALID.txt','w').write(t)
