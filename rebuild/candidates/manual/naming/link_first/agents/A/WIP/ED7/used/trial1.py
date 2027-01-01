"""trial of the class A kit C_TYPEFLAGS_1: changed copies of 8 rows in L/w/used/trial (nothing in the tree), compiled there"""
import sys,os,glob,re; sys.argv=sys.argv[:1]; sys.path.insert(0,os.environ['KEEP']); from lib7 import *
ST=L7+'w/used/trial/'; D={'007f5ae0':['PHYSICAL'],'007f67c0':['AICREATURE'],'007f68b0':['AICREATURE'],'008dcb60':['AICREATURE','SEARCHTOOLS_ALLTHINGSBODY_TYPEMASK'],'00914650':['CREATUREBASE'],'00947eb0':['OBJECT'],'00959800':['OBJECT','DEADCREATURE'],'0075e4c0':[]}
if os.environ.get('ONLY'): D={a:f for a,f in D.items() if a in os.environ['ONLY']}
for a,F in D.items():
    p=glob.glob(W+'rebuild/src/compiled/*/*/*_%s.cpp'%a)[0]; t=open(p,newline='').read(); nl='\r\n' if '\r\n' in t else '\n'
    if F: m=re.search(r'^#define FABLE_RETAIL_CTHING(SEARCHTOOLS)?\s*$',t,re.M); t=t[:m.start()]+''.join('#define FABLE_RETAIL_CTHING%s%s%s'%(x,'' if 'MASK' in x else '_STATTYPEFLAGS',nl) for x in F)+t[m.start():]
    else:
        o='        PSaveStream->Write3DVector(value);'+nl+'        break;'+nl; assert t.count(o)==1
        t=t.replace(o,o+nl.join(['    case MODE_LOAD_BINARY: {','        CPersistTraits<C3DVector> traits;','        traits.TransferBinaryIn(*PLoadStream, value);','        break;','    }',''])) 
    if not F: t=t.replace('#define FABLE_RETAIL_CPERSISTTRAITS'+nl,'#define FABLE_RETAIL_CPERSISTTRAITS'+nl+'#define FABLE_RETAIL_CPERSISTTRAITS_C3DVECTOR_BINARYIN'+nl+'#define FABLE_RETAIL_CDATAINPUTSTREAM'+nl+'#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM'+nl,1)
    q=ST+p[len(W):]; os.makedirs(os.path.dirname(q),exist_ok=True); open(q,'w',newline='').write(t)
print(comp(ST,list(D),L7+'w/used/trialobj'))
