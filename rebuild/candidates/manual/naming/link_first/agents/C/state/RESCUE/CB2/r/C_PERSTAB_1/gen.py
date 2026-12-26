import re,glob,os,sys
S='/tmp/claude-0/s/912842151751/scratchpad/'; R=S+'lanes/CB2/r/C_PERSTAB_1/'; W=S+'wt_cb2_h/rebuild/src/compiled/'
SC='NScript::CV_MurderTwistFinalScript::'; EM='NScript::CV_ExposeMayorScript::'
# row: T, headers of T, traits (B block-scope no init, F function scope value-initialised, T temporary, N none), extra defines
NS=['FABLE_RETAIL_NSCRIPT']
C={
'004ab710':('double',[], 'B',[]), '004cc3f0':('short',[],'B',[]), '00410be0':('long',[],'B',[]), '004b8d70':('int',[],'B',[]),
'00580371':('EHeroTrainingStatus',['engine/EHeroTrainingStatus.h'],'B',[]),
'005cc1e8':('CDefIndex',['engine/CDefIndex.h'],'F0',['FABLE_RETAIL_CDATAINPUTSTREAM','FABLE_RETAIL_CMEMORYDATAINPUTSTREAM','FABLE_RETAIL_CPERSISTTRAITS_BOOL_CLASS','FABLE_RETAIL_CPERSISTTRAITS_CDEFINDEX_BINARYIN_SIZE_BODY','FABLE_RETAIL_CDEFINDEX_INLINE_DEFAULT_CTOR']),
'004859ad':('C3DVector',['engine/C3DVector.h'],'B',['FABLE_RETAIL_CDATAINPUTSTREAM','FABLE_RETAIL_CMEMORYDATAINPUTSTREAM','FABLE_RETAIL_CPERSISTTRAITS_C3DVECTOR_BINARYIN']),
'00800b90':('C2DVector',['engine/C2DVector.h'],'B',['FABLE_RETAIL_CDATAINPUTSTREAM','FABLE_RETAIL_CMEMORYDATAINPUTSTREAM','FABLE_RETAIL_CDATAINPUTSTREAM_READ2DVECTOR','FABLE_RETAIL_CPERSISTTRAITS_C2DVECTOR_BINARYIN']),
'006420f0':('CRGBColour',['engine/CRGBColour.h'],'N',['FABLE_RETAIL_CDATAINPUTSTREAM','FABLE_RETAIL_CMEMORYDATAINPUTSTREAM','FABLE_RETAIL_CRGBCOLOUR_DWORD_COPY']),
'004109a0':('CCharString',['fable_string.h'],'F',['FABLE_RETAIL_CDATAINPUTSTREAM','FABLE_RETAIL_CMEMORYDATAINPUTSTREAM','FABLE_RETAIL_CPERSISTTRAITS_CCHARSTRING_BINARYIN']),
'006babd0':('CFaction',['engine/CFaction.h'],'F0',['FABLE_RETAIL_CFACTION_CTOR_OUTOFLINE','FABLE_RETAIL_CFACTION_ASSIGN_OUTOFLINE','FABLE_RETAIL_CPERSISTTRAITS_BINARYOUT_CONSTREF']),
'007ad6d0':('EScriptingStateGroups',['engine/EScriptingStateGroups.h'],'F',[]),
'007b45a0':('ECrimeSeverity',['engine/ECrimeSeverity.h'],'B',[]),
'00cdca70':('EGameflowPosition',['engine/CQ_SunnyvaleMasterData.h'],'F',[]), '00cdcdd0':('EPlaceInHeroSouls',['engine/CQ_SunnyvaleMasterData.h'],'F',[]),
'00e257c0':('NScript::CQR_EscortTrader_ManagerScript::EscortTraderManagerPhase',['engine/CQR_EscortTrader_ManagerScript.h'],'F',NS),
'00e75840':(EM+'STAGE_IN_PATH',['engine/CV_ExposeMayorScript.h'],'F',NS), '00e759f0':(EM+'PATH_ID',['engine/CV_ExposeMayorScript.h'],'F',NS),
'00eb65a0':(SC+'ESheriffState',['engine/CV_MurderTwistFinalScript.h'],'F',NS), '00eb6750':(SC+'EAssassinState',['engine/CV_MurderTwistFinalScript.h'],'F',NS),
'00f2d4d0':('EFeatAttackType',['engine/CFeatDef.h'],'F',['FABLE_RETAIL_CCHARSTRING','FABLE_RETAIL_CDEFSTRINGTABLE','FABLE_RETAIL_DEF_CLASS_BASE']),
}
C['00410ac0']=('CWideString',['fable_string.h'],'F',['FABLE_RETAIL_CDATAINPUTSTREAM','FABLE_RETAIL_CMEMORYDATAINPUTSTREAM','FABLE_RETAIL_CPERSISTTRAITS_CWIDESTRING_BINARYIN'])
BASE=['FABLE_RETAIL_CPERSISTCONTEXT','FABLE_RETAIL_CDATAOUTPUTSTREAM']
def src(a): return glob.glob(W+'*/*/*_%s.cpp'%a)[0]
def gen(a):
    T,hd,tr,df=C[a]; t=open(src(a)).read(); L=t.split('\n')
    com=[]; prag=[]
    for x in L:
        if x.startswith('#pragma optimize'): prag.append(x)
        elif x.startswith('//'): com.append(x)
        elif x.strip(): break
    b=t[t.index('template <class T>\nvoid CPersistContext::Transfer('):]
    b=re.sub(r'case (\d):',lambda m:'case MODE_%s:'%['LOAD_TEXT','SAVE_TEXT','LOAD_BINARY','SAVE_BINARY','CLEAR'][int(m[1])],b)
    b=b.replace('*LoadStream','*PLoadStream').replace('(LoadStream','(PLoadStream').replace(' SaveStream->',' PSaveStream->')
    b=b.replace('TransferBinaryIn(PLoadStream, &value)','TransferBinaryIn(*PLoadStream, value)').replace('TransferBinaryIn(PLoadStream, value)','TransferBinaryIn(*PLoadStream, value)')
    b=re.sub(r'template void CPersistContext::Transfer<[^;]*;','template void CPersistContext::Transfer<%s>(const char* name, %s& value, const %s& defaultValue);'%(T,T,T),b)
    if a=='005cc1e8': b=b.replace('WriteSLONG(value.Index)','WriteSLONG(value)')
    if a in('004b8d70','007b45a0'): b=b.replace('    case MODE_LOAD_BINARY:\n        CPersistTraits<T>().TransferBinaryIn(*PLoadStream, value);\n        break;\n','    case MODE_LOAD_BINARY: {\n        CPersistTraits<T> traits;\n        traits.TransferBinaryIn(*PLoadStream, value);\n        break;\n    }\n')
    d=(NS if NS==df else [])+BASE+(['FABLE_RETAIL_CPERSISTTRAITS'] if tr[0] in 'F' or tr=='T' else [])+(['FABLE_RETAIL_CPERSISTTRAITS_DEFAULTVAL_COPYINIT'] if '::' in T else [])+[x for x in df if x not in NS]
    if T=='CCharString': b=b.replace('PSaveStream->WriteNullTerminatedString','PSaveStream->WriteNullTerminatedString')
    inc=[]
    if 'FABLE_RETAIL_CMEMORYDATAINPUTSTREAM' in d: inc.append('engine/CMemoryDataInputStream.h')
    if T=='CFaction': inc.append('engine/CFaction.h')
    inc+=['engine/CDataOutputStream.h']+(['engine/CRGBColour.h'] if T=='CRGBColour' else [])+(['engine/C2DVector.h'] if T=='C2DVector' else [])+['engine/CPersistContext.h','engine/CPersistTraits.h','engine/CPersistContext_TransferableComponent.h']+hd
    inc=list(dict.fromkeys(inc))
    out='\n'.join(com)+'\n'+(''.join(p+'\n' for p in prag) if a not in('004859ad','005cc1e8') else '')+''.join('#define %s\n'%x for x in d)+''.join('#include "%s"\n'%x for x in inc)+(''.join(p+'\n' for p in prag) if a in('004859ad','005cc1e8') else '')+'\n'+b
    open(R+'e/%s.cpp'%a,'w').write(out)
for a in (sys.argv[1:] or C): gen(a)
