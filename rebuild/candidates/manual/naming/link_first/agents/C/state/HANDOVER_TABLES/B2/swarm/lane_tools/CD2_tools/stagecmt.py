"""stagecmt.py KIT: rows of the stage whose text differs from in/KIT/src, and the comment lines (Leaf, Flags) that the build wrote, against in/ and HEAD"""
import sys,os,re,glob
S='SCRATCH/'; K=sys.argv[1]; I=S+f'lanes/CD2/in/{K}/src/'; T=S+f'codex_review/kits/{K}/stage/'; H=S+'lanes/CD2/tree/'
import difflib; kinds={}
for p in sorted(glob.glob(T+'**/*.cpp',recursive=True)):
    if '_test.cpp' in p: continue
    r=re.search(r'_([0-9a-f]{8})\.cpp$',p)[1]; a=open(p,errors='replace').read().replace('\r','').split('\n'); q=I+r+'.cpp'
    h=H+'rebuild/'+p.split('/stage/')[1].split('rebuild/')[-1]; g=open(h,errors='replace').read().replace('\r','').split('\n') if os.path.exists(h) else []
    if not os.path.exists(q): kinds.setdefault('NOT IN in/ (taken in by the builder)',[]).append(r+(' same as HEAD' if a==g else ' differs from HEAD')); continue
    b=open(q,errors='replace').read().replace('\r','').split('\n')
    for l in difflib.unified_diff(b,a,lineterm='',n=0):
        if l[:3] in('---','+++','@@ ') or l[:2]=='@@' or not l[1:].strip(): continue
        kinds.setdefault(('+' if l[0]=='+' else '-')+' '+re.sub(r'^(// \w+:).*',r'\1',l[1:])[:70],[]).append(r+(' (HEAD has the line)' if l[1:] in g else ''))
    if '// Flags:' in '\n'.join(a): kinds.setdefault('Flags line in the stage',[]).append(r)
for k,v in kinds.items(): print(k,len(v),'\n    ',' '.join(v)[:1500])
