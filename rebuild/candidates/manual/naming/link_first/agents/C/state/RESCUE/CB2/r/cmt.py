import re
E='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_IPTR_2/e/%s.cpp'
def ed(a,f):
    p=E%a; t=open(p,encoding='latin-1').read().split('\n'); t=f(t); t=[l for l in t if '---- shared AI state-group model' not in l]
    open(p,'w',encoding='latin-1').write('\n'.join(t))
def cut(t,a,b,new=[]): return t[:a-1]+new+t[b:]
ed('00962c10',lambda t:cut(cut(t,13,14,['// Shape: GetSubDef<CCreatureDef> keeps its own size-optimised out-of-line body in this object (engine/CDefClassBase_GetSubDef.h), so VC7.1',
 '// keeps the def in a register; its destructor releases it.']),5,6,['// sub-def of one of two creature groups (CCreatureDef::CreatureGroup 0x10000 / 0x8000); latch the enemy and flip a coin (> 50 of','// 100) for the direction of the circling (GoClockwise).']))
ed('00963640',lambda t:cut(t,16,25,['// Shape: GetSubDef<CCreatureDef> keeps its own size-optimised out-of-line body in this object (engine/CDefClassBase_GetSubDef.h), so VC7.1',
 '//          keeps the def in a register; the name and filter are named locals in a block and the NEGATED search result is the bool',
 '//          kept in bl across both destructors (`neg ; sbb ; inc`); the target is a ternary `missing ? enemy : centre`.']))
ed('0097b900',lambda t:cut(t,15,20,['// Shape: the arena search\'s out-pointer is initialised to 0 and the name is a named CCharString in a block (the filter',
 '//          is a temporary copied from it); the body of GetPFirstThing is visible (engine/CThingSearchTools.h).']))
ed('0094dac0',lambda t:cut(cut(t,15,17),11,13,['// Shape: the XY delta is a C2DVector and its length is kept on the FPU (`fld st(0) ; fmul st(1)`, fsqrt) against',
 '// TROLL_MAX_THROWING_DISTANCE (+0x24).']))
ed('0096c2e0',lambda t:cut(t,13,19,['// Shape: the first target pointer is a named local in its own block (with an unnamed temporary VC7.1 merges the two exits that latch the',
 '//          target); VC7.1 itself leaves its constructor out of line there (0x00668B60) and expands the others.']))
ed('00911630',lambda t:t)
