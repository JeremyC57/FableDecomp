# gen_rm.py : P4A_E3A CReactionMatch rows, the `...Retail` local polymorphic model replaced by the class's header (CLASS opt-in)
import re,glob,os,sys
S=os.environ['S']; W=os.environ['W']; OUT=S+'/p4a/e3/new'
ROWS={
 '006feb50':('CReactionMatch_SecondaryAxisMRShifted','TransferBinaryOut','?TransferBinaryOut@CReactionMatch_SecondaryAxisMRShifted@@UBEXAAVCDataOutputStream@@@Z','?TransferBinaryOut@CReactionMatch_SecondaryAxisMRShiftedRetail@@QBEXAAVCDataOutputStream@@@Z','slot 4 of 0x0125B6E8'),
 '006febc0':('CReactionMatch_SecondaryAxisCentredMRShifted','TransferBinaryOut','?TransferBinaryOut@CReactionMatch_SecondaryAxisCentredMRShifted@@UBEXAAVCDataOutputStream@@@Z','?TransferBinaryOut@CReactionMatch_SecondaryAxisCentredMRShiftedRetail@@QBEXAAVCDataOutputStream@@@Z','slot 4 of 0x0125B700'),
 '006fec30':('CReactionMatch_AsymmetricPyramid','TransferBinaryOut','?TransferBinaryOut@CReactionMatch_AsymmetricPyramid@@UBEXAAVCDataOutputStream@@@Z','?TransferBinaryOut@CReactionMatch_AsymmetricPyramidRetail@@QBEXAAVCDataOutputStream@@@Z','slot 4 of 0x0125B718'),
 '00700180':('CReactionMatch_SecondaryAxisMRShifted','Match','?Match@CReactionMatch_SecondaryAxisMRShifted@@UAEMABVCOpinionSet@@@Z','?Match@CReactionMatch_SecondaryAxisMRShiftedRetail@@QAEMABVCOpinionSet@@@Z','slot 1 of 0x0125B6E8'),
 '00700200':('CReactionMatch_SecondaryAxisCentredMRShifted','Match','?Match@CReactionMatch_SecondaryAxisCentredMRShifted@@UAEMABVCOpinionSet@@@Z','?Match@CReactionMatch_SecondaryAxisCentredMRShiftedRetail@@QAEMABVCOpinionSet@@@Z','slot 1 of 0x0125B700'),
 '007002a0':('CReactionMatch_AsymmetricPyramid','Match','?Match@CReactionMatch_AsymmetricPyramid@@UAEMABVCOpinionSet@@@Z','?Match@CReactionMatch_AsymmetricPyramidRetail@@QAEMABVCOpinionSet@@@Z','slot 1 of 0x0125B718'),
}
for a,(cls,meth,new,old,slot) in ROWS.items():
    f=glob.glob(f'{W}/rebuild/src/compiled/00/{a[2:4]}/*_{a}.cpp')[0]
    t=open(f).read()
    t=re.sub(r'\nstruct '+cls+r'Retail \{.*?\n\};\nFABLE_STATIC_ASSERT\(sizeof\('+cls+r'Retail\) == sizeof\('+cls+r'\)\);\n','\n',t,flags=re.S)
    t=t.replace(cls+'Retail::',cls+'::')
    assert 'Retail' not in t.split('// Leaf')[1], (a, 'Retail left')
    t=t.replace(f'// Leaf: {meth}@{cls}\n', f'// Leaf: {new}\n')
    mac='FABLE_RETAIL_'+cls.upper().replace('_','_')+'_CLASS'
    mac='FABLE_RETAIL_'+cls.upper()+'_CLASS'
    inc=f'#include "engine/{cls}.h"'
    assert t.count(inc)==1
    note=(f'// Naming (P4A_E3A, E3 pilot): the self moves onto the RTTI class: {new} ({slot}; retail RTTI .?AV{cls}@@; Ego_r +\n'
          f'//   FableWin name sets), the virtual of engine/{cls}.h under {mac} (was the row-local polymorphic model\n'
          f'//   {cls}Retail, self {old}). Same layout and member names; the body is unchanged.\n')
    t=t.replace(inc, note+'#define '+mac+'\n'+inc)
    open(f'{OUT}/{os.path.basename(f)}','w').write(t)
    print(a, os.path.basename(f))
