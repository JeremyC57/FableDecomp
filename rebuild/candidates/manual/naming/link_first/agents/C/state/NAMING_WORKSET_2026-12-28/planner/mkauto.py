"""mkauto.py: writes the layer that apply.py lays over ready/: auto/<path>, AUTO.tsv (file, origin of the text, addresses of the edits it covers, edits left, proof, md5 of the text it stands on),
AUTO_LINES.tsv (every line of HOW.tsv that was judged: done with its proof, or open with what fails), AUTO_FLAGS.tsv, AUTO_THIN.tsv."""
from gent import *
def main():
    H=how();shutil.rmtree(ORD+'auto',ignore_errors=True);WD={}
    if os.path.exists(ORD+'WITHDRAWN.tsv'):
        for l in open(ORD+'WITHDRAWN.tsv').read().split('\n'):
            if l.count('\t')>1:f,m,w=l.split('\t')[:3];WD[f,m]=w                 # trycheck has refused this text in its kit
    F=[f for f in H if '/src/' in f and Q.fa(f) and ready(f) is not None];R=run({Q.fa(f):current(f)[0] for f in F},FL={Q.fa(f):current(f)[2] for f in F})
    A=[('file','text','edits covered','edits left','proof','stands on')];L=[('file','address','state','md5 of the line','result','proof or what fails')];FLG=[('address','flags')];TH=[('thin row','host')];n=collections.Counter()
    for f in sorted(H):
        a=Q.fa(f);x=ready(f)
        if x is None or not a:continue
        if '/tests/' in f:
            b=BT.get(f)
            if not b or b['pre']!=md(x) or (f,md(b['text'])) in WD:
                w=WD.get((f,md(b['text']))) if b else LGT.get(f)
                if w:
                    for l in H[f]:L.append((f,*l[:2],md(l[2]),'open',w))
                continue
            if b['text']!=x:Q.wr(ORD+'auto/'+f,b['text'])
            A.append((f,'new text' if b['text']!=x else 'as in ready/',','.join(sorted({l[0] for l in H[f]})),0,b['proof'],b['pre']));n['tests']+=1
            for l in H[f]:L.append((f,*l[:2],md(l[2]),'done',b['proof']))
            continue
        if '/src/' not in f:continue
        cur,org,fl=current(f);r=R.get(a)
        if (f,md(cur)) in WD:
            for l in H[f]:L.append((f,*l[:2],md(l[2]),'open','a prepared text failed in its kit: '+WD[f,md(cur)]))
            n['withdrawn']+=1;continue
        z=cover(f,r,H);ok=[l for l,k,p in z if k and l[1] not in('applied','fault')];nl=sum(not k for l,k,p in z)
        for l,k,p in z:
            if l[1] not in('applied','fault') or org and not k:L.append((f,*l[:2],md(l[2]) if l[1] not in('applied','fault') else '-','done' if k else 'open',p[:260]))
        if org and sc(f,r,H)<0:org=[]
        if ok or org:
            if cur!=x:
                Q.wr(ORD+'auto/'+f,cur);n['new texts']+=1
                if fl is not None and tuple(fl)!=flags(a):FLG.append((a,' '.join(fl)))
                for h in re.findall(r'^\s*#\s*include\s+"[^"]*src/compiled/[^"]*_([0-9a-f]{8})\.cpp"',cur,re.M):
                    if h!=a and h not in Q.thin().get(a,()):TH.append((a,h))
            else:n['ready/ proved as it is']+=1
            A.append((f,'; '.join(org)[:300] if cur!=x else 'as in ready/',','.join(dict.fromkeys(l[0] for l in ok)) or '-',nl,'own bytes equal, decided names at %d calls and references, wrong used copies %d'%(len(r['mine']),len(r['wrong'])),md(x)))
    # headers: an edit that only offers a declaration behind a new switch is not needed when every row of that address is proved without it
    ST=collections.defaultdict(list)
    for q in L[1:]:
        if '/src/' in q[0]:ST[q[1]].append(q[4]=='done')
    OPT=re.compile(r'shared class does not declare it yet|not needed when|no edit gives the text|opt-in|default-off|new switch|no text change|nothing to change|NEW FILE',re.I)
    BLK={l[0] for f in F for l in H[f] if not isinstance(R.get(Q.fa(f)),dict) or R[Q.fa(f)]['own']!='equal'}          # a row that does not come right yet: it may miss just this declaration
    RT={}
    for f in H:
        if '/src/' in f:RT[f]=current(f)[0]
    for f in sorted(H):
        if '/src/' in f or '/tests/' in f:continue
        x=ready(f);hn=f.split('include/')[-1];rd_=None;ok=[];nl=0
        for l in H[f]:
            if l[1] in('applied','fault'):continue
            v=ST.get(l[0]);W=None
            if re.search(r'no text change|nothing to change',l[2]):W='the edit says itself that no text changes'
            elif OPT.search(l[2]) and l[0] not in BLK and (v is None or all(v)):
                own_=SXF.get(l[0]);W='not needed or already declared behind a switch: '+('all %d edits of this address in sources are proved by compile without it'%len(v) if v else 'no source has an open edit of this address')
            if W and (x is not None or 'NEW FILE' in l[2] or 'no edit gives' in l[2]):ok.append(l);L.append((f,l[0],l[1],md(l[2]),'done',W))
            else:nl+=1
        if ok:A.append((f,'as in ready/',','.join(dict.fromkeys(l[0] for l in ok)),nl,'only declarations; every row of the address is proved',('*' if x is not None else '-')));n['headers']+=1
    for f,b in B_.items():                                                      # for the next run: the text the changes stand on
        r=ready(f)
        if r is None:continue
        if b['pre']==md(r):b['pretext']=r
        else:
            x_,o_,g_=current(f)
            if o_:b.update(text=x_,pre=md(r),pretext=r,origin=o_)
    pickle.dump(B_,open(BEST+'.n','wb'));os.replace(BEST+'.n',BEST)
    Q.tsv(ORD+'AUTO.tsv',A);Q.tsv(ORD+'AUTO_LINES.tsv',L);Q.tsv(ORD+'AUTO_FLAGS.tsv',FLG);Q.tsv(ORD+'AUTO_THIN.tsv',TH);print('AUTO: %d files %s; lines done %d, open %d; flags %d, new thin rows %d'%(len(A)-1,dict(n),sum(l[4]=='done' for l in L),sum(l[4]=='open' for l in L),len(FLG)-1,len(TH)-1))
LGT=pickle.load(open(BD+'log_t.pkl','rb')) if os.path.exists(BD+'log_t.pkl') else {}
if __name__=='__main__':main()
