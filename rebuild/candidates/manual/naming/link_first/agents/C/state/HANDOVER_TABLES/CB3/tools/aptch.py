# aptch.py: edit command of C_TCHOMES_1: the four headers with a new switch, eight sources, six tests; the two new headers have to stand in the throwaway commit already
import os,sys
I=os.environ['L']+'/in/C_TCHOMES_1/'; W=os.environ['W']; os.chdir(W); sys.path.insert(0,os.environ['N']); import census_pairs as CP
ent=CP.catalog('.'); n=0
def put(q,b):
    global n; o=open(q,'rb').read(); b=b.replace(b'\r\n',b'\n'); b=b.replace(b'\n',b'\r\n') if b'\r\n' in o else b; assert b!=o or 'CTCO' in q,q; open(q,'wb').write(b); n+=1
for h in sorted(os.listdir(I+'hdr')): put('rebuild/include/engine/'+h,open(I+'hdr/'+h,'rb').read())
for k,f in(('src','Source'),('tests','TestSource')):
    for x in sorted(os.listdir(I+k)): put('rebuild/'+('src/compiled/' if k=='src' else 'tests/')+ent[x[:8]][f],open(I+k+'/'+x,'rb').read())
print('edited',n)
