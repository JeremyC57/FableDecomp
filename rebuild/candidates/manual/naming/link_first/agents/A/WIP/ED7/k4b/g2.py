from sw import run,ALL; from pdbtext import HEAD,body
S=ALL+['CGRAPHICINFO_GETBANK_PRIVATE','STLP_DESTROY_FASTCALL']
def go(n,t): print(n,'|',run(S,'gr',HEAD+t)[:60],flush=True)
b=body(bl=1,rh=2,ti=0,bi=1,im=1,cr=0,cg=1); k='    std::pair<long, long> key(morph.OriginalTextureIndex, morph.MorphID);\n'; s='GFIntToCharString(key.first) + "-" + GFIntToCharString(key.second)'; assert k in b and s in b
go('symbol from morph',b.replace(s,'GFIntToCharString(morph.OriginalTextureIndex) + "-" + GFIntToCharString(morph.MorphID)'))
go('symbol first from morph',b.replace(s,'GFIntToCharString(morph.OriginalTextureIndex) + "-" + GFIntToCharString(key.second)'))
go('symbol second from morph',b.replace(s,'GFIntToCharString(key.first) + "-" + GFIntToCharString(morph.MorphID)'))
go('key = make_pair',b.replace(k,'    std::pair<long, long> key = std::pair<long, long>(morph.OriginalTextureIndex, morph.MorphID);\n'))
go('const key',b.replace(k,'    const std::pair<long, long> key(morph.OriginalTextureIndex, morph.MorphID);\n'))
c=body(bl=1,rh=2,ti=2,bi=0,im=1,cr=0,cg=1)
go('!cache.BankFileIndex',c.replace('if (cache.BankFileIndex == 0)','if (!cache.BankFileIndex)'))
go('const long texture_index',body(bl=1,rh=2,ti=2,bi=1,im=1,cr=0,cg=1))
