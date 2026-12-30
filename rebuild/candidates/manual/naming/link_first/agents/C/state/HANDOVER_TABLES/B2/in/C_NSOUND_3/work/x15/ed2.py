p='SCRATCH/lanes/CD2/n3/gent5.py'; t=open(p).read()
def r(a,b,n=1):
    global t
    assert t.count(a)==n,(t.count(a),a); t=t.replace(a,b)
r('''template <class P> static P Dirty(P p) { Fill(); return p; }
\'\'\'''','''template <class P> static P Dirty(P p) { Fill(); return p; }
\'\'\'
LATE="""// the first, second .. destructor of a lock or a text on the way throws when it is through: nothing is destroyed twice, everything else goes
static int g_late; static void Late() { if (g_late && !--g_late) throw 3; }
#define LATE(call, gone) do { int k = 1; for (;; ++k) { int caught = 0; g_log[0] = 0; g_late = k; try { call; } catch (int) { caught = 1; } if (g_late) { g_late = 0; break; } if (!caught || !(gone)) printf("throw in destructor %d, log %s\\\\n", k, g_log); CHECK(caught && (gone)); } CHECK(k > 1); g_log[0] = 0; } while (0)
"""
def late(r,b):
    n=0
    for a in ('--g_depth; Step("U"); }','g_text = 0; }','--g_live; Step("~"); }'):
        n+=b.count(a); b=b.replace(a,a[:-1]+'Late(); }')
    if not n: return None
    L=[]
    if r in SW:
        for z in re.finditer(r'SWEEP\\(',b[b.index('int main()'):]):
            q=b[b.index('int main()'):]; s=q[z.end():close(q,z.end()-1)-1]; call,gone,most=split(s)
            if int(most)>=40: L.append(f'LATE({call}, {gone});')
        k=b.rindex('SWEEP('); 
        for s in L:   # each right behind its sweep
            w='SWEEP('+s[5:-2]; i=b.index(w); e=close(b,b.index('(',i)); assert b[e]==';'; b=b[:e+1]+' '+s+b[e+1:]
    else:
        q=b.index('int main()'); z=re.compile(r'UNW\\(').search(b,q); assert z,r; s=b[z.end():close(b,z.end()-1)-1]; call=split(s)[0]; a='    if (g_bad) {'; assert b.count(a)==1; b=b.replace(a,f'    LATE({call}, !g_depth);\\n'+a); L=[1]
    assert L,r; return b
def split(s):
    out=[''];d=0;q=''
    for ch in s:
        if q: q='' if ch==q else q
        elif ch in '"\\'': q=ch
        elif ch in '([{': d+=1
        elif ch in ')]}': d-=1
        if ch==',' and not d and not q: out.append('')
        else: out[-1]+=ch
    return [x.strip() for x in out]
''')
r("    a='    if (g_bad) {'; assert out.count(a)==1; out=out.replace(a,'    { int last","    q=late(r,out)\n    if q: out=q; h+=LATE\n    a='    if (g_bad) {'; assert out.count(a)==1; out=out.replace(a,'    { int last")
open(p,'w').write(t)
