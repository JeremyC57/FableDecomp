// Leaf: ??RCMessageEventFilter_HasExtraData@@QBE_NABVCMessageEvent@@@Z
struct E { char pad[0x3c]; int f3c; };
class CMessageEvent;
struct CMessageEventFilter_HasExtraData { int f0; bool operator()(CMessageEvent const&) const; };
bool CMessageEventFilter_HasExtraData::operator()(CMessageEvent const& e) const{ int d = ((E*)&e)->f3c - this->f0; return d == 0; }