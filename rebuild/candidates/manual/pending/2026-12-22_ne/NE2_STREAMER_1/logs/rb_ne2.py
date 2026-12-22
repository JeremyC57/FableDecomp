"""rb_ne2.py: respell_batch.py with two row lists read from the kit inputs ($NE_IN); every check stays the tool's own.
SAMEOBJ.tsv (one address per line): rows whose edit changes no symbol. They must prove objeq with an empty rename map (the whole object identical); a failure stops the build.
VIRT.tsv (one address per line): rows whose class gains its real virtual functions (EXTRA_RULES, coordinator ruling 2026-12-22) and that respell no symbol: leafeq of the
row's own unchanged function; pk_all as for every row; the added functions and vftable slots are checked by virt_check.py."""
import os,sys
RB=os.path.abspath('tools/decomp_pipeline/linux_lane/lane_tools/naming_batch/respell_batch.py'); t=open(RB,encoding='utf-8').read()
def lst(n):
    p=os.environ['NE_IN']+n; return {l.split('\t')[0].strip().lower() for l in open(p) if l.strip()} if os.path.exists(p) else set()
def rep(a,b):
    global t
    assert t.count(a)==1,(t.count(a),a); t=t.replace(a,b)
NF={l.split('\t')[0]:l.split('\t')[3] for l in (open(os.environ['NE_IN']+'CATALOG_EDITS.tsv').read().splitlines() if os.path.exists(os.environ['NE_IN']+'CATALOG_EDITS.tsv') else []) if l.split('\t')[1:2]==['CompilerFlags']}   # rows whose CompilerFlags this kit changes: the new object and the `// Flags:` line use the new flags, the HEAD object HEAD's
OWN=set()
INCP={}   # INCL.tsv (row, parent source): a landed row that compiles an edited row's source (`#include "../src/compiled/..."`): its HEAD object is compiled with the parent's HEAD text
if os.path.exists(os.environ['NE_IN']+'INCL.tsv'):
    for l in open(os.environ['NE_IN']+'INCL.tsv').read().splitlines():
        a,s,*own=l.split('\t'); INCP.setdefault(a,[]).append('rebuild/src/compiled/'+s)
        if own==['own']: OWN.add(a)   # the parent is equal only in its own function (README says why): so is this row
SAME,VIRT=lst('SAMEOBJ.tsv'),lst('VIRT.tsv'); assert not SAME&VIRT
rep("    eqd = header_includers(W, hdrs) if hdrs else set()","    eqd = (header_includers(W, hdrs) if hdrs else set()) | set(%r)"%sorted(SAME|VIRT|set(INCP)))
# a header the kit adds (untracked): built like a changed one; HEAD has no text for it, and no HEAD text includes it
rep("'rebuild/include').splitlines() if l[:2].strip() == 'M']","'rebuild/include').splitlines() if l[:2].strip() in ('M', '??')]")
rep("    for p in getattr(a, '_hdrs', []):   # tools02d: the shared headers of a --headers build\n        d = open(p, 'rb').read();","    for p in getattr(a, '_hdrs', []):   # tools02d: the shared headers of a --headers build\n        NEW_ = head_bytes(p) is None; d = open(p, 'rb').read();")
i_=t.index("    for p in getattr(a, '_hdrs', []):"); x_="'replace', sha(head_bytes(p))))"; j_=t.index(x_,i_); t=t[:j_]+"*(('add', '') if NEW_ else ('replace', sha(head_bytes(p))))))"+t[j_+len(x_):]
rep("        hnew = {h: open(h, 'rb').read() for h in hdrs}\n        open(sp, 'wb').write(h_txt)","        hdo_ = list(hdrs) + %r.get(o, []); hnew = {h: open(h, 'rb').read() for h in hdo_}\n        open(sp, 'wb').write(h_txt)"%INCP)
rep("            for h in hdrs: open(h, 'wb').write(head_bytes(h))   # tools02d","            for h in hdo_:\n                if head_bytes(h) is not None: open(h, 'wb').write(head_bytes(h))   # tools02d")
rep("            for h in hdrs: open(h, 'wb').write(hnew[h])\n        open(sp, 'wb').write(new_txt)","            for h in hdo_: open(h, 'wb').write(hnew[h])\n        open(sp, 'wb').write(new_txt)")
rep("            selfm, calls = leafeq_plan(mp, P_.get(o + '#self') or '')","            selfm, calls = leafeq_plan(mp, P_.get(o + '#self') or '')\n            if selfm is None and not mp and o in %r: selfm = (P_.get(o + '#self'), P_.get(o + '#self'))"%sorted(VIRT))
# a row without a self line, or one that a changed header reaches and that respells nothing: its $T / $L labels are renumbered when the header adds declarations; the strict pairing (NE_tobj) proves the whole object
rep("            else: revert('objeq_rename fails: '","            elif NE_tobj(ho, no, mf, CO): proof = 'objeq'; print('TLABEL', o, 'whole object equal but for renumbered $T labels')\n            else: revert('objeq_rename fails: '")
# INCL rows (EH funclets and thin rows of an edited parent): the census has no self for them, so it is read from self_symbols.tsv
rep("    tab = [l.split('\\t') for l in open('rebuild/oracles/reloc_bindings.tsv').read().splitlines()[1:]]\n","    P_.update({l.split('\\t')[0] + '#self': l.split('\\t')[1] for l in open('rebuild/oracles/self_symbols.tsv').read().splitlines()[1:] if l.split('\\t')[0] in %r})\n    tab = [l.split('\\t') for l in open('rebuild/oracles/reloc_bindings.tsv').read().splitlines()[1:]]\n"%set(INCP))
# whole object too: the compiler's $T labels (EH data, renumbered when a header adds declarations) are paired by relocation position, then objeq_rename must pass
ELSE_="                else: revert('objeq_rename and leafeq fail: ' + (r.stdout.strip().splitlines() or ['?'])[-1][:120]); continue\n"   # stays with its own `if`
rep("                if r2.returncode == 0: proof = 'leafeq'\n"+ELSE_,"                if r2.returncode == 0: proof = 'leafeq'\n"+ELSE_+"                whole = NE_tobj(ho, no, mf, CO); print('WHOLE', o, 'equal' if whole else 'differs')\n                if o in %r and not whole: revert('includer of an edited row: whole object differs beyond renames and $T numbers'); continue\n"%(set(INCP)-OWN))
rep("        why = normalize_comments(o, sp, kv, lns + hself, P_)","        kvn = dict(kv, CompilerFlags=%r[o]) if o in %r else kv\n        why = normalize_comments(o, sp, kvn, lns + hself, P_)"%(NF,NF))
rep("        if not cc(sp, no, kv): revert('new text does not compile'); continue","        if not cc(sp, no, kvn): revert('new text does not compile'); continue")
def NE_tobj(ho,no,mf,CO):
    import subprocess
    sys.path.insert(0,CO); from objeq_rename import coff
    a,b=coff(ho),coff(no); m={}
    if len(a[0])!=len(b[0]): return False
    for x,y in zip(a[0],b[0]):
        if x['name']==y['name']=='.debug$S': continue   # the build record; objeq_rename skips it as well
        if (x['name'],x['raw'] if 'raw' in x else 0,len(x['rel']))!=(y['name'],y['raw'] if 'raw' in y else 0,len(y['rel'])): return False
        for p,q in zip(x['rel'],y['rel']):
            u,v=a[1][p[1]]['name'],b[1][q[1]]['name']
            if u[:2]=='$T' and v[:2]=='$T':
                if m.setdefault(u,v)!=v: return False
                # the pair must be the same table: same section number, offset and class (objeq_rename checks only the section's NAME, and every EH table is in an .xdata$x)
                if [a[1][p[1]][k] for k in('sec','value','cls')]!=[b[1][q[1]][k] for k in('sec','value','cls')]: return False
    if len(set(m.values()))!=len(m): return False
    f=mf+'.t'; open(f,'w').write(open(mf).read()+''.join('%s\t%s\n'%z for z in sorted(m.items()) if z[0]!=z[1]))
    return subprocess.run(['python3',os.path.join(CO,'objeq_rename.py'),ho,no,f],capture_output=True).returncode==0
sys.argv[0]=RB; sys.path.insert(0,os.path.dirname(RB)); exec(compile(t,RB,'exec'),{'__name__':'__main__','__file__':RB,'NE_tobj':NE_tobj})
