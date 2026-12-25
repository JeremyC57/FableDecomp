# uv.py KIT HOLDER : variants of a unit file with a size-mode specialization of a component query; prints for each: functions equal, the copy equal
import sys,os,re,subprocess
S='/tmp/claude-0/s/912842151751/scratchpad/'; L=S+'lanes/CB2/'; K,H,INC,SIG,BODYT,BASE,REG,HOME=sys.argv[1:9]; R=L+'r/%s/'%K
t=open(R+'e/%s.cpp'%H,encoding='latin-1').read(); a='#include "%s"\n'%INC; assert t.count(a)==1
def spec(style,y):
    pre={'loc':'    bool found = UsingComponents.test(%s);\n','cloc':'    const bool found = UsingComponents.test(%s);\n','cr':'    const bool& found = UsingComponents.test(%s);\n','hl':'    bool found = HasTC(%s);\n','hcr':'    const bool& found = HasTC(%s);\n'}.get(style,'')
    if pre: pre=pre%BODYT
    test={'loc':'found','cloc':'found','cr':'found','hl':'found','hcr':'found','test':'UsingComponents.test(%s)','has':'HasTC(%s)','eq':'UsingComponents.test(%s) == true','ne':'UsingComponents.test(%s) != false','idx':'UsingComponents[%s]','two':'!!UsingComponents.test(%s)','cref':'((const CThing*)this)->UsingComponents.test(%s)','hast':'HasTC(%s) == true'}[style]
    if '%s' in test: test=test%BODYT
    c='const ' if 'const' in SIG.split(')')[-1] else ''
    return '''// Fidelity: scaffolding, not retail. The body of the member template, compiled for size as its home 0x%s is; the functions below expand it.
#pragma optimize("s", on)
%stemplate<> inline bool CThing::%s
{
%s    if (%s) {
        ETCInterfaceType type = %s;
        %sCVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> >* map = &Components;
        CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> >::%siterator it = map->LowerBound(type);
        if (it == map->end() || %s < it->first)
            it = map->end();
        *out = (%s*)it->second;
        return true;
    }
    return false;
}
#pragma optimize("", on)
'''%(HOME.upper(),'#pragma optimize("y", off)\n' if y else '',SIG,pre,test,BODYT,c,'const_' if c else '',BODYT,BASE)
env=dict(os.environ,FABLE_ROOT=S+'wt_cb2_h',FABLE_HDR_OVERLAY=R+'inc'); os.makedirs(R+'uv',exist_ok=True)
F=[l.rstrip('\n').split('\t') for l in open(R+'FUN.tsv')]; F=[f for f in F if re.search(r'\b0x%s\b'%f[0].upper(),t) or True]
for n,s,y,dec in [(v,None if v=='base' else v,1,0) for v in os.environ.get('V','base test has eq ne two hast').split()]:
    u=t if s is None else t.replace(a,a+spec(s,y))
    if dec: u=u.replace('#define FABLE_RETAIL_CTHING\n','#define FABLE_RETAIL_STLP_BITSET_TEST_DECL\n#define FABLE_RETAIL_CTHING\n',1)
    p=R+'uv/%s.cpp'%n; o=R+'uv/%s.obj'%n; open(p,'w',encoding='latin-1').write(u)
    if os.path.exists(o): os.remove(o)
    r=subprocess.run(['nice','-n','19','python3','-I','tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py',p,o,'-I'+R+'inc','-I'+S+'wt_cb2_h/rebuild/include']+os.environ.get('XFL','').split(),capture_output=True,text=True,env=env,cwd=S+'wt_cb2_h')
    if not os.path.exists(o): print(n,'COMPILE',[l[:200] for l in (r.stdout+r.stderr).split('\n') if 'error' in l][:3]); continue
    bad=[]; ok=0
    for f in F+[[HOME,REG]]:
        x=subprocess.run(['python3',L+'tools/eqretail.py',o,f[0],f[1]],capture_output=True,text=True,env=env,cwd=S+'wt_cb2_h').stdout
        l=x.split('\n')[0]
        if ' EQ ' in l: ok+=1
        else: bad.append(f[0]+':'+(' '.join(re.findall(r' \d+ NEQ',l)) or 'none'))
    print(n,'equal',ok,'of',len(F)+1,'not',bad[:12])
