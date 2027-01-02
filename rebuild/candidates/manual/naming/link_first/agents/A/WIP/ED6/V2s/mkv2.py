# sources of C_VORBIS_1 (48 thin rows, no unit changes); run only after restore.sh
import sys,os,re; sys.argv=['x']; sys.path.insert(0,os.environ['KEEP']); sys.path.insert(0,os.environ['KEEP']+'/used'); from scan import *
P={x[-12:-4]:x for x in open('w/J/cpps.txt').read().split()}; OUT='w/V2/thin/'; os.makedirs(OUT,exist_ok=True); M={}
R=dict(l.split('\t')[:2] for l in open('w/J/VLIST.tsv').read().splitlines())
for a,u in R.items():
    if u=='00c8bb20' and flags(a)!=flags(u): R[a]='00c8c240'
for a in list(R):
    if R[a] in ('00c8c240','00c8b770','00c8bf90'): R[a]='00c8bb20'
for a in '00c9beb0 00c9c000 00c9c1e0 00c9c2f0 00c9c500 00c9bf30 00c9c400'.split(): R[a]='00c9c620'
for a in '00c9cb40 00c9cb60 00c9cb80'.split(): R[a]='00c9cc60'
for a in '00c8b770 00c8bf90 00c8c240 00c8c730'.split(): R[a]='00c8bb20'   # the whole of vorbisfile.c is one unit, w/V2/one.py
FL={a:C()[u]['CompilerFlags'] for a,u in R.items() if C()[a].get('CompilerFlags')!=C()[u].get('CompilerFlags')}   # follow the unit: CATALOG_EDITS
VF={'00c8c240':'vorbisfile.c','00c8bb20':'vorbisfile.c','00c8b770':'vorbisfile.c','00c8bf90':'vorbisfile.c','00c8d690':'framing.c','00c8d9d0':'framing.c','00c8f960':'block.c','00c91ab0':'psy.c','00c95a10':'sharedbook.c','00c9c620':'mdct.c','00c9c000':'mdct.c','00c9cc60':'bitrate.c','00c9dd60':'envelope.c','00ca02b0':'res0.c','00ca0890':'res0.c','00ca1e80':'floor1.c','00ca36e0':'floor0.c'}
DROP=('Shape','TU','Callee','Convention','Structures','Layout','Data','Module','Grades','Inline-budget')
src=lambda a: subprocess.run(['git','-C',W,'show','HEAD:'+P[a]],capture_output=True).stdout.decode('latin1').replace('\r\n','\n')
import subprocess
for a,u in sorted(R.items()):
    H=[]
    for l in src(a).split('\n'):
        if not l.startswith('//') or l.startswith('// ----'): break
        H.append(l)
    K=[H[0]]; on=True
    for l in H[1:]:
        m=re.match(r'// ?([A-Z][\w-]*)[ \w./@()-]*?[:(]',l)
        if m and not l.startswith('//  '): on=not m[1].startswith(DROP)
        if on: K.append(l)
    K=[('// Flags: '+FL[a]) if a in FL and l.startswith('// Flags:') else l for l in K]; lib='libogg, src/framing.c' if VF[u]=='framing.c' else 'libvorbis 1.0.1, lib/'+VF[u]
    if a in FL and not any(l.startswith('// Flags:') for l in K): K.insert([i for i,l in enumerate(K) if l.startswith('// Leaf: ')][0]+1,'// Flags: '+FL[a])
    K=['// Leaf: _floater_interpolate@16' if l=='// Leaf: _floater_interpolate' else l for l in K]   # the symbol in every table and object
    assert sum(l.startswith('// Leaf: ') for l in K)==1,a
    f=FL.get(a) or C()[a].get('CompilerFlags') or 'none'
    K.append('// Option S thin row (owner ruling 2026-11-24) of 0x%s: both functions belong to %s. That unit holds this function, equal to retail with all call targets.\n//   The unit is included below with no code of its own, and compiled with that unit\'s catalog flags (%s).'%(u.upper(),lib,f))
    open(OUT+a+'.cpp','w',encoding='latin1',newline='').write('\n'.join(K)+'\n#include "../%s"\n'%P[u].split('rebuild/',1)[1]); M[a]='thin row of 0x%s; its own copy of the library file is gone'%u.upper()
    if C()[a].get('CompilerFlags')!=C()[u].get('CompilerFlags'): print('flags',a,C()[a].get('CompilerFlags'),'unit',u,C()[u].get('CompilerFlags'))
open('w/V2/MV2.tsv','w').write(''.join('%s\t%s\n'%x for x in sorted(M.items()))); print(len(M),'rows',len(set(R.values())),'units',collections.Counter(R.values()).most_common(3))
