"""dupname.py KIT [all]: reads the comments of the kit's stage files (sources, headers, tests) and prints
 A  a line in which one of the kit's NEW names stands twice or more (it may have been two names before the replacement)
 B  a 'was / were / landed as / formerly' line whose old name is the row's present name or class
Only lines that differ from HEAD are printed unless 'all' is given. Nothing is written."""
import os,re,sys,subprocess
S=os.environ['S']; k=sys.argv[1]; al=len(sys.argv)>2; st=S+'/codex_review/kits/%s/stage/'%k
new=set()
for l in open(os.environ['L']+'/k/%s/HAND.tsv'%k).read().split('\n')[1:]:
    q=l.split('\t')
    if len(q)<4 or q[1]==q[2]: continue
    f=lambda s:set(x for x in re.findall(r'[A-Za-z_]\w{4,}',re.sub(r'@@[A-Z].*','',s.lstrip('?0123456789_G')))) 
    new|=f(q[2])-f(q[1])
W=re.compile(r'\b(was|were|formerly|landed (?:as|under)|renamed|->|instead of)\b')
n=[0,0]
for r,_,fs in os.walk(st):
    for f in sorted(fs):
        p=os.path.join(r,f); rel=p[len(st):]
        if not f.endswith(('.cpp','.h')): continue
        t=open(p,encoding='latin-1').read().split('\n')
        h=subprocess.run(['git','-C',S+'/wt_coord','show','origin/FullDecomp-C:'+rel],capture_output=True).stdout.decode('latin-1').split('\n'); hs=set(h)
        leaf=next((l for l in t if l.startswith('// Leaf:')),''); own=set(re.findall(r'[A-Za-z_]\w{4,}',re.sub(r'@@[A-Z].*','',leaf[8:].strip().lstrip('?0123456789_G'))))
        for i,l in enumerate(t,1):
            if '//' not in l or (l in hs and not al): continue
            c=l[l.index('//'):]
            w=re.findall(r'[A-Za-z_]\w{4,}',c)
            d=sorted(x for x in new if w.count(x)>1)
            if d: n[0]+=1; print('A %s:%d %s | %s'%(os.path.basename(f),i,','.join(d),c[:420]))
            m=W.search(c)
            if m:
                o=set(re.findall(r'[A-Za-z_]\w{4,}',c[m.start():]))&(own|new)
                if o: n[1]+=1; print('B %s:%d %s | %s'%(os.path.basename(f),i,','.join(sorted(o)),c[:420]))
print('new names',len(new),'A',n[0],'B',n[1])
