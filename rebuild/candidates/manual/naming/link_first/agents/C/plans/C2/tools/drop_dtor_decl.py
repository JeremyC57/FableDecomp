#!/usr/bin/env python3
"""drop_dtor_decl.py ROOT KIT.tsv [--write]
Edit of group G1 (and the like): in every owner row of KIT.tsv delete the one line `virtual ~X();` of the compiler-generated destructor
??1X@Scope@NScript@@UAE@XZ named in ENTITIES (tmp list beside the kit: <KIT>.classes.tsv = row<TAB>class<TAB>scope).
Refuses a file (exit 1, nothing written at all) when the line is not there exactly once, when ~X is written anywhere else, or when the
class has no base CEntityScriptBase with a virtual destructor in sight (then the implicit one would not be virtual)."""
import sys,os,re
def main():
    root,kit=sys.argv[1:3];write='--write' in sys.argv;C=root+'/rebuild/src/compiled';bad=[];todo={}
    idx={}
    for r,_,fs in os.walk(C):
        for f in fs:
            m=re.search(r'_([0-9a-f]{8})\.cpp$',f)
            if m:idx.setdefault(m.group(1),r+'/'+f)
    for l in open(kit[:-4]+'.classes.tsv'):
        row,e,s=l.rstrip('\n').split('\t');p=idx.get(row)
        if not p:bad.append((row,'no source'));continue
        t=todo.get(p) or open(p,newline='').read()
        pat=re.compile(r'^[ \t]*virtual ~%s\(\);[^\n]*\n'%re.escape(e),re.M)
        if len(pat.findall(t))!=1 or len(re.findall(r'~%s\b'%re.escape(e),t))!=1:bad.append((row,'line not there exactly once'));continue
        if not re.search(r'(class|struct)\s+([\w:]+::)?%s\s*:\s*(public\s+)?(::)?CEntityScriptBase\b'%re.escape(e),t):bad.append((row,'base not seen'));continue
        if '#include "engine/CEntityScriptBase.h"' not in t and not re.search(r'virtual ~CEntityScriptBase\(\)',t):bad.append((row,'base has no virtual destructor'));continue
        todo[p]=pat.sub('',t,count=1)
    for b in bad:print(*b,sep='\t')
    print('files',len(todo),'refused',len(bad))
    if bad:return 1
    if write:
        for p,t in todo.items():
            with open(p,'w',newline='') as f:f.write(t)
    return 0
sys.exit(main())
