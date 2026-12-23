"""mutants.py : (tree root; FABLE_ROOT) as ATMOS_1/mutants.py, for the rows of NE3_ATMOS_2"""
import os,sys
EE=os.path.dirname(os.path.abspath(__file__)); t=open(EE+'/../ATMOS_1/mutants.py').read(); i=t.index("LK='    PKCProtectionInstance"); j=t.index('def run(a,h,x,y):')
exec(open(EE+'/spec.py').read())
G='''
LK='    PKCProtectionInstance lock(&g_lock_0143bb14);\\n'
for r in ROWS:
    if r[7]: m(r[0],(LK,''))
for a,f in(('00c14b50','m_bMuted'),('00c14bc0','m_bFrozen')): m(a,('    m_pResources->m_bDirty = true;\\n',''),('m_bDirty = true','m_bDirty = false'),('->%s == '%f,'->%s != '%f),('->%s = '%f,'->%s = !'%f),('        return;\\n','        ;\\n'))
m('00c14b20',('= true','= false'),('m_bDirty','m_bMuted')); m('00c14930',('= overrides','= !overrides'),('m_bSFXRangeOverrides','m_bFrozen')); m('00c14820',('= time','= -time'),('m_blendTime = time','m_blendTime = (float)(long)time'))
m('00c148c0',('(handle, gain)','(handle, (float)(long)gain)'),('(handle, gain)','((unsigned long)gain, gain)')); m('00c14970',('return m_p','return !m_p'),('HasEntry(handle)','HasEntry(handle + 1)')); m('00c149e0',('ReleaseByKey(handle)','ReleaseByKey(0)'))
m('00c14860',('m_sfxDampingDistance = ','m_sfxDampingWeight = ')); m('00c14890',('m_sfxDampingWeight = ','m_sfxDampingDistance = '))
m('00c14c30',('    m_pSoundSystem->DeleteAtmosSystem();\\n',''),('m_pSoundSystem->','reinterpret_cast<CSoundSystem*>(this)->')); m('00c147f0',('m_generalMixer','m_ambientMixer')); m('00c14800',('m_ambientMixer','m_sfxMixer')); m('00c14810',('m_sfxMixer','m_generalMixer'))
m('00c14c40',('new CSoundAtmos(this)','new CSoundAtmos(0)'),('new CSoundAtmos(this)','0')); m('00c14ca0',('GetCount()','GetCount() + 1'),('m_atmospheres','m_channels')); m('00c14d00',('GetItemByIndex(index)','GetItemByIndex(index + 1)'),('GetItemByIndex(index)','GetFirst()'))
x='    m_pResources->ReleaseOwnerEntries(atmos);\\n'; y='    m_pInstances->DestroyOwnerInstances(atmos);\\n'; z='    delete atmos;\\n'; m('00c14a50',(x,''),(y,''),(z,''),(x+y,y+x),(y+z,z+y),(z,'    atmos->DeleteMe();\\n'))
m('00c2a300',('    if (entry)\\n',''),('entry->m_gain = gain','entry->m_gain = (float)(long)gain'),('m_byHandle.FindByKey(handle)','m_byHandle.FindByKey(handle + 1)'),('entry->m_gain = gain','entry->m_handle = (unsigned long)gain'))
m('00c088d0',(LK,''),('        delete Atmos;\\n',''),('        Atmos = 0;\\n',''),('        delete Atmos;\\n','        Atmos->DeleteMe();\\n'))
'''
t=t[:i]+G+t[j:]; t=t.replace("open(os.environ['KEEP']+'/ATMOS_1/rows_main.txt').read().split()","[l.split()[0] for l in open(EE+'/leaf.tsv')]").replace("os.environ['L']+'/mut'","os.environ['L']+'/mut2'"); assert '/mut2' in t; exec(compile(t,'mutants','exec'))
