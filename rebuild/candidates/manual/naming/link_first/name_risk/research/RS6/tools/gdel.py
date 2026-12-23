"""gdel.py: a row that is a scalar deleting destructor under a helper name -> the class with its virtual destructor, from which the compiler makes ??_G
 writes work/gnew/<row>.cpp and work/gdel.tsv (row, file, {old: new}, form)"""
from edit import *
import clproof as C
PATH=['']
def scope(comps,inner):
    """inner text inside the namespaces / classes comps"""
    ns=set(hdridx()['ns']); pre='';post=''; cur=''
    for c in comps:
        cur=(cur+'::' if cur else '')+c
        if cur in ns or c in ns: pre+='namespace %s {\n'%c; post='}\n'+post
        else: pre+='class %s { public:\n'%c; post='};\n'+post
    return pre+inner+post
def gen(a,row,tgt,names,src0,fin):
    d=parse(tgt); D=d['comps'][:-1]
    if '<' in ''.join(D) or '`' in ''.join(D): return []
    y=[n for n in names if not n.startswith('??3@YAXPAX@Z')]
    if len(y)!=1 or names[-1]!='??3@YAXPAX@Z': return []
    y=y[0]; L=fin.get(y,y); e=parse(L)
    if not L.startswith('??1') or '<' in e['cls'] or '`' in e['cls']: return []
    vd='virtual ' if d['st']=='virtual' else ''; ve='virtual ' if e['st']=='virtual' else ''
    com=[l for l in src0.replace('\r\n','\n').split('\n') if l.startswith('//')]; pr=[l for l in src0.split('\n') if re.match(r'\s*#\s*pragma\s+optimize\s*\(\s*"[sty]+"\s*,\s*o',l)]
    n=0; out=[]
    for l in com:
        if re.match(r'// Leaf:',l): l='// Leaf: '+tgt; n=1
        out.append(l)
    if not n: out.insert(1 if out and re.match(r'// (?!Leaf|Flags)',out[0]) else 0,'// Leaf: '+tgt)
    head='\n'.join(out)+'\n'+'\n'.join(dict.fromkeys(pr))+('\n' if pr else '')
    C1='::'.join(D); C2=e['cls']; acc='' 
    use='namespace {                                                  // Fidelity: scaffolding, not retail: makes the compiler write the deleting destructor\nvoid* MakeOne() { return new %s; }\n}\n'%C1 if vd else 'namespace {                                                  // Fidelity: scaffolding, not retail: makes the compiler write the deleting destructor\nvoid DeleteOne(%s* object) { delete object; }\n}\n'%C1
    R=[]
    if L=='??1'+tgt[4:].split('@@')[0]+'@@'+L.split('@@',1)[1]:
        R.append(('own_dtor',head+scope(D[:-1],'class %s { public:\n    %s~%s();\n};\n'%(D[-1],vd,D[-1]))+use))
    elif C1!=C2:
        E=e['comps'][:-1]; ea='protected' if e['acc']=='protected' else 'public'
        R.append(('base_dtor',head+scope(E[:-1],'class %s { %s:\n    %s~%s();\n};\n'%(E[-1],ea,ve,E[-1]))+scope(D[:-1],'class %s : public %s { public:\n%s};\n'%(D[-1],C2,''))+use))
    ix=[h for h in hdridx()['ix'].get(C1,[]) if h.startswith(('engine/','libpk/')) and '_quarantine' not in h]
    for h in sorted(ix,key=lambda h:(D[-1]+'.h' not in h,len(h)))[:2]:
        for m in ['']+['#define %s\n'%q for q in macros(h) if 'DTOR' in q or D[-1].upper() in q][:4]:
            v=head+m+'#include "%s"\n'%h
            for k in (missing_fwds(v,PATH[0],tgt,0) or []):
                if h not in k: v=v.replace(m+'#include',k+'\n'+m+'#include',1) if not k.startswith('#') else v
            R.append(('header'+(':'+m.split()[1] if m else ''),v+use))
    return R
if __name__=='__main__':
    db=json.load(open(ME+'/work/db.json')); sd=json.load(open(ME+'/work/side.json')); ent=catalog(); g=json.load(open(ME+'/work/g.json'))
    from side import rows_b; br,_=rows_b()
    fin={nh(o['x']):x['target'] for o,x in zip(db,sd) if x['target']}
    for o,x in zip(db,sd):
        if x['side']=='row': fin[nh(o['row'])]=x['target']
    os.makedirs(ME+'/work/gnew',exist_ok=True); out=[]; bad=[]; F={r[0]:r for r in tsv(LK+'/lp4/rows.tsv')}; c=collections.Counter()
    for a,r,t,n in g:
        s=open(W+'/rebuild/src/compiled/'+ent[a]['Source'],encoding='utf-8',errors='replace').read()
        if a in br: c['B row']+=1; continue
        PATH[0]=W+'/rebuild/src/compiled/'+ent[a]['Source']; G=gen(a,r,t,n,s,fin)
        if not G: c['no form: '+('template class' if '<' in parse(t)['cls'] else 'callee is not a destructor by name' if len(n)==2 else 'other shape')]+=1; continue
        why=''; fl=F[a][3]
        for lab,v in G:
            if warns(v)-warns(s): why=why or 'shared header exists for a class of the row'; continue
            un,de,er=names(v.replace('namespace {   ','namespace FableCheck {   '),fl,'g')
            for _ in range(5):
                if un is not None or not er: break
                w=repair(v,er[0])
                if not w: break
                v=w; un,de,er=names(v.replace('namespace {   ','namespace FableCheck {   '),fl,'g')
            if un is None: why=lab+' '+er[0][-120:]; continue
            y=[nh(fin.get(q,q)) for q in n if not q.startswith('??3@')][0]
            if nh(t).replace('??_G','??_E') not in de|un and nh(t) not in de|un or y not in un: why=lab+(': the class in the header makes the destructor itself or has another virtual' if nh(t) in de else ': no ??_G'); continue
            why=''
            f=ME+'/work/gnew/%s.cpp'%a; open(f,'w').write(v); mp={r:t}; mp.update({q:fin.get(q,q) for q in n if fin.get(q,q)!=q}); out.append('%s\t%s\t%s\t%s\n'%(a,f,json.dumps(mp),lab)); c[lab]+=1; break
        if why: c['X '+why[:60]]+=1; bad.append((a,t,why))
    open(ME+'/work/gdel.tsv','w').writelines(out); json.dump(bad,open(ME+'/work/gdel_bad.json','w')); print(c.most_common(12))
