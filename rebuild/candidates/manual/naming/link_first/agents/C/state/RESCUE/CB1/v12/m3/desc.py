# desc.py (run by mkkit.sh): desc3.py writes the class lines; descriptive are only the STLport instances whose spelling changes
import os,subprocess
L=os.environ['L']; K='C_OPENTAB_3'; subprocess.run(['python3',L+'/v12/pk/desc3.py',K,L+'/v12/m3'],check=True)
own={q[0]:(q[1],q[2]) for q in (l.rstrip('\n').split('\t') for l in open(L+'/k/%s/HAND.tsv'%K)) if len(q)>3 and q[0]==q[3]}
B="no PDB lists this STLport 4.6 instance (the PDB builds use another STL); "
D={'004ab470':B+'_list.h; its one call, at 0x004DE6D1, is in CTCCreatureItemLevitationBase::CTCCreatureItemLevitationBase 0x004DE6B6, whose member LevitatingItems is a std::list<CThing*> (Ego_r.pdb)',
   '007f8760':B+'_algo.h; FableWin.pdb and Ego_d.pdb list for_each with the same function object CKillParticle over their own vector iterator; its calls are in CTCParticleAttacher (0x007F8877, 0x007F8B2A, 0x007F8B84)'}
with open(L+'/k/%s/DESCRIPTIVE.tsv'%K,'w') as f:
    f.write('action\taddress\tsymbol\tbasis\tnote\n')
    for a in sorted(D): f.write('\t'.join(('add',a,own[a][1],'one-source:caller-binding',D[a]+'; was:'+own[a][0]))+'\n')
subprocess.run(['python3',L+'/t/labelev.py',K,L+'/pm/rawname_m3.out'],check=True)
