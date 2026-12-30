"""newtext.py: new texts written whole. R(row, comment lines, code): '// Leaf:' (name wanted, else HEAD's own name) + comments + code -> w/C_ONE_08"""
from rel import *
st='w/C_ONE_08/'
def R(a,com,code,leaf=None):
    w=leaf or (D.get(a,{}).get('right')) or P[a+'#self']; p=st+src(a); fl=re.search(r'(?m)^// Flags:[^\r\n]*',text(W+src(a)))
    ls=com.strip().split('\n'); o='// '+ls[0]+'\n// Leaf: '+w+'\n'+''.join('// '+l+'\n' for l in ls[1:])+((fl[0]+'\n') if fl else '')
    os.makedirs(os.path.dirname(p),exist_ok=True); open(p,'w',encoding='latin1',newline='').write(o+code.strip('\n')+'\n')
