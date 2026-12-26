"""E4_CALLS_2: header texts, each behind its own new switch"""
import os,sys,subprocess; sys.path.insert(0,os.environ['L']+'/tools'); from edlib import *
def freshp(p): open(p,'wb').write(subprocess.run(['git','show',os.environ.get('BASE','HEAD')+':'+p],capture_output=True,check=True).stdout)
p='rebuild/include/engine/CEngineInternalPrimitiveBase.h'; freshp(p)
edf(p,'''#ifdef FABLE_RETAIL_DEBUG_BONE_PASS29
private:
#endif
 static CEngineInterpolationInfo CurrentInterpolationInfo;                    // 0x0143B8E0
#ifdef FABLE_RETAIL_DEBUG_BONE_PASS29
public:
#endif
''','''#ifdef FABLE_RETAIL_DEBUG_BONE_PASS29
private:
#endif
#ifdef FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_CURRENTINTERPOLATE_PRIVATE
    // Opt-in (kit E4_CALLS_2): private, as in ?CurrentInterpolationInfo@CEngineInternalPrimitiveBase@@0VCEngineInterpolationInfo@@A.
private:
#endif
 static CEngineInterpolationInfo CurrentInterpolationInfo;                    // 0x0143B8E0
#ifdef FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_CURRENTINTERPOLATE_PRIVATE
public:
#endif
#ifdef FABLE_RETAIL_DEBUG_BONE_PASS29
public:
#endif
''')
edf(p,'''    static CEngineInterpolationInfo CurrentInterpolationInfo;   // 0x0143B8E0
#endif
''','''#ifdef FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_CURRENTINTERPOLATE_PRIVATE
private:                                                        // kit E4_CALLS_2: private, as in ?CurrentInterpolationInfo@CEngineInternalPrimitiveBase@@0VCEngineInterpolationInfo@@A
#endif
    static CEngineInterpolationInfo CurrentInterpolationInfo;   // 0x0143B8E0
#ifdef FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_CURRENTINTERPOLATE_PRIVATE
public:
#endif
#endif
''')
edf(p,'''    static void FABLE_FASTCALL SetCurrentInterpolateInfo(const CEngineInterpolationInfo& info);
''','''#ifdef FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_SETCURRENTINTERPOLATEINFO_INLINE
    // Opt-in (kit E4_CALLS_2, rows 0x00B31D10 0x00B32660): the body in the class. FableWin.pdb has it in Engine_Primitive_Renderer.obj, not in the class's own object.
    static void FABLE_FASTCALL SetCurrentInterpolateInfo(const CEngineInterpolationInfo& info) { CurrentInterpolationInfo = info; }
#else
    static void FABLE_FASTCALL SetCurrentInterpolateInfo(const CEngineInterpolationInfo& info);
#endif
''')
