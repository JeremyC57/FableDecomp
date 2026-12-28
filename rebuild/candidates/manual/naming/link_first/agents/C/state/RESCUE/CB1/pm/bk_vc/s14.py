import io,contextlib,itertools
import sw; from sw import *
U=open(D+'src/00aca830.cpp').read(); S8=open(D+'src/00ac8c80.cpp').read()
P='FABLE_RETAIL_C3DVECTOR_'; G='FABLE_RETAIL_GFFASTONEOVERSQRT_'
exec('''def both(name,src):\n'''+open('s4.py').read().split('def both(name,src):\n')[1].split("if __name__")[0])
C='#include <new>\n'; IA='#define FABLE_RETAIL_CARRAY_INDEX_ASSERT\n'; assert C in U
AT='#define FABLE_RETAIL_CARRAY_ORIGINAL_AT_VECTOR_INDEX_PASS22\n'; assert AT in U
six=re.compile(r'(    FABLE_RETAIL_ASSERT\([^\n]*\n)+')
no6=lambda s:six.sub('',s)
only=lambda n:(lambda s:six.sub(lambda m:''.join(m[0].splitlines(True)[:n]),s))
ia=lambda s:s.replace(C,IA+C,1)
if __name__=='__main__':
    print(U.count('.At('))
    vs=[('U',U),('Uia',ia(U)),('Uia_no6',ia(no6(U)))]+[('Uia_%d'%n,ia(only(n)(U))) for n in range(1,6)]
    with ThreadPoolExecutor(3) as ex:
        for r in ex.map(lambda v:both(*v),vs): print(r[0],*[x for x in r[1:] if ' no ' not in x],sep=' | ')
