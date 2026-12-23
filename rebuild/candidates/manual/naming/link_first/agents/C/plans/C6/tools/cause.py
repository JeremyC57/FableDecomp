"""cause.py: join copies.tsv with the source definitions -> tmp/cause.tsv: one line per differing copy with home def, copy def, first class of cause"""
import sys,os,collections,re,functools,hashlib;sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
import pp,ident
T=ident.table()
@functools.lru_cache(400)
def de(a): return pp.get(a)
def short(f):
    return f.split('rebuild/include/')[-1] if 'rebuild/include/' in f else 'row:'+f.split('/')[-1] if '/src/compiled/' in f else f.split('/')[-1]
def eff(fl,opt):
    """optimisation in force: letters s/t, y"""
    F=fl.split(); s='t';y='y'
    for x in F:
        if x=='/Os' : s='s'
        if x=='/Ot' : s='t'
        if x=='/O1': s='s'
        if x=='/O2': s='t'
        if x=='/Oy-': y='-'
        if x=='/Od': s='d'
    o=dict(opt)
    if o.get('s')=='on': s='s'
    if o.get('s')=='off' or o.get('t')=='on': s='t'
    if o.get('y')=='off': y='-'
    if o.get('y')=='on': y='y'
    if o.get('g')=='off': s='d'
    return s+y
def flagset(fl): return ' '.join(sorted(set(x for x in fl.split() if x not in('/O2','/Oy','/W3','/Os','/Ot','/Oy-','/nologo'))))
def cls(a,n):
    c=T[n][0]
    return [k for k in de(a)['classes'] if c and k['name']==c[-1]]
def best(a,n):
    d=ident.find(de(a)['defs'],de(a)['classes'],n,T[n]); return d
def norm(b): return re.sub(r'\bthis -> ','',b)
C=[l.rstrip('\n').split('\t') for l in open(pp.D+'/tmp/copies.tsv')][1:]
if __name__=='__main__':
    g=open(pp.D+'/tmp/cause.tsv','w'); K=collections.Counter()
    g.write('cause\tfunction\thome\tholder\tverdict\tnh\tnc\thopt\tcopt\thdef\tcdef\thflags\tcflags\n')
    for n,h,a,v,nh,nc,sel,hf,cf in C:
        if v=='EQ': continue
        H=best(h,n);A=best(a,n)
        hd=H[-1] if H else None;cd=A[-1] if A else None
        # several overloads / template branches: prefer a pair with equal text
        for x in H:
            for y in A:
                if norm(x['body'])==norm(y['body']): hd,cd=x,y
        tm='$' in n; ho=eff(hf,de(h)['end'] if tm else hd['opt'] if hd else ()); co=eff(cf,de(a)['end'] if tm else cd['opt'] if cd else ())
        hl=short(hd['file'])+':'+str(hd['line']) if hd else '-'; cl=short(cd['file'])+':'+str(cd['line']) if cd else '-'
        if not hd or not cd: c='nodef' if not cd and not hd else 'nodef_copy' if not cd else 'nodef_home'
        elif norm(hd['body'])==norm(cd['body']) and hd['tail']==cd['tail'] and (hd['forceinline'],hd['noinline'])==(cd['forceinline'],cd['noinline']):
            c='text_same'
        else: c='text_diff'
        src='home=ROW' if hl.startswith(('ROW','row:')) else 'home=hdr'
        src+=',copy=ROW' if cl.startswith(('ROW','row:')) else ',copy=hdr'
        o='opt_same' if ho==co else 'opt_diff'
        f='fl_same' if flagset(hf)==flagset(cf) else 'fl_diff'
        k='/'.join([c,src,o,f]); K[k]+=1
        g.write('\t'.join([k,n,h,a,v,nh,nc,ho,co,hl,cl,hf,cf])+'\n')
    for k,v in K.most_common(): print(v,k)
