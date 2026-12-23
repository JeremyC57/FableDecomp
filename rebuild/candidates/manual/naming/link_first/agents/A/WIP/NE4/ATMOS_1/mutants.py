"""mutants.py : (tree root; FABLE_ROOT) every wrong body must fail its row's test. One change in the row's source or in a header it uses, put into the test's text; no tree file is written"""
import os,sys,re,glob,subprocess,tempfile
from pathlib import Path
A=os.environ['FABLE_ROOT']; sys.path[:0]=[A+'/tools/decomp_pipeline']; a_=sys.argv; sys.argv=['x']; import verify_and_land as V; sys.argv=a_
e=V.env(); HD={'libpk/CSoundAtmos.h':0,'engine/LHA_CAtmosSystem.h':0,'engine/LHA_CAtmos.h':0,'libpk/PKCTRList.h':0,'libpk/PKCTRKeyedList.h':0}
rd=lambda p:open(p,newline='').read().replace('\r\n','\n')
def flat(a):
    t=rd(glob.glob('rebuild/tests/*/*/*_%s_test.cpp'%a)[0])
    while 1:
        m=re.search(r'#include "\.\./(src/[^"]+)"[^\n]*\n',t)
        if not m: return t
        t=t.replace(m[0],rd('rebuild/'+m[1]))
def withh(t,h):
    seen=0
    for n in ('libpk/CSoundAtmos.h','engine/LHA_CAtmos.h','engine/LHA_CAtmosSystem.h','libpk/PKCTRKeyedList.h','libpk/PKCTRList.h'):
        x='#include "%s"'%n
        if x in t: k=t.index(x); j=t.index('\n',k)+1; t=t[:k]+rd('rebuild/include/'+n)+t[j:]
        if n==h: return t
    return t
M=[]
def m(a,*c):
    for x in c: M.append((a,'')+x if len(x)==2 else (a,)+x)
H='libpk/CSoundAtmos.h'; AS='engine/LHA_CAtmosSystem.h'; AT='engine/LHA_CAtmos.h'; LI='libpk/PKCTRList.h'
LK='    PKCProtectionInstance lock(&g_lock_0143bb14);\n'
for a in '00c2c590 00c2c600 00c2c750 00c2c7e0 00c2c8f0 00c2c970 00c2c9d0 00c2ca40 00c2cad0 00c38410 00c38600'.split(): m(a,(LK,''))
m('00c2c590',('&m_gainValue, &m_gainMask','&m_gainMask, &m_gainValue'),('fader, on','fader, !on'),('&m_gainValue, &m_gainMask','&m_pitchValue, &m_pitchMask')); m('00c2c600',('&m_pitchValue, &m_pitchMask','&m_pitchMask, &m_pitchValue'),('fader, on','fader, true'))
m('00c2c6b0',('m_gainValue(0)','m_gainValue(1)'),('m_pitchMask(0), ',''),('{\n}','{\n    (&m_gainValue)[1] = 0;\n}'))
MD='    virtual ~CMixerConfiguration() {}'; m('00c147d0',(AS,MD,'    virtual ~CMixerConfiguration() { ((long*)this)[1] = 0; }')); m('00c147b0',(AS,MD,'    virtual ~CMixerConfiguration() { operator delete(this); }')); m('00c2c6e0',(AS,MD,'    virtual ~CMixerConfiguration() { operator delete(this); }'))
AD='    virtual ~CAtmos() { }'; m('00c2c700',(AT,AD,'    virtual ~CAtmos() { ((long*)this)[2] = 0; }')); m('00c2c710',(AT,AD,'    virtual ~CAtmos() { operator delete(this); }'))
m('00c2c730',('&m_mixer','(CFlagOverride*)&m_channels')); m('00c38400',('&m_mixer','(CFlagOverride*)&m_gain')); m('00c2c750',('DeleteAtmos(this)','DeleteAtmos(0)'),('    m_pSystem->DeleteAtmos(this);\n',''))
m('00c2c7e0',('    if (!host)\n        return 0;\n',''),('    if (!group)\n        return 0;\n',''),('(this, group, gain)','(this, group, 0.0f)'),('(this, group, gain)','(0, group, gain)'),('FindGroup(number)','FindGroup(0)'),('m_pResources)->Register','m_pInstances)->Register'),('    return channel;','    return 0;'))
m('00c2c8f0',('    delete channel;\n',''),('m_pResources)->Handle','m_pInstances)->Handle'),('m_pInstances)->Handle(reinterpret_cast<CEvent_00c2c8f0*>(channel))','m_pInstances)->Handle(0)'))
m('00c2c970',('m_channels.GetCount()','m_pSystem->m_channels.GetCount()'),('return m_channels.GetCount()','return m_channels.GetCount() + 1')); m('00c2c9d0',('(index)','(index + 1)'),('GetItemByIndex(index)','GetFirst()'))
m('00c2ca40',('id, e, a, b, c, d','id, a, b, c, d, e'),('Create(this','Create(0'),('    return static_cast','    return 0 * static_cast'))
m('00c2cad0',('m_nextId++','m_nextId'),('m_nextId++','m_nextId + 0; ++m_pSystem->m_pSoundSystem->EventManager->m_nextId; ++handle'),('&local, a, b','&local, b, a'),('&local, a, b','&position, a, b'))
m('00c2cbd0',('    m_pSystem->m_atmospheres.Add(this);\n',''),('m_channels(0)','m_channels((PKCTRAllocator*)system)'),('m_pSystem(system)','m_pSystem(0)'),('m_atmospheres.Add(this)','m_atmospheres.Add(0)'))
m('00c2cc60',('    m_pSystem->m_atmospheres.Remove(this);\n',''),('while (','if ('),('        DeleteChannel(channel);','        m_channels.Remove(channel);'))
m('00c2cdc0',('source->GetCount() + m_pImpl->GetCount()','source->GetCount()'),('        Add(item);\n',''),('        source->Remove(item);\n        Add(item);','        Add(item);\n        source->Remove(item);\n        Add(item);')); m('00c15540',('source->GetCount() + m_pImpl->GetCount()','m_pImpl->GetCount()'),('        Add(item);\n',''))
CL=': PKCTRUnkeyedList<CSoundAtmosChannel>(&m_tree), m_tree(allocator) { }'; m('00c2cfe0',(H,CL,CL.replace('m_tree(allocator)','m_tree(0)')),(H,CL,CL.replace('(&m_tree)','(0)')))
CD='    virtual ~CSoundAtmosChannelList() { }'; m('00c2d030',(H,CD,CD.replace('{ }','{ m_tree.~PKCTRRedblackTree(); }')),(H,CD,CD.replace('{ }','{ operator delete(this); }'))); m('00c2d080',(H,CD,CD.replace('{ }','{ operator delete(this); }')))
m('00c2cd90',(LI,'    virtual ~CTypedListBase() { }','    virtual ~CTypedListBase() { ((long*)this)[2] = 0; }'),('libpk/PKCTRKeyedList.h','    virtual ~PKCTRUnkeyedList() { }','    virtual ~PKCTRUnkeyedList() { operator delete(this); }'))
m('00c14ad0',('channel = m_channels.FindBankChannel(bank))','channel = 0)'),('channel->m_pAtmos->DeleteChannel(channel)','m_atmospheres.GetFirst()->DeleteChannel(channel)'),('FindBankChannel(bank); channel;','GetFirst(); channel;'))
m('00c38410',('DeleteChannel(this)','DeleteChannel(0)')); m('00c38600',('gain, 0.0f, time','gain, time, 0.0f'),('gain, 0.0f, time','time, 0.0f, gain'))
m('00c38470',('    m_pAtmos->m_pSystem->m_channels.Remove(this);\n',''),('    m_pAtmos->m_channels.Remove(this);\n','')); m('00c38570',('    m_gain.SetImmediate(gain);\n',''),('    m_pAtmos->m_channels.Add(this);\n',''),('    m_pAtmos->m_pSystem->m_channels.Add(this);\n',''),('m_pGroup(group)','m_pGroup(0)'))
D_='CSoundAtmos::~CSoundAtmos() { Log("~atmos"); }'; m('00c2d0a0',(D_,'CSoundAtmos::~CSoundAtmos() { Log("~atmos"); operator delete(this); }')); D_='CSoundAtmosChannel::~CSoundAtmosChannel() { Log("~channel"); }'; m('00c38680',(D_,D_.replace(' }',' operator delete(this); }')))
def fwd(a,x,y): m(a,(x,y))
for i,L_ in ((0,'152b0 152c0 152d0 152f0 15310 15330 15340 15350 15360 15370'),(1,'- - - 151e0 - 15220 15230 15240 15250 15260')):
    for a,(x,y) in zip(L_.split(),(('MorphToArray(this)','MorphToTree(this)'),('MorphToTree(this)','MorphToArray(this)'),('Find(this, item)','FindByKey(this, item)'),('Remove(this, item)','Remove(item, this)'),('Add(this, item)','Remove(this, item)'),('GetFirst())','GetLast())'),('GetLast())','GetFirst())'),('(index)','(-index)'),('Reserve(count)','Reserve(0)'),('return m_pImpl->GetCount()','return 0'))):
        if a!='-': m('00c'+a,(x,y))
for a in('00c154b0','00c15400'): m(a,('*static_cast<T**>(item)','static_cast<T*>(item)'))
for a in('00c15450','00c153a0'): m(a,('m_pImpl->ForEach(&parameter)','m_pImpl->ForEach(visitor)'),('    m_pImpl->ForEach(&parameter);\n',''))
AX='    virtual ~PKCTRItemAdapter() { }'
for a in('00c154a0','00c153f0','00c154d0','00c15420'): m(a,(LI,AX,AX.replace('{ }','{ operator delete(this); }')))
m('00c15290',(LI,'explicit PKCTRList(PKCContainer_00c17b70* impl) : m_pImpl(impl) { }','explicit PKCTRList(PKCContainer_00c17b70* impl) : m_pImpl(0) { }')); m('00c15160',('PKCTRList<T>::~PKCTRList()\n{\n','PKCTRList<T>::~PKCTRList()\n{\n    m_pImpl = 0;\n')); m('00c15380',('{ ++g_nBase; }','{ ++g_nBase; operator delete(this); }'))
def run(a,h,x,y):
    t=flat(a); t=withh(t,h) if h else t
    k=t.count(x)
    if not k: return 'NOT APPLIED'
    t=t.replace(x,y,1); d=Path(tempfile.mkdtemp(dir=os.environ['L']+'/mut')); f=d/'t.cpp'; f.write_text(t); o=d/'t.obj'; ex=d/'t.exe'
    c=V.cl(['/nologo','/c','/Od','/W3','/Fo%s'%o,str(f)],e)
    if c.returncode: return 'DOES NOT COMPILE '+''.join(l+' ' for l in (c.stdout+c.stderr).splitlines() if 'error' in l)[:300]
    l=V.run_tool(V.VC/'bin'/'link.exe',['/nologo','/out:%s'%ex,str(o)],V.toolset_env(e))
    if l.returncode: return 'DOES NOT LINK '+l.stdout[:300]
    try: r=subprocess.run([V.WINE,str(ex)],capture_output=True,text=True,errors='replace',env=e,timeout=40)
    except subprocess.TimeoutExpired: return 'fails (runs on)'
    return 'NOT CAUGHT' if r.returncode==0 and 'PASS' in r.stdout else 'fails'
os.makedirs(os.environ['L']+'/mut',exist_ok=True); bad=0; cov={x[0] for x in M}; own=set(open(os.environ['KEEP']+'/ATMOS_1/rows_main.txt').read().split())
sel=set(a_[1:])
for a,h,x,y in M:
    if sel and a not in sel: continue
    r=run(a,h,x,y); bad+=not r.startswith('fails'); print('ok ' if r.startswith('fails') else 'BAD',a,repr(x[:50]),'->',repr(y[:50]),'|',r,flush=True)
print(len(M),'wrong bodies;',bad,'not caught; rows without one:',sorted(own-cov))
