O='GameCODA SDK 2.10 CODAApi.lib '; G='one-source:gamecoda-sdk'; _f=O+'FloatReverbDspEngine.obj '; _r=O+'ReverbDspEngine.obj '; _l=O+'FloatLongReverb.obj '
_ord='; the object has its functions in retail\'s order from 0x00C69660 to 0x00C6A9F0'
def _p(c,ct,dt,gd,tab,o=_f,note=_ord):
    r=[]
    if ct: r.append((ct,c,c,o+'defines ??0%s@@QAE@XZ; it stores the class table 0x%s%s'%(c,tab,note),G))
    if dt: r.append((dt,c,'~'+c,o+'defines ??1%s@@UAE@XZ%s; the deleting destructor of the class table 0x%s calls it'%(c,note,tab),G))
    if gd: r.append((gd,c,"`scalar deleting destructor'",o+'defines ??_G%s@@UAEPAXI@Z; slot 0 of the class table 0x%s that the constructor stores'%(c,tab),G))
    return r
_e='CFloatReverbDspEngine'; _d='CReverbDspEngine'
T=_p('CFloatFilter','00c69660','00c69680','00c696a0','012B9578')+_p('CFloatEcho','00c69720','00c69740','00c69780','012B957C')+_p('CFloatPitch','00c697a0','00c697c0','00c69800','012B9580') \
+_p('CFloatReverbConstants',None,'00c69870','00c698b0','012B9584')+_p('CFloatReflection','00c69880','00c698a0','00c699f0','012B9588')+_p('CFloatShortReverbModule','00c698d0','00c69930','00c69a10','012B958C') \
+_p('CFloatLongReverbModule',None,'00c69990',None,'012BF07C')+_p('CFloatShortReverb','00c6a280','00c6a2e0','00c6a3b0','012B9590')+_p('CFloatLongReverb',None,'00c6a340',None,'012BF080') \
+_p('CFloatLongReverbModule','00c75530',None,'00c75590','012BF07C',_l,'')+_p('CFloatLongReverb','00c75980',None,'00c75a00','012BF080',_l,'')+_p(_e,'00c6a650','00c6a780','00c6a9f0','012B9594')+[
('00c6a3d0',_e,'Destroy',_f+'defines ?Destroy@CFloatReverbDspEngine@@QAEXXZ, 58 bytes, the same as retail',G),
('00c6a8b0',_e,'Create',_f+'defines ?Create@CFloatReverbDspEngine@@QAE_NPAVCFloatReverbConstants@@@Z, 308 bytes, the same as retail',G)] \
+_p(_d,'00c77440','00c775a0','00c77650','012BF0C8',_r,'')+[
('00c77410',_d,'StartFading',_r+'defines ?StartFading@CReverbDspEngine@@AAEXXZ, 19 bytes, the same as retail',G),
('00c77430',_d,'StopFading',_r+'defines ?StopFading@CReverbDspEngine@@AAEXXZ, 14 bytes, the same as retail',G),
('00c77470',_d,'DestroyParameterBuffers',_r+'defines ?DestroyParameterBuffers@CReverbDspEngine@@IAEXXZ, 42 bytes, the same as retail',G),
('00c775e0',_d,'CreateParameterBuffers',_r+'defines ?CreateParameterBuffers@CReverbDspEngine@@IAE_NXZ, 109 bytes, the same as retail',G),
('00c774a0',_d,'Commit',_r+'defines ?Commit@CReverbDspEngine@@UAEXPAX_N@Z, 67 bytes, the same as retail; slot 1 of the class table 0x012BF0C8',G),
('00c774f0',_d,'Process',_r+'defines ?Process@CReverbDspEngine@@UAE_NPAX_NPAPAXI@Z, 160 bytes, the same as retail; slot 2 of the class table 0x012BF0C8',G),
('00c77590',_d,'Clear',_r+'defines ?Clear@CReverbDspEngine@@UAEXXZ, one ret; slot 3 of the class table 0x012BF0C8, the only place that holds this address',G)]
WHY={}
