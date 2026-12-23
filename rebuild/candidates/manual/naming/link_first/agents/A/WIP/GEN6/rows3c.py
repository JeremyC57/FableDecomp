# rows3c.py: GEN_SDK_3, the members of CCodaContext and CCodaListener
import os; exec(open(os.environ['L']+'/rows3b.py').read().split("SDK='GameCODA")[0])
SDK='GameCODA 2.10 SDK CODAApi.lib'
w('00c3d310',f'''// CCodaContext::SetCoords(CCOORDINATES coords) -- the direction of the z axis: -1 for the right-handed system, 1 for the left-handed one; a change marks the sources for an update
// Leaf: ?SetCoords@CCodaContext@@QAEXW4CCOORDINATES@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C3D310, 69 bytes, thiscall `ret 4`. Its caller is CODA_SetCoordinateSystem 0x00C33600.
// Name: {SDK}, CodaContext.obj ?SetCoords@CCodaContext@@QAEXW4CCOORDINATES@@@Z: the same instructions; its members lie 8 bytes
//   further on (m_fZAxis, m_ffUpdate); one source.
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CCODACONTEXT_SETTINGS
#include "engine/CCodaContext.h"

void CCodaContext::SetCoords(CCOORDINATES coords)
{{
    float axis = coords == C_COORDS_RHS ? -1.0f : 1.0f;
    if (axis != m_fZAxis) {{
        m_fZAxis = axis;
        m_ffUpdate |= 0xbf8000;
    }}
}}
''')
w('00c3d3e0',f'''// CCodaContext::SetMacroFxFactor(float fFactor) -- store the macro effects factor; a change marks the sources for an update
// Leaf: ?SetMacroFxFactor@CCodaContext@@QAEXM@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C3D3E0, 42 bytes, thiscall `ret 4`. Its caller is CODA_SetMacroFXFactor 0x00C33670.
// Name: {SDK}, CodaContext.obj ?SetMacroFxFactor@CCodaContext@@QAEXM@Z: the same instructions and the same bit 0x800000; its members lie
//   8 bytes further on (m_fMacroFxFactor, m_ffUpdate); one source.
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CCODACONTEXT_SETTINGS
#include "engine/CCodaContext.h"

void CCodaContext::SetMacroFxFactor(float fFactor)
{{
    if (m_fMacroFxFactor != fFactor) {{
        m_fMacroFxFactor = fFactor;
        m_ffUpdate |= 0x800000;
    }}
}}
''')
w('00c3d610',f'''// CCodaContext::ReleaseSource(CCodaSource* pSource) -- release the source, take it out of the 3D or the 2D list, and put it back into the free chain or delete it
// Leaf: ?ReleaseSource@CCodaContext@@QAEXPAVCCodaSource@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C3D610, 75 bytes, thiscall `ret 4`. Callers: CODA_SourceRelease 0x00C35980, Create2DSource 0x00C3DA60
//   and Create3DSource 0x00C3DB80 (which drop a source that cannot be created).
// Name: {SDK}, CodaContext.obj ?ReleaseSource@CCodaContext@@QAEXPAVCCodaSource@@@Z: the same calls in the same order (one source).
// Callees: slot 4 (Release) and slot 1 (Is3D) of the source, CCodaObjectList::Remove 0x00C3C9E0, CCodaObjectList::AddFree 0x00C3CA00, the
//   deleting destructor (slot 0).
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CCODACONTEXT_CREATE3D
#define FABLE_RETAIL_CCODAOBJECTLIST_API
#include "engine/CCodaContext.h"
#include "engine/CCodaSource.h"

void CCodaContext::ReleaseSource(CCodaSource* pSource)
{{
    pSource->Release();
    CCodaObjectList& list = pSource->Is3D() ? m_3DSources : m_2DSources;
    list.Remove(pSource);
    if (list.GetNumFree() >= 0)
        list.AddFree(pSource);
    else
        delete pSource;
}}
''')
w('00c3d660',f'''// CCodaContext::ReleaseListener(CCodaListener* pListener) -- release the listener, take it out of the list, and put it back into the free chain or delete it
// Leaf: ?ReleaseListener@CCodaContext@@QAEXPAVCCodaListener@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C3D660, 62 bytes, thiscall `ret 4`. Callers: CODA_ListenerRelease 0x00C33820 and CreateListener 0x00C3DCD0.
// Name: {SDK}, CodaContext.obj ?ReleaseListener@CCodaContext@@QAEXPAVCCodaListener@@@Z: the same calls in the same order, on the
//   list m_Listeners (one source); its Release is virtual, the game's is expanded in line (the store of 0x80000000 into m_ffUpdate).
// Callees: CCodaObjectList::Remove 0x00C3C9E0, CCodaObjectList::AddFree 0x00C3CA00, the deleting destructor (slot 0).
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CCODACONTEXT_LISTENERS
#define FABLE_RETAIL_CCODAOBJECTLIST_API
#define FABLE_RETAIL_CCODALISTENER_LIFETIME
#define FABLE_RETAIL_CCODAOBJECT_CTOR
#include "engine/CCodaContext.h"
#include "engine/CCodaObject.h"
#include "engine/CCodaListener.h"

void CCodaContext::ReleaseListener(CCodaListener* pListener)
{{
    pListener->Release();
    m_Listeners.Remove(pListener);
    if (m_Listeners.GetNumFree() >= 0)
        m_Listeners.AddFree(pListener);
    else
        delete pListener;
}}
''')
w('00c40410',f'''// CCodaListener::Create() -- mark the listener as created and set its vectors: position and velocity 0, front z, top y, right x
// Leaf: ?Create@CCodaListener@@QAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C40410, 62 bytes, thiscall, plain `ret`. Its caller is CCodaContext::CreateListener 0x00C3DCD0.
// Name: {SDK}, CodaListener.obj ?Create@CCodaListener@@QAE_NXZ, called from the same place (one source).
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CCODALISTENER_LIFETIME
#define FABLE_RETAIL_CCODAOBJECT_CTOR
#include "engine/CCodaObject.h"
#include "engine/CCodaListener.h"

bool CCodaListener::Create()
{{
    m_ffUpdate &= 0x7fffffff;
    m_vPosition.x = m_vPosition.y = m_vPosition.z = 0.0f;
    m_vVelocity.x = m_vVelocity.y = m_vVelocity.z = 0.0f;
    m_vFront.Set(0.0f, 0.0f, 1.0f);
    m_vTop.Set(0.0f, 1.0f, 0.0f);
    m_vRight.Set(1.0f, 0.0f, 0.0f);
    return true;
}}
''')
w('00c3ce50',f'''// CCodaListener::CCodaListener() -- a listener that is not created: m_ffUpdate = 0x80000000
// Leaf: ??0CCodaListener@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C3CE50, 25 bytes, thiscall, plain `ret`; its class table is 0x012B5A80. Its only reference is the
//   `eh vector constructor iterator` push in CCodaContext::Create 0x00C3DFD0, which makes an array of listeners of 0x4C bytes.
// Name: {SDK}, CodaContext.obj ??0CCodaListener@@QAE@XZ, an in-class body used at the same place (one source).
// Callees: CCodaObject::CCodaObject 0x00C4CF20.
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_PASS22_CCODACONTEXT_CREATE
#define FABLE_RETAIL_CCODAOBJECT_CTOR
#include "engine/CCodaObject.h"
#include "engine/CCodaListener.h"

CCodaListener::CCodaListener():m_ffUpdate(0x80000000)
{{
}}
''')
w('00c3dcd0',f'''// CCodaContext::CreateListener() -- take a listener from the free chain or make a new one, create it and put it into the list; error -9 when there is none
// Leaf: ?CreateListener@CCodaContext@@QAEPAVCCodaListener@@XZ
// Flags: /O2 /Oy /W3 /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C3DCD0, 260 bytes, thiscall, plain `ret`. Its caller is CODA_ListenerCreate 0x00C33810.
// Name: {SDK}, CodaContext.obj ?CreateListener@CCodaContext@@QAEPAVCCodaListener@@XZ: the same steps on the same members
//   (m_nMaxListeners +0x74, m_Listeners +0x44); one source.
// Callees: CCodaObjectList::GetFree 0x00C3C9A0, CodaMalloc 0x00C3C360, CCodaObject::CCodaObject 0x00C4CF20, CCodaListener::Create 0x00C40410,
//   ReleaseListener 0x00C3D660, CCodaObjectList::RemoveFree 0x00C3CA30, CCodaObjectList::Add 0x00C3C9B0. SetError is expanded in line
//   (CODA_Error 0x0143BB48, CODA.m_pfnErrorCallback 0x0143BBD4).
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CCODACONTEXT_CREATE3D
#define FABLE_RETAIL_CCODACONTEXT_LISTENERS
#define FABLE_RETAIL_CCODAOBJECTLIST_API
#define FABLE_RETAIL_CCODALISTENER_LIFETIME
#define FABLE_RETAIL_CCODAOBJECT_CTOR
#include "engine/CCodaContext.h"
#include "engine/CCodaObject.h"
#include "engine/CCodaListener.h"

CCodaListener* CCodaContext::CreateListener()
{{
    CCodaListener* pListener = 0;
    if (m_nMaxListeners > 0) {{
        pListener = static_cast<CCodaListener*>(m_Listeners.GetFree());
    }} else if (m_nMaxListeners == -1) {{
        pListener = new CCodaListener;
    }} else {{
        CODA.SetError(-9);
    }}
    if (!pListener)
        return 0;
    if (!pListener->Create()) {{
        ReleaseListener(pListener);
        pListener = 0;
    }}
    if (m_nMaxListeners > 0)
        m_Listeners.RemoveFree();
    m_Listeners.Add(pListener);
    return pListener;
}}
''')
t=open(path('00c3df10'),encoding='utf-8').read()
t=t.replace('typedef void (__stdcall* PFNREPORT_00c3df10)(long error);\nextern PFNREPORT_00c3df10 g_pfnReport_0143bbd4;   // 0x0143BBD4\n\n','')
a='''        if (!CODA_Error) {
            CODA_Error = error;
            if (g_pfnReport_0143bbd4)
                g_pfnReport_0143bbd4(error);
        }
'''
if a in t:
    t=t.replace(a,'        CODA.SetError(error);\n').replace('#define FABLE_RETAIL_CCODACONTEXT_ENVIRONMENTS\n','#define FABLE_RETAIL_CCODACONTEXT_ENVIRONMENTS\n#define FABLE_RETAIL_CCODACONTEXT_CREATE3D\n',1); assert 'g_pfnReport' not in t; w('00c3df10',t)
t=open(path('00c3df10'),encoding='utf-8').read(); w('00c3df10',''.join(l for l in t.splitlines(True) if 'still under the name that 0x00C3DCD0' not in l))
