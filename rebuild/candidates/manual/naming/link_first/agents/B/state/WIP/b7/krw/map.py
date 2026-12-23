P=[('CDspGain','CFloatFilter'),('CReverbDelay','CFloatEcho'),('CReverbPreDelay','CFloatPitch'),('CCombFilter','CFloatReflection'),('CReverbFilterTap','CFloatShortReverbModule'),('CReverbDiffuserStage','CFloatLongReverbModule'),('CReverbTapBank','CFloatShortReverb'),('CReverbDiffuser','CFloatLongReverb'),('CVtable_012b9584','CFloatReverbConstants'),('CSoundFormatBase','CReverbConstants'),('CVtable_012bf0c8','CReverbDspEngine'),('CReverbProcessor','CFloatReverbDspEngine'),('CVtable_012bf050','CReverbDspProcessor'),('CDspObject','CReverbDspProcessor')]
out=[]
for a,b in P:
    for f in ('??0%s@@QAE@XZ','??_7%s@@6B@','??_G%s@@UAEPAXI@Z','??_E%s@@UAEPAXI@Z'): out.append((f%a,f%b))
    for q in 'QU': out.append(('??1%s@@%sAE@XZ'%(a,q),'??1%s@@UAE@XZ'%b))
out+=[('?ReleaseBlock@CVtable_012bf0c8@@QAEXXZ','?DestroyParameterBuffers@CReverbDspEngine@@IAEXXZ'),('?Shutdown@CReverbProcessor@@QAEXXZ','?Destroy@CFloatReverbDspEngine@@QAEXXZ'),('?Clear@CTimerList_00c6ae90@@QAEXXZ','?Destroy@CFloatReverbDspEngine@@QAEXXZ'),('??1CTimerList_00c6ae90@@QAE@XZ','??1CFloatReverbDspEngine@@UAE@XZ'),('??1CTimerSlot_00c6ae90@@QAE@XZ','??1CFloatReverbConstants@@UAE@XZ'),('??_7CTimerSlot_00c6ae90@@6B@','??_7CReverbConstants@@6B@'),('??1CVtable_012b9584@@QAE@XZ','??1CFloatReverbConstants@@UAE@XZ')]
open('/opt/fable_lane/p9_b7/krw/map.tsv','w').write(''.join('%s\t%s\n'%x for x in out))
