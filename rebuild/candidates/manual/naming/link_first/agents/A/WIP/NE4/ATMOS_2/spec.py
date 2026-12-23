"""spec.py : the rows of NE3_ATMOS_2: address, slot (None: no slot), name, mangled, what it does, includes/flags, body"""
LK='    PKCProtectionInstance lock(&g_lock_0143bb14);\n'; B='PKCDeferredBank'
def V(n,ret,args): return '?%s@PKCDeferredBank@@UAE%s%s@Z'%(n,ret,args) if args!='X' else '?%s@PKCDeferredBank@@UAE%sXZ'%(n,ret)
MC='PAVCMixerConfiguration@LHA@@'
ROWS=[
('00c14b20',0,'UpdateMaps',V('UpdateMaps','X','X'),'void','','marks the map system as changed, so that its next update looks at every map again',1,'    m_pResources->m_bDirty = true;\n'),
('00c14b50',1,'MuteMaps',V('MuteMaps','X','_N'),'void','bool mute','mutes the maps or lets them sound again; a change marks the map system as changed',1,'    if (m_pResources->m_bMuted == mute)\n        return;\n    m_pResources->m_bMuted = mute;\n    m_pResources->m_bDirty = true;\n'),
('00c14bc0',2,'FreezeMaps',V('FreezeMaps','X','_N'),'void','bool freeze','freezes the maps or lets them go on; a change marks the map system as changed',1,'    if (m_pResources->m_bFrozen == freeze)\n        return;\n    m_pResources->m_bFrozen = freeze;\n    m_pResources->m_bDirty = true;\n'),
('00c14930',3,'SetMapSFXRangeOverrides',V('SetMapSFXRangeOverrides','X','_N'),'void','bool overrides','whether the ranges of map sound effects may be overridden',1,'    m_pResources->m_bSFXRangeOverrides = overrides;\n'),
('00c148c0',4,'SetMapHandleGain',V('SetMapHandleGain','X','IM'),'void','unsigned int handle, float gain','the gain of one map entry',1,'    m_pResources->SetEntryValue(handle, gain);\n'),
('00c14970',5,'IsMapHandleActive',V('IsMapHandleActive','_N','I'),'bool','unsigned int handle','whether the map system still has an entry with this handle',1,'    return m_pResources->HasEntry(handle);\n'),
('00c149e0',6,'RemoveMapHandle',V('RemoveMapHandle','X','I'),'void','unsigned int handle','takes the entry with this handle out of the map system',1,'    m_pResources->ReleaseByKey(handle);\n'),
('00c14820',7,'SetMapBlendTime',V('SetMapBlendTime','X','M'),'void','float time','how long the map system blends',1,'    m_pResources->m_blendTime = time;\n'),
('00c14860',8,'SetSFXDampingDistance',V('SetSFXDampingDistance','X','M'),'void','float distance','the distance from which sound effects are damped',1,'    m_sfxDampingDistance = distance;\n'),
('00c14890',9,'SetSFXDampingWeight',V('SetSFXDampingWeight','X','M'),'void','float weight','how much sound effects are damped',1,'    m_sfxDampingWeight = weight;\n'),
('00c14c30',10,'DeleteMe',V('DeleteMe','X','X'),'void','','the sound system deletes its atmosphere system, this object',0,'    m_pSoundSystem->DeleteAtmosSystem();\n'),
('00c147f0',11,'GetGeneralMixerConfiguration',V('GetGeneralMixerConfiguration',MC,'X'),'LHA::CMixerConfiguration*','','the fader settings for everything the atmospheres play',0,'    return &m_generalMixer;\n'),
('00c14800',12,'GetAmbientMixerConfiguration',V('GetAmbientMixerConfiguration',MC,'X'),'LHA::CMixerConfiguration*','','the fader settings for ambient sounds',0,'    return &m_ambientMixer;\n'),
('00c14810',13,'GetSFXMixerConfiguration',V('GetSFXMixerConfiguration',MC,'X'),'LHA::CMixerConfiguration*','','the fader settings for sound effects',0,'    return &m_sfxMixer;\n'),
('00c14c40',14,'NewAtmos',V('NewAtmos','PAVCAtmos@LHA@@','X'),'LHA::CAtmos*','','a new atmosphere of this system, without channels; the atmosphere adds itself to the list',0,'    return new CSoundAtmos(this);\n'),
('00c14ca0',15,'GetAtmosCount',V('GetAtmosCount','I','X'),'unsigned int','','how many atmospheres there are',1,'    return m_atmospheres.GetCount();\n'),
('00c14d00',16,'GetAtmos',V('GetAtmos','PAVCAtmos@LHA@@','I'),'LHA::CAtmos*','unsigned int index','one atmosphere by its place in the list',1,'    return m_atmospheres.GetItemByIndex(index);\n'),
('00c14a50',None,'DeleteAtmos','?DeleteAtmos@PKCDeferredBank@@QAEXPAVCAtmos@LHA@@@Z','void','LHA::CAtmos* atmos','takes everything of an atmosphere out of the map system and out of what is playing, then deletes it',0,'    m_pResources->ReleaseOwnerEntries(atmos);\n    m_pInstances->DestroyOwnerInstances(atmos);\n    delete atmos;\n'),
]
OLD_NAME={'00c14b50':'SetOptionCC','00c14bc0':'SetOptionCD'}
