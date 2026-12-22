"""Mechanical cut of the invented-class list: table RTTI, RTTI port labels, _Methods classes, DirectShow headers, template free functions."""
import pickle,re,collections,sys,glob,struct,subprocess,os
S=sys.argv[1]; O=pickle.load(open(S+'/invcls3.pkl','rb')); c,_,sdk=pickle.load(open(S+'/invcls.pkl','rb'))
exe=open(S+'/dl/game/Fable The Lost Chapters/Fable.exe','rb').read()
pe=struct.unpack_from('<I',exe,0x3c)[0]; ns=struct.unpack_from('<H',exe,pe+6)[0]; os_=struct.unpack_from('<H',exe,pe+20)[0]; base=0x400000
secs=[struct.unpack_from('<IIII',exe,pe+24+os_+40*i+8) for i in range(ns)]
def off(va):
    r=va-base
    for vs,rv,rs,po in secs:
        if rv<=r<rv+min(vs,rs) : return po+r-rv
def dw(va):
    o=off(va); return struct.unpack_from('<I',exe,o)[0] if o is not None else None
def rtti(t):
    l=dw(t-4)
    if not l or off(l) is None or dw(l)!=0: return None
    td=dw(l+12); o=off(td) if td else None
    if o is None: return None
    s=exe[o+8:exe.index(b'\0',o+8)]
    return s.decode('latin1') if s.startswith(b'.?A') else None
assert rtti(0x0126980C),'known table must resolve'; print('control 0126980c',rtti(0x0126980C))
port={}
for p in ('labels_rtti_port','labels_rtti_port_dtors'):
    for l in open(f'ghidra_out/{p}.tsv',errors='replace'):
        q=l.rstrip('\n').split('\t'); 
        if len(q)>1: port[q[0].lower()]=q[1]
ds=set()
for f in glob.glob('rebuild/include/strmbase/**/*',recursive=True):
    if os.path.isfile(f): ds|=set(re.findall(r'\b(?:class|struct|union)\s+(?:AM_NOVTABLE\s+)?([A-Za-z_]\w*)',open(f,errors='replace').read()))
ds={'CBaseObject','CUnknown','CUnknownObject','CBaseReferenceClock','CPosPassThru','CPersistStream','CRenderedInputPin','CAutoLock','CCritSec','CAMThread','CAMEvent','CAMSchedule','CPullPin','CDispBasic','CDispParams','CMediaControl','CMediaEvent','CMediaPosition','CMediaSeeking','CSourceSeeking','CSourcePosition','CSource','CSourceStream','COutputQueue','CGenericList','CRefTime','CNode','CNodeCache','CImageAllocator','CImageSample','CImagePalette','CImageDisplay','CDrawImage','CLoadDirectDraw','CTransInPlaceFilter','CTransInPlaceInputPin','CTransInPlaceOutputPin','CTransformFilter','CTransformInputPin','CTransformOutputPin','CVideoTransformFilter','CEnumPins','CEnumMediaTypes','CMemAllocator','CMediaSample','CMediaType','CClassFactory','CFactoryTemplate','CRendererInputPin','CRendererPosPassThru','CMsgThread','CPersistFile','CDeferredCommand','CCmdQueue','CTimeoutEvent','CTestSink','CQualityControl','CAMMsgEvent','CFilterGraph','CDynamicOutputPin','CPassThruAllocator'}
DSB=re.compile(r'^CBase(Pin|InputPin|OutputPin|Allocator|List|Filter|Dispatch|Renderer|ReferenceClock|VideoRenderer|ControlVideo|ControlWindow|MediaFilter|PropertyPage|StreamControl|Window|BasicVideo|VideoWindow)$')
known=set()
for f in ('egor_pdb_names','fablewin_pdb_names','egod_carved_names'):
    known|=set(re.findall(r'\w+',open(f'ghidra_out/{f}.tsv',errors='replace').read()))
lb={}
for p in glob.glob('rebuild/candidates/manual/naming/link_first/LINK_BREAKING_OPEN.part*.tsv'):
    for l in open(p).read().splitlines()[1:]:
        q=l.split('\t')
        if q[3][0] in '123': lb[q[0]]=q[3]
done={'agree_pdb','agree_std','agree_descriptive','generated_linkonly','agree_proc'}
out=open(S+'/rc/CLASSES.tsv','w'); out.write('class\tfamily\tanswer\treal\tevidence\trows\tlink_rows\taddresses\n'); T=collections.Counter(); R=collections.Counter(); LK=collections.Counter()
for f,L in O.items():
    for k,cnt,a,s in L:
        rows=[r for r in c[k] if r[1] not in done]
        if not rows: continue
        ans,real,ev='research','',''
        ports=[(x,port[x]) for x,_,_ in rows if x in port]
        if f.startswith('template free'): ans='not_a_class'
        elif 'CVtable_' in k and (m:=re.search(r'CVtable_([0-9a-fA-F]{8})',k)) and rtti(int(m.group(1),16)): ans='rtti_table'; real=rtti(int(m.group(1),16)); ev='locator of table '+m.group(1)
        elif ports:
            ans='rtti_port'; real=' '.join(sorted({re.sub(r'^\?\??\$?\w*?@','',y) if not y.startswith('??') else re.sub(r'^\?\?(_?[A-Z0-9])','',y) for _,y in ports}))[:120]; ev=f'{len(ports)} of {len(rows)} rows in labels_rtti_port'
        elif re.search(r'_?Methods?$',k) and re.sub(r'_?Methods?$','',k) in known: ans='methods_suffix'; real=re.sub(r'_?Methods?$','',k); ev='class of that name in a PDB set'
        elif re.search(r'_Retail$',k) and k[:-7] in known: ans='retail_suffix'; real=k[:-7]; ev='class of that name in a PDB set'
        elif k in ds or re.sub(r'_[0-9a-f]{8}$','',k) in ds or DSB.match(re.sub(r'_[0-9a-f]{8}$','',k)): ans='dshow'; real=re.sub(r'_[0-9a-f]{8}$','',k); ev='class of the DirectShow base classes (list from memory: check the headers)'
        elif re.search(r'_[0-9a-f]{8}$',k) and k[:-9] in known and len(k)>14 and not re.search('Vtable',k): ans='pdbname_plus_address'; real=k[:-9]; ev='UNPROVEN: propagated label or real; needs a check per class'
        n=len(rows); l=sum(x in lb for x,_,_ in rows)
        T[ans]+=1;R[ans]+=n;LK[ans]+=l
        out.write('\t'.join([k,f,ans,real,ev,str(n),str(l),' '.join(x for x,_,_ in rows)])+'\n')
for k,v in T.most_common(): print(f'{k:22} classes {v:5} rows {R[k]:5} link rows {LK[k]}')
