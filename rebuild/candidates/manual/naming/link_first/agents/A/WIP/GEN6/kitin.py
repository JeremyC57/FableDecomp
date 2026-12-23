# kitin.py: the side inputs of the CODA kit: DESCRIPTIVE.in, TABLE_ADD.tsv (deletes of names that no source uses any more)
import os,collections
W=os.environ['W']; K=os.environ['KEEP']+'/GEN_SDK_3/'; O=W+'/rebuild/oracles/'
old={}
for l in open(O+'descriptive_names.tsv',encoding='utf-8',errors='replace'):
    q=l.rstrip('\n').split('\t'); old.setdefault(q[0],[]).append(q[1])
self_=[]
for l in open(K+'HAND.tsv').read().splitlines()[1:]:
    q=l.split('\t')
    if q[0]==q[3]: self_.append((q[0],q[1],q[2]))
for l in open(K+'HANDOWN.in').read().splitlines():
    q=l.split('\t')
    if q[1]!=q[2]: self_.append((q[0],q[1],q[2]))
self_=sorted(set(self_))
S='GameCODA SDK 2.10 CODAApi.lib, '
N={'00c33470':'ApiGlobal.obj; equal 14 bytes; calls SAL_GetPlatformDefaults','00c334d0':'ApiGlobal.obj; equal 32 bytes; the same call on CODA','00c333e0':'ApiGlobal.obj; equal 3 bytes; called right before CODA_Create, the same place in the API',
'00c3e260':'SALApiWin32.obj; the same seven stores, three of them from the same members of g_SalCaps','00c3ec30':'SalPlatform.obj; the same members, object and virtual calls; the game\'s library returns bool, like its CreateSw 0x00C3F9D0',
'00c3fd20':'SalPlatform.obj; called from the same place in CSalContext::Create, the same calls in the same order','00c4d340':'SalContext.obj; the same calls and variables in the same order; its caller 0x00C3DFD0 already uses the name',
'00c33590':'ApiGlobal.obj; equal 47 bytes','00c3ea60':'SalPlatform.obj; equal 20 bytes','00c3ea80':'SalPlatform.obj; equal 3 bytes; called by CODA_GetOutputConfig','00c33600':'ApiGlobal.obj; equal 10 bytes; calls CCodaContext::SetCoords','00c33670':'ApiGlobal.obj; equal 10 bytes; calls CCodaContext::SetMacroFxFactor',
'00c336a0':'ApiGlobal.obj; equal 10 bytes; calls CCodaContext::Process','00c336f0':'ApiGlobal.obj; the same function on CODA.m_pSal; the SDK tests the mixer pointer, the game the output stream','00c33770':'ApiHrtfFullHQ.obj; the same three stores; four SDK functions share the body, this one fits the stored mode HRTF_FULL',
'00c33810':'ApiListener.obj; equal 10 bytes; calls CCodaContext::CreateListener','00c33820':'ApiListener.obj; the same tail call to CCodaContext::ReleaseListener, without the SDK\'s kind query','00c33dc0':'Api3DSource.obj; the same three flag tests, SetError and CCodaContext::Create3DSource','00c35ec0':'Api2DSource.obj; the same three flag tests, SetError and CCodaContext::Create2DSource',
'00c35980':'ApiSource.obj; the same tail call to CCodaContext::ReleaseSource, without the SDK\'s kind query','00c35990':'ApiSource.obj; the same buffer test, SetError -6 and CCodaSource::SetBuffer, without the SDK\'s kind queries','00c3d310':'CodaContext.obj; equal but for the member offsets (8 bytes further on in the SDK)','00c3d3e0':'CodaContext.obj; equal but for the member offsets (8 bytes further on in the SDK)',
'00c3d610':'CodaContext.obj; the same calls in the same order; its callers 0x00C3DA60 and 0x00C3DB80 already use the name','00c3d660':'CodaContext.obj; the same calls in the same order on m_Listeners','00c3dcd0':'CodaContext.obj; the same steps on m_nMaxListeners and m_Listeners','00c40410':'CodaListener.obj; called from the same place in CreateListener','00c3ce50':'CodaContext.obj; the element constructor of the same array in CCodaContext::Create'}
D=[]
for a,o,n in self_:
    if a=='00c1c1a0': b,t='style','what the body does: it calls CODA_Create with the default platform description; libpk has no PDB and no RTTI; no string or SDK name found'
    else: b,t='one-source:gamecoda-sdk',S+N.pop(a)+'; no PDB name'
    have=old.get(a,[]); act='replace' if have and n not in have else 'add'
    if n in have: continue
    D.append((act,a,n,b,t+'; was:'+o))
assert not N,N
open(K+'DESCRIPTIVE.in','w').write(''.join('\t'.join(q)+'\n' for q in D)); print(len(self_),'selves;',len(D),'lines;',collections.Counter(q[0] for q in D))
drop='''?g_voiceCaps@@3PAUSVoiceCaps@@A|?g_UnprovenAudioConfig_0139C988@@3UCUnprovenAudioConfiguration24@@A|?g_UnprovenAudioConfig_0139C9A0@@3UCUnprovenAudioConfiguration24@@A|?g_UnprovenAudioConfig_0139C9B8@@3UCUnprovenAudioConfiguration24@@A|?g_UnprovenAudioConfig_0139C9D0@@3UCUnprovenAudioConfiguration24@@A
?g_defaultWord_0139c9b8@@3KA|?g_defaultWord_0139c9d0@@3KA|?g_defaultWord_0139c9f4@@3KA|?Device@X_00c3f110@@3PAXA|?g_UnprovenAudioCount_0139C9FC@@3IA|?g_audioFlags@@3KA|?CurrentSetting@X_00c3f110@@3IA|?g_speakerCount@@3JA|?g_speakerMask@@3KA|?g_AudioClockRate@@3_JA
?g_pNotificationManager@@3PAUCNotificationManager@@A|?g_pVoiceManager@@3PAVCVoiceManager@@A|?g_pHardwareEAX@@3PAUCHardwareEAX@@A|?g_pEAXManager@@3PAVCEAXManager@@A|?g_pfnReport_0143bbd4@@3P6GXJ@ZA|?g_audioDirtyFlags@@3KA'''.replace('\n','|').split('|')
T=[]
for l in open(O+'reloc_bindings.tsv'):
    q=l.rstrip('\n').split('\t')
    if q[0] in drop: T.append(('delete',q[0],q[1],q[2],'GEN_SDK_3: a part of %s; every row that used the name now reads the member'%('g_SalCaps' if q[1]<'0143' else 'CODA')))
open(K+'TABLE_ADD.tsv','w').write(''.join('\t'.join(q)+'\n' for q in T)); print(len(drop),'names;',len(T),'deletes')
for f in ('data_vas.tsv','descriptive_names.tsv'):
    for l in open(O+f,encoding='utf-8',errors='replace'):
        if any(x in l for x in drop): print(f,l[:200].rstrip())
