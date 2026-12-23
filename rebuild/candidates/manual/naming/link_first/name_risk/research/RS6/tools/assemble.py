"""assemble.py: work/*.json(l) -> EDITS.tsv GROUPS.tsv OPEN.tsv PROVEN.tsv FOR_B.tsv FOR_C.tsv RENAME_FIRST.tsv patches/ (one patch, KIT.tsv, HAND.tsv per group)"""
import sys,difflib; from clean import clean
import difflib,shutil,subprocess; from edit import *; import runall as RA, importlib.util
sys.path.insert(0,ME+'/work'); from stand import helper
db,sd,ent,slf,br=RA.db,RA.sd,RA.ent,RA.slf,RA.br; NEW=json.load(open(ME+'/work/selfnew.json')); FO=json.load(open(ME+'/work/follow.json')); exe=json.load(open(ME+'/work/exe.json')); loc=json.load(open(ME+'/work/locus.json')); PQ=json.load(open(ME+'/work/pdbq.json'))
SRC=lambda u:'rebuild/src/compiled/'+ent[u]['Source'] if u in ent else ''
good_=lambda r:r['cl']=='ok' and r['own']=='equal' and not r['snap'] and r['names']=='ok'
def jl(p): return {r['u']:r for r in map(json.loads,open(p))} if os.path.exists(p) else {}
res=jl(ME+'/work/res.jsonl'); prv=jl(ME+'/work/prove.jsonl'); G_=jl(ME+'/work/prove_gdel.jsonl'); FIN=jl(ME+'/work/prove_tree.jsonl'); OTH=json.load(open(ME+'/work/others.json'))['files']; COP={r[0]:r for r in tsv(ME+'/COPIES_OF_ALIASES.tsv')}
if FIN:          # the text that is shipped, compiled from the tree the patches were put into
    for u,p in FIN.items():
        for q in(prv,G_):
            if u in q and not good_(p): q[u]=p
good=lambda r:r['cl']=='ok' and r['own']=='equal' and not r['snap'] and r['names']=='ok'
STALE=set(subprocess.run(['git','-C',W,'diff','--name-only','83b8c40e2a','HEAD','--','rebuild/src/compiled','rebuild/include'],capture_output=True,text=True).stdout.split())
sp=importlib.util.spec_from_file_location('open_report',W+'/tools/decomp_pipeline/linux_lane/lane_tools/gen/open_report.py')
def lanes():
    p=subprocess.run(['grep','-rl','--include=open_report.py','def lanes',W+'/tools',W+'/rebuild/candidates/manual/naming/link_first'],capture_output=True,text=True).stdout.split()
    ns={}; src_=open(p[0],encoding='utf-8').read(); m=re.search(r'^def lanes\(.*?(?=^def |\Z)',src_,re.M|re.S); exec('import collections,os,re\n'+m.group(0),ns)
    return ns['lanes']([W+'/rebuild/candidates/manual/naming/link_first/A_INFLIGHT_NOW.tsv'],W+'/rebuild/candidates/manual/COORDINATION_CLAIMS.tsv')
LN=lanes(); LC={}
def line(f,o):
    if f not in LC: LC[f]=open(f,encoding='utf-8',errors='replace').read()
    return LC[f].count('\n',0,o)+1
def declof(g):
    try: return (decl(g) or '').strip()
    except Exception: return ''
# --- state of every (object, wrong name): ok / why not
def why_plain(w):
    w=re.sub(r"/tmp/\S*?/(x_|g_|t/)?\S*?(?=\(\d)",'',w)
    return w[:170]
STATE={}; proof={}
for u,r in res.items():
    p=prv.get(u)
    for x,l in r['ok'].items():
        if p and good(p): STATE[u,x]=('ok',l)
        elif p: STATE[u,x]=('bad','edit '+l+' made, but the compiled row fails: '+(p['cl'] if p['cl']!='ok' else 'own function '+p['own'] if p['own']!='equal' else 'other function: '+str(p['snap'][:1]) if p['snap'] else p['names'])[:150])
        else: STATE[u,x]=('bad','edit made, not compiled')
    for x,w in r['bad'].items(): STATE[u,x]=('bad',why_plain(w))
for u,p in G_.items():
    if good(p):
        for k in [k for k in STATE if k[0]==u]: STATE[k]=('bad','other edit of the row chosen')
        for x in p['map']: STATE[u,x]=('ok','class_with_virtual_dtor')
GD={u for u,p in G_.items() if good(p)}
FOL=collections.defaultdict(list)
for u_,L_ in FO.items():
    for x_,g_ in L_: FOL[x_].append(u_)
if __name__=='__main__':
    ALI=[]; cnt=collections.Counter(); need_ok=collections.defaultdict(list); hand=[]; openl=[]; forb=[]; forc=[]; ren=[]
    done_self=set()
    for i,(o,x) in enumerate(zip(db,sd)):
        X,a,t,s=o['x'],o['a'],x['target'],x['side']; ex=exe.get(X,{}); ev=x['why']+('' if not ex else '; Fable.exe: '+', '.join('%d uses %s %s'%(len(v),'' if k=='goes elsewhere' else 'go',k.replace('goes ','')) if k!='goes elsewhere' else '%d uses go to %s'%(len(v),v[0][2]) for k,v in ex.items()))
        kd=' + '.join(kinds(X,t)) if t else ''; row_new=NEW.get(a); objs=[u for u in o['need']]; tabl=RA.tab(o)
        rec=dict(x=X,a=a,t=t,side=s,ev=ev,kd=kd,objs=objs)
        if in_c(a):
            forc.append((X,o['row'],a,s,t,x['why'],kd,len(objs),' '.join(objs[:40]),'; '.join('%s %d'%(k,len(v)) for k,v in ex.items()),'yes' if o['defs'] else '')); cnt['C: range of account C']+=1; continue
        if s=='B' or a in br and s in('row',): forb.append((a,'landed row',X,t,x['why'],'the used name is the name of the plan or of the row that B edits; no edit of mine')); cnt['B: account B\'s plan closes it']+=1; continue
        if s=='hash': openl.append((X,o['row'],a,'the two names differ only in the per-file number of an anonymous namespace','the function must not be in an anonymous namespace, or caller and function must be one file (owner question 1)',len(objs))); cnt['open']+=1; continue
        if s=='siblings': openl.append((X,o['row'],a,'the researchers disagree on this row: '+x['why'],'one name for the address; then the uses follow',len(objs))); cnt['open']+=1; continue
        if s=='shared': openl.append((X,o['row'],a,'%d rows have this landed name, and it is a proven one; the used name is not'%o['shared'],'which of the rows is the function of that name; the others need their own template arguments or class',len(objs))); cnt['open']+=1; continue
        if s in('open_multi','open_noaddr'): openl.append((X,o['row'],a,x['why'] if s=='open_multi' else 'CRT function without a landed row address','one of the proven names must be chosen by hand: the PDB of the other class or a second caller decides' if s=='open_multi' else 'link the VC7.1 CRT object (toolchain_library row)',len(objs))); cnt['open']+=1; continue
        if ex.get('goes elsewhere'): openl.append((X,o['row'],a,'in Fable.exe %d uses go to %s, not to the row'%(len(ex['goes elsewhere']),ex['goes elsewhere'][0][2]),'use the name of the function at that address',len(objs))); cnt['open']+=1; continue
        if a in PQ and PQ[a].get('taken'): rec['note']='PDB name is landed at '+' '.join(PQ[a]['taken'])
        bu=[u for u in objs if u in br]; mine=[u for u in objs if u not in br]
        for u in bu: forb.append((u,'caller',X,t,x['why'],'uses the first name, should use the second'+(' (the row %s is renamed)'%a if row_new else '')))
        parts=[(u,X,t) for u in mine if X!=t]          # a caller that has the right name already needs no edit
        lost=X==t and not row_new and not x.get('sib')
        if row_new and slf.get(a) and slf[a]!=row_new and a not in br:
            parts.append((a,slf[a],row_new))
            for u in FOL.get(slf[a],()):
                if u in br: forb.append((u,'caller',slf[a],row_new,x['why'],'right today; the row %s is renamed'%a)); bu.append(u)
                else: parts.append((u,slf[a],row_new))
        rec['parts']=parts; bad=[(u,q,g,STATE.get((u,q),('bad','not tried'))[1]) for u,q,g in parts if STATE.get((u,q),('bad',))[0]!='ok']
        if lost: bad.append((a,slf.get(a,''),t,'the right name is landed at %s as well: that row needs its own name first'%' '.join(RA.TAKEN[a][1]) if a in RA.TAKEN else 'the row must take the name its callers use; no script edit of the row')); parts.append((a,slf.get(a,''),t))
        rec['bad']=bad; rec['bu']=bu
        if not parts and not bu and x.get('sib'): rec['cls']='sib'; cnt['auto: %s renames the row; every use has that name already'%x['sib']]+=1
        elif not parts and not bu: rec['cls']='none'; cnt['auto: no code uses the name (only unreferenced copies); no edit']+=1
        elif not parts: rec['cls']='B'; cnt['B: account B\'s plan closes it']+=1
        elif not bad: rec['cls']='auto'; cnt['auto: every caller edited and compiled'+(', but a caller is in B\'s lines' if bu else '')]+=1
        else: rec['cls']='hand'; cnt['hand']+=1
        ALI.append(rec)
    for k,v in sorted(cnt.items()): print(v,k)
    print('sum',sum(cnt.values()))
    # --- groups: rows that meet through a name go together
    E=collections.defaultdict(dict)                       # row -> {old: (new, recipe)}
    for (u,x),(k,l) in STATE.items():
        if k=='ok':
            g=RA.NEW.get(u) if x==slf.get(u) and RA.NEW.get(u) else dict(RA.U.get(u,[])).get(x)
            if u in GD: g=G_[u]['map'].get(x,g)
            if g: E[u][x]=(g,l)
    par={u:u for u in E}
    def f(u):
        while par[u]!=u: par[u]=par[par[u]]; u=par[u]
        return u
    big=0; by=collections.defaultdict(list)
    for u in E:
        for x in E[u]: by[x].append(u)
    for r in ALI:
        L=[u for u,_,_ in r.get('parts',[]) if u in E]
        for u in L[1:]:
            a_,b_=f(L[0]),f(u); par[a_]=b_
    comp=collections.defaultdict(list)
    for u in E: comp[f(u)].append(u)
    print('rows edited',len(E),'components',len(comp),'largest',sorted((len(v) for v in comp.values()),reverse=True)[:12])
    closes=collections.Counter(); AT=collections.defaultdict(list)
    for r in ALI:
        if r['cls']=='auto': AT[f(r['parts'][0][0])].append(r)
    # a caller may only take a name that its row has or gets here; a row may only give up a name when all callers follow
    ADR={}; SIBR={}
    for o,x in zip(db,sd):
        ADR[o['x'],x['target']]=o['a']
        if x.get('sib'): SIBR[o['a']]=(x['sib'],x['target'])
    nm=lambda a:E[a][slf[a]][0] if a in E and slf.get(a) in E[a] else slf.get(a)
    LACK=collections.defaultdict(set); LEFT=collections.defaultdict(set); SIBD=collections.defaultdict(set)
    for u in E:
        for x,(g,_) in E[u].items():
            if x==slf.get(u):
                for v in FOL.get(x,()):
                    if x not in E.get(v,()): LEFT[f(u)].add(v)
                continue
            a=ADR.get((x,g))
            if a is None or nm(a)==g: continue
            if a in SIBR and SIBR[a][1]==g: SIBD[f(u)].add((SIBR[a][0],a))
            else: LACK[f(u)].add(a)
    late=lambda c:c in LACK or c in LEFT
    print('components that wait for a row',sum(map(late,comp)),'rows',sum(len(comp[c]) for c in comp if late(c)),'names closed there',sum(len(AT[c]) for c in comp if late(c)),'| wait for a sibling',sum(len(comp[c]) for c in SIBD if not late(c)),'names',sum(len(AT[c]) for c in SIBD if not late(c)))
    # pack: components of one landed function, best closes per row first, into groups of at most 60 rows
    C=sorted(comp,key=lambda c:(-len(AT[c])/len(comp[c]),len(comp[c]),c)); GR=[]; cur=[]; nr=0
    QU=re.compile(r'^(self_shim|self_specialization|\w*newclass)'); made=lambda c:any(helper(q[0]) for u in comp[c] for x,q in E[u].items() if not x==slf.get(u))
    quick=lambda c:any(QU.match(l) for u in comp[c] for _,l in E[u].values())
    lane=lambda u:sorted(LN.get(u,()))
    hv=lambda c:any(lane(u) or SRC(u) in STALE or in_c(u) or any('hand' not in w for w in OTH.get(SRC(u),())) for u in comp[c]); RISKY={'different','same bytes, other call targets'}
    cop=lambda c:any(COP.get(x,['']*9)[5] in RISKY and COP[x][4]!='0' for u in comp[c] for x in E[u]); C.sort(key=lambda c:not cop(c)); Q=[c for c in C if not late(c)]; parts=[[c for c in Q if not hv(c) and not made(c) and not quick(c)],[c for c in Q if not hv(c) and not made(c) and quick(c)],[c for c in Q if not hv(c) and made(c)],[c for c in Q if hv(c)],[c for c in C if late(c)]]; KINDG=[]
    for pi,part in enumerate(parts):
        for c in part:
            n=len(comp[c])
            if cur and nr+n>60: GR.append(cur); KINDG.append(pi); cur=[]; nr=0
            cur.append(c); nr+=n
        if cur: GR.append(cur); KINDG.append(pi); cur=[]; nr=0
    shutil.rmtree(ME+'/groups',ignore_errors=True); os.makedirs(ME+'/groups')
    ed=open(ME+'/EDITS.tsv','w'); ed.write('group\tmethod\tfile_or_row\told\tnew\tretail_address\tevidence\tcloses\n')
    gt=open(ME+'/GROUPS.tsv','w'); gt.write('group\tcloses\tfiles\trows_to_compile\trows\trisk\tclaimed_by\tcomes_after\twhat\n'); addr={}; GU=[]
    for o,x in zip(db,sd): addr[o['x']]=o['a']
    for a,s in slf.items():
        if a in NEW: addr.setdefault(s,a)
    # shared headers: only guarded declarations that an accepted row uses
    HB=json.load(open(HBJ)) if os.path.exists(HBJ) else {}; used=collections.defaultdict(set); used_by=collections.defaultdict(set)
    for u in E:
        s1=open(ME+('/work/gnew/' if u in GD else '/work/new/')+u+'.cpp',encoding='utf-8',errors='replace').read()
        for m in re.findall(r'^#define (\w+_DECL\d*)$',s1,re.M):
            if m in HB: used[m].add(u); used_by[u].add(m)
    import edit as ED; ED._hb[0]={m:HB[m] for m in HB if m in used}; shutil.rmtree(ME+'/blocks',ignore_errors=True); os.makedirs(ME+'/blocks'); D=ME+'/groups/H000'; os.makedirs(D); hp=open(D+'/headers.patch','w',encoding='utf-8',errors='surrogateescape',newline=''); hs=sorted({v[0] for v in ED._hb[0].values()})
    for h in hs:
        a0=open(W+'/rebuild/include/'+h,encoding='utf-8',errors='surrogateescape',newline='').read(); a1=hdr_text(h)
        for l in difflib.unified_diff(a0.splitlines(True),a1.splitlines(True),'a/rebuild/include/'+h,'b/rebuild/include/'+h): hp.write(l if l.endswith('\n') else l+'\n\\ No newline at end of file\n')
        bl=open(ME+'/blocks/'+os.path.basename(h),'w'); bl.write('// '+h+': goes in at the end of the class body; nothing changes for a file that does not define the macro\n')
        for m,(h2,path,dl,acc,g) in sorted(ED._hb[0].items()):
            if h2==h:
                bl.write('// class %s\n#ifdef %s\n%s:\n    %s\n#endif\n'%('::'.join(path),m,acc,dl)); ed.write('\t'.join(['H000','auto_header','rebuild/include/'+h,'',g,addr.get(g,''),'%s declared under %s; used by %s'%(dl,m,' '.join(sorted(used[m]))),'0'])+'\n')
        bl.close()
    hp.close(); gt.write('\t'.join(map(str,['H000',0,len(hs),0,'','none: %d declarations, each under its own new macro; the text every other file gets is the same'%len(ED._hb[0]),'','nothing; before all G groups','shared header declarations that the G groups use']))+'\n')
    ev={r['x']:r['ev'] for r in ALI}; cov=[]
    for n,cs in enumerate(GR,1):
        g='G%03d'%n; us=sorted(u for c in cs for u in comp[c]); last={}
        for c in cs:
            for r in AT[c]: last[max(u for u,_,_ in r['parts']),r['parts'][0][1] if False else None]=0
        cl=collections.Counter()
        for c in cs:
            for r in AT[c]:
                u=max(q[0] for q in r['parts']); xx=[q[1] for q in r['parts'] if q[0]==u][0]; cl[u,xx]+=1
        D=ME+'/groups/'+g; os.makedirs(D); P=open(D+'/rows.patch','w',encoding='utf-8',errors='surrogateescape',newline=''); K=open(D+'/KIT.tsv','w'); H=open(D+'/HAND.tsv','w'); rec=collections.Counter(); seen=set()
        H.write('owner\told\tnew\ttarget\n'); K.write('address\tfamily\tkind\tside\troute\ttarget_spelling\towner_rows\tflags\n'); fam=collections.defaultdict(set)
        for u in us:
            s0=open(W+'/'+SRC(u),encoding='utf-8',errors='surrogateescape',newline='').read(); s1=open(ME+('/work/gnew/' if u in GD else '/work/new/')+u+'.cpp',encoding='utf-8',errors='surrogateescape',newline='').read(); s1=clean(s1,s0)
            d=list(difflib.unified_diff(s0.splitlines(True),s1.splitlines(True),'a/'+SRC(u),'b/'+SRC(u)))
            for l in d: P.write(l if l.endswith('\n') else l+'\n\\ No newline at end of file\n')
            for x,(t,l) in sorted(E[u].items()):
                a=addr.get(x,''); se=(x==slf.get(u)); rec[l.split(':')[0]]+=1
                ed.write('\t'.join([g,'auto_respell',SRC(u),x,t,a,(ev.get(x,'follows the renamed row'))+'; edit '+l+'; compiled: own function equal to Fable.exe',str(cl[u,x])])+'\n')
                H.write('%s\t%s\t%s\t%s\n'%(u,x,t,a.split()[0] if a else ''))
                fam[a,'self' if se else 'binder',t].add(u)
        for (a,k,t),w in sorted(fam.items()): K.write('\t'.join([a,'RS6_'+g,k,k,'hand_port',t,','.join(sorted(w)),''])+'\n')
        P.close();K.close();H.close(); c_=sum(cl.values()); cov.append((g,c_,len(us))); GU.append((g,us))
        cla=sorted({z for u in us for z in lane(u)})+(['account C: %d rows in its ranges'%sum(map(in_c,us))] if any(map(in_c,us)) else [])+['%s edits %d of the files'%(w,sum(w in OTH.get(SRC(u),()) for u in us)) for w in sorted({w for u in us for w in OTH.get(SRC(u),()) if 'hand' not in w})]; st=[u for u in us if SRC(u) in STALE]
        hn=sorted({ED._hb[0][m][0].split('/')[-1] for u in us for m in used_by[u]}); open(D+'/HEADERS.txt','w').write('\n'.join(hn)+('\n' if hn else ''))
        gt.write('\t'.join(map(str,[g,c_,len(us),len(us),' '.join(us),'compiled one by one: every function as before; left to the gate: link, tables, tests'+('; %d files changed since the snapshot: '%len(st)+' '.join(st) if st else ''),'; '.join(cla),'H000'+['','; owner question 2 (old body as an inline function, explicit specialization, or a one-line class where no shared header has it)','; owner question 3 (the landed name is itself made up from an address: rename the row first?), RENAME_FIRST.tsv','; the claim, the other researcher\'s edit of the file, or account C','; these rows must take their right name first (WAIT_ROWS.tsv): '+' '.join(sorted({a for c in cs for a in LACK.get(c,())}))+('; and these callers must follow in the same kit: '+' '.join(sorted({a for c in cs for a in LEFT.get(c,())})) if any(c in LEFT for c in cs) else '')][KINDG[n-1]]+(''.join('; %s renames %s first'%(w,' '.join(sorted(a for q,a in {z for c in cs for z in SIBD.get(c,())} if q==w))) for w in sorted({z[0] for c in cs for z in SIBD.get(c,())}))),', '.join('%s %d'%q for q in rec.most_common(4))]))+'\n')
    def W_(n,h,L): open(ME+'/'+n,'w').write(h+'\n'+''.join('\t'.join(map(str,r)).replace('\n',' ')+'\n' for r in L))
    wr=collections.defaultdict(set); want={}
    for u in E:
        for x,(g,_) in E[u].items():
            a=ADR.get((x,g))
            if x!=slf.get(u) and a in LACK.get(f(u),()) and nm(a)!=g: wr[a].add(u); want[a]=g
    W_('WAIT_ROWS.tsv','row\tfile\tlanded_name\tname_it_must_take\tproven_caller_edits_that_wait',[(a,SRC(a) if a in RA.ent else '',slf.get(a,''),want[a],' '.join(sorted(v))) for a,v in sorted(wr.items(),key=lambda q:-len(q[1]))]); print('rows to rename by hand first',len(wr))
    # hand lines
    hl=collections.OrderedDict()
    for r in ALI:
        if r['cls']!='hand': continue
        nb=len(r['bad'])
        for k,(u,q,t,w) in enumerate(r['bad']):
            key=(u,q); L=[z for z in loc[[0,0][0]:0]]
            hl.setdefault(key,[t,w,0,r]); hl[key][2]+=(k==nb-1)
    li={o['x']:i for i,o in enumerate(db)}; fg=collections.Counter()
    for (u,q),(t,w,c_,r) in hl.items():
        L=[z for z in (loc[li[q]] if q in li else []) if z[0]==u]; wh=''
        if L and L[0][1]!='none' and L[0][2]:
            f_=L[0][2]; wh=f_.split('wt_gen/')[-1]+':%d'%line(f_,L[0][3])
        se=q==slf.get(u) and RA.NEW.get(u); grp='HS' if se and q!=t and '@std@@' in t else 'HG' if se and t.startswith('??_G') else 'HR' if se else 'HT' if '@std@@' in t else 'HU'; fg[grp]+=c_
        d=declof(t); do=('give the row its own name: ' if se else 'write the call with: ')+(d if d else 'the new name')+(' (declared at %s)'%wh if wh else '')+'; script stopped: '+w
        hand.append((grp,'hand',SRC(u) or u,q,t,addr.get(q,''),(ev.get(q,'')+'; '+do).replace('\t',' ').replace('\n',' '),c_))
    hand.sort(key=lambda r:(r[0],r[5],r[2]))
    for h in hand: ed.write('\t'.join(map(str,h))+'\n')
    for r in ALI:
        if r['cls'] in('table','none','sib'): ed.write('\t'.join([{'table':'TABLES','none':'NOEDIT','sib':'SIBLING'}[r['cls']],'auto_header' if r['cls']=='table' else 'none',' '.join(r['objs'][:12]) or '-',r['x'],r['t'],r['a'],r['ev']+('; only class tables use it: the class block of RS1 to RS3 closes it' if r['cls']=='table' else '' if r['cls']=='sib' else '; no object refers to it, only unreferenced copies have the name'),'1'])+'\n')
    WH={'HS':'row takes the name of an STLport instance: use the STLport header form or a thin row (tinst3.py)','HG':'row is a deleting destructor under a helper name: class with virtual destructor, or thin row of the destructor (respell_batch --gthin)','HR':'row takes another own name','HT':'call goes to an STLport instance: shared STLport header','HU':'call of a game function'}
    for h in ('HU','HT','HR','HG','HS'):
        us={x[2] for x in hand if x[0]==h}; gt.write('\t'.join(map(str,[h,fg[h],len(us),len(us),'see EDITS.tsv','bytes can change: compile every row','','the G groups',WH[h]]))+'\n')
    ed.close();gt.close()
    W_('OPEN.tsv','name_used\tname_of_the_landed_row\trow\twhy_open\twhat_would_settle_it\tobjects_that_use_it',openl)
    W_('FOR_B.tsv','row\twhat_the_row_is\tname_used\tright_name\tevidence\tfound',forb)
    W_('FOR_C.tsv','name_used\tname_of_the_landed_row\trow\twhich_side_changes\tright_name\tevidence\tkind_of_difference\tobjects_that_use_it\tobjects\tfable_exe\tcopies_exist',forc)
    pr=[]
    for q in (prv,G_):
        for u,p in q.items():
            if p['cl']!='ok': pr.append((u,SRC(u),'no: '+p['cl'],'','','',len(p['map'])))
            else: pr.append((u,SRC(u),'yes',p['own'],'yes' if not p['snap'] else 'no: '+str(p['snap'][:2]),p['names'],len(p['map']),' '.join(p['new'])))
    W_('PROVEN.tsv','row\tfile\tcompiled\town_function_against_Fable.exe\tall_functions_as_before\tcalls_under_the_landed_names\tnames_changed\tnew_unreferenced_or_scaffold_symbols',pr)
    for a,L in collections.defaultdict(list,{}).items(): pass
    R={}
    for o,x in zip(db,sd):
        if x['side']=='use' and x['target']==o['row'] and not in_c(o['a']) and helper(o['row']) and not helper(o['x']): R.setdefault((o['a'],o['row']),[]).append((o['x'],len(o['need'])))
    W_('RENAME_FIRST.tsv','row\tlanded_name\tnames_its_callers_use',[(a,n,' | '.join('%s (%d)'%q for q in L)) for (a,n),L in sorted(R.items())])
    W_('ROWS_IN_C.tsv','row\tfile\tgroup_of_mine_that_edits_it',[(u,SRC(u),g) for g,us in GU for u in us if in_c(u)])
    rc=collections.Counter()
    for r in ALI:
        if r['cls']=='auto':
            ls={STATE[u,q][1].split(':')[0] for u,q,_ in r['parts']}; rc['old body kept as an inline function' if any(l.startswith('self_shim') for l in ls) else 'explicit specialization' if any('specialization' in l for l in ls) else 'one-line class (no shared header has it)' if any('newclass' in l for l in ls) else 'plain']+=1
    print('closed by',dict(rc)); print('with a copy that differs',sum(1 for r in ALI if r['cls']=='auto' and COP.get(r['x'],['']*9)[5] in RISKY and COP[r['x']][4]!='0'),'of',sum(1 for r in ALI if COP.get(r['x'],['']*9)[5] in RISKY and COP[r['x']][4]!='0'))
    au=sum(v for k,v in cnt.items() if k.startswith('auto')); c0=sum(c for _,c,_ in cov); print('groups',len(GR),'closed by them',c0,'auto',au,'hand',cnt['hand'],'hand lines',len(hand)); k=0
    for i,(g,c,n) in enumerate(cov,1):
        k+=c
        if i in(1,2,5,10,15,20,30,40,60,80) or i==len(cov): print('after',g,'closed',k,'rows',sum(q[2] for q in cov[:i]))
