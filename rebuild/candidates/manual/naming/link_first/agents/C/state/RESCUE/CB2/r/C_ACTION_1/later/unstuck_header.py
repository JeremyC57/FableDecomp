for _d in ('handinc','inc'):
    _f=A+_d+'/engine/CCreatureAction_BanditKingUnstuck.h'; _x=open(W+'include/engine/CCreatureAction_BanditKingUnstuck.h' if _d=='handinc' else O+'CCreatureAction_BanditKingUnstuck.h',encoding='latin-1',newline='').read()
    _i=_x.index('#ifdef FABLE_RETAIL_CCREATUREACTION_BANDITKINGUNSTUCK_VIRTUAL_MODEL'); _p='#pragma pack(push, 1)\n'; _j=_x.index(_p,_i)+len(_p)
    _x=_x[:_j]+'#ifdef FABLE_RETAIL_CCREATUREACTION_BANDITKINGUNSTUCK_NATURAL    // off by default (account C, 2026-12-25): natural alignment, no named tail bytes; Clone 0x008C98E0 copies the two members only\n#pragma pack(4)\n#endif\n'+_x[_j:]
    _q='    unsigned char _pad_0x116[0x2];'; _k=_x.index(_q,_j); _e=_x.index('\n',_k)+1
    _x=_x[:_k]+'#ifndef FABLE_RETAIL_CCREATUREACTION_BANDITKINGUNSTUCK_NATURAL\n'+_x[_k:_e]+'#endif\n'+_x[_e:]
    import re as _re; _m=_re.search(r'[^\n]*offsetof\([^\n]*_pad_0x116\)[^\n]*\n',_x[_k:]); _s=_k+_m.start(); _x=_x[:_s]+'#ifndef FABLE_RETAIL_CCREATUREACTION_BANDITKINGUNSTUCK_NATURAL\n'+_m.group(0)+'#endif\n'+_x[_k+_m.end():]
    open(_f,'w',encoding='latin-1',newline='').write(_x)
