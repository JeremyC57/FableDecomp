struct HKEY__;
struct CRegistryKey { char pad[0x4]; unsigned long f; void Attach(HKEY__* v); };
// Leaf: ?Attach@CRegistryKey@@QAEXPAUHKEY__@@@Z
void CRegistryKey::Attach(HKEY__* v){ this->f = (unsigned long)v; }