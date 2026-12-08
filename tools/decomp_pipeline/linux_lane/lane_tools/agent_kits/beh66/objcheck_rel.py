# objcheck_rel.py <lvwdir> <unitdir>: object check for re-landed ctor rows: leaf defined, every NCreatureMode symbol referenced is a landed
# leaf or PDB name, pk_all on all COMDAT copies (the class's ??_G checked against its retail vftable slot 0), sections.
import sys,os,re,subprocess,json,struct,glob
sys.path.insert(0,'tools/decomp_pipeline'); sys.path.insert(0,'tools/decomp_pipeline/linux_lane/lane_tools/pk_all')
import pk_all
L,U=sys.argv[1:3]; W=os.environ['W']; EXE=os.environ['FABLE_EXE']
exe=open(EXE,'rb').read(); pe=struct.unpack_from('<I',exe,0x3c)[0]; ns=struct.unpack_from('<H',exe,pe+6)[0]; op=struct.unpack_from('<H',exe,pe+20)[0]
secs=[struct.unpack_from('<IIII',exe,pe+24+op+40*i+8) for i in range(ns)]
def rd(va,n):
    for vs,v,rs,ro in secs:
        if v<=va-0x400000<v+rs: o=va-0x400000-v+ro; return exe[o:o+n]
binds=[l.rstrip('\n').split('\t') for l in open(W+'/rebuild/oracles/reloc_bindings.tsv')]
egor=set(l.rstrip('\n').split('\t')[1] for l in open(W+'/ghidra_out/egor_pdb_names.tsv') if '\t' in l)
fwin=set(l.rstrip('\n').split('\t')[1] for l in open(W+'/ghidra_out/fablewin_pdb_names.tsv') if '\t' in l)
leaves=set(re.findall(r'// Leaf: (\S+)',subprocess.run(['grep','-rh','// Leaf:',W+'/rebuild/src/compiled'],capture_output=True,text=True).stdout))
pl=json.load(open(U+'/payload_relanded.json'))
for e in pl['result']['authored']:
    a=e['address']; o=f'{L}/{a[:2]}/{a[2:4]}/{a}/{a}.obj'; leaf=e['leaf']; cls=re.match(r'\?\?0(\w+)@NCreatureMode',leaf).group(1)
    vt=[b[1] for b in binds if len(b)>2 and b[2]==a and b[0].startswith('??_7')]
    ov={}
    if vt: ov[f'??_G{cls}@NCreatureMode@@UAEPAXI@Z']=struct.unpack('<I',rd(int(vt[0],16),4))[0]
    r=pk_all.check(o,a,leaf=leaf,row_length=int([l.split('\t')[2] for l in open(U+'/oracle_relanded.tsv') if l.startswith(a)][0]),overrides=ov)
    bad=[f"{l['verdict']}:{l['symbol'][:70]}" for l in r['lines'] if l['verdict'] not in ('EQ','EQ_AMBIG','SELF')]
    t=subprocess.run(['objdump','-t',o],capture_output=True,text=True).stdout
    syms=set(re.findall(r'\(nx \d+\) 0x[0-9a-f]+ (\S+)$',t,re.M))
    nsy=[s for s in syms if 'NCreatureMode' in s and not s.startswith(('??_7','??_R','??_E','??_G'))]
    unk=[s for s in nsy if s not in leaves and s not in egor and s not in fwin]
    print(a,cls,'leaf_ok' if r['leaf_ok'] else 'LEAF?', 'vt0=%s'%(hex(list(ov.values())[0]) if ov else '-'),'nonEQ=['+', '.join(bad)+']','unknown_ns_syms='+str(unk))
