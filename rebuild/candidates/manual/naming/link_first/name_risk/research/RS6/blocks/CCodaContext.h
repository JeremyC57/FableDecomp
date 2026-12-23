// engine/CCodaContext.h: goes in at the end of the class body; nothing changes for a file that does not define the macro
// class CCodaObjectList
#ifdef FABLE_RETAIL_CCODAOBJECTLIST_ADD_DECL
public:
    void Add(CCodaObject*);
#endif
// class CCodaObjectList
#ifdef FABLE_RETAIL_CCODAOBJECTLIST_GETFREE_DECL
public:
    CCodaObject* GetFree() const;
#endif
// class CCodaObjectList
#ifdef FABLE_RETAIL_CCODAOBJECTLIST_REMOVEFREE_DECL
public:
    void RemoveFree();
#endif
