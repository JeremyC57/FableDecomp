# text29.py: preprocessed text (gcc cpp, the options of equiv_check.py) of the row files and tests 0x00C20720-0x00C21A50, from the tree before and after the kit, both read at one and the same path
import os,glob,subprocess,hashlib
S=os.environ['S'];X=os.environ['L']+'/v12/kb2'; C=X+'/cur29'; R=[]
rows=sorted(a for a in open(X+'/diff_all.rows').read().split() if '00c20720'<=a<='00c21a50')
for a in rows:
    for kind in('src/compiled','tests'):
        o=[]
        for v in('base','new'):
            if os.path.lexists(C): os.remove(C)
            os.symlink(X+'/'+v,C); f=glob.glob(C+'/rebuild/'+kind+'/*/*/*_%s*.cpp'%a)
            assert len(f)==1,(a,f)
            r=subprocess.run(['cpp','-P','-fno-diagnostics-show-caret','-nostdinc','-undef','-D_MSC_VER=1310','-D_M_IX86=600','-D_WIN32','-x','c++','-I',C+'/rebuild/include','-I',S+'/stubinc_equiv',f[0]],capture_output=True)
            assert b'error' not in r.stderr and len(r.stdout)>100,(a,kind,r.stderr[:300]); o.append(r.stdout)
        R.append('%s\t%s\t%s\t%d bytes\t%s'%(a,kind.split('/')[0],'SAME' if o[0]==o[1] else 'DIFFERS',len(o[0]),hashlib.sha1(o[0]).hexdigest()))
R.append('rows %d, texts %d, same %d, different %d'%(len(rows),len(R),sum('\tSAME' in r for r in R),sum('\tDIFFERS' in r for r in R)))
open(X+'/text29.txt','w').write('\n'.join(R)+'\n'); print(R[-1]); os.remove(C)
