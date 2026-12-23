"""active.py: gcc -E -fdirectives (not cl: no object) of a row, then where the ACTIVE text (macros evaluated) declares the member of mangled name m.
Result per use: decl = [(file,line,text)]; none for a destructor / deleting destructor = the compiler makes it (implicit, the object's own pick-any copy)."""
import re,os,subprocess,functools,sys
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__))); import locate as L
W=L.W
@functools.lru_cache(None)
def pp(src):
    t=subprocess.run(['gcc','-E','-x','c++','-undef','-nostdinc','-I',os.path.dirname(os.path.abspath(__file__))+'/emptyinc','-D_MSC_VER=1310','-D_M_IX86=600','-D_WIN32=1','-D__cplusplus=199711L','-I',L.INC,'-I',L.INC+'/engine','-I',W+'/rebuild/src',W+'/'+src],capture_output=True,text=True,errors='replace')
    out=[];f='';n=0;m=[]
    for l in t.stdout.split('\n'):
        q=re.match(r'# (\d+) "([^"]*)"',l)
        if q: n=int(q.group(1))-1; f=q.group(2); continue
        n+=1; out.append(l); m.append((f.replace(W+'/',''),n))
    miss=re.findall(r'fatal error: (\S+): No such',t.stderr)
    return L.blank('\n'.join(out)),'\n'.join(out),m,miss
def find(src,m):
    name,sc=L.qual(m); t,raw,mp,miss=pp(src)
    if not name or name.startswith('?'): return [],miss
    if name.startswith('operator') and len(name)>8: rx=re.compile(r'operator\s*'+re.escape(name[8:])+r'\s*\(')
    elif name=='operator': rx=re.compile(r'operator\s+[\w :*]+\(')
    else: rx=re.compile((r'~\s*'+re.escape(name[1:]) if name[0]=='~' else r'(?<![~\w])'+re.escape(name))+r'\s*(?:<[^;(]*>)?\s*\(')
    regs=L.regions(t,sc[0]) if sc and not sc[0].startswith('#') and sc[0]!='std' else [(0,0,len(t),'')]
    hits=[]
    for a,b,c,k in regs:
        for x in rx.finditer(t,b,c):
            # member depth only (a call inside a body is not a declaration)
            if k and t.count('{',b,x.start())!=t.count('}',b,x.start()): continue
            if not k and name[0]!='~' and re.search(r'[.>=(,]\s*$',t[max(0,x.start()-3):x.start()]): continue
            ln=t.count('\n',0,x.start()); s=raw.rfind('\n',0,x.start())+1; e=raw.find('\n',x.start())
            hits.append((mp[ln][0],mp[ln][1],raw[s:e if e>0 else None].strip()[:220],k))
    return hits,miss
if __name__=='__main__':
    import json,collections
    F=json.load(open('tmp/facts2.json')); C=collections.Counter(); M=collections.Counter()
    for e in F:
        for c in e['callers']:
            h,miss=find(c['src'],e['X']); c['act']=h[:3]; M.update(miss)
            c['aw']='none' if not h else ('own' if h[0][0]==c['src'] else 'hdr')
            C[(c['where'],c['aw'],'R' if c['calls']+c['abs'] else '!')]+=1
    json.dump(F,open('tmp/facts3.json','w'),indent=1)
    for k,v in C.most_common(): print(k,v)
    print('includes not found',M.most_common(8))
