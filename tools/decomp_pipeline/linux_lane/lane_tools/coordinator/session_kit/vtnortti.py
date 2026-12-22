# vtnortti.py (agent BEH56, EVIDENCE ONLY, never the gate): vtgate2 with a no-RTTI fallback: the retail vftable address from the ??_7 symbol's reloc_bindings line
# vtgate2.py <obj> [...]: ruling 9 gate over EVERY ??_7 vftable COMDAT the object defines (row class and bases alike).
# Retail vftable per class via RTTI (TypeDescriptor .?AV<mangled> -> COL (sig 0, offset 0) -> dword pointing at the COL -> vftable = that + 4).
# Each slot relocation symbol s at retail slot address a:
#   ??_G/??_E of the vftable's class -> our ??_G COMDAT bytes must equal retail at a (relocs masked; absent COMDAT = external, needs binding);
#   a has bindings (reloc_bindings / self_symbols / landed // Leaf:) -> s must be one of them;
#   a unbound -> s must be in a PDB name set (Ego_r, FableWin, egod_carved) [NOTE];  else BAD.
# Also: slot count must equal retail (next retail dword not a code address: a function entry in .text, BEH14 ruling 1; BEH16: or after
# a C3 / C2 xx 00 ret; a .text dword ends the table only when proven mid-instruction, else RETAIL_LONGER). Prints per-vftable summary + BAD lines; final line GATE2 OK/BAD.
import sys,os,struct,glob,re
W=os.environ['W']
sys.path.insert(0,W+'/tools/decomp_pipeline')
import reloc_identity as RI
E=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',E,0x3c)[0]; ns=struct.unpack_from('<H',E,pe+6)[0]; so=pe+24+struct.unpack_from('<H',E,pe+20)[0]
SEC=[]
for i in range(ns):
    q=so+40*i; vsz,va_,rs,rp=struct.unpack_from('<IIII',E,q+8); SEC.append((E[q:q+8].rstrip(b'\0'),va_+0x400000,max(vsz,rs),rs,rp))
def rd(va,k):
    for nm,v,sz,rs,rp in SEC:
        if v<=va<v+rs: return E[rp+va-v:rp+va-v+k]
def f2va(off):
    for nm,v,sz,rs,rp in SEC:
        if rp<=off<rp+rs: return v+off-rp
TXT=[(v,v+sz) for nm,v,sz,rs,rp in SEC if nm==b'.text'][0]
# BEH15 (BEH14 ruling 1): a retail vftable ends at the first dword that is not a CODE address in .text. "Code address" = in .text AND a
# known function entry (auto-re-candidates / manual-re-candidates / self_symbols / reloc_bindings addresses). A .text-range dword that
# is no function entry (e.g. 0x00444E45 = the string "END\0" after ??_7CThing slot 45, mid-instruction) ends the table.
FN=set()
for f,c in (('auto-re-candidates.tsv',0),('manual-re-candidates.tsv',0),('self_symbols.tsv',0),('reloc_bindings.tsv',1)):
    for l in open(W+'/rebuild/oracles/'+f,errors='replace'):
        q=l.split('\t')
        if len(q)>c and re.match(r'^(0x)?[0-9a-fA-F]{8}$',q[c].strip()): FN.add(int(q[c].strip(),16))
for f in glob.glob(W+'/ghidra_out/labels_*.tsv')+[W+'/rebuild/manifest/functions.tsv',W+'/rebuild/manifest/boundary-starts.tsv']:
    for l in open(f,errors='replace'):
        q=l.split('\t',1)[0].strip()
        if re.match(r'^(0x)?[0-9a-fA-F]{8}$',q): FN.add(int(q,16))
# the function lists miss tiny slot stubs (0x004CD1F0 `xor eax,eax; ret` ...): also a .text dword right after int3 padding (0xCC) is an entry
# BEH16 (vtgate2 gap): a function start may also follow a `C3` ret or a `C2 xx 00` ret imm16 (packed /Os code with no int3 padding).
def after_ret(x):
    b=rd(x-3,3); return b[2]==0xC3 or (b[0]==0xC2 and b[2]==0)
def is_code(x): return TXT[0]<=x<TXT[1] and (x in FN or rd(x-1,1)==b'\xcc' or after_ret(x))
# GEN5 2026-12-22: a retail table also ends where the next one starts. Without RTTI no locator stands between two tables, so the dword behind the last slot is slot 0 of the next table (libpk's two-slot visitors,
# GEN_HAND_2 and GEN_GDP_A). The start of a table is PROVEN only by an instruction that stores its address in an object: mov dword ptr [reg / esp + d], imm32 (C7 /0). A binding or a slot value is no proof.
# Checked against all 2,665 tables whose start retail's type information gives: every start is stored that way, and none of the 71,222 words behind their slot 0 is (coordinator).
_T=rd(TXT[0],[rs for nm,v,sz,rs,rp in SEC if nm==b'.text'][0])
def table_stores(x):
    b=struct.pack('<I',x); i=_T.find(b); r=[]
    while i>=0:
        for k in (2,3,4,6,7):   # C7 modrm [sib] [disp8 | disp32] imm32
            if i-k<0 or _T[i-k]!=0xc7: continue
            m=_T[i-k+1]; md,rm=m>>6,m&7
            if not m&0x38 and md!=3 and k==2+(rm==4)+{0:4 if rm==5 else 0,1:1,2:4}[md]: r.append(TXT[0]+i-k); break
        i=_T.find(b,i+1)
    return r
# BEH16: the dword after a retail table that is in .text but no proven function start. It ends the table (END) only when it is PROVEN
# mid-instruction: a capstone linear sweep from the nearest known function entry at or below it steps OVER it. Anything else (an
# instruction boundary, a sweep that cannot reach it, no entry within MIDCAP bytes) fails as RETAIL_LONGER (the safe direction).
# The cap is tight (a sweep across a switch jump table could desync; CThing's "END\0" case is 0x35 bytes from its entry); Fable.exe
# has no base-relocation directory, so no exact fixup test exists. VTG_STRICT_END=1 disables the END path (every .text dword fails).
MIDCAP=int(os.environ.get('VTG_MIDCAP','0x100'),16); STRICT_END=os.environ.get('VTG_STRICT_END')=='1'
import bisect
FNS=sorted(x for x in FN if TXT[0]<=x<TXT[1])
def mid_instruction(x):
    i=bisect.bisect_right(FNS,x)-1
    if STRICT_END: return False,'VTG_STRICT_END=1'
    if i<0 or x-FNS[i]>MIDCAP: return False,'no known entry within 0x%x below'%MIDCAP
    e=FNS[i]
    import capstone
    md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32); code=rd(e,x-e+16); a=e
    while a<x:
        ins=next(md.disasm(code[a-e:a-e+16],a),None)
        if ins is None: return False,'sweep from %08x stops at %08x (undecodable)'%(e,a)
        if ins.address<x<ins.address+ins.size: return True,'inside `%s %s` at %08x (sweep from entry %08x)'%(ins.mnemonic,ins.op_str,ins.address,e)
        a+=ins.size
    return False,'instruction boundary (sweep from entry %08x)'%e
def retail_vft(mangled):
    td=b'.?AV'+mangled.encode()+b'\0'; out=[]; p=E.find(td)
    while p>=0:
        tdva=f2va(p)-8; pat=struct.pack('<I',tdva); q=E.find(pat)
        while q>=0:
            if q>=12 and struct.unpack_from('<II',E,q-12)==(0,0):
                colva=f2va(q-12); c=E.find(struct.pack('<I',colva))
                while c>=0:
                    if c%4==0 or True: out.append(f2va(c)+4)
                    c=E.find(struct.pack('<I',colva),c+1)
            q=E.find(pat,q+1)
        p=E.find(td,p+1)
    return sorted(set(x for x in out if x))
bound={}
for l in open(W+'/rebuild/oracles/self_symbols.tsv',errors='replace'):
    q=l.rstrip('\n').split('\t')
    if len(q)>1: bound.setdefault(q[0].lower(),set()).add(q[1])
for l in open(W+'/rebuild/oracles/reloc_bindings.tsv',errors='replace'):
    q=l.rstrip('\n').split('\t')
    if len(q)>1: bound.setdefault(q[1].lower(),set()).add(q[0])
for xf in filter(None,os.environ.get('VTG_EXTRA','').split(':')):   # extra bindings (a run's SELF_SYMBOLS.tsv: address symbol ...)
    for l in open(xf,errors='replace'):
        q=l.rstrip('\n').split('\t')
        if len(q)>1 and re.match(r'^[0-9a-fA-F]{8}$',q[0]): bound.setdefault(q[0].lower(),set()).add(q[1]); print('VTG_EXTRA',q[0],q[1][:100])
_pdb=None
def pdbset(s):
    global _pdb
    if _pdb is None:
        _pdb={}
        G=W+'/ghidra_out/'
        for k,f,c in (('Ego_r',G+'egor_pdb_names.tsv',1),('FableWin',G+'fablewin_pdb_names.tsv',1),('Ego_d',G+'egod_carved_names.tsv',0)):
            for l in open(f,errors='replace'):
                q=l.rstrip('\n').split('\t')
                if len(q)>c: _pdb.setdefault(q[c],set()).add(k)
    return _pdb.get(s,set())
def leaves(a):
    s=set()
    for f in glob.glob(f'{W}/rebuild/src/compiled/{a[0:2]}/{a[2:4]}/*_{a}.cpp'):
        m=re.search(r'// Leaf: (\S+)',open(f,errors='replace').read())
        if m: s.add(m.group(1))
    return s
if sys.argv[1:2]==['--selftest']:
    # planted controls for the BEH16 paths (FN emptied, so only the byte rules can call an address a function start)
    FN.clear(); ok=True
    def chk(name,got,want):
        global ok; ok&=(got==want); print('SELFTEST',name,'OK' if got==want else 'FAIL',got)
    c3=[x for x in FNS if rd(x-1,1)==b'\xc3'][:1]; c2=[x for x in FNS if rd(x-3,1)==b'\xc2' and rd(x-1,1)==b'\0'][:1]
    chk('entry %08x after C3, FN empty -> start'%c3[0],is_code(c3[0]),True)
    chk('entry %08x after C2 xx 00, FN empty -> start'%c2[0],is_code(c2[0]),True)
    FN.update(FNS)
    chk('004cbfb3 (boundary after sub esp,8) not a start',is_code(0x004cbfb3),False)
    chk('004cbfb3 boundary -> not proven mid (fail)',mid_instruction(0x004cbfb3)[0],False)
    chk('00444e45 (CThing END) proven mid',mid_instruction(0x00444e45)[0],True)
    chk('004cbfb1 mid (inside sub esp,8)',mid_instruction(0x004cbfb1)[0],True)
    chk('012b4788 is a table start (stored at 00c2de99)',table_stores(0x012b4788)[:1],[0x00c2de99])
    chk('012b3ab4 is a table start (stored on the stack at 00c243ec)',table_stores(0x012b3ab4)[:1],[0x00c243ec])
    chk('012b4790 (slot 2 of 012b4788) is no table start',table_stores(0x012b4790),[])
    far=[x for x in FNS if x>0x00500000 and x-FNS[FNS.index(x)-1]>MIDCAP+0x10][:1]
    chk('%08x+0x%x beyond cap -> fail'%(far[0]-0x10 if far else 0,0),mid_instruction(far[0]-1)[0] if far else False,False)
    print('SELFTEST', 'PASS' if ok else 'FAIL'); sys.exit(0 if ok else 1)
bad=0
for o in sys.argv[1:]:
    secs,syms=RI.coff_read(o)
    byname={v['name']:v for v in syms.values() if v['sec']>0}
    for vs,v in sorted(byname.items()):
        if not vs.startswith('??_7'): continue
        if not vs.endswith('@@6B@'): print(f'{vs} BAD unhandled vftable form (multiple inheritance / not @@6B@): check by hand'); bad+=1; continue
        sec=secs[v['sec']-1]; base=v['value']; nslot=(len(sec['data'])-base)//4
        mang=vs[4:-3]; C=mang[:-2] if mang.endswith('@@') else mang
        rv=retail_vft(mang)
        if not rv:
            bb=[int(l.split('\t')[1],16) for l in open(W+'/rebuild/oracles/reloc_bindings.tsv',errors='replace') if l.split('\t')[0]==vs]
            if len(set(bb))==1: rv=bb[:1]; print(f'{vs} NO_RTTI: retail vftable from reloc_bindings {bb[0]:08x}')
        if len(rv)!=1: print(f'{vs} retail vftable {"not found" if not rv else "ambiguous "+",".join("%08x"%x for x in rv)}'); bad+=1; continue
        rv=rv[0]; ret=struct.unpack('<%dI'%nslot,rd(rv,4*nslot)); lines=[]; nb=0; nn=0
        for k in range(nslot):
            si=sec['relocs'].get(base+4*k); s=syms[si]['name'] if si is not None else None
            a='%08x'%ret[k]; ok=False; why=''
            if not is_code(ret[k]): nb+=1; lines.append(f'  {k} BAD retail slot {a} is not a code address in .text (our vftable longer than retail?)'); continue
            if s and (s.startswith('??_G') or s.startswith('??_E')):
                g=byname.get(s.replace('??_E','??_G',1))
                if g:
                    gs=secs[g['sec']-1]; d=gs['data'][g['value']:]; r=rd(ret[k],len(d)); m=set()
                    for ro in gs['relocs']: m.update(range(ro,ro+4))
                    eqb=all(i in m or d[i]==r[i] for i in range(len(d))); ok=eqb or s[4:6]=='?$'   # NOTE only for template helpers (CIntelligentPointer<T> ...)
                    why='??_G bytes EQ (%d)'%len(d) if eqb else 'NOTE ??_G bytes NEQ vs the retail slot (%d; NOTE for template helpers only, BAD otherwise; ruling 9 allows ??_G names; the copy is pk_all\'s to judge)'%len(d); nn+=not eqb
                else:
                    exp=bound.get(a,set())|leaves(a); ok=s in exp; why='external ??_G '+('bound' if ok else 'unbound')
            else:
                exp=bound.get(a,set())|leaves(a)
                if exp: ok=s in exp; why='' if ok else 'want '+';'.join(sorted(exp))[:200]
                else:
                    ps=pdbset(s); ok=bool(ps); why=('NOTE unbound slot, PDB '+'+'.join(sorted(ps))) if ok else 'unbound and not in a PDB set'
                    nn+=ok
            nb+=not ok
            if not ok or 'NOTE' in why or '??_G' in why: lines.append(f'  {k} {"OK" if ok else "BAD"} {a} {s} {why}')
        nx=struct.unpack('<I',rd(rv+4*nslot,4))[0]
        nt=table_stores(rv+4*nslot)
        if nt: lines.append('  END next table %08x starts here: its address is stored by the instruction at %08x'%(rv+4*nslot,nt[0]))
        elif is_code(nx): nb+=1; lines.append('  RETAIL_LONGER next dword %08x is a code address (function entry, or after CC / C3 / C2 xx 00)'%nx)
        elif TXT[0]<=nx<TXT[1]:
            mid,why=mid_instruction(nx)
            if mid: lines.append('  END next dword %08x is in .text but proven mid-instruction: %s'%(nx,why))
            else: nb+=1; lines.append('  RETAIL_LONGER next dword %08x is in .text and not proven mid-instruction (%s): fail'%(nx,why))
        bad+=nb
        print(f'{os.path.basename(o)} {vs} retail {rv:08x} slots {nslot} {"OK" if not nb else "BAD"} notes {nn}')
        print('\n'.join(lines)) if lines else None
print('GATE2', 'OK' if not bad else 'BAD')
