#include "utils.h"

// #define ASOC_NAME ...
// #define ASOC_VALUE_TYPE ...
// #define ASOC_VALUE_NULLV ...
// #define ASOC_VALUE_FREEFUN ... (any/undefined) [-]
// #define ASOC_KEY_TYPE ...
// #define ASOC_KEY_NULLV ...
// #define ASOC_KEY_FREEFUN ... [-]
// #define ASOC_KEY_HASHFUN ... [-]
// #define ASOC_KEY_EQLSFUN ... [-]
// #define ASOC_KEY_COPYFUN ... [-]
// #define ASOC_TYPEDEFS ... (true/undefined)
// #define ASOC_VALUE_BEFORE_KEY ... (true/undefined)
// #define ASOC_ONLY_2_POW_CAPACITY ... (true/undefined) [-]
// #define ASOC_PREPARE_ELEMENT_IN_BUCKET ... (true/undefined) [-]
// #include "gasoc.h"
// #undef ASOC_NAME
// #undef ASOC_VALUE_TYPE
// #undef ASOC_VALUE_NULLV
// #undef ASOC_VALUE_FREEFUN [-]
// #undef ASOC_KEY_TYPE
// #undef ASOC_KEY_NULLV
// #undef ASOC_KEY_FREEFUN [-]
// #undef ASOC_KEY_HASHFUN [-]
// #undef ASOC_KEY_EQLSFUN [-]
// #undef ASOC_KEY_COPYFUN [-]
// #undef ASOC_TYPEDEFS
// #undef ASOC_VALUE_BEFORE_KEY
// #undef ASOC_ONLY_2_POW_CAPACITY [-]
// #undef ASOC_PREPARE_ELEMENT_IN_BUCKET [-]

// logic for generate names for structs
#define ASOC_BUCKET CONCAT(ASOC_NAME, bucket)
#define ASOC_ELEMENT CONCAT(ASOC_NAME, element)
#define ASOC_FUNCTION(fun) _FUNCTION(ASOC_NAME, fun)


#if ASOC_TYPEDEFS
  typedef struct ASOC_NAME ASOC_NAME;
#endif


struct ASOC_ELEMENT {
  #if ASOC_VALUE_BEFORE_KEY
    ASOC_VALUE_TYPE value;
    ASOC_KEY_TYPE key;
  #else
    ASOC_KEY_TYPE key;
    ASOC_VALUE_TYPE value;
  #endif
};

// BUCKET
  #define NAME ASOC_BUCKET
  #define TYPE struct ASOC_ELEMENT
  #define NULLV ((ASOC_ELEMENT) { \
    key: ASOC_KEY_NULLV, \
    value: ASOC_VALUE_NULLV, \
  })
  #undef FREEFUN
  #if ASOC_TYPEDEFS
    #define TYPEDEFS ASOC_TYPEDEFS
  #else
    #undef TYPEDEFS
  #endif
  #include "glist.h"
  #undef NAME
  #undef TYPE
  #undef NULLV
  #if ASOC_TYPEDEFS
    #undef TYPEDEFS
  #endif
//


// gasoc
struct ASOC_NAME {
  size_t size;
  size_t capacity;
  struct ASOC_BUCKET* array;
};

void ASOC_FUNCTION(init)(struct ASOC_NAME* asoc, size_t capacity);
void ASOC_FUNCTION(setCapacity)(struct ASOC_NAME* asoc, size_t capacity);
MUT_WEAK(struct ASOC_BUCKET*) ASOC_FUNCTION(getBucketByHash)(struct ASOC_NAME* asoc, int hash);
MUT_WEAK(struct ASOC_BUCKET*) ASOC_FUNCTION(getBucket)(struct ASOC_NAME* asoc, BORROW(ASOC_KEY_TYPE) key);
type_errno(MUT_BORROW(struct ASOC_ELEMENT*)) ASOC_FUNCTION(getElement)(struct ASOC_NAME* asoc, BORROW(ASOC_KEY_TYPE) key);
type_errno(MUT_BORROW(ASOC_VALUE_TYPE)) ASOC_FUNCTION(get)(struct ASOC_NAME* asoc, BORROW(ASOC_KEY_TYPE) key);
bool ASOC_FUNCTION(containsBucketByHash)(struct ASOC_NAME* asoc, int hash);
bool ASOC_FUNCTION(containsBucket)(struct ASOC_NAME* asoc, BORROW(ASOC_KEY_TYPE) key);
bool ASOC_FUNCTION(contains)(struct ASOC_NAME* asoc, BORROW(ASOC_KEY_TYPE) key);
type_errno(OWNER(ASOC_VALUE_TYPE)) ASOC_FUNCTION(set)(struct ASOC_NAME* asoc, ASOC_KEY_TYPE const key, OWNER(ASOC_VALUE_TYPE) value);
type_errno(OWNER(ASOC_VALUE_TYPE)) ASOC_FUNCTION(setByOwnKey)(struct ASOC_NAME* asoc, OWNER(ASOC_KEY_TYPE) key, OWNER(ASOC_VALUE_TYPE) value);
type_errno(OWNER(ASOC_VALUE_TYPE)) ASOC_FUNCTION(remove)(struct ASOC_NAME* asoc, ASOC_KEY_TYPE const key);
void_errno ASOC_FUNCTION(removeAndFree)(struct ASOC_NAME* asoc, ASOC_KEY_TYPE const key);
void ASOC_FUNCTION(freeElements)(struct ASOC_NAME* asoc);
void ASOC_FUNCTION(free)(struct ASOC_NAME* asoc);
void ASOC_FUNCTION(delete)(struct ASOC_NAME* asoc);

#undef ASOC_BUCKET
#undef ASOC_ELEMENT
#undef ASOC_FUNCTION
