import re
D='SCRATCH/lanes/CD2/n2/'
H={'00c2d260':['CInstanceManager'],'00c2d420':['CInstanceManager'],'00c2d520':['CInstanceManager'],'00c2d5e0':['CInstanceManager'],'00c38510':['CSoundAtmos'],'00c38830':['CInstance'],'00c38840':['CInstance'],'00c38a20':['CInstance'],'00c38cd0':['CInstance'],'00c3a8f0':['CInstance'],'00c46f40':['CSoundAtmos','CAmbientSource']}
for r,h in H.items():
    t=open(D+f'src/{r}.cpp').read()
    t=re.sub(r'(?ms)^(struct|class) (CInstance|CInstanceManager|SThemeRequest|CInterpolatedFloat|CSoundAtmosChannel|CAmbientSource|CScaleOwner|CASyncDecoder|CRampedParam)\s*\{.*?^\};[^\n]*\n','',t)
    t=re.sub(r'(?m)^(struct|class) CInterpolatedFloat \{[^\n]*\};[^\n]*\n','',t)
    t=re.sub(r'(?m)^(#include "libpk/(PKCWideString|CASyncDecoder)\.h")','// \\1',t); t=re.sub(r'(?m)^#define FABLE_RETAIL_PKCWIDESTRING_LIFETIME\n','',t)
    i=re.search(r'(?m)^(?!//)',t).start(); open(D+f'hc/{r}.cpp','w').write(t[:i]+''.join(f'#include "libpk/{x}.h"\n' for x in h)+t[i:])
