"""ehself.py KIT FOLDER [write]: every row whose own name changes and whose HEAD object has __ehhandler$OLD needs the HAND line __ehhandler$OLD __ehhandler$NEW -"""
import os,sys
L=os.environ['L']; K,F=sys.argv[1:3]; p=f'{L}/k/{K}/HAND.tsv'; t=open(p).read(); R={}
for l in t.splitlines():
    q=l.split('\t')
    if len(q)>3: R.setdefault(q[0],[]).append(q)
add=[]; miss=0
for a in open(f'{L}/v12/{F}/all.lst').read().split():
    f=f'{L}/v12/{F}/obj_old/{a}.obj'
    if not os.path.exists(f): miss+=1; continue
    o=open(f,'rb').read()
    for q in R.get(a,[]):
        if q[0]==q[3] and q[1]!=q[2] and ('__ehhandler$'+q[1]).encode()+b'\0' in o and not any(x[1]=='__ehhandler$'+q[1] for x in R[a]): add.append('\t'.join([a,'__ehhandler$'+q[1],'__ehhandler$'+q[2],'-']))
if add and sys.argv[-1]=='write': open(p,'w').write(t.rstrip('\n')+'\n'+'\n'.join(add)+'\n')
print(K,'missing',len(add),'no old object',miss); print('\n'.join(add))
