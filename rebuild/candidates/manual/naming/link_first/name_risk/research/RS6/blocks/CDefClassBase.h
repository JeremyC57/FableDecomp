// engine/CDefClassBase.h: goes in at the end of the class body; nothing changes for a file that does not define the macro
// class CDefClassBase
#ifdef FABLE_RETAIL_CDEFCLASSBASE_ASSIGN_DECL
public:
    CDefClassBase& operator=(CDefClassBase const&);
#endif
