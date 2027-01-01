"""mk2.py : ADDR.tsv lines of kit C_ONE_LEFT2 (address, name that stays, evidence, rows); repeatable"""
import os
S=os.environ['S']; K='C_ONE_LEFT2'; d='w/LEFT2'; rows=open(d+'/rows').read().split()
LO={l.split('\t')[0]:l.rstrip('\n').split('\t') for l in open(S+'/keep/ED6/LEFTOVERS.tsv')}; pm='Ego_r.pdb and FableWin.pdb'
A=[('006b6180',LO['006b6180'][2],pm,'006b6560 006b6b30 006b5b80 006b6590'),('006b6560',LO['006b6560'][2],'STLport fill over the nested class','006b6560'),
('0138cba8','_LookFov','static float in all three PDBs; the four functions in one unit','0092ae70 0092afe0'),('004498c0','?GetPlayer@CPlayerManager@@QAEAAVCPlayer@@J@Z',pm,'0044a070'),
('00cd27b4',LO['00cd27b4'][2],'compiler-generated, from the map unit','00cd27b4 00cd2c1e'),('00cd2c1e','??_G?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@QAEPAXI@Z','compiler-generated','00cd2c1e'),('00453554',LO['00453554'][2],'STLport','007a3bc0')]
L=[l for l in open('ADDR.tsv') if l.rstrip('\n').split('\t')[-1]!=K]
for a,n,e,r in A: assert n and not n.endswith('@0@') and set(r.split())<=set(rows),(a,n); L.append('\t'.join((a,'B',n,e,'',r,'-','-','ready',K))+'\n')
open('ADDR.tsv','w').writelines(L); print(len(rows),'rows',len(A),'addresses'); [print(q[0],q[1][:140]) for q in A]
open(d+'/flags','w').write('')
