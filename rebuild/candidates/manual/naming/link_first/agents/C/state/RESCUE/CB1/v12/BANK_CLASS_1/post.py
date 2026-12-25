"""post.py: after cutkit.py: the lines of 0x00C098F0, 0x00C31D90 and 0x00C31DB0, and three notes of rows outside the kit that name the old class"""
import os
L=os.environ['L'];W=os.environ['W'];Q=L+'/v12/BANK_CLASS_1/';K=L+'/k/C_BANK_CLASS_1/'
add=[l.rstrip('\n').split('\t') for l in open(Q+'add.txt') if '\t' in l]; self_={q[0]:q[2] for q in add if q[0]==q[3]}
k=open(K+'KIT.tsv').read().splitlines()
for a,s in self_.items():
    if not any(l.startswith(a) for l in k): k.append('\t'.join((a,'C_BANK_CLASS_1','respell','self','hand_port',s,a,'')))
open(K+'KIT.tsv','w').write(k[0]+'\n'+'\n'.join(sorted(k[1:]))+'\n')
N='libpk, no PDB or RTTI for the class; not in the name lists of Ego_r, FableWin and Ego_d (NE4 2026-12-23); '
notes={'00c098f0':('replace','destructor of the owner that GetChecked 0x00C09920 and Release 0x00C099F0 are called on (assertion texts name PKCAutoDelete.h); the only reference is the unwind code of CSoundSystem::LoadBank at 0x01210AB3; it deletes through slot 6, the deleting destructor of table 0x012B25A8'),
'00c31d90':('add',"destructor of the holder of an open file: constructor 0x00C31D80, GetChecked 0x00C31DB0, whose assertion text names PKCAutoFile.cpp; it calls slot 3 (Close) of the file"),
'00c31db0':('add','the assertion text names PKCAutoFile.cpp, line 26; the callers 0x00C172F0 and 0x00C174A0 use the result as CAudioFile*')}
d=open(K+'DESCRIPTIVE.tsv').read().splitlines(); have={l.split('\t')[1] for l in d}
for a,(act,t) in notes.items():
    if a not in have: d.append('\t'.join((act,a,self_[a],'style',N+t)))
H={l.split('\t')[0]:l.rstrip('\n').split('\t') for l in open(W+'/rebuild/oracles/descriptive_names.tsv')}
for a in ('00c09b10','00c09b20','00c0e580'):
    q=H[a]; n=q[3].replace('CScriptHost::PurgeUnreferencedOwners','CStreamSoundBank::DeleteUnreferencedSamples').replace('(landed CScriptHost)','(CStreamSoundBank)').replace(', see NAME_FIXES',''); assert 'CScriptHost' not in n and n!=q[3]
    if a not in have: d.append('\t'.join(('replace',a,q[1],q[2],n)))
open(K+'DESCRIPTIVE.tsv','w').write(d[0]+'\n'+'\n'.join(sorted(d[1:],key=lambda l:l.split('\t')[1]))+'\n')
S=L+'/k/C_BANK_CLASS_1.spec.tsv'; sp=open(S).read().splitlines()
for a,c,f in (('00c098f0','PKCAutoDelete<CStreamSoundBank>','~PKCAutoDelete'),('00c31d90','PKCAutoFile','~PKCAutoFile')):
    l='\t'.join((a,c,f,'descriptive (libpk, no PDB or RTTI): '+notes[a][1]+'; the compiled name of the row is '+self_[a]))
    if l not in sp: sp.append(l)
l='00c31d90\t=pattern\tADDCHILD_OK\t00c31d90_TEST PASS'
if l not in sp: sp.append(l)
open(S,'w').write('\n'.join(sorted(sp))+'\n'); print(len(k)-1,len(d)-1,len(sp))
