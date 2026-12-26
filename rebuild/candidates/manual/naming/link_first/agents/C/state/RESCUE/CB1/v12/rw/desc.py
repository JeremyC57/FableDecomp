"""desc3.py, then the table facts in the notes"""
import os,subprocess,sys
L=os.environ['L']; K='C_RESWORLD_1'; subprocess.run([sys.executable,L+'/v12/pk/desc3.py',K,L+'/v12/rw'],check=True)
I='the item type is that of the landed lists over this table (0x00C2B3D0, 0x00C2B530, libpk/CResourceLists.h)'
W={'00c2ae70':'also slot 8 of the base table 0x012B41D0; '+I,'00c2b0d0':'slot 10 of the base table 0x012B41D0 too; '+I,'00c2b120':'called by the deleting destructor in slot 1 of the adapter table 0x012B4258, which 0x00C2B0D0 stores','00c2b130':'slot 0 of the adapter table 0x012B4258, which 0x00C2B0D0 stores','00c2b150':'slot 1 of the adapter table 0x012B4258, which 0x00C2B0D0 stores'}
s='FableWin and Ego_d;'
for f,i in ((L+'/k/%s/DESCRIPTIVE.tsv'%K,1),(L+'/k/%s.spec.tsv'%K,0)):
    o=[]
    for l in open(f).read().splitlines():
        q=l.split('\t')
        if q[i] in W: assert l.count(s)==1,l; l=l.replace(s,s+' '+W[q[i]]+';')
        o.append(l)
    open(f,'w').write('\n'.join(o)+'\n')
