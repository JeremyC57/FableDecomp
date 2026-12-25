# apsrc.py KIT: edit command of a kit whose whole sources stand in in/KIT/src and tests in in/KIT/tests (line ends as in the tree)
import os,sys
I=os.environ['L']+'/in/'+sys.argv[1]+'/'; os.chdir(os.environ['W']); sys.path.insert(0,os.environ['N']); import census_pairs as CP
ent=CP.catalog('.'); n=0
for k,f in(('src','Source'),('tests','TestSource')):
    for x in sorted(os.path.relpath(os.path.join(d,y),I+k) for d,_,ys in os.walk(I+k) for y in ys):   # ROW.cpp, or (tests) the path of the tree 00/45/..._ROW_test.cpp
        r=x[:8] if '/' not in x else x[:-len('_test.cpp')][-8:]; e=ent[r][f]; assert '/' not in x or x==e,(x,e)
        q='rebuild/'+('src/compiled/' if k=='src' else 'tests/')+e; o=open(q,'rb').read(); b=open(I+k+'/'+x,'rb').read().replace(b'\r\n',b'\n'); b=b.replace(b'\n',b'\r\n') if b'\r\n' in o else b; assert b!=o,q; open(q,'wb').write(b); n+=1
print('edited',n)
