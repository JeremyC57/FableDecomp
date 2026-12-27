"""replhist.py KIT OLDNAME: every comment line of the kit's stage files that is HEAD's line with OLDNAME replaced by another word;
prints it with its neighbours when one of the three lines has a word of history or of comparison. Nothing is written."""
import os,re,sys,subprocess
S=os.environ['S']; k,old=sys.argv[1:3]; st=S+'/codex_review/kits/%s/stage/'%k
W=re.compile(r'\b(was|were|formerly|landed|named|called|renamed|both|two|models?|stand-ins?|instead|not the|until|propagated|agent\d+)\b')
nt=n=0
for r,_,fs in os.walk(st):
    for f in sorted(fs):
        p=os.path.join(r,f); rel=p[len(st):]
        if not f.endswith(('.cpp','.h')): continue
        t=open(p,encoding='latin-1').read().replace('\r','').split('\n')
        h=subprocess.run(['git','-C',S+'/wt_coord','show','origin/FullDecomp-C:'+rel],capture_output=True).stdout.decode('latin-1').replace('\r','').split('\n')
        pats=[re.compile('^'+r'\w+'.join(re.escape(x) for x in l.split(old))+'$') for l in h if old in l and '//' in l]; hs=set(h)
        for i,l in enumerate(t):
            if l in hs or '//' not in l or old in l or not any(q.match(l) for q in pats): continue
            nt+=1; near=[x for x in t[max(0,i-1):i+2] if '//' in x]
            if any(W.search(x) for x in near):
                n+=1; print('## %s:%d'%(f,i+1)); print('\n'.join(('> ' if x is l else '  ')+x.strip()[:400] for x in near))
print('replaced comment lines',nt,'with history words near',n)
