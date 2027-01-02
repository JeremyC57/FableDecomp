import os,re,sys
W=os.environ['W']+'/'; S=os.environ['S']; P={p[-12:-4]:p for p in open('w/J/cpps.txt').read().split()}; F=S+'/keep/ED6/F7/'
rd=lambda a:open(W+P[a],newline='',encoding='latin1').read()
def put(d,a,t):
    cr='\r\n' in rd(a); t=t.replace('\r\n','\n'); open('w/T11/%s/%s.cpp'%(d,a),'w',newline='',encoding='latin1').write(t.replace('\n','\r\n') if cr else t)
def thin(d,a,own,why):
    s=rd(a).replace('\r\n','\n'); L=s.split('\n'); leaf=next(l for l in L if l.startswith('// Leaf:')); first=next(l for l in L if l.startswith('// ') and not l.startswith(('// Leaf','// Vendor','// Flags','// Retail'))); vp=[l for l in L if l.startswith('// Vendor-proof:')]
    put(d,a,'\n'.join([first]+vp+[leaf,'// Option S thin row (owner ruling 2026-11-24) of 0x%s: %s'%(own.upper(),why),'//   The unit is included below with no code of its own, and compiled with that unit\'s catalog flags (none).','#include "../%s"'%P[own].replace('rebuild/',''),'']))
psy='libvorbis 1.0.1, lib/psy.c, has seed_curve, seed_loop, seed_chase, max_seeds and _vp_tonemask one after the other, as Fable.exe does. That unit holds all five,\n//   each equal to retail with all call targets.'
M11={}
s=rd('00c92ca0'); x='static void seed_chase('; assert s.count(x)==1; s=s.replace(x,'static void __stdcall seed_chase('); i=s.index('// Land the leaf only:'); j=s.index('\n',i); cr='\r' if s[j-1]=='\r' else ''
s=s[:i]+'// Unit: this file is the owner of the whole slice. seed_loop 0x00C92E20, seed_chase 0x00C92F10, max_seeds 0x00C93080 and _vp_tonemask 0x00C93E30 are thin rows of it;'+cr+'\n//   all five are equal to retail. seed_chase takes its three arguments off the stack itself (`ret 0Ch` at 0x00C93077; max_seeds has no `add esp` after the call at 0x00C93094), so it is `__stdcall` here; with it max_seeds gets retail\'s convention.'+s[j-len(cr):]
i=s.index('/* Same-TU caller chain'); j=s.index('*/',i)+2; s=s[:i]+'/* _vp_tonemask 0x00C93E30, the caller of the chain: with it the statics above get retail\'s conventions. */'+s[j:]
i=s.index('#define P_BANDS 17'); s=s[:i]+'#include "rebuild_abi.h"'+('\r' if cr else '')+'\n'+s[i:]
k=s.index('#include "rebuild_abi.h"'); s=s[:k]+re.sub(r'(?<![\w])__stdcall','FABLE_STDCALL',s[k:]).replace('void __fastcall _vp','void FABLE_FASTCALL _vp')
s=s.replace("so it is `__stdcall` here; with it max_seeds","so it is FABLE_STDCALL here; with it max_seeds")
put('s11','00c92ca0',s); M11['00c92ca0']='seed_chase is __stdcall; the file is the unit of five rows of psy.c'
for a in ('00c92e20','00c92f10','00c93080','00c93e30'): thin('s11',a,'00c92ca0',psy); M11[a]='thin row of 0x00C92CA0, which holds the five functions of psy.c, all equal'
thin('s11','00c9c870','00c9c620','libvorbis 1.0.1, lib/mdct.c, has mdct_forward right after mdct_backward, as Fable.exe does. That unit holds both,\n//   each equal to retail with all call targets.'); M11['00c9c870']='thin row of 0x00C9C620, which holds both transforms, equal'
s=rd('00991450').replace('\r\n','\n')
def sub(s,x,y):
    assert s.count(x)==1,(s.count(x),x); return s.replace(x,y)
s=sub(s,'    CThreadedFile() : FileHandle((void*)-1) { }\n','    CThreadedFile();\n'); i=s.index('CThreadedFile* Create_CThreadedFile()')
s=s[:i]+'CThreadedFile::CThreadedFile()\n    : OpenedForWrite(false), OpenFlag(false)\n{\n    FileHandle = (void*)-1;                    // INVALID_HANDLE_VALUE\n}\n'
s=sub(s,'#include "fable_compiler.h"\n','// Unit: the constructor 0x0098DFD0 is a thin row of this file. FableWin.pdb and Ego_r.pdb have the constructor and ~CThreadedFile in lib_threaded_file.cpp (lines 55 to 59\n// and 63 to 65). The constructor: the two flags are mem-initialisers (one `xor al,al`), the handle is assigned last, in the body; DeviceID, Length and PhysicalSortKey stay unset.\n#include "fable_compiler.h"\n')
put('s11','00991450',s); M11['00991450']='the constructor 0x0098DFD0 as retail has it, in place of one of its own that left the two flags unset; the unit of both'
thin('s11','0098dfd0','00991450','FableWin.pdb and Ego_r.pdb have this constructor and ~CThreadedFile in lib_threaded_file.cpp (lines 55 to 59 and 63 to 65). That unit holds\n//   the constructor and the deleting destructor, both equal to retail with all call targets.'); M11['0098dfd0']='thin row of 0x00991450, which holds the constructor and the deleting destructor, both equal'
open(F+'M11.tsv','w').write(''.join('%s\t%s\n'%x for x in sorted(M11.items())))
