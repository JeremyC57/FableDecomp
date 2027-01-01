import os,subprocess,sys,glob
S=os.environ['S']; os.chdir(S+'/wt_gen'); D='rebuild/candidates/manual/naming/link_first/agents/C/state/WINDDOWN_2026-12-31/C_NCURE_14'
B='355139f4fb'
def tree(r): 
    o=subprocess.run(['git','ls-tree','-r','--name-only',r,'rebuild/src/compiled','rebuild/tests','rebuild/include'],capture_output=True,text=True).stdout.split('\n'); return o
TB=tree(B);TH=tree('HEAD')
def sh(r,f): 
    p=subprocess.run(['git','show',r+':'+f],capture_output=True); return p.stdout.replace(b'\r\n',b'\n') if p.returncode==0 else None
import re
def idx(T):
    s={};t={}
    for f in T:
        m=re.search(r'_([0-9a-f]{8})(_test)?\.cpp$',f)
        if not m: 
            m=re.search(r'([0-9a-f]{8})[^/]*\.cpp$',f)
            if not m: continue
        (t if f.startswith('rebuild/tests') else s).setdefault(m[1],[]).append(f)
    return s,t
sb,tb=idx(TB);sh_,th=idx(TH)
rows=open(D+'/in.txt').read().split()
for a in rows:
    out=[a]
    for kind,ib,ih,d in(('src',sb,sh_,'e'),('test',tb,th,'et')):
        fb=ib.get(a,[]);fh=ih.get(a,[])
        k=D+'/%s/%s.cpp'%(d,a); k=open(k,'rb').read().replace(b'\r\n',b'\n') if os.path.exists(k) else None
        if len(fb)!=1 or len(fh)!=1: out.append('%s paths %s %s'%(kind,fb,fh)); continue
        b,h=sh(B,fb[0]),sh('HEAD',fh[0])
        st='nokit' if k is None else 'k==head' if k==h else 'k!=head'
        out.append(kind+' '+st+(' HEADCHANGED' if b!=h else ''))
    print(' | '.join(out))
print()
for r,_,fs in os.walk(D+'/inc'):
    for f in fs:
        p=os.path.join(r,f); rel='rebuild/include/'+p.split('/inc/')[1]; k=open(p,'rb').read().replace(b'\r\n',b'\n'); b,h=sh(B,rel),sh('HEAD',rel)
        import difflib
        dl=lambda x,y: (sum(l.startswith('-') and not l.startswith('---') for l in d),sum(l.startswith('+')and not l.startswith('+++') for l in d)) if (d:=list(difflib.unified_diff(x.decode('latin1').split('\n'),y.decode('latin1').split('\n'),n=0))) else (0,0)
        print(rel,'base->head',dl(b,h) if b and h else (b is None,h is None),'head->kit -/+',dl(h,k),'base->kit',dl(b,k) if b else None)
