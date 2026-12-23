"""edit.py [ROOT] : row texts of kit E1_RTREE_1 (17 trees, 34 destructors): RS5's includes and instantiation, checked comments; the multimap pairs take their own template. Writes rows.txt, E1_RTREE_1.tsv, DESCRIPTIVE / LABELS / MANIFEST_RELABEL / EXPECTED_MOVES."""
import os,re,glob,struct,bisect,sys
K=os.environ['KEEP']+'/RTREE_1/'; root=sys.argv[1]+'/' if len(sys.argv)>1 else ''
src=open(K+'pairs.py').read().split("for e,v in G.items():\n    v.sort()")[0]; exec(src)
TREES='004ad690 004c2950 004c4490 005286d0 00553690 00567980 0056d440 006196d0 00630a10 00696970 00755e80 00792300 00797840 00527950 007e8fe0 00738eb0 00869bb0'.split()
XR=__import__('subprocess').run([sys.executable,os.environ['KEEP']+'/xr.py']+[a for e in TREES for a in G[e]],capture_output=True,text=True).stdout
ref={l.split()[0]:l.split(' ',1)[1] for l in XR.splitlines() if l.strip()}
man={}
for l in open('rebuild/manifest/functions.tsv',errors='replace'):
    q=l.split('\t'); man[q[0]]=(q[1],q[2])
CALLED={'004ae200':'called by CSkeletalMorphResourceManager\'s deleting destructor 0x004AE3B0, whose member CachedMorphs is a map (Ego_r.pdb)','00756ab0':'called by CTCHeroRememberCrimes\' deleting destructor 0x00756CC0','00569260':'unreferenced (no call, jump or address in Fable.exe)'}
PDB={q[6]:q[0].split('\\')[-1] for q in (l.rstrip('\n').split('\t') for l in open('ghidra_out/fablewin_obj_functions.tsv',errors='replace')) if len(q)>6 and q[6].startswith(('??1?$map@','??1?$multimap@'))}
rows=[]; T=['address\tfamily\tkind\tside\troute\ttarget_spelling\towner_rows\tflags']; D=['action\taddress\tsymbol\tbasis\tnote']; B=['address\tname\tevidence']; M=['address\tmodule\tname\tmanifest_name_now\tmanifest_module_now']; E=['address\tfrom\tto']
BASIS='best-evidence:callee spelling + retail neighbours (container ctor/dtor adjacency; PDB name sets, $MAP not decisive)'
def wrap(s,first='// ',rest='//   ',w=150):
    out=[]; cur=first
    for x in s.split(' '):
        if len(cur)+len(x)>w and cur.strip('/ '): out.append(cur.rstrip()); cur=rest
        cur+=x+' '
    return '\n'.join(out+[cur.rstrip()])+'\n'
for e in TREES:
    lo,hi=sorted(G[e]); ctor=ks[bisect.bisect_left(ks,hi)-1]; multi='?$multimap@' in nm(ctor)
    for a,o in ((lo,hi),(hi,lo)):
        t=open(os.environ['S']+'/research/RS5/rows/%s.cpp'%a).read(); new_=new[a]; body=t[t.index('#define'):]
        if multi and a==hi:
            new_=new_.replace('??1?$map@','??1?$multimap@',1)
            i=body.index('\ntemplate std::map<'); inst=body[i:].strip(); assert inst.count('::~map();')==1
            inst=inst.replace('template std::map<','template std::multimap<',1).replace('::~map();','::~multimap();')
            body='#define FABLE_RETAIL_STLP_MULTIMAP_DTOR_DECL_ONLY\n'+body[:i].replace('#define FABLE_RETAIL_STLP_MAP_FORCEINLINE_DTOR\n','')+'''
// Fidelity: STLport's multimap declares no destructor; the opt-in declares it and this empty body stands for the compiler's (as in 0x00AD6650).
template <class K, class V, class Compare, class A>
std::multimap<K, V, Compare, A>::~multimap()
{
}

'''+inst+'\n'
        ty=re.search(r'(?m)^template (std::\w+<.*)::~(\w+)\(\);',body); ty,sh=re.sub(r' +([>,])',r'\1',ty[1]),ty[2]; ty=re.sub(r'>(?=>)','> ',ty)
        up=lambda x:'0x'+x.upper(); r=ref.get(a,'[]').strip(); used='unreferenced (no call, jump or address in Fable.exe)' if r=='[]' else CALLED.get(a,'CHECK '+r)
        if a==lo: s1='%s::~_Rb_tree() -- STLport 4.6 tree destructor: when the tree holds nodes _M_erase %s on the root, header reset, count zeroed; then the header node freed'%('std::_Rb_tree of '+cont if 0 else ty.split('<')[0],up(e))
        else: s1='std::%s::~%s() -- STLport 4.6 container destructor: the member tree\'s destructor inline (_M_erase %s on the root, header reset, count zeroed, header node freed)'%(sh,sh,up(e))
        order=('Order: this body directly follows the container\'s constructor %s%s; VC7.1 emits a container\'s constructor and destructor together (ruling R-B1-2).'%(up(ctor),'' if 'CUnproven' not in nm(ctor) else ' (its row still has a stand-in name)')) if a==hi else 'Order: of the two bodies over this callee the higher one, %s, directly follows the container\'s constructor %s and is ~%s; this one is the tree\'s (ruling R-B1-2).'%(up(hi),up(ctor),'multimap' if multi else 'map')
        txt=wrap(s1)+'// Leaf: %s\n'%new_+wrap('Retail: Fable.exe (TLC, VC7.1) @ %s, 66 bytes; %s.'%(up(a),used))+wrap('Type: %s'%ty+', the type of the landed callee %s (_M_erase).'%up(e))+(wrap(order+' _Rb_tree instances are in no PDB name set: descriptive_names.tsv.') if a==lo else wrap('Name: FableWin.pdb, %s. '%PDB[new_]+order))
        if multi: txt+=wrap('A multimap, not a map: the constructor %s is multimap\'s.'%up(ctor))
        txt+=wrap('Was the stand-in %s, shared with %s.'%(nm(a),up(o)))
        f=src_f=glob.glob('rebuild/src/compiled/*/*/*_%s.cpp'%a)[0]; open(root+f,'w').write(txt+body.rstrip('\n')+'\n')
        rows.append(a); T.append('\t'.join((a,'ED1','self','self','hand_port',new_,a,'')))
        k='~_Rb_tree' if a==lo else '~'+sh
        if a==lo: D.append('\t'.join(('add',a,new_,BASIS,'R-B1-2. %s over the landed callee %s. Byte-identical twin %s. Order: %s'%('Tree' if a==lo else ty,up(e),up(o),'%s directly follows the container constructor %s (emitted together); lower = ~_Rb_tree'%(up(hi),up(ctor)) if a==lo else 'directly follows the container constructor %s (emitted together); higher = ~%s'%(up(ctor),sh)))))
        mod='std::'+('_Rb_tree' if a==lo else sh); B.append('\t'.join((a,mod+'::'+k,('descriptive (STLport instance): '+ty[:160] if a==lo else 'FableWin.pdb %s: '%PDB[new_]+ty[:160])+'; callee %s'%up(e))))
        if man[a]!=(k,mod): M.append('\t'.join((a,mod,k,man[a][0],man[a][1])))

for a in ('004ae3b0','00756cc0','004c5da0','004c3550'): open(root+glob.glob('rebuild/src/compiled/*/*/*_%s.cpp'%a)[0],'w').write(open(K+'callers/%s.cpp'%a).read())
open(root+glob.glob('rebuild/tests/*/*/*_004ae3b0_test.cpp')[0],'w').write(open(K+'callers/004ae3b0_test.cpp').read())
# the list base destructor that ~CTCGraphicAppearance 0x004C5DA0 calls: RS6 G008 row, its type comes from that caller's member
LB=re.search(r'// Leaf: (\S+)',open(K+'callers/004c3550.cpp').read())[1]; WAS={l.split('\t')[0]:l.split('\t')[1] for l in open('rebuild/oracles/descriptive_names.tsv',errors='replace')}['004c3550']
T.append('\t'.join(('004c3550','ED1','self','self','hand_port',LB,'004c3550','')))
D.append('\t'.join(('replace','004c3550',LB,'one-source:caller-binding','~CTCGraphicAppearance 0x004C5DA0 destroys its member Components (Ego_r.pdb: list<CAGraphicAppearanceComponent*>) with it; ~list is a function of its own, 0x004C3E60, one jump to this address, so this is ~_List_base. No PDB set lists _List_base instances; was:'+WAS)))
B.append('004c3550\tstd::_List_base::~_List_base\tdescriptive (STLport instance): caller 0x004C5DA0, member Components'); M.append('\t'.join(('004c3550','std::_List_base','~_List_base',man['004c3550'][0],man['004c3550'][1])))
for f,x in (('rows.txt',rows+['004ae3b0','00756cc0','004c5da0','004c3550']),('E1_RTREE_1.tsv',T),('DESCRIPTIVE.tsv',D),('LABELS.tsv',B),('MANIFEST_RELABEL.tsv',M)): open(K+f,'w').write('\n'.join(x)+'\n')
print(len(rows),'rows',len(M)-1,'relabels'); print({a:r for a,r in ref.items() if r.strip()!='[]'})
