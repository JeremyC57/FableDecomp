"""cand.py : the landed rows whose source reaches (includes at any depth, conditional ones count) a text that can make a copy of one of the kit's functions; one line per row with the reasons -> cand.txt"""
import os,re,sys; sys.argv=['x']*3; sys.path.insert(0,os.environ['KEEP']); from lib7 import cat
W=os.environ['W'].rstrip('/')+'/rebuild/'; I=re.compile(r'^\s*#\s*include\s*[<"]([^">]+)[">]',re.M); M={}; X={}
def txt(p):
    if p not in X: X[p]=open(p,errors='replace').read()
    return X[p]
def inc(p):
    if p not in M:
        d=os.path.dirname(p); M[p]=[]
        for x in I.findall(txt(p)):
            for q in (d+'/'+x,W+'include/'+x,W+'src/'+x):
                if os.path.isfile(q): M[p].append(os.path.normpath(q)); break
    return M[p]
def clo(p):
    s={p}; l=[p]
    while l:
        for q in inc(l.pop()):
            if q not in s: s.add(q); l.append(q)
    return s
D=re.compile(r'^\s*#\s*define\s+(\w+)',re.M); dd={}
def defs(p):
    if p not in dd: dd[p]=set(D.findall(txt(p)))
    return dd[p]
SW={'SetString':('FABLE_RETAIL_CCHARSTRING_FORMAT_PASS29','FABLE_RETAIL_CCHARSTRING_SHOP_CONSTRUCTOR26'),'Frame':('FABLE_RETAIL_CGRAPHICFRAME_GETTEXTURE','FABLE_RETAIL_CFRAMEDATA_UPLOADFRAME'),'IP':('FABLE_RETAIL_CINTELLIGENTPOINTER_CONVERT_MUTABLE',)}
OWN={'SetString':r'\bSetString\s*\(\s*const char','Frame':r'class CGraphicFrame\b\s*(\{|:)|class CGraphicInfoFrame\b\s*(\{|:)','IP':r'CIntelligentPointer\s*\(\s*CIntelligentPointer<','Reset':r'CDefPointer<\s*const C(FrontEndDef|MeleeCombatAbilityDef|ScriptDef)\b','Spline':r'CLinearSpline','Dgram':r'struct DatagrammPacket\s*\{','Anim':r'CMeshBankStateBlock','Phon':r'CArray<\s*CLipSyncPhoneme','Vec':r'ToC2DVectorI'}
n=0; out=open(os.environ['L']+'/kit_C_NAMES2_1/cand.txt','w')
for a,kv in sorted(cat().items()):
    p=os.path.normpath(W+'src/compiled/'+kv['Source'])
    if not os.path.exists(p): continue
    c=clo(p); d=set().union(*(defs(q) for q in c)); r=[k for k,v in SW.items() if d&set(v)]
    for k,v in OWN.items():
        if k not in r and any(re.search(v,txt(q)) for q in c if k not in('SetString','Frame') and ('include/' not in q or k=='Reset') or k in('SetString','Frame') and 'include/' not in q): r.append(k)
    if r: n+=1; print(a,*r,sep='\t',file=out)
print(n,'rows')
