import glob,os,re
W=os.environ['W']; K=os.path.dirname(os.path.abspath(__file__)); n=0
import json
NOTE=json.load(open(K+'/notes.json')) if os.path.exists(K+'/notes.json') else {}
ED=json.load(open(K+'/edits.json'))
def head(t):
    o=[]
    for l in t.split('\n'):
        if l.startswith('//'): o.append(l)
        elif l.strip()=='' or l.startswith('#pragma optimize') and not any(x.startswith('//') for x in o): 
            if l.strip()=='' : continue
        else: break
    return o
for f in sorted(glob.glob(K+'/src/*.cpp')):
    a=os.path.basename(f)[:-4]; p=glob.glob(f'{W}/rebuild/src/compiled/*/*/*_{a}.cpp'); assert len(p)==1,(a,p)
    h=open(p[0],newline='').read(); crlf='\r\n' in h; h=h.replace('\r',''); r=open(f).read().replace('\r','')
    rl=r.split('\n'); have=set(x.strip() for x in rl)
    leaf=[l for l in rl if l.startswith('// Leaf:')]; assert len(leaf)==1,(a,leaf)
    keep=[l for l in head(h) if l.strip() not in have and not l.startswith('// Leaf:') and not re.match(r'//\s*Flags:',l)]
    if len([l for l in head(r)])>=len(head(h))-1: keep=[]     # the recipe kept HEAD's notes
    note=NOTE.get(a) or NOTE.get('*')
    body=[l for l in rl]
    if keep:
        body.remove(leaf[0]); 
        k=1 if keep and not keep[0].startswith('// Naming') else 0
        out=keep[:k]+leaf+keep[k:]+([note] if note else [])+body
    else:
        i=max(j for j,l in enumerate(rl[:len(head(r))+6]) if l.startswith('//'))
        out=rl[:i+1]+([note] if note else [])+rl[i+1:]
    t='\n'.join(out).rstrip('\n')+'\n'
    for x,y in ED.get(a,[]): assert t.count(x)==1,(a,x); t=t.replace(x,y)
    open(p[0],'w',newline='').write(t.replace('\n','\r\n') if crlf else t); n+=1
print('applied',n)
for f in sorted(glob.glob(K+'/thin/*.cpp')):   # whole file
    a=os.path.basename(f)[:-4]; p=glob.glob(f'{W}/rebuild/src/compiled/*/*/*_{a}.cpp'); assert len(p)==1,(a,p)
    h=open(p[0],'rb').read(); t=open(f,'rb').read(); open(p[0],'wb').write(t.replace(b'\n',b'\r\n') if b'\r\n' in h else t); n+=1
print('applied with thin',n)
print('applied',n)
for f in sorted(glob.glob(K+'/tests/*_test.cpp')):   # tests that declare a respelt name
    a=os.path.basename(f)[:8]; p=glob.glob(f'{W}/rebuild/tests/*/*/*_{a}_test.cpp'); assert len(p)==1,(a,p)
    b=open(p[0],'rb').read(); crlf=b'\r\n' in b; t=open(f).read(); open(p[0],'w',newline='').write(t.replace('\n','\r\n') if crlf else t); print('test',a)
