# assemble.py : write the P4B_STL3 row sources into the worktree (run from its root): HEAD comment header (Leaf line made the full new
# self) + a port / widen note + the measured port text (port/<a>.cpp). Prints the new self per row (from the probe objects).
import os, re, sys, glob
S=os.environ['S']; D=S+'/p4b/stl3'
sys.path.insert(0,'tools/decomp_pipeline/linux_lane/lane_tools/pk_all'); import pk_all as P
var={l.split('\t')[0]: l.rstrip('\n').split('\t') for l in open(S+'/p4b/r7/R7_VARIANTS.tsv')}
NEWOVR={'008840d0': open(D+'/008840d0.new').read().strip()}
WHY={'006f2760':'lower_bound out of line (0x006F0C70) with upper_bound expanded, a shape fable_map.h has no opt-in for (BOUNDS_OUTOFLINE calls both: LEAFEQ FAIL)',
     '006f27b0':'lower_bound out of line (0x006F0CF0) with upper_bound expanded (as 0x006F2760; BOUNDS_OUTOFLINE: LEAFEQ FAIL)',
     '008843f0':"the header port defines a reached pick-any _M_create_node whose header body was measured NEQ at its home 0x008840D0 (it expands ??0CBaseIntelligentPointer)",
     '00a61360':"the header port gains a pick-any copy of _Rb_global<bool>::_M_decrement graded NEQ against its home 0x004294E2 (the /O2 body; retail's copy is size-optimised)",
     '00813580':"the header's _M_create_node is not expanded in this TU's _M_insert (an out-of-line call where retail expands malloc + the pair copy: LEAFEQ FAIL)",
     '008840d0':"the header's _M_create_node expands CIntelligentPointer's base constructor where retail calls ??0CBaseIntelligentPointer (LEAFEQ FAIL)"}
out=[]
for l in open(D+'/rows.tsv'):
    a,kind,_=l.rstrip('\n').split('\t')
    f=glob.glob(f'rebuild/src/compiled/{a[:2]}/{a[2:4]}/*_{a}.cpp')[0]
    head=open(f,encoding='utf-8',newline='').read()
    new=NEWOVR.get(a) or var[a][2]
    s,sec,_,_=P.coff(f'{D}/obj/{a}.port.obj'); assert new in P.functions(s,sec), a
    hs,hsec,_,_=P.coff(f'{D}/obj/{a}.head.obj')
    lf=re.search(r'^// Leaf:\s*(\S+)',head,re.M).group(1); old=[x for x in P.functions(hs,hsec) if x.startswith(lf)]; old=old[0] if len(old)==1 else lf
    port=open(f'{D}/port/{a}.cpp',encoding='utf-8',newline='').read()
    if kind=='W':
        note=(f"// Widened in place (P4B_STL3, PLAN4 ruling C5-R1): the port onto the shared stlport/fable_map.h was measured NEQ ({WHY[a]}), so the\n"
              f"//   row-local model keeps its body and takes STLport 4.6.2's spelling: "
              + {'00813580':"_Rb_tree_iterator<V, _Nonconst_traits<V> > and the fifth parameter class _Alloc = allocator<V>",'008840d0':"_Rb_tree_iterator<V, _Nonconst_traits<V> > and the fifth parameter class _Alloc = allocator<V>",'008843f0':"_Rb_tree_iterator<V, _Nonconst_traits<V> > and the fifth parameter class _Alloc = allocator<V>",'00a61360':"_Rb_tree_iterator<V, _Nonconst_traits<V> > and pair's struct class key"}.get(a,"_Rb_tree_iterator<V, _Nonconst_traits<V> >")
              + f". LEAFEQ PASS against HEAD.\n//   Was {old}.\n")
        t=re.sub(r'^// Leaf:[^\n]*\n', lambda m: f'// Leaf: {new}\n'+note, port, count=1, flags=re.M)
    else:
        m=re.match(r'((?:[ \t]*//[^\n]*\n)+)', head); hdr=m.group(1) if m else ''
        hdr=re.sub(r'^// Leaf:[^\n]*\n', f'// Leaf: {new}\n', hdr, count=1, flags=re.M)
        defs=re.findall(r'^#define (FABLE_\w+)', port, re.M)
        note=(f"// Port (P4B_STL3, PLAN4 ruling C5-R1; R7: the shared header's emitted spelling is canonical): the row-local STLport model is replaced\n"
              f"//   by the unmodified stlport/fable_map.h ({', '.join(defs) if defs else 'no opt-in'}); the row keeps its element types and instantiates the\n"
              f"//   one member explicitly. LEAFEQ PASS against HEAD (same bytes and relocations under the respell map).\n//   Was {old}.\n")
        t=hdr+note+port
    open(f,'w',encoding='utf-8',newline='').write(t); out.append((a,old,new))
open(D+'/MAP.tsv','w').write(''.join(f'{a}\t{o}\t{n}\n' for a,o,n in out)); print(len(out),'rows written')
