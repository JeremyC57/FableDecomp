# soptin.py <header rel (engine/X.h)> <Class> <allocaddr> <ctoraddr> <alloc-pdb-sets> <ctor-pdb-sets>:
# add-only opt-in FABLE_RETAIL_<CLASS>_ALLOC_DECLS at the end of the NScript level-script class body (explicit public:), AUTH30 R2 / nf88:
# the (CScriptDataBase*, CGameScriptInterfaceBase&) ctor (unless the class already declares it unconditionally) and the in-class Alloc body.
# Prints: macro, and 'ctor-in-header' / 'ctor-in-optin[:<enclosing macro>]'.
import sys,os,re,shutil,subprocess,textwrap
A=os.environ['A']; W=os.environ['W']; T=os.environ['T']
rel,cls,row,ctor,asets,csets=sys.argv[1:7]
ov=f'{A}/HEADERS/{rel}'
if not os.path.exists(ov): shutil.copy(f'{W}/rebuild/include/{rel}',ov)
t=open(ov).read(); mac='FABLE_RETAIL_'+cls.upper()+'_ALLOC_DECLS'
if mac in t: print('already',mac); sys.exit(0)
m=re.search(r'^class '+re.escape(cls)+r'\s*:\s*public[^{\n]*\{',t,re.M); assert m
i=t.index('{',m.start()); depth=0; j=i
while True:
    ch=t[j]
    if ch=='{': depth+=1
    elif ch=='}':
        depth-=1
        if depth==0: break
    j+=1
body=t[i:j]; ls=t.rfind('\n',0,j)+1; assert t[ls:j].strip()=='',repr(t[ls:j+2])
# ctor declared unconditionally at class level?
stack=[]; how='ctor-in-optin'; encl=None; bdepth=0
for line in body.splitlines():
    s=line.strip()
    if re.match(r'#\s*if',s): stack.append(s)
    elif re.match(r'#\s*endif',s): stack and stack.pop()
    if re.search(r'(?<![~\w])'+re.escape(cls)+r'\s*\(\s*(class\s+)?CScriptDataBase\s*\*',line) and line.startswith(('    ',' ')) and not line.startswith('        '):
        if not stack: how='ctor-in-header'
        else: encl=stack[-1]
sig=f'?Alloc@{cls}@NScript@@SIPAVCScriptBase@@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z'
csig=f'??0{cls}@NScript@@QAE@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z'
if how=='ctor-in-header':
    c=f'Opt-in (agent BEH, 2026-12-06, row 0x{row.upper()} NScript::{cls}::Alloc; EXTRA_RULES AUTH30 R2, the nf88 form): the script factory {sig} ({asets}; public static __fastcall), defined in the class so that a row taking its address emits it pick-any. Its constructor 0x{ctor.upper()} {csig} ({csets}) is declared above. In-class Alloc body only, no layout change.'
else:
    c=f'Opt-in (agent BEH, 2026-12-06, row 0x{row.upper()} NScript::{cls}::Alloc; EXTRA_RULES AUTH30 R2, the nf88 form): the constructor 0x{ctor.upper()} {csig} ({csets}; public, user-declared) and the script factory {sig} ({asets}; public static __fastcall), defined in the class so that a row taking its address emits it pick-any.'
    if encl: c+=f' The constructor is also declared under `{encl}`: define only one of the two.'
    c+=' Declaration and in-class Alloc body only, no layout change.'
lines=[f'#ifdef {mac}']+textwrap.wrap(c,width=140,initial_indent='    // ',subsequent_indent='    // ',break_long_words=False,break_on_hyphens=False)+['public:']
if how!='ctor-in-header': lines.append(f'    {cls}(CScriptDataBase* data, CGameScriptInterfaceBase& game);'.ljust(90)+f'// 0x{ctor.upper()}')
lines.append(f'    static CScriptBase* FABLE_FASTCALL Alloc(CScriptDataBase* data, CGameScriptInterfaceBase& game) {{ return new {cls}(data, game); }}')
lines.append('#endif')
t=t[:ls]+'\n'.join(lines)+'\n'+t[ls:]
open(ov,'w').write(t)
subprocess.run(['python3',f'{T}/lane_merge/pin_asserts.py',f'{W}/rebuild/include',f'{A}/HEADERS',rel],capture_output=True)
print(mac,how+(':'+encl if encl else ''))
