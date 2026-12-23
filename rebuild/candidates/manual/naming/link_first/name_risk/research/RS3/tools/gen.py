#!/usr/bin/env python3
"""gen.py TABLE|CLASS|0xADDRESS ...   the virtual functions of a class in retail's order, ready to paste, and what is missing
gen.py --all OUTFILE                    one line per table of TABLES.tsv: table, address, class, slots, verdict (auto / hand), header, reason
gen.py --check                         the generated tables against every object table that is already right, by name; then deliberate mistakes
Order and addresses come from Fable.exe, names and types from the PDB's virtual function records (debug-only slots left out by alignment with the landed rows), classes without
a PDB from the base's record and the landed names. Needs only the files named in common.py; reads, never writes outside its own folder. rowfix.py applies the result to a row,
prove.py compiles it."""
import sys; sys.path.insert(0,'/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/research/RS3/tools')
from plan0 import *; from block import *; from poly import poly,prelude,save as savepoly
import synth
def find(x):
    """-> [(address, class or None)]"""
    if re.fullmatch(r'(0x)?[0-9a-fA-F]{7,8}',x): ad=[int(x,16)]
    elif x.startswith('??_7'): ad=[int(y,16) for y in va.get(x,())]
    else: ad=PRIM.get(scope(x),[])
    return [(a,pdbcls(a)) for a in ad]
def gen(a,c):
    """dict: lines per class of the chain, names, problems, header"""
    r=dict(address=a,cls=c,prob=[],names=[],cl=[],header='')
    rr=retail(a); r['n']=len(rr)
    if not c:
        h=chain(a); r['prob'].append('no PDB record of the class (%s)'%(h[0]+(' at offset %d'%h[1] if h[1] else '') if h else 'no RTTI')); r['names']=[(k,f,rowname(f),'landed name') for k,f in enumerate(rr)]; return r
    sl=slots_for(c,c)
    if not sl: r['prob'].append('PDB list does not fit retail\'s'); return r
    for x in sl: r['names'].append((x['k'],x['addr'],x['name'],'' if x['name']==x['row'] or not x['name'] else 'landed row is '+x['row']))
    ch=chain_of(c)
    for i,q in enumerate(ch):
        s=slots_for(q,c); nb=len(slots_for(ch[i+1],c) or []) if i+1<len(ch) else 0
        if not s: r['prob'].append('no slot list for '+q); continue
        l,u,p=decls(q,s,nb); r['prob']+=p; f,n,p2=forwards(u); r['prob']+=p2; r['cl'].append((q,ch[i+1] if i+1<len(ch) else None,l,f,n))
    h=prelude(c); r['header']=h
    return r
def show(x):
    f=find(x)
    if not f: print('// %s: no retail table known'%x)
    for a,c in f:
        r=gen(a,c); print('// table 0x%08X, %d slots, class %s'%(a,r['n'],c)); h=r['header']
        if isinstance(h,tuple): print('// shared header, all functions declared:\n'+''.join('#define %s\n'%m for m in h[0])+''.join('#include "%s"\n'%i for i in h[1]))
        elif h: print('// shared header missing or incomplete: '+h)
        for q,b,l,fw,ne in r['cl']:
            print('\n'.join(fw)); print('class %s%s {   // nested types: %s\n%s\n};'%(q.split('::')[-1],' : public '+b if b else '','; '.join(k+': '+' '.join(sorted(v)) for k,v in ne.items()) or 'none','\n'.join(l)))
        for k,ad,n,w in r['names']:
            if w or not n: print('// slot %d 0x%s %s  %s'%(k,(ad or '').upper(),n,w))
        for p in r['prob']: print('// PROBLEM: '+p)
        print('// verdict: '+('hand' if r['prob'] else 'auto'))
def alias(n): return re.sub(r'^\?\?_E','??_G',L.blank(n))
NAMES,_,_=pickle.load(open(ME+'rownames.pkl','rb')) if os.path.exists(ME+'rownames.pkl') else ({},0,0)
def diff(gn,obj,rr):
    """slots where the generated name contradicts the right object's symbol. Same symbol, or both names of the same retail row, is agreement"""
    o=[]
    if len(gn)!=len(obj): return ['length %d / %d'%(len(gn),len(obj))]
    for k,(g,s,f) in enumerate(zip(gn,obj,rr)):
        if g is None: o.append(('none',k)); continue
        if alias(g)==alias(s): continue
        row=rowname(f)
        if alias(s)==alias(row) and g in NAMES.get(f,()): o.append(('row misnamed',k)); continue
        o.append(('differs',k,g,s,f))
    return o
def check():
    from objtab import OT; import random; random.seed(3)
    tot=C.Counter(); bad=[]; good=[]
    for q in R(O+'vft/vft_copies.tsv'):
        if q['verdict']!='right' or len(q['retail'].split())!=1: continue
        a=int(q['retail'],16); c=pdbcls(a); s=OT.get((q['table'],q['object']))
        if not s: continue
        if not c: tot['tables without PDB class']+=1; continue
        sl=slots_for(c,c)
        if not sl: tot['no slot list']+=1; continue
        gn=[x['name'] if x['name'] or x['addr']!='00bfea08' else '__purecall' for x in sl]; d=diff(gn,s,retail(a)); tot['copies']+=1; tot['slots']+=len(s)
        for x in d: tot[x[0] if isinstance(x,tuple) else 'length']+=1
        z=[x for x in d if not isinstance(x,tuple) or x[0]=='differs']
        if z: bad.append((q['table'],q['object'],z[:2]))
        elif len(s)>=3: good.append((gn,s,retail(a)))
    print(dict(tot)); print(len(bad),'copies with a contradiction'); k=C.Counter((x[2][0][2],x[2][0][3]) if isinstance(x[2][0],tuple) else x[2][0] for x in bad)
    for z,n in k.most_common(25): print('  ',n,z)
    m=C.Counter()
    for gn,s,rr in random.sample(good,300):
        i=random.randrange(len(gn)-1); g=list(gn); 
        if g[i]!=g[i+1]: g[i],g[i+1]=g[i+1],g[i]; m['swap '+('found' if any(not isinstance(x,tuple) or x[0]=='differs' for x in diff(g,s,rr)) else 'MISSED')]+=1
        g=list(gn); del g[i]; m['drop '+('found' if diff(g,s,rr) and not isinstance(diff(g,s,rr)[0],tuple) else 'MISSED')]+=1
        g=list(gn); 
        if g[i] and '@' in g[i]: g[i]=g[i].replace('@','X@',1); m['rename '+('found' if any(isinstance(x,tuple) and x[0]=='differs' for x in diff(g,s,rr)) else 'MISSED')]+=1
    print('deliberate mistakes:',dict(m))
def every(out):
    if os.path.exists(out) and not open(out).readline().startswith('table\tretail_address\tclass\t'): sys.exit('%s exists and is not a list of this tool: give the file to WRITE'%out)
    n=C.Counter()
    with open(out,'w') as f:
        f.write('table\tretail_address\tclass\tslots\tverdict\theader\treason\n')
        for t in T:
            ad=find(t)
            for a,c in ad or [(None,None)]:
                if a is None: v=('hand','','no retail address: the class is a stand-in of the row, or several retail tables share the name'); r=None
                else:
                    r=gen(a,c); h=r['header']; v=('hand' if r['prob'] else 'auto',(' '.join(h[1])+(' with '+' '.join(h[0]) if h[0] else '')) if isinstance(h,tuple) else '','; '.join(r['prob']) or ('' if isinstance(h,tuple) else 'header: '+str(h)))
                n[v[0]]+=1; f.write('\t'.join([t,'%08x'%a if a else '',c or '',str(r['n']) if r else '',v[0],v[1],v[2]])+'\n')
    savepoly(); print(dict(n))
if __name__=='__main__':
    a=sys.argv[1:]
    if not a: print(__doc__)
    elif a[0]=='--check': check()
    elif a[0]=='--all': every(a[1])
    else:
        for x in a: show(x)
