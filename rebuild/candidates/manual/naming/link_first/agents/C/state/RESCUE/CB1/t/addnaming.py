"""addnaming.py FOLDER KIT: 'the self was' line where a renamed row has none; prints rows whose line names another symbol"""
import os,sys
T=sys.argv[1].rstrip('/')+'/'; K=sys.argv[2]
for l in open(T+'handrun.out'):
    q=l.rstrip('\n').split('\t')
    if len(q)==4 and q[0]==q[3] and q[1]!=q[2]:
        f=T+'src/%s.cpp'%q[0]; t=open(f,encoding='latin-1',newline='').read()
        if 'Naming (kit' in t:
            if q[1] not in t: print('naming?',q[0],q[1])
            continue
        ls=t.split('\n'); i=next(i for i,x in enumerate(ls) if not x.startswith('//'))
        ls.insert(i,'// Naming (kit %s): the self was %s.'%(K,q[1])+('\r' if ls[0].endswith('\r') else '')); open(f,'w',encoding='latin-1',newline='').write('\n'.join(ls)); print('added',q[0])
