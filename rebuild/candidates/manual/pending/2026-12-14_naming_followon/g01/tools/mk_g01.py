# mk_g01.py : respell the landed rows of manager vftable 0x012B2748 onto libpk/CSoundEventManager.h (FABLE_RETAIL_CSOUNDEVENTMANAGER_LHA_ENGINE).
# Run from the tree root. Per row: the landed comment block is kept (old Leaf / Flags lines dropped), the landed local views are kept
# (so every callee keeps its landed spelling), the row's own class becomes the shared CSoundEventManager and its method the LHA::CEngine one.
import glob, re, sys
C = 'CSoundEventManager'
def L(name, sig): return '?%s@%s@@UAE%s' % (name, C, sig)
VIEW = '    %s* self = reinterpret_cast<%s*>(this);   // the landed layout view of this row\n'
LOCK = '    PKCProtectionInstance lock(&g_lock_0143bb14);\n'
R = {}
# addr: (pdb name, mangled tail, offset, signature text, [lines to drop], start-of-old-definition, new definition, extra)
R['00c10b00'] = ('SetCodaMonitorAllowedPostStopTailDurationMS', 'XI@Z', 4, 'void (unsigned)', 'class CUnprovenPKInterface_012B2748 {', None,
 'void CSoundEventManager::SetCodaMonitorAllowedPostStopTailDurationMS(unsigned int durationMS)\n{\n' + LOCK + '    CodaMonitorAllowedPostStopTailDurationMS = durationMS;\n}\n')
R['00c10c80'] = ('SetEventParamsCallback', 'XPAVCEventParamsCallback@LHA@@@Z', 12, 'void (LHA::CEventParamsCallback*)', '#pragma pack(push,1)', None,
 'void CSoundEventManager::SetEventParamsCallback(LHA::CEventParamsCallback* callback) { EventParamsCallback = callback; }\n')
R['00c10ba0'] = ('GetSampleRate', 'HXZ', 16, 'int ()', 'struct CEditControlCentre_00c10ba0 {', None,
 'int CSoundEventManager::GetSampleRate()\n{\n' + LOCK + '    return (int)reinterpret_cast<CTarget_00c10ba0*>(Resources)->Get();\n}\n')
R['00c10c10'] = ('SetCaptureOutputCallback', 'HPAVCCaptureOutput@LHA@@@Z', 20, 'int (LHA::CCaptureOutput*)', 'struct CEditControlCentre_00c10c10 {', None,
 'int CSoundEventManager::SetCaptureOutputCallback(LHA::CCaptureOutput* callback)\n{\n' + LOCK + '    return (int)reinterpret_cast<CTarget_00c10c10*>(Resources)->Find(callback);\n}\n')
R['00c11200'] = ('SetInterruptBehaviourIncorporatesPriority', 'X_N@Z', 24, 'void (bool)', 'class CUnprovenPKInterface_012B2748 {', None,
 'void CSoundEventManager::SetInterruptBehaviourIncorporatesPriority(bool incorporatesPriority)\n{\n' + LOCK + '    InterruptBehaviourIncorporatesPriority = incorporatesPriority;\n}\n')
R['00c11120'] = ('SetPlatform2DGain', 'XM@Z', 28, 'void (float)', 'class CUnprovenPKInterface_012B2748 {', None,
 'void CSoundEventManager::SetPlatform2DGain(float gain)\n{\n' + LOCK + '    Platform2DGain = gain;\n}\n')
R['00c11150'] = ('GetPlatform2DGain', 'MXZ', 32, 'float ()', 'struct CAudioListener_00c11150 {', None,
 'float CSoundEventManager::GetPlatform2DGain()\n{\n    PKCProtectionInstance lock((PKCCriticalSection*)g_AudioProfileSection_0143bb14);\n    return Platform2DGain;\n}\n')
R['00c10db0'] = ('GetOutputConfig', '?AW4EOutputConfigs@CEngine@LHA@@XZ', 40, 'LHA::CEngine::EOutputConfigs ()', 'class CUnprovenPKInterface_012B2748 {', None,
 '// E_OUTPUT_CONFIG_SPEAKERS (1) unless the +0x18 flag of the resources is set, then E_OUTPUT_CONFIG_HEADPHONES (0).\n'
 'LHA::CEngine::EOutputConfigs CSoundEventManager::GetOutputConfig()\n{\n    return (LHA::CEngine::EOutputConfigs)!reinterpret_cast<CLibWorld_00c1c620*>(Resources)->Paused;\n}\n')
R['00c10dd0'] = ('SetRolloffCurve', 'HM@Z', 44, 'int (float)', 'struct CEditControlCentre_00c10dd0 {', None,
 'int CSoundEventManager::SetRolloffCurve(float curve)\n{\n' + LOCK + '    Helper_00c1bd80(*reinterpret_cast<void**>(&curve));   // the landed callee view takes the same stack word\n    Member7c8 |= 6;\n    reinterpret_cast<COwner_00c10dd0*>(Owner)->PokeListener();\n    return 0;\n}\n')
R['00c10fe0'] = ('SetListenerSpatialData', 'XABVCVector@LHA@@00@Z', 48, 'void (const LHA::CVector&, const LHA::CVector&, const LHA::CVector&)', None, 'void CPhysicalPrimitiveMesh_00c10fe0::SetFrame(',
 'void CSoundEventManager::SetListenerSpatialData(const LHA::CVector& a, const LHA::CVector& b, const LHA::CVector& c)\n{\n' + LOCK +
 '    C3DVector_00c10fe0 first(a.X, a.Y, a.Z);\n    C3DVector_00c10fe0 second(b.X, b.Y, b.Z);\n    C3DVector_00c10fe0 third(c.X, c.Y, c.Z);\n    reinterpret_cast<CPhysicalPrimitiveMesh_00c10fe0*>(this)->Update(first, second, third);\n}\n',
 ['    void SetFrame(const C3DVector_00c10fe0* a, const C3DVector_00c10fe0* b, const C3DVector_00c10fe0* c);\n'])
R['00c110a0'] = ('SetListenerPos', 'XABVCVector@LHA@@@Z', 52, 'void (const LHA::CVector&)', None, 'void CPhysicalPrimitiveMesh_00c110a0::SetPosition(',
 'void CSoundEventManager::SetListenerPos(const LHA::CVector& position)\n{\n' + LOCK +
 '    C3DVector_00c110a0 local(position.X, position.Y, position.Z);\n    reinterpret_cast<CPhysicalPrimitiveMesh_00c110a0*>(this)->Update(local);\n}\n',
 ['    void SetPosition(const C3DVector_00c110a0* position);\n'])
R['00c11ac0'] = ('FindEvent', 'HIABVCET@LHA@@@Z', 68, 'int (unsigned, const LHA::CET&)', 'struct CSoundEventManager {', None,
 'int CSoundEventManager::FindEvent(unsigned int tag, const LHA::CET& et)\n{\n' + LOCK +
 '    const SObjectKey_00c196a0* key = reinterpret_cast<const SObjectKey_00c196a0*>(&et);\n'
 '    CObject_00c196a0* object = reinterpret_cast<CUnprovenOwner_00C11AC0*>(Owner)->m_pObjectMap->Find(key);\n    if (object == 0)\n        return -1;\n'
 '    for (unsigned long group = 0; group < object->GetEntryTable()->GetGroupCount(); ++group) {\n'
 '        for (unsigned long index = 0; index < object->GetEntryTable()->GetEntryCount(group); ++index) {\n'
 '            CEntry_00c119d0* entry = object->GetEntryTable()->GetEntry(group, index);\n'
 '            int state = FindEvent(tag, reinterpret_cast<LHA::CDriver*>(entry));   // slot 18 (+72), the driver overload 0x00C119D0\n'
 '            if (state >= 0)\n                return state;\n        }\n    }\n    return -1;\n}\n')
R['00c119d0'] = ('FindEvent', 'HIPAVCDriver@LHA@@@Z', 72, 'int (unsigned, LHA::CDriver*)', None, 'long CCombatStateTable_00c119d0::ProcessAnimationState(',
 'int CSoundEventManager::FindEvent(unsigned int tag, LHA::CDriver* driver)\n{\n' + VIEW % ('CCombatStateTable_00c119d0', 'CCombatStateTable_00c119d0') +
 '    CEntry_00c119d0* entry = reinterpret_cast<CEntry_00c119d0*>(driver);\n' + LOCK +
 '    if (entry) {\n        CSampleRef key;\n        key.Bind(entry->m_pSample, (long)entry, entry->m_params.GetCategory(), (long)tag);\n'
 '        CStateHit_00c119d0* hit = self->m_states.Find(&key);\n        key.Release();\n        if (hit)\n            return hit->m_state;\n    }\n    return -1;\n}\n',
 ['    long ProcessAnimationState(void* tag, CEntry_00c119d0* entry);\n'])
def ev(a, name, tail, off, sig, cls, olddecl, olddef, body, args):
    R[a] = (name, tail, off, sig, None, olddef, '%s CSoundEventManager::%s(%s)\n{\n' % (sig.split(' (')[0], name, args) + VIEW % (cls, cls) + LOCK + body + '}\n', [olddecl])
ev('00c11330', 'EventStop', 'XI@Z', 88, 'void (unsigned)', 'CInventory_00c11330', '    void ProcessSelection(void* key);\n', 'void CInventory_00c11330::ProcessSelection(',
 '    CObserver_00c11330* observer = self->m_observable.Find((void*)handle);\n    if (observer) {\n        observer->Select(self);\n        self->Refresh();\n    }\n', 'unsigned int handle')
ev('00c114b0', 'EventRelease', 'XI@Z', 92, 'void (unsigned)', 'CInventory_00c114b0', '    void NotifyObserver(void* key);\n', 'void CInventory_00c114b0::NotifyObserver(',
 '    CObserver_00c114b0* observer = self->m_observable.Find((void*)handle);\n    if (observer)\n        observer->Notify(self);\n', 'unsigned int handle')
ev('00c113b0', 'EventSetGain', 'XIM@Z', 100, 'void (unsigned, float)', 'CObserved_00c113b0', '    void Inventory_ProcessWeaponSelection_00c113b0(void* key, void* argument);\n', 'void CObserved_00c113b0::Inventory_ProcessWeaponSelection_00c113b0(',
 '    CObserver* observer = self->m_observable.Find((void*)handle);\n    if (observer)\n        observer->Notify(self, *reinterpret_cast<void**>(&gain));   // event slot 2; the landed view passes the float as a stack word\n', 'unsigned int handle, float gain')
ev('00c11430', 'EventSetPitch', 'XIM@Z', 104, 'void (unsigned, float)', 'CObserved_00c11430', '    void Inventory_ProcessSecondaryAction_00c11430(void* key, void* argument);\n', 'void CObserved_00c11430::Inventory_ProcessSecondaryAction_00c11430(',
 '    CObserver* observer = self->m_observable.Find((void*)handle);\n    if (observer)\n        observer->Notify(self, *reinterpret_cast<void**>(&pitch));   // event slot 3; the landed view passes the float as a stack word\n', 'unsigned int handle, float pitch')
ev('00c11650', 'EventGetPosition', 'MIAAH@Z', 112, 'float (unsigned, int&)', 'CInventory_00c11650', '    float GetItemValue(void* key, float* out);\n', 'float CInventory_00c11650::GetItemValue(',
 '    CObserver_00c11650* observer = self->m_observable.Find((void*)handle);\n    if (!observer) {\n        loops = 0;\n        return 1.0f;\n    }\n    return observer->GetValue(self, reinterpret_cast<float*>(&loops));   // event slot 9\n', 'unsigned int handle, int& loops')
ev('00c11c00', 'EventGetState', 'HI@Z', 116, 'int (unsigned)', 'CInventory_00c11c00', '    long QueryBinding(void* key);\n', 'long CInventory_00c11c00::QueryBinding(',
 '    CObserver_00c11c00* observer = self->m_observable.Find((void*)handle);\n    if (observer) {\n        if (!observer->Accepts(self)) {\n            observer->Reset(self);\n            return -1;   // LHA::CEngine::E_STATE_INVALID\n        }\n        return observer->GetValue(self);\n    }\n    return -1;\n', 'unsigned int handle')
ev('00c115d0', 'EventSetPan', 'XIM@Z', 96, 'void (unsigned, float)', 'CSoundEventManagerView_00c115d0', '    void DispatchToEntry(void* key, void* argument);\n', 'void CSoundEventManager::DispatchToEntry(',
 '    CObserver* observer = self->m_eventSet.Find((void*)handle);\n    if (observer)\n        observer->Notify(self, *reinterpret_cast<void**>(&pan));   // event slot 7; the landed view passes the float as a stack word\n', 'unsigned int handle, float pan')
for a, n, off, callee in (('00c11710', 'SetReverbTailWaitTimeMS', 128, 'AddObserver_00c25e80'), ('00c11780', 'SetReverbFadeUpTimeMS', 132, 'AddObserver'), ('00c117f0', 'SetReverbFadeDownTimeMS', 136, 'AddObserver_00c25e50')):
    ev(a, n, 'XM@Z', off, 'void (float)', 'CParticleProgram_' + a, '    void AddConstraintRepeat_%s(void* observer);\n' % a, 'void CParticleProgram_%s::AddConstraintRepeat_%s(' % (a, a),
       '    self->m_observable.%s(*reinterpret_cast<void**>(&timeMS));   // the fader at +0x7D8; the landed callee view takes the same stack word\n' % callee, 'float timeMS')
ev('00c11860', 'SetReverbParameters', '_NABVCReverbParameters@LHA@@@Z', 140, 'bool (const LHA::CReverbParameters&)', 'CEditControlCentre_00c11860', '    bool SetTheme(const STheme_00c11860* theme);\n', 'bool CEditControlCentre_00c11860::SetTheme(',
 '    self->m_theme = *reinterpret_cast<const STheme_00c11860*>(&parameters);   // 84 bytes to +0x82C\n    self->m_themeChanged = true;\n    self->m_view.Update();\n    return true;\n', 'const LHA::CReverbParameters& parameters')
ev('00c118e0', 'SetReverbLevel', 'XMM@Z', 144, 'void (float, float)', 'CPersistContext_00c118e0', '    void Transfer(void* a, void* b);\n', 'void CPersistContext_00c118e0::Transfer(',
 '    self->m_fader.SetValue(a, b);\n', 'float a, float b')
bc = open('rebuild/build_candidates.ps1', encoding='utf-8-sig').read()
out = []
for a, r in sorted(R.items()):
    name, tail, off, sig, cut, olddef, newdef = r[:7]; drops = r[7] if len(r) > 7 else []
    f = glob.glob('rebuild/src/compiled/00/c1/*_%s.cpp' % a)[0]; s = open(f, encoding='utf-8').read()
    if not s.endswith('\n'): s += '\n'
    lines = s.split('\n'); i = 0
    while i < len(lines) and (lines[i].startswith('//') or not lines[i].strip()): i += 1
    head = [l for l in lines[:i] if not re.match(r'//\s*(Leaf|Flags):', l)]; code = '\n'.join(lines[i:])
    key = cut if cut else olddef
    assert code.count(key) == 1, (a, key, code.count(key)); code = code[:code.index(key)]
    if a == '00c115d0':
        assert code.count('struct CSoundEventManager {') == 1; code = code.replace('struct CSoundEventManager {', 'struct CSoundEventManagerView_00c115d0 {   // the landed layout view of this row')
    for d in drops:
        assert code.count(d) == 1, (a, d); code = code.replace(d, '')
    m = re.search(r"Address = '%s'\r?\n(.*?)\n    \}" % a, bc, re.S); fl = re.search(r"CompilerFlags = '([^']*)'", m.group(1))
    extra = [x for x in (fl.group(1).split() if fl else []) if x not in ('/O2', '/Oy', '/W3')]
    leaf = L(name, tail)
    new = ['// Leaf: ' + leaf] + (['// Flags: ' + ' '.join(extra)] if extra else []) + [
        '// Name (naming follow-on g01, 2026-12-14; F-NFB20-2): 0x%s is slot %d (+%d) of the libpk engine vtable 0x012B2748, the LHA::CEngine slot' % (a.upper()[2:].rjust(8, '0'), off // 4, off),
        '//   that Ego_r.pdb (LF_CLASS 0x62CC0) and FableWin.pdb both declare as `%s %s%s` at vftable offset %d; the retail `ret N` agrees.' % (sig.split(' (')[0], name, '(' + sig.split(' (')[1], off),
        '//   The class is the libpk descriptive owner (no PDB or RTTI). Only the row\'s own name changed: the local views below are the landed',
        '//   ones, so every callee keeps its landed spelling, and the comments that follow describe them under the old stand-in name.',
        '// Descriptive: class CSoundEventManager; the basis is in rebuild/oracles/descriptive_names.tsv.'] + head
    text = '\n'.join(new) + '\n#define FABLE_RETAIL_CSOUNDEVENTMANAGER_LHA_ENGINE\n#include "libpk/CSoundEventManager.h"\n' + code + newdef
    open(f, 'w', encoding='utf-8').write(text); out.append((a, leaf, name, off, sig, f))
open(sys.argv[1], 'w').write('address\tleaf\tname\tvftable_offset\tpdb_signature\tsource\n' + ''.join('\t'.join(map(str, o)) + '\n' for o in out))
print(len(out), 'rows')
