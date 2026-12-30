import glob,re
for r in open('rows.txt').read().split():
    f=glob.glob(f'st.orig/rebuild/tests/00/*/*{r}*')+glob.glob(f'../tree/rebuild/tests/00/{r[2:4]}/*{r}*'); x=open(f[0],errors='replace').read() if f else ''
    print(r,len(x),len(re.findall('include.*src',x)),'st' if f and f[0].startswith('st') else 'HEAD',f[0].split('/')[-1] if f else '')
