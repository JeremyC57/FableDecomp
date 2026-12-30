import csv,re,os,sys,json,collections as C,functools,glob,subprocess
S='SCRATCH/';O=S+'cr/tmp1/ord/';H=S+'wt_census/';SW=S+'swarm/'
sys.path.insert(0,O)
def tsv(p): return list(csv.DictReader(open(p,errors='replace'),delimiter='\t',quoting=csv.QUOTE_NONE))
def rd(p):
    try:return open(p,errors='replace').read()
    except OSError:return None
fa=lambda f:(re.search(r'_([0-9a-f]{8})(?:_test)?\.cpp$',f) or [0,None])[1]
isrc=lambda f:'/src/compiled/' in f; ihdr=lambda f:'/include/' in f; itest=lambda f:'/tests/' in f
ORD={r['kit']:r for r in tsv(O+'ORDER.tsv')};SEQ=list(ORD);POS={k:i for i,k in enumerate(SEQ)}
ED=C.defaultdict(set);JO=C.defaultdict(set)
for r in tsv(O+'KIT_FILES.tsv'):
    (JO if r['how'].startswith('joins') else ED)[r['kit']].add(r['file'])
SX={};TX={}
for d,o in(('rebuild/src/compiled/',SX),('rebuild/tests/',TX)):
    for p in glob.iglob(H+d+'*/*/*.cpp'):
        a=fa(p)
        if a:o[a]=p[len(H):]
OED={k:set(v) for k,v in ED.items()}          # as the order has it
# --- moves since the start (BRIEF_ORDER.md, EXTRA.tsv)
MOVE=[];
def leave(k,a,to,why):
    for m in(SX,TX):
        if m.get(a) in ED[k]:ED[k].discard(m[a])
    MOVE.append((a,k,to,why))
def join(k,a):
    for m in(SX,TX):
        if m.get(a):ED[k].add(m[a])
for a in ['00be3110']:leave('C_NCURE_14',a,'C_ONEFILE_3','EXTRA')
leave('C_NCURE_15','00f36a30','C_ONEFILE_3','EXTRA');leave('C_NCURE_18','00b3be10','C_ONEFILE_3','EXTRA');leave('C_NCURE_20','00b3c5d0','C_ONEFILE_3','EXTRA')
for a in('00ab37b0','00add920'):leave('C_WCURE_13',a,'C_ONEFILE_3','EXTRA')
for a in('00a99610','00abc080','00abc1b0','00ac1020'):leave('C_WCURE_13',a,'C_MESHCHUNK_1','EXTRA')
leave('C_NR3P3_1','009bb0d0','C_PERSISTCTX_2','EXTRA');leave('C_NCURE_2','009ba390','C_STRPARSER_1','EXTRA')
leave('C_NCURE_6','005c3180','C_GETSUBDEF_3','BRIEF 20:52')
for a in('006b1a20','006b1d30','007f53b0'):leave('C_NCURE_7',a,'C_GETSUBDEF_3','BRIEF 20:52')
leave('C_NMIX_17','00c55270','C_NMIX_1','BRIEF 21:07')
join('C_NCURE_17','0053e880')
XR={'C_PERSISTCTX_2':'009ba9d0 009badd0 009bb0d0 009bb110 009bba40 009bbcc0 009bc120','C_STRPARSER_1':'009b9570 009b9940 009b99c0 009b9a20 009b9aa0 009b9ba0 009b9c00 009b9c60 009b9ce0 009b9d70 009b9e00 009b9ee0 009b9fc0 009ba1d0 009ba390 009ba5b0',
 'C_MESHCHUNK_1':'00a99110 00a99610 00aba360 00aba370 00aba980 00abaa10 00abafe0 00abb300 00abb390 00abc080 00abc1b0 00ac0ce0 00ac0d70 00ac0e50 00ac0ee0 00ac1020 00ac1160',
 'C_CPPFORM_1':rd('/home/user/FableDecomp/rebuild/candidates/manual/naming/link_first/agents/C/state/RESCUE/CB2/r/C_CPPFORM_1/all.txt'),
 'C_ONEFILE_3':'00ab37b0 00ab3740 00ab3870 00add690 00add920 00b3be10 00b3c4b0 00b3c5d0 00be2cd0 00be3110 00f35c60 00f36a30',
 'C_BANKFILE_1':' '.join(re.findall(r'[0-9a-f]{8}',rd(S+'lanes/CD2/in/C_BANKFILE_1/rows.txt') or ''))}
XL={'C_PERSISTCTX_2':'2','C_STRPARSER_1':'2','C_MESHCHUNK_1':'2','C_CPPFORM_1':'2','C_ONEFILE_3':'1','C_BANKFILE_1':'2'}
XPOS={'C_PERSISTCTX_2':12.5,'C_STRPARSER_1':52.4,'C_MESHCHUNK_1':65.4,'C_CPPFORM_1':106.4,'C_ONEFILE_3':60.4,'C_BANKFILE_1':106.5}
for k,v in XR.items():
    POS[k]=XPOS[k]
    for a in v.split():join(k,a)
for h in('CVertexStreamFormat.h','CEngineLandscapeMeshBuilder.h'):ED['C_ONEFILE_3'].add('rebuild/include/engine/'+h)
ED['C_ONEFILE_3'].add('rebuild/include/stlport/fable_animation_byte_vector_owners.h')
ED['C_BANKFILE_1'].add('rebuild/include/engine/CBankFile.h')
for h in('engine/CStringParser.h','engine/CParsedItem.h','fable_string.h'):ED['C_STRPARSER_1'].add('rebuild/include/'+h)
# --- kits begun: their real rows
IN={'C_GETSUBDEF_1':'CB3','C_GETSUBDEF_2':'CB3','C_GETSUBDEF_3':'CB3','C_NMIX_1':'CB3','C_NSOUND_1':'CD2','C_NSOUND_2':'CD2','C_NSOUND_3':'CD2','C_SHARED_3':'CD2'}
HN={os.path.basename(f):f for f in subprocess.run(['git','-C',H,'ls-files','rebuild/include'],capture_output=True,text=True).stdout.split()}
for f in ED['C_NMIX_1']|ED['C_NSOUND_2']|ED['C_NSOUND_3']:
    if ihdr(f):HN[os.path.basename(f)]=f
DROPPED={}
for k,l in IN.items():
    d=S+'lanes/%s/in/%s/'%(l,k);rows=set((rd(d+'rows.txt') or '').split());new=set()
    for a in rows:
        if a in SX:new.add(SX[a])
        else:new.add('rebuild/src/compiled/?/_%s.cpp'%a)
    for p in glob.glob(d+'tests/*.cpp'):
        a=os.path.basename(p)[:8];new.add(TX.get(a,'rebuild/tests/?/_%s_test.cpp'%a))
    old=ED[k];oh={f for f in old if ihdr(f)};DROPPED[k]=({fa(f) for f in old if isrc(f)}-rows,rows-{fa(f) for f in old|JO[k] if isrc(f)})
    if k in('C_GETSUBDEF_1',):hh={HN[x] for x in('CDefString.h','CDefClassBase_GetSubDef.h','CTCHeroAttachableAppearanceModifiers.h','CTCEnemy.h')}
    elif k=='C_GETSUBDEF_3':hh={HN[x] for x in('CTCBoss.h','NThingShot_CTCShotDefinitionBase.h') if x in HN}
    elif k in('C_GETSUBDEF_2','C_NSOUND_1','C_SHARED_3'):hh=set()
    else:
        hh=set(oh)
        for p in glob.glob(d+'hdr/**/*.h',recursive=True):
            b=os.path.basename(p);f=HN.get(b)
            if k=='C_NSOUND_3' and b in('CASyncDecoder.h','CFader.h','CInstance.h','PKCAutoDeleteArray.h','PKCBufferedReader.h','PKCBufferedReaderParams.h','PKCWideString.h','CAudioResources.h'):continue   # texts of C_NSOUND_2 / HEAD (STATE_KITS_D4)
            hh.add(f or 'rebuild/include/libpk/'+b)
    ED[k]=new|hh|({f for f in old if itest(f)} if k.startswith('C_NS') else set())
LANDED={'C_LASTTABLES_1','C_LASTTABLES_2','C_ACTIONDTOR_1','C_WHDR_STL','C_WHDR_ENG','C_HOMENAME_4'}      # git log subjects "land:" / BRIEF_ORDER
QUEUED={'C_SHARED_3','C_WEATHER_1'}
STATE={'C_GETSUBDEF_1':'built','C_GETSUBDEF_2':'begun','C_GETSUBDEF_3':'begun','C_NMIX_1':'begun','C_NSOUND_1':'building','C_NSOUND_2':'begun','C_NSOUND_3':'begun'}
ALL=sorted(set(ED),key=lambda k:POS[k]);LANE={k:ORD[k]['lane'] if k in ORD else XL[k] for k in ALL}
NEED={k:set() if ORD[k]['needs kits']=='-' else set(ORD[k]['needs kits'].split(', ')) for k in ORD}
ME=[k for k in SEQ if LANE[k] in '34']
# --- texts
def text(k,f):
    if k in IN and not f.startswith('rebuild/include'):
        a=fa(f);d=S+'lanes/%s/in/%s/'%(IN[k],k)
        t=rd(d+('tests/' if itest(f) else 'src/')+a+'.cpp') if a else None
        if t is not None:return t
    if k in IN and ihdr(f):
        for p in glob.glob(S+'lanes/%s/in/%s/hdr/**/%s'%(IN[k],k,os.path.basename(f)),recursive=True):return rd(p)
    for p in(O+'ready_kit/%s/%s'%(k,f),O+'ready_fixed/%s/%s'%(k,f),O+'ready/'+f):
        if os.path.exists(p):return rd(p)
    return None
@functools.lru_cache(None)
def head(f):return rd(H+f)
# --- includes at HEAD (transitive)
IDX={os.path.relpath(p,H+'rebuild/include'):p[len(H):] for p in glob.glob(H+'rebuild/include/**/*',recursive=True) if os.path.isfile(p)}
INC=re.compile(r'^\s*#\s*include\s+"([^"]+)"',re.M)
def direct(f,t):
    o=set()
    for q in INC.findall(t or ''):
        d=os.path.normpath(os.path.join(os.path.dirname(f),q))
        if os.path.exists(H+d):o.add(d)
        elif q in IDX:o.add(IDX[q])
        elif q.startswith('../src/') :
            o.add(os.path.normpath('rebuild/tests/'+q))
        else:
            m=re.search(r'src/compiled/.*_([0-9a-f]{8})\.cpp',q)
            if m and m[1] in SX:o.add(SX[m[1]])
            elif q.startswith(('engine/','libpk/','stlport/','fable')):o.add('rebuild/include/'+q)
    return o
@functools.lru_cache(None)
def dh(f):return frozenset(direct(f,head(f)))
def reach(f,t=None):
    seen=set();st=list(direct(f,t) if t is not None else dh(f))
    while st:
        x=st.pop()
        if x in seen:continue
        seen.add(x);st+=dh(x)
    return seen
