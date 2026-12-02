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
// #define ASOC_TYPEDEFS ... (true/false)
// #define ASOC_VALUE_BEFORE_KEY ... (true/false)
// #define ASOC_ONLY_2_POW_CAPACITY ... (true/false) [-]
// #define ASOC_PREPARE_ELEMENT_IN_BUCKET ... (true/false) [-]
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
#define ASOC_BUCKET_HEAD CONCAT(ASOC_NAME, bucket_head)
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

struct ASOC_BUCKET_HEAD /* extends ASOC_BUCKET */ {
  nullable struct ASOC_BUCKET* next;
  struct ASOC_ELEMENT element;
  bool active;
};
struct ASOC_BUCKET {
  nullable struct ASOC_BUCKET* next;
  struct ASOC_ELEMENT element;
};

// gasoc
struct ASOC_NAME {
  size_t size;
  size_t capacity;
  struct ASOC_BUCKET_HEAD* array;
};

void ASOC_FUNCTION(init)(struct ASOC_NAME* asoc, size_t capacity);
void ASOC_FUNCTION(setCapacity)(struct ASOC_NAME* asoc, size_t capacity);
struct ASOC_BUCKET_HEAD* ASOC_FUNCTION(getBucketByHash)(struct ASOC_NAME* asoc, int hash);
struct ASOC_BUCKET_HEAD* ASOC_FUNCTION(getBucket)(struct ASOC_NAME* asoc, const ASOC_KEY_TYPE key);
type_errno(struct ASOC_ELEMENT*) ASOC_FUNCTION(getElement)(struct ASOC_NAME* asoc, const ASOC_KEY_TYPE key);
type_errno(ASOC_VALUE_TYPE) ASOC_FUNCTION(get)(struct ASOC_NAME* asoc, const ASOC_KEY_TYPE key);
bool ASOC_FUNCTION(containsBucketByHash)(struct ASOC_NAME* asoc, int hash);
bool ASOC_FUNCTION(containsBucket)(struct ASOC_NAME* asoc, const ASOC_KEY_TYPE key);
bool ASOC_FUNCTION(contains)(struct ASOC_NAME* asoc, const ASOC_KEY_TYPE key);
type_errno(owner ASOC_VALUE_TYPE) ASOC_FUNCTION(set)(struct ASOC_NAME* asoc, const ASOC_KEY_TYPE key, owner ASOC_VALUE_TYPE value);
type_errno(owner ASOC_VALUE_TYPE) ASOC_FUNCTION(setByOwnKey)(struct ASOC_NAME* asoc, owner ASOC_KEY_TYPE key, owner ASOC_VALUE_TYPE value);
type_errno(owner ASOC_VALUE_TYPE) ASOC_FUNCTION(remove)(struct ASOC_NAME* asoc, const ASOC_KEY_TYPE key);
void_errno ASOC_FUNCTION(removeAndFree)(struct ASOC_NAME* asoc, const ASOC_KEY_TYPE key);
void ASOC_FUNCTION(freeElements)(struct ASOC_NAME* asoc);
void ASOC_FUNCTION(free)(freeowner struct ASOC_NAME* asoc);
void ASOC_FUNCTION(delete)(freeowner struct ASOC_NAME* asoc);

#undef ASOC_BUCKET
#undef ASOC_ELEMENT
#undef ASOC_FUNCTION

#ifndef ASOC_BUCKET_foreach
  #define ASOC_BUCKET_foreach(ASOC_NAME, variable, iterable) for ( \
    nullable struct CONCAT(ASOC_NAME, bucket)* _currBucket = (struct CONCAT(ASOC_NAME, bucket)*) (iterable); \
    _currBucket != null && ((variable = &_currBucket->element), 1); \
    _currBucket = _currBucket->next)
#endif
// struct ASOC_ELEMENT* element; foreach(ASOC_BUCKET, element, bucket) { ... }
#ifndef ASOC_BUCKET_withCurr_foreach
  #define ASOC_BUCKET_withCurr_foreach(ASOC_NAME, variable, iterable, currBucket) for ( \
    currBucket = (struct CONCAT(ASOC_NAME, bucket)*) (iterable); \
    currBucket != null && ((variable = &currBucket->element), 1); \
    currBucket = currBucket->next)
#endif

#ifndef ASOC_BUCKET_HEAD_foreach
  #define ASOC_BUCKET_HEAD_foreach(ASOC_NAME, variable, iterable) \
    if (iterable->active) ASOC_BUCKET_foreach(ASOC_NAME, variable, iterable)
#endif
// struct ASOC_ELEMENT* element; foreach(ASOC_BUCKET, element, bucket) { ... }
#ifndef ASOC_BUCKET_HEAD_withCurr_foreach
  #define ASOC_BUCKET_HEAD_withCurr_foreach(ASOC_NAME, variable, iterable, currBucket) \
    if (iterable->active) ASOC_BUCKET_withCurr_foreach(ASOC_NAME, variable, iterable, currBucket)
#endif
