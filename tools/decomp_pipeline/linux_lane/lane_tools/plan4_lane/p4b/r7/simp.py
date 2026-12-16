import re
def simp(d):
    d = re.sub(r"class std::allocator<[^<>]*(?:<[^<>]*(?:<[^<>]*>[^<>]*)*>[^<>]*)*>", "A", d)
    d = re.sub(r"struct std::less<[^<>]*(?:<[^<>]*>[^<>]*)*>", "L", d)
    d = re.sub(r"struct std::_Select1st<[^<>]*(?:<[^<>]*(?:<[^<>]*>[^<>]*)*>[^<>]*)*>", "S1", d)
    d = re.sub(r"struct std::_Identity<[^<>]*(?:<[^<>]*>[^<>]*)*>", "Id", d)
    d = d.replace("struct std::","").replace("class std::","").replace("std::","").replace("class ","").replace("struct ","").replace("__thiscall ","")
    return d
