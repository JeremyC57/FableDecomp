# optin.py <Class> <rowaddr> <ctoraddr> <ctor-sources> [alloc|noalloc] [extra decl lines (each "decl|comment")...]
# Adds an add-only opt-in FABLE_RETAIL_<CLASS>_ALLOC_DECLS to $A/HEADERS/engine/<Class>.h right inside the polymorphic class head
# (after the GETNAME_ALLOC block when it directly follows the head, else after the head's `public:` line, else after the head with
# an explicit public: and the restored label). Then pins moved asserts.
import sys,os,re,shutil,subprocess
S=os.environ['S']; W=os.environ['W']; A=os.environ['A']
cls,row,ctor,srcs=sys.argv[1:5]; mode=sys.argv[5] if len(sys.argv)>5 else 'noalloc'; extra=sys.argv[6:]
rel=f'engine/{cls}.h'; ov=f'{A}/HEADERS/{rel}'
if not os.path.exists(ov): shutil.copy(f'{W}/rebuild/include/{rel}',ov)
t=open(ov).read()
mac='FABLE_RETAIL_'+cls.upper()+'_ALLOC_DECLS'
if mac in t: print('already has',mac); sys.exit(0)
head=re.compile(r'^(?:class|struct) '+re.escape(cls)+r'\s*:\s*public[^{\n]*\{[^\n]*\n',re.M)
m=None
start=0
if os.environ.get('BRANCH'):
    bm=re.search(r'#(?:el)?if(?:def|\s+defined\()\s*\(?'+os.environ['BRANCH']+r'\b',t); assert bm,'branch macro not found'; start=bm.end()
for mm in head.finditer(t,start):
    m=mm; break
assert m, 'no polymorphic class head'
# insert at the end of the class body (just before its closing `};`), opening with an explicit `public:`: nothing follows, so no
# access label needs restoring, and the access in force at the insertion point never matters.
i=t.index('{',m.start()); depth=0
while True:
    ch=t[i]
    if ch=='{': depth+=1
    elif ch=='}':
        depth-=1
        if depth==0: break
    i+=1
ls=t.rfind('\n',0,i)+1
assert t[ls:i].strip()=='', 'closing brace not on its own line: '+repr(t[ls:i+2])
pos=ls; g=None; need_label=True
lines=[f'#ifdef {mac}']
import textwrap
cmt=f'Opt-in (agent BEH, 2026-12-06, row 0x{row.upper()} {cls}::Alloc, which tail-jumps to it): the out-of-line default constructor 0x{ctor.upper()} ??0{cls}@@QAE@XZ ({srcs}; public)' if os.environ.get('NOCTOR')!='1' else f'Opt-in (agent BEH, 2026-12-06, row 0x{row.upper()} {cls}::Alloc):'
if mode=='alloc': cmt+=(' and' if os.environ.get('NOCTOR')!='1' else '')+f' the static factory ?Alloc@{cls}@@SIPAVCAIStateGroupBase@@XZ ({os.environ.get("ALLOCSRC","Ego_r.pdb + FableWin.pdb")})'
elif os.environ.get('VIA_GETNAME'): cmt+='; Alloc itself comes from FABLE_RETAIL_CAISTATEGROUP_GETNAME_ALLOC'
cmt+='.'
for e in extra: cmt+=' '+e.split('|',1)[1]
cmt+=' Declarations only, no layout change.'
lines+=textwrap.wrap(cmt,width=140,initial_indent='    // ',subsequent_indent='    // ',break_long_words=False,break_on_hyphens=False)
if need_label: lines.append('public:')
if os.environ.get('NOCTOR')!='1':
    r1=[l.split('\t') for l in open(A+'/R1_CTOR_FLAGS.tsv') if l.startswith(row.lower()+'\t')]
    if r1 and r1[0][6].startswith('compiler-generated'):
        w=r1[0][6].rstrip('\n')[len('compiler-generated'):].strip(' ()')
        lines.append('    // R1: compiler-generated in '+('Ego_r + FableWin' if w=='both' else w))
    lines.append(f'    {cls}();'.ljust(74)+f'// 0x{ctor.upper()}')
if mode=='alloc': lines.append(f'    static class CAIStateGroupBase* FABLE_FASTCALL Alloc();')
for e in extra: lines.append('    '+e.split('|',1)[0])
lines.append('#endif')
t=t[:pos]+'\n'.join(lines)+'\n'+t[pos:]
if os.environ.get('FWD'):
    names=os.environ['FWD'].split(',')
    fl=[f'#ifdef {mac}']+textwrap.wrap(f'// Opt-in (agent BEH, 2026-12-06, row 0x{row.upper()}): the class below names {" and ".join(names)} without declaring it, so the header compiles only after an include that does; this forward declaration (class key V, Ego_r.pdb) lets a row include it alone. Declaration only, no layout change.',width=140,subsequent_indent='// ',break_long_words=False,break_on_hyphens=False)+[f'class {n};' for n in names]+['#endif']
    hs=m.start()
    t=t[:hs]+'\n'.join(fl)+'\n'+t[hs:]
open(ov,'w').write(t)
subprocess.run(['python3',f'{W}/tools/decomp_pipeline/linux_lane/lane_tools/lane_merge/pin_asserts.py',f'{W}/rebuild/include',f'{A}/HEADERS',rel])
print(mac)
