# desc.py (run by mkkit.sh): desc3.py writes the lines and flags; the name of 0x00E96660 stands in three PDBs, so it gets no descriptive line and its spec line says so
import os,re,subprocess
L=os.environ['L']; S=os.environ['S']; K='C_MOVIE_6'; subprocess.run(['python3',L+'/v12/pk/desc3.py',K,L+'/v12/mw'],check=True)
n='?Main@CM_HeroInsideHouse@CV_HauntedHouseScript@NScript@@EAEXXZ'
for f in('Ego_r','FableWin','Ego_d'): assert n.encode() in open(S+'/pdb/debug tlc/'+f+'.pdb','rb').read(),f   # the carved list of Ego_d lacks it, the PDB has it
p=L+'/k/%s/DESCRIPTIVE.tsv'%K; t=[l for l in open(p) if l.split('\t')[1]!='00e96660']; open(p,'w').writelines(t)
p=L+'/k/%s.spec.tsv'%K; o=[]; c=0
for l in open(p):
    q=l.rstrip('\n').split('\t')
    if q[0]=='00e96660' and q[1]!='=flags':
        r='haunted house: lock the door behind the hero, raise the two forcefields and a physical barrier, play the scene; when the house is cleared remove them again'
        q[3]='Ego_r.pdb, FableWin.pdb and Ego_d.pdb list the method; slot 1 of table 0x012ECD20; '+r+'; the compiled name of the row is '+n; c+=1
    o.append('\t'.join(q)+'\n')
open(p,'w').writelines(o); print('spec lines corrected',c)
