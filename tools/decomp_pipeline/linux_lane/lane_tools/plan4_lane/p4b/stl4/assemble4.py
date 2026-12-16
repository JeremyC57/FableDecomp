# assemble4.py : write the P4B_STL4 row sources into the worktree (run from its root): HEAD comment header (Leaf line made the full new
# self) + a port / widen note + the measured port text (final/<a>.cpp). Writes MAP.tsv (addr, old self, new self).
import os, re, sys, glob
S=os.environ['S']; D=S+'/p4b/stl4'
sys.path.insert(0,'tools/decomp_pipeline/linux_lane/lane_tools/pk_all'); import pk_all as P
WHY={'008843f0':"the header port defines a reached pick-any _M_create_node whose header body was measured NEQ at its home 0x008840D0 (it expands ??0CBaseIntelligentPointer)",
     '008840d0':"the header's _M_create_node expands CIntelligentPointer's base constructor where retail calls ??0CBaseIntelligentPointer (LEAFEQ FAIL)",
     '00884120':"its tree is the 0x008843F0 instance, whose header port is NEQ at 0x008840D0; this TU's inline _M_create_node copy must carry the same spelling as the widened 0x008840D0",
     '00884490':"its tree is the 0x008843F0 instance, whose header port is NEQ at 0x008840D0; this TU's _M_clone_node / _M_create_node copies must carry the widened spelling"}
out=[]
for l in open(D+'/rows4.tsv'):
    a,kind=l.rstrip('\n').split('\t')[:2]
    f=glob.glob(f'rebuild/src/compiled/{a[:2]}/{a[2:4]}/*_{a}.cpp')[0]
    head=open(f,encoding='utf-8',newline='').read()
    new=open(f'{D}/obj/{a}.new').read().strip()
    s,sec,_,_=P.coff(f'{D}/obj/{a}.port.obj'); assert new in P.functions(s,sec), a
    hs,hsec,_,_=P.coff(f'{D}/obj/{a}.head.obj')
    lf=re.search(r'^// Leaf:\s*(\S+)',head,re.M).group(1); hf=P.functions(hs,hsec)
    old=[x for x in hf if x==lf] or [x for x in hf if x.startswith(lf)]; old=old[0] if len(old)==1 else lf
    port=open(f'{D}/final/{a}.cpp',encoding='utf-8',newline='').read()
    if kind=='W':
        note=(f"// Widened in place (P4B_STL4, PLAN4 ruling C5-R1, the STL3 follow-on): the port onto the shared stlport/fable_map.h is not usable here\n"
              f"//   ({WHY[a]}), so the row-local model keeps its body and takes STLport 4.6.2's spelling: _Rb_tree_iterator<V, _Nonconst_traits<V> >\n"
              f"//   and the fifth parameter class _Alloc = allocator<V>. LEAFEQ PASS against HEAD.\n//   Was {old}.\n")
        t=re.sub(r'^// Leaf:[^\n]*\n', lambda m: f'// Leaf: {new}\n'+note, port, count=1, flags=re.M)
    else:
        m=re.match(r'((?:[ \t]*//[^\n]*\n)+)', head); hdr=m.group(1) if m else ''
        defs=re.findall(r'^#define (FABLE_RETAIL_STLP\w+|FABLE_RETAIL_PASS22_LIP_SYNC_SAMPLE_READ)', port, re.M)
        was = f"\n//   Was {old}." if old!=new else ""
        note=(f"// Port (P4B_STL4, PLAN4 rulings R7 / C5-R1: the shared header's emitted spelling is canonical; R7 port class, the callee takes\n"
              f"//   what the ported caller relocates to): the row-local STLport model is replaced by the unmodified stlport/fable_map.h\n"
              f"//   ({', '.join(defs) if defs else 'no opt-in'}); the row keeps its element types. LEAFEQ PASS against HEAD (same bytes and\n"
              f"//   relocations under the respell map).{was}\n")
        t=hdr+port
        assert len(re.findall(r'^// Leaf:',t,re.M))==1, (a, 'leaf lines')
        t=re.sub(r'^// Leaf:[^\n]*\n', lambda mm: f'// Leaf: {new}\n'+note, t, count=1, flags=re.M)
    open(f,'w',encoding='utf-8',newline='').write(t); out.append((a,old,new))
open(D+'/MAP.tsv','w').write(''.join(f'{a}\t{o}\t{n}\n' for a,o,n in out)); print(len(out),'rows written')
