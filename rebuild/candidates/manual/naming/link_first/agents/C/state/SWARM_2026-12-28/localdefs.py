#!/usr/bin/env python3
"""localdefs.py SRCDIR|FILE.. [--inc rebuild/include] : every class, struct or enum with a body that a row's source defines itself, and every shared header that DEFINES the same name anywhere
(also nested, also in a file with another name), with the switches (#if lines) that enclose the definition there, and the PDB size (struct_layouts_egor.tsv). Read-only.
A line with a header = a real try is due (take the switches named). 'no header' = no definition of that NAME; the class may still have another name there: look for its size and members.
Output: row, name, bytes in the PDB, header:line, switches."""
import sys,os,re,glob,collections
S='/tmp/claude-0/s/912842151751/scratchpad'; A=sys.argv[1:]; I=S+'/wt_coord/rebuild/include'
if '--inc' in A: i=A.index('--inc'); I=os.path.abspath(A[i+1]); del A[i:i+2]
D=re.compile(r'^[ \t]*(?:template\s*<[^>]*>\s*)?(?:typedef\s+)?(class|struct|enum|union)\s+(?:__declspec\([^)]*\)\s*)?((?:\w+::)*\w+)\b(?=[^;(){}=]*(?:\{|$))',re.M)
def strip(t): return re.sub(r'//[^\n]*|/\*.*?\*/',lambda m:'\n'*m[0].count('\n'),t,flags=re.S)
def defs(t):
    """(name, line, enclosing switches) of definitions with a body"""
    t=strip(t); L=t.split('\n'); st=[]; out=[]; sw={}
    for n,l in enumerate(L,1):
        s=l.strip()
        if s.startswith('#if'): st.append(s)
        elif s.startswith(('#else','#elif')) and st: st[-1]='NOT('+st[-1]+')'+(' '+s if s.startswith('#elif') else '')
        elif s.startswith('#endif') and st: st.pop()
        sw[n]=[x for x in st if not re.match(r'#ifndef FABLE_(ENGINE|LIBPK|STLPORT|CANDIDATES)?_?\w*_H\b',x)]
    for m in D.finditer(t):
        i=m.end(); j=next((k for k in range(i,min(i+600,len(t))) if t[k] in '{;'),None)
        if j is not None and t[j]=='{': n=t.count('\n',0,m.start(2))+1; out.append((m[2].split('::')[-1],n,sw[n]))
    return out
H=collections.defaultdict(list)
for d,_,fs in os.walk(I):
    for f in fs:
        if f.endswith(('.h','.hpp','.inl')):
            for nm,n,s in defs(open(d+'/'+f,encoding='latin-1').read()): H[nm].append((os.path.relpath(d+'/'+f,I),n,s))
SZ={}
for l in open('/tmp/claude-0/s/912842151751/scratchpad/wt_coord/ghidra_out/struct_layouts_egor.tsv',errors='replace'):
    q=l.split('\t'); SZ.setdefault(q[0].split('::')[-1],q[1]) if len(q)>1 else 0
F=[y for x in A for y in (sorted(glob.glob(x+'/*.cpp')) if os.path.isdir(x) else [x])]; c=collections.Counter()
for f in F:
    r=os.path.basename(f)[:-4]; seen=set()
    for nm,n,s in defs(open(f,encoding='latin-1').read()):
        if nm in seen: continue
        seen.add(nm); h=H.get(nm,[]); c['with a header' if h else 'no header']+=1
        for p,k,w in h[:6] or [('no header','',[])]: print(r,nm,SZ.get(nm,'-'),'%s:%s'%(p,k),' && '.join(w)[:300] or '-',sep='\t')
print('files %d, local definitions %s'%(len(F),dict(c)),file=sys.stderr)
