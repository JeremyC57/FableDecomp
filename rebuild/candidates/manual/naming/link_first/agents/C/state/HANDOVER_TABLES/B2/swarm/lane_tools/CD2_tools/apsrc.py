# apsrc.py KIT: edit command of a kit whose whole sources stand in in/KIT/src and tests in in/KIT/tests (line ends as in the tree)
import os,sys
I=os.environ['L']+'/in/'+sys.argv[1]+'/'; os.chdir(os.environ['W']); sys.path.insert(0,os.environ['N']); import census_pairs as CP
ent=CP.catalog('.'); n=0
for k,f in(('src','Source'),('tests','TestSource')):
    for x in sorted(os.listdir(I+k)) if os.path.isdir(I+k) else []:
        q='rebuild/'+('src/compiled/' if k=='src' else 'tests/')+ent[x[:8]][f]; o=open(q,'rb').read(); b=open(I+k+'/'+x,'rb').read().replace(b'\r\n',b'\n'); b=b.replace(b'\n',b'\r\n') if b'\r\n' in o else b; assert b!=o,q; open(q,'wb').write(b); n+=1
print('edited',n)
