#!/usr/bin/env python3
# NGC edit: respell NGlobalConsole globals in binder rows + tests (run at worktree root)
import re,subprocess,sys
M='/tmp/claude-0/s/998039617953/scratchpad/p4c/ngc/map.tsv'
rows=[l.rstrip('\n').split('\t') for l in open(M) if l.strip()]
NS='NGlobalConsole'
def files(old):
    return subprocess.check_output(['git','grep','-l','-w',old,'--','rebuild/src','rebuild/tests'],text=True).split()
done=[]
for a,old,new,t in rows:
    for f in files(old):
        s=open(f).read(); L=s.split('\n'); out=[]
        w=re.compile(r'\b%s\b'%re.escape(old))
        for ln in L:
            if not w.search(ln): out.append(ln); continue
            m=re.match(r'^extern\s+(?:unsigned char|bool|long|unsigned long)\s+%s\s*;(.*)$'%re.escape(old),ln)
            if m:
                cm=m.group(1).rstrip()
                cm=re.sub(r'\s*$','',cm)
                cm=cm.replace('(descriptive)','(Ego_d)').replace('descriptive','Ego_d')
                if '//' in cm and 'Ego_d' not in cm: cm=cm+' (Ego_d)'
                out.append('namespace %s { extern %s %s; }%s'%(NS,t,new,('   '+cm.strip()) if cm.strip() else '')); continue
            m=re.match(r'^(static\s+)?(?:unsigned char|bool|long)\s+%s\s*(=\s*[^;,]+)?;(.*)$'%re.escape(old),ln)
            if m:
                out.append('namespace %s { %s%s %s%s; }%s'%(NS,m.group(1) or '',t,new,(' '+m.group(2)) if m.group(2) else '',m.group(3))); continue
            if ln.lstrip().startswith('//'):
                out.append(w.sub('%s::%s'%(NS,new),ln)); continue
            out.append(w.sub('%s::%s'%(NS,new),ln))
        open(f,'w').write('\n'.join(out)); done.append((old,f))
for o,f in done: print(o,f)
