# vtgate2.py <obj> [...]: ruling 9 gate over EVERY ??_7 vftable COMDAT the object defines (row class and bases alike).
# Retail vftable per class via RTTI (TypeDescriptor .?AV<mangled> -> COL (sig 0, offset 0) -> dword pointing at the COL -> vftable = that + 4).
# Each slot relocation symbol s at retail slot address a:
#   ??_G/??_E of the vftable's class -> our ??_G COMDAT bytes must equal retail at a (relocs masked; absent COMDAT = external, needs binding);
#   a has bindings (reloc_bindings / self_symbols / landed // Leaf:) -> s must be one of them;
#   a unbound -> s must be in a PDB name set (Ego_r, FableWin, egod_carved) [NOTE];  else BAD.
#   and s must be the name of the function's own landed row (home_other below; proposed by account C, 2026-12-26): a name that only some caller binds to a is
#   BAD, a link would not find it. A deleting destructor the object brings itself is found, so there another name of the row is only printed (HOME_NAME).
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
# A4.1 (advisor 2026-12-15, RULINGS Q4 g44): a retail table ends at the first dword that is not a MANIFEST function start (a
# rebuild/manifest/functions.tsv start, a boundary-starts.tsv start, a manifest-gaps.tsv gap start, or a catalog row address, the
# interior rows): RETAIL_LONGER only when the next dword IS one. The byte heuristics above (after CC / C3 / C2 xx 00, labels,
# binding addresses) still decide whether a SLOT is code; they no longer extend a table. Cross-check (second source): the
# RTTI manifest rebuild/manifest/rtti-vtables.tsv (a subset of each table's slots) may list no code slot past the emitted count
# (slots whose dword is no code are its scanner reading on into following data, e.g. 0x012318C8 slot 8 = 0x00730041 "As").
MAN=set()
for f,c in (('functions.tsv',0),('boundary-starts.tsv',0),('manifest-gaps.tsv',4)):
    for l in open(W+'/rebuild/manifest/'+f,errors='replace'):
        q=l.rstrip('\n').split('\t')
        if len(q)>c and re.match(r'^[0-9a-fA-F]{8}$',q[c].strip()): MAN.add(int(q[c],16))
for l in open(W+'/rebuild/oracles/auto-re-candidates.tsv',errors='replace'):
    q=l.split('\t',1)[0].strip()
    if re.match(r'^[0-9a-fA-F]{8}$',q): MAN.add(int(q,16))
RTV={}
for l in open(W+'/rebuild/manifest/rtti-vtables.tsv',errors='replace'):
    q=l.rstrip('\n').split('\t')
    if len(q)>3 and re.match(r'^[0-9a-fA-F]{8}$',q[1]) and q[2].isdigit(): RTV.setdefault(int(q[1],16),{})[int(q[2])]=int(q[3],16)
def rtti_slots(rv):
    """the highest slot + 1 the RTTI manifest lists for the table at rv with a code address (it lists a subset of slots, and its
    scanner reads on into following data, whose dwords are no code); None when it lists none"""
    d={k:v for k,v in RTV.get(rv,{}).items() if v in MAN or is_code(v)}
    return max(d)+1 if d else None
def wide2(w):
    """True for two printable wide letters"""
    b=struct.pack('<I',w); return b[1]==b[3]==0 and 32<=b[0]<127 and 32<=b[2]<127
def table_end(nx,nx2=None):
    """(ends, line): the dword after the emitted slots ends the retail table unless it is a manifest function start; two wide letters that
    only happen to be one end it too when the dword nx2 behind goes on with wide letters and is no function start (crawl/rtti.py ends_table)"""
    if nx in MAN and nx2 is not None and wide2(nx) and wide2(nx2) and nx2 not in MAN:
        return True,'END next dword %08x is wide text that goes on with %08x (it only happens to be a function start)'%(nx,nx2)
    if nx in MAN: return False,'RETAIL_LONGER next dword %08x is a manifest function start'%nx
    if TXT[0]<=nx<TXT[1]: return True,'END next dword %08x is in .text but no manifest function start (A4.1)%s'%(nx,' [heuristic start: after CC / C3 / C2, or a label]' if is_code(nx) else '')
    return True,''
def retail_vft(mangled):
    # tools02e (S2_SPS-5): a struct's type descriptor is .?AU<mangled> (CStackEntry, CRadialBlurEntry, CScreenFilterEntry ...), a class's .?AV
    out=[]
    for pre in (b'.?AV', b'.?AU'): out+=_retail_vft(pre+mangled.encode()+b'\0')
    if not out and '?A0x' in mangled:   # (account B, 2026-12-22, CShaderStats) the ?A0x hash follows the file path: retail's type name with
        # any hash; one fitting type gives the table, several stay `ambiguous`
        pat=re.compile(rb'\.\?A[VU]'+re.escape(AN(mangled)).encode().replace(re.escape(AN0).encode(),rb'\?A0x[0-9a-f]{8}')+rb'\0')
        for td in sorted(set(pat.findall(E))): out+=_retail_vft(td)
    return sorted(set(out))
AN0='?A0x'
def AN(s): return re.sub(r'\?A0x[0-9a-f]{8}',AN0,s)
def isin(s,exp):   # a slot name against the names expected there; names of an anonymous namespace compare with the hash masked
    return s in exp or (bool(s) and AN0 in s and AN(s) in {AN(x) for x in exp})
def _retail_vft(td):
    out=[]; p=E.find(td)
    while p>=0:
        tdva=f2va(p)-8; pat=struct.pack('<I',tdva); q=E.find(pat)
        while q>=0:
            if q>=12 and struct.unpack_from('<II',E,q-12)==(0,0):
                colva=f2va(q-12); c=E.find(struct.pack('<I',colva))
                while c>=0:
                    if c%4==0 and not TXT[0]<=f2va(c)<TXT[1] and c+8<=len(E) and TXT[0]<=struct.unpack_from('<I',E,c+4)[0]<TXT[1]: out.append(f2va(c)+4)   # a class table stands aligned and outside .text, and its slot 0 is a function (a chance hit in _PDATA is not)
                    c=E.find(struct.pack('<I',colva),c+1)
            q=E.find(pat,q+1)
        p=E.find(td,p+1)
    return sorted(set(x for x in out if x))
bound={}; own={}
for l in open(W+'/rebuild/oracles/self_symbols.tsv',errors='replace'):
    q=l.rstrip('\n').split('\t')
    if len(q)>1: bound.setdefault(q[0].lower(),set()).add(q[1]); own.setdefault(q[0].lower(),set()).add(q[1])
for l in open(W+'/rebuild/oracles/reloc_bindings.tsv',errors='replace'):
    q=l.rstrip('\n').split('\t')
    if len(q)>1: bound.setdefault(q[1].lower(),set()).add(q[0])
xown={}
for xf in filter(None,os.environ.get('VTG_EXTRA','').split(':')):   # extra bindings (a run's SELF_SYMBOLS.tsv: address symbol ...)
    for l in open(xf,errors='replace'):
        q=l.rstrip('\n').split('\t')
        if len(q)>1 and re.match(r'^[0-9a-fA-F]{8}$',q[0]): bound.setdefault(q[0].lower(),set()).add(q[1]); xown.setdefault(q[0].lower(),set()).add(q[1]); print('VTG_EXTRA',q[0],q[1][:100])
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
        t=open(f,errors='replace').read()
        for m in (re.search(r'// Leaf: (\S+)',t),re.search(r'^// Vendor-library: \S+ (\?\S+) -- ',t,re.M)):   # a library row has no Leaf line: its proof line names it
            if m: s.add(m.group(1))
    return s
own.update(xown)   # a run's new names take the place of the landed ones
def home_other(s,a):
    """the names of the landed row at a when s is none of them (??_E is the alias of ??_G, the hash of an anonymous namespace is masked), else []; a row without a full name gives []"""
    h={x for x in own.get(a) or leaves(a) if x[:1] in ('?','_','@')}; f=lambda x: AN(x).replace('??_E','??_G',1)
    return [] if f(s) in {f(x) for x in h} else sorted(h)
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
    far=[x for x in FNS if x>0x00500000 and x-FNS[FNS.index(x)-1]>MIDCAP+0x10][:1]
    chk('%08x+0x%x beyond cap -> fail'%(far[0]-0x10 if far else 0,0),mid_instruction(far[0]-1)[0] if far else False,False)
    # A4.1 controls: 0x012318C8 (CInputTypeMouseButtonEvent, 8 slots; then UTF-16 "As" = 0x00730041) ends; a manifest start does not
    chk('A4.1 00730041 (string after 012318c8) ends the table',table_end(0x00730041)[0],True)
    chk('A4.1 00447ab0 (a manifest start) is RETAIL_LONGER',table_end(0x00447ab0)[0],False)
    # L"Prerequisites" behind the 25 slots of CUIStateDef's table 0x0125871C: L"Pr" is 0x00720050, a function start
    chk('text behind 0125871c ends the table',table_end(*struct.unpack('<II',rd(0x0125871c+100,8)))[0],True)
    chk('00720050 before a code address is RETAIL_LONGER',table_end(0x00720050,0x00447ab0)[0],False)
    chk('00720050 before zero is RETAIL_LONGER',table_end(0x00720050,0)[0],False)
    chk('00720050 alone is RETAIL_LONGER',table_end(0x00720050)[0],False)
    chk('A4.1 RTTI manifest code slots of 012318c8 end at 8 (slots 8 / 12 are the string)',rtti_slots(0x012318c8),8)
    # chance bytes in .text that equal a locator's address are no class table (account C, 2026-12-25): eight unaligned ones, one aligned one
    chk('one table for NCreatureMode::CModeSitChair',retail_vft('CModeSitChair@NCreatureMode@@'),[0x01267b74])
    chk('one table for CAIStateGroup_SeekEnemy',retail_vft('CAIStateGroup_SeekEnemy@@'),[0x0128b7c8])
    # chance bytes in _PDATA (0x01449880; the dword there, 0x0241020a, is no code address): slot 0 of a class table is a function (account C, 2026-12-27)
    chk('one table for CAIStateGroup_MeleeCombatNearbyBase',retail_vft('CAIStateGroup_MeleeCombatNearbyBase@@'),[0x0128b954])
    print('SELFTEST', 'PASS' if ok else 'FAIL'); sys.exit(0 if ok else 1)
# Tables the type information does not give (owner, 2026-12-22): a class without a type descriptor (libpk, libcoda, script classes) and the
# `??_7X@@6B<Base>@@@` tables of a class with several bases. The retail address is the symbol's binding, and every slot is compared as above. Proof asked of the address:
#   * exactly one target in reloc_bindings.tsv, and that ADDRESS is bound to a class table at HEAD already: an address only the kit knows is BAD. A binding the kit adds or moves is printed (BINDING_BY_KIT);
#   * an instruction of .text stores the address in an object (table_stores): a table starts exactly there;
#   * a type descriptor in front of the table (its locator) must name the class, and for `6B<Base>` the base that stands at the locator's offset; a table without a locator is BAD when other tables of the class have one;
#   * no other table starts inside the emitted slots; the table ends where the next stored table starts, else as above (table_end).
# A deleting destructor's slot is compared by NAME here when the slot has one (the 28 to 36 masked bytes of `??_G` are the same in every class, so they prove no class); `??_E` is the alias of `??_G`.
def table_stores(x):
    """the instructions `mov dword ptr [reg + d], imm32` (C7 /0) that store x; every one of the 2,665 table starts the type information gives is stored that way, no word behind their slot 0 is (GEN5)"""
    b=struct.pack('<I',x); i=_T.find(b); r=[]
    while i>=0:
        for k in (2,3,4,6,7):   # C7 modrm [sib] [disp8 | disp32] imm32
            if i-k<0 or _T[i-k]!=0xc7: continue
            m=_T[i-k+1]; md,rm=m>>6,m&7
            if not m&0x38 and md!=3 and k==2+(rm==4)+{0:4 if rm==5 else 0,1:1,2:4}[md]: r.append(TXT[0]+i-k); break
        i=_T.find(b,i+1)
    return r
_T=rd(TXT[0],[rs for nm,v,sz,rs,rp in SEC if nm==b'.text'][0])
def bindings7(lines):
    d={}
    for l in lines:
        q=l.rstrip('\n').split('\t')
        if len(q)>1 and q[0].startswith('??_7'): d.setdefault(AN(q[0]),set()).add(int(q[1],16))
    return d
_b7=None
def b7():
    """(this tree's ??_7 bindings, HEAD's); HEAD's from VTG_HEAD_BINDINGS (the gate's copy) or git, and no HEAD table is an error, not an empty list"""
    global _b7
    if _b7 is None:
        f=os.environ.get('VTG_HEAD_BINDINGS')
        if f: h=open(f,errors='replace').read().split('\n')
        else:
            import subprocess
            h=subprocess.run(['git','-C',W,'show','HEAD:rebuild/oracles/reloc_bindings.tsv'],check=True,capture_output=True).stdout.decode(errors='replace').split('\n')
        now=bindings7(open(W+'/rebuild/oracles/reloc_bindings.tsv',errors='replace')); head=bindings7(h); assert len(head)>1000,'HEAD class-table bindings not read'
        _b7=(now,head)
    return _b7
def u32(va,n=1):
    b=rd(va,4*n); return struct.unpack('<%dI'%n,b) if b and len(b)==4*n else None
def tdname(td):
    b=rd(td+8,512) if td else None
    return b.split(b'\0')[0].decode('latin1')[4:] if b and b[:3]==b'.?A' else None
def locator(rv):
    """(class, offset, [bases at that offset], has a virtual base) of the complete object locator in front of the table at rv, or None"""
    p=u32(rv-4); c=u32(p[0],5) if p else None
    if not c or c[0]!=0 or not tdname(c[3]): return None
    h=u32(c[4],4); at=[]; virt=False
    for p in (u32(h[3],h[2]) or ()) if h and h[2]<1000 else ():
        d=u32(p,5)
        if d:
            virt|=d[3]!=0xffffffff
            if d[3]==0xffffffff and d[2]==c[1]: at.append(tdname(d[0]))
    return tdname(c[3]),c[1],at,virt
def has_locator(mang):
    """some table of the class has a locator. The descriptor alone proves nothing: a library class compiled without type information (CBaseRenderer) has one when a game class derives from it"""
    for td in (b'.?AV'+mang.encode()+b'\0',b'.?AU'+mang.encode()+b'\0'):
        p=E.find(td)
        while p>=0:
            q=E.find(struct.pack('<I',f2va(p)-8))
            while q>=0:
                if q>=12 and E[q-12:q-8]==b'\0\0\0\0' and struct.unpack_from('<I',E,q-8)[0]<0x10000:
                    c=f2va(q-12); h=u32(struct.unpack_from('<I',E,q+4)[0],4)
                    if c and h and h[0]==0 and 0<h[2]<1000 and E.find(struct.pack('<I',c))>=0: return True
                q=E.find(struct.pack('<I',f2va(p)-8),q+1)
            p=E.find(td,p+1)
    return False
def bound_table(vs,mang):
    """(retail address or None, lines, faults) of a table the type information does not give"""
    now,head=b7(); L=[]; t=now.get(AN(vs),set())
    if len(t)!=1: return None,[],['retail vftable not found: no type descriptor gives it and %s'%('no landed binding' if not t else 'its bindings differ: '+','.join('%08x'%x for x in sorted(t)))]
    rv=min(t); bad=[]; names=sorted(k for k,x in head.items() if rv in x)
    if head.get(AN(vs),set())!=t: L.append('  BINDING_BY_KIT %08x: HEAD binds %s; HEAD\'s names of this address: %s'%(rv,'this name to '+','.join('%08x'%x for x in sorted(head[AN(vs)])) if AN(vs) in head else 'no such name',', '.join(names)[:300] or 'none'))
    if not names: bad.append('BAD the address %08x is no landed class table: only the kit binds it'%rv)
    st=table_stores(rv)
    if st: L.append('  BOUND %08x from the landed bindings; stored by the instruction at %s'%(rv,', '.join('%08x'%x for x in st[:3])))
    else: bad.append('BAD no instruction stores %08x: no table starts there'%rv)
    c=locator(rv)
    if c:
        if AN(c[0])!=AN(mang): bad.append('BAD the type descriptor in front of %08x names %s'%(rv,c[0]))
        b=vs[vs.rindex('@@6B')+4:-1]; m=b.endswith('@@') and '@@' not in b[:-2] and not re.search(r'(^|@)[0-9]@',b)
        if vs.endswith('@@6B@'): pass
        elif not m or c[3]: L.append('  NOTE base part of the name not checked (%s)'%('virtual bases' if c[3] else 'compressed name'))
        elif b not in c[2]: bad.append('BAD no base %s at offset %d, there: %s'%(b,c[1],', '.join(map(str,c[2]))[:200]))
        else: L.append('  BASE %s at offset %d by the type descriptor'%(b,c[1]))
    elif has_locator(mang): bad.append('BAD other tables of the class have a type descriptor in front, the one at %08x has none'%rv)
    return rv,L,bad
bad=0
for o in sys.argv[1:]:
    seen={}
    secs,syms=RI.coff_read(o)
    byname={v['name']:v for v in syms.values() if v['sec']>0}
    for vs,v in sorted(byname.items()):
        if not vs.startswith('??_7'): continue
        if '@@6B' not in vs: print(f'{vs} BAD unhandled vftable form: check by hand'); bad+=1; continue
        sec=secs[v['sec']-1]; base=v['value']; nslot=(len(sec['data'])-base)//4
        si_form=vs.endswith('@@6B@'); mang=vs[4:-3] if si_form else vs[4:vs.rindex('@@6B')+2]
        rv=retail_vft(mang) if si_form else []; byb=not rv; lines=[]; nb=0; nn=0
        if byb:
            r1,lines,flt=bound_table(vs,mang)
            if r1 is not None and r1 in seen: flt.append('BAD %08x is the table of %s in this object already'%(r1,seen[r1]))
            if r1 is None: print(f'{vs} {flt[0]}'); bad+=1; continue
            nb+=len(flt); lines+=['  '+x for x in flt]; rv=[r1]
        if len(rv)!=1: print(f'{vs} retail vftable {"not found" if not rv else "ambiguous "+",".join("%08x"%x for x in rv)}'); bad+=1; continue
        rv=rv[0]; seen.setdefault(rv,vs); ret=struct.unpack('<%dI'%nslot,rd(rv,4*nslot))
        inner=[k for k in range(1,nslot) if byb and table_stores(rv+4*k)]
        if inner: nb+=1; lines.append('  BAD another table starts at slot %d (%08x): ours is longer than retail'%(inner[0],rv+4*inner[0]))
        for k in range(nslot):
            si=sec['relocs'].get(base+4*k); s=syms[si]['name'] if si is not None else None
            a='%08x'%ret[k]; ok=False; why=''
            if not is_code(ret[k]): nb+=1; lines.append(f'  {k} BAD retail slot {a} is not a code address in .text (our vftable longer than retail?)'); continue
            if s and (s.startswith('??_G') or s.startswith('??_E')):
                g=byname.get(s.replace('??_E','??_G',1)); exp=bound.get(a,set())|leaves(a)
                if byb and (exp or not g):
                    ok=isin(s,exp) or isin(s.replace('??_E','??_G',1),exp) or isin(s.replace('??_G','??_E',1),exp); why='??_G by name' if ok else 'want '+(';'.join(sorted(exp))[:200] or '(slot without a name)')
                elif g:
                    gs=secs[g['sec']-1]; d=gs['data'][g['value']:]; r=rd(ret[k],len(d)); m=set()
                    for ro in gs['relocs']: m.update(range(ro,ro+4))
                    eqb=all(i in m or d[i]==r[i] for i in range(len(d))); ok=eqb or (s[4:6]=='?$' and not byb)   # NOTE only for template helpers (CIntelligentPointer<T> ...)
                    why='??_G bytes EQ (%d)'%len(d) if eqb else 'NOTE ??_G bytes NEQ vs the retail slot (%d; NOTE for template helpers only, BAD otherwise; ruling 9 allows ??_G names; the copy is pk_all\'s to judge)'%len(d); nn+=not eqb
                else:
                    exp=bound.get(a,set())|leaves(a); ok=isin(s,exp); why='external ??_G '+('bound' if ok else 'unbound')
            else:
                exp=bound.get(a,set())|leaves(a)
                if exp: ok=isin(s,exp); why='' if ok else 'want '+';'.join(sorted(exp))[:200]
                else:
                    ps=pdbset(s); ok=bool(ps); why=('NOTE unbound slot, PDB '+'+'.join(sorted(ps))) if ok else 'unbound and not in a PDB set'
                    nn+=ok
            h=home_other(s,a) if ok and s else []
            if h and s[:4] in ('??_G','??_E') and byname.get(s.replace('??_E','??_G',1)): why+='; HOME_NAME '+h[0][:160]
            elif h: ok=False; why='the row of this function has another name: '+';'.join(h)[:200]
            nb+=not ok
            if not ok or 'NOTE' in why or '??_G' in why: lines.append(f'  {k} {"OK" if ok else "BAD"} {a} {s} {why}')
        nx=struct.unpack('<I',rd(rv+4*nslot,4))[0]
        ends,why=table_end(nx,struct.unpack('<I',rd(rv+4*nslot+4,4).ljust(4,b'\0'))[0]); nt=table_stores(rv+4*nslot) if byb else []
        if nt: ends,why=True,'END next table %08x starts here, stored by the instruction at %08x'%(rv+4*nslot,nt[0])
        if not ends: nb+=1; lines.append('  '+why)
        elif why: lines.append('  '+why)
        rs=rtti_slots(rv)
        if rs is not None and rs>nslot: nb+=1; lines.append('  RTTI_SLOTS the RTTI manifest lists a code slot %d, %d emitted (our table is short)'%(rs-1,nslot))
        bad+=nb
        print(f'{os.path.basename(o)} {vs} retail {rv:08x} slots {nslot} {"OK" if not nb else "BAD"} notes {nn}')
        print('\n'.join(lines)) if lines else None
print('GATE2', 'OK' if not bad else 'BAD')
