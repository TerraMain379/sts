#include "utils.h"
#include "allocator.h"

// #define ASOC_NAME ...
// #define ASOC_VALUE_TYPE ...
// #define ASOC_VALUE_NULLV ...
// #define ASOC_VALUE_FREEFUN ...
// #define ASOC_KEY_TYPE ...
// #define ASOC_KEY_NULLV ... [-]
// #define ASOC_KEY_FREEFUN ...
// #define ASOC_KEY_HASHFUN ...
// #define ASOC_KEY_EQLSFUN ...
// #define ASOC_KEY_COPYFUN ...
// #define ASOC_TYPEDEFS ... (true/void) [-]
// #define ASOC_VALUE_BEFORE_KEY ... (true/void) [-]
// #define ASOC_ONLY_2_POW_CAPACITY ... (true/void)
// #define ASOC_PREPARE_ELEMENT_IN_BUCKET ... (true/void)
// #include "gasoc.h"
// #undef ASOC_NAME
// #undef ASOC_VALUE_TYPE
// #undef ASOC_VALUE_NULLV
// #undef ASOC_VALUE_FREEFUN
// #undef ASOC_KEY_TYPE
// #undef ASOC_KEY_NULLV [-]
// #undef ASOC_KEY_FREEFUN
// #undef ASOC_KEY_COPYFUN
// #undef ASOC_TYPEDEFS [-]
// #undef ASOC_VALUE_BEFORE_KEY [-]
// #undef ASOC_ONLY_2_POW_CAPACITY
// #undef ASOC_PREPARE_ELEMENT_IN_BUCKET

// logic for generate names for structs
#define ASOC_BUCKET CONCAT(ASOC_NAME, bucket)
#define ASOC_ELEMENT CONCAT(ASOC_NAME, element)
#define ASOC_FUNCTION(fun) _FUNCTION(ASOC_NAME, fun)


// BUCKET
  #define NAME ASOC_BUCKET
  #define TYPE struct ASOC_ELEMENT
  #define NULLV ((struct ASOC_ELEMENT) { \
    key: ASOC_KEY_NULLV, \
    value: ASOC_VALUE_NULLV, \
  })
  #undef FREEFUN
  #if ASOC_TYPEDEFS
    #define TYPEDEFS ASOC_TYPEDEFS
  #else
    #undef TYPEDEFS
  #endif
  #include "glist.c.h"
  #undef NAME
  #undef TYPE
  #undef NULLV
  #if ASOC_TYPEDEFS
    #undef TYPEDEFS
  #endif
//


void ASOC_FUNCTION(init)(struct ASOC_NAME* asoc, size_t capacity) {
  asoc->size = 0;
  asoc->capacity = capacity;
  asoc->array = A_xloc(sizeof(struct ASOC_BUCKET) * capacity);
  Utils_memset(asoc->array, 0, sizeof(struct ASOC_BUCKET) * capacity);
}
void ASOC_FUNCTION(setCapacity)(struct ASOC_NAME* asoc, size_t capacity) {
}
MUT_WEAK(struct ASOC_BUCKET*) ASOC_FUNCTION(getBucketByHash)(struct ASOC_NAME* asoc, int hash) {
  #if ASOC_ONLY_2_POW_CAPACITY
    size_t addr = (size_t) hash & (asoc->capacity-1);
  #else
    size_t addr = (size_t) hash % asoc->capacity;
  #endif
  return &asoc->array[addr];
}
MUT_WEAK(struct ASOC_BUCKET*) ASOC_FUNCTION(getBucket)(struct ASOC_NAME* asoc, BORROW(ASOC_KEY_TYPE) key) {
  int hash = ASOC_KEY_HASHFUN(key);
  return ASOC_FUNCTION(getBucketByHash)(asoc, hash);
}
type_errno(MUT_BORROW(struct ASOC_ELEMENT*)) ASOC_FUNCTION(getElement)(struct ASOC_NAME* asoc, BORROW(ASOC_KEY_TYPE) key) {
  struct ASOC_BUCKET* bucket = ASOC_FUNCTION(getBucket)(asoc, key);
  for (size_t i = 0; i < bucket->size; i++) {
    struct ASOC_ELEMENT* element = _FUNCTION(ASOC_BUCKET, get)(bucket, i);
    if (ASOC_KEY_EQLSFUN(key, element->key)) {
      errno = 0; return element;
    }
  }
  errno = 1; return null;
}
type_errno(MUT_BORROW(ASOC_VALUE_TYPE)) ASOC_FUNCTION(get)(struct ASOC_NAME* asoc, BORROW(ASOC_KEY_TYPE) key) {
  struct ASOC_ELEMENT* element = ASOC_FUNCTION(getElement)(asoc, key);
  if (!errno) return element->value;
  else return (ASOC_VALUE_NULLV);
}
bool ASOC_FUNCTION(containsBucketByHash)(struct ASOC_NAME* asoc, int hash) {
  #if ASOC_ONLY_2_POW_CAPACITY
    size_t addr = (size_t) hash & (asoc->capacity-1);
  #else
    size_t addr = (size_t) hash % asoc->capacity;
  #endif
  return asoc->array[addr].size != 0;
}
bool ASOC_FUNCTION(containsBucket)(struct ASOC_NAME* asoc, BORROW(ASOC_KEY_TYPE) key) {
  int hash = ASOC_KEY_HASHFUN(key);
  return ASOC_FUNCTION(containsBucketByHash)(asoc, hash);
}
bool ASOC_FUNCTION(contains)(struct ASOC_NAME* asoc, BORROW(ASOC_KEY_TYPE) key) {
  struct ASOC_ELEMENT* element = ASOC_FUNCTION(getElement)(asoc, key);
  return element != null;
}
type_errno(OWNER(ASOC_VALUE_TYPE)) ASOC_FUNCTION(set)(struct ASOC_NAME* asoc, ASOC_KEY_TYPE const key, OWNER(ASOC_VALUE_TYPE) value) {
  struct ASOC_BUCKET* bucket = ASOC_FUNCTION(getBucket)(asoc, key);
  for (size_t i = 0; i < bucket->size; i++) {
    struct ASOC_ELEMENT* element = _FUNCTION(ASOC_BUCKET, get)(bucket, i);
    if (ASOC_KEY_EQLSFUN(key, element->key)) {
      ASOC_VALUE_TYPE oldValue = element->value;
      element->value = value;
      errno = 0; return oldValue;
    }
  }
  struct ASOC_ELEMENT element = (struct ASOC_ELEMENT) {
    .key = ASOC_KEY_COPYFUN(key),
    .value = value,
  };
  #if ASOC_PREPARE_ELEMENT_IN_BUCKET
    _FUNCTION(ASOC_BUCKET, insert)(bucket, element, 0);
  #else
    _FUNCTION(ASOC_BUCKET, add)(bucket, element);
  #endif
  errno = 1; return (ASOC_VALUE_NULLV);
}
type_errno(OWNER(ASOC_VALUE_TYPE)) ASOC_FUNCTION(setByOwnKey)(struct ASOC_NAME* asoc, OWNER(ASOC_KEY_TYPE) key, OWNER(ASOC_VALUE_TYPE) value) {
  struct ASOC_BUCKET* bucket = ASOC_FUNCTION(getBucket)(asoc, key);
  for (size_t i = 0; i < bucket->size; i++) {
    struct ASOC_ELEMENT* element = _FUNCTION(ASOC_BUCKET, get)(bucket, i);
    if (ASOC_KEY_EQLSFUN(key, element->key)) {
      ASOC_VALUE_TYPE oldValue = element->value;
      element->value = value;
      #ifdef ASOC_KEY_FREEFUN
        ASOC_KEY_FREEFUN(key);
      #endif
      errno = 0; return oldValue;
    }
  }
  struct ASOC_ELEMENT element = (struct ASOC_ELEMENT) {
    .key = key,
    .value = value,
  };
  #if ASOC_PREPARE_ELEMENT_IN_BUCKET
    _FUNCTION(ASOC_BUCKET, insert)(bucket, element, 0);
  #else
    _FUNCTION(ASOC_BUCKET, add)(bucket, element);
  #endif
  errno = 1; return (ASOC_VALUE_NULLV);
}
type_errno(OWNER(ASOC_VALUE_TYPE)) ASOC_FUNCTION(remove)(struct ASOC_NAME* asoc, ASOC_KEY_TYPE const key) {
  struct ASOC_BUCKET* bucket = ASOC_FUNCTION(getBucket)(asoc, key);
  for (size_t i = 0; i < bucket->size; i++) {
    struct ASOC_ELEMENT* element = _FUNCTION(ASOC_BUCKET, get)(bucket, i);
    if (ASOC_KEY_EQLSFUN(key, element->key)) {
      ASOC_VALUE_TYPE oldValue = element->value;
      #ifdef ASOC_KEY_FREEFUN
        ASOC_KEY_FREEFUN(element->key);
      #endif
      _FUNCTION(ASOC_BUCKET, remove)(bucket, i);
      errno = 0; return oldValue;
    }
  }
  errno = 1; return (ASOC_VALUE_NULLV);
}
void_errno ASOC_FUNCTION(removeAndFree)(struct ASOC_NAME* asoc, ASOC_KEY_TYPE const key) {
  OWNER(ASOC_VALUE_TYPE) removed = ASOC_FUNCTION(remove)(asoc, key);
  #ifdef ASOC_VALUE_FREEFUN
    int errno1 = errno;
    if (!errno1) ASOC_VALUE_FREEFUN(&removed);
    errno = errno1;
  #endif
}
void ASOC_FUNCTION(freeElements)(struct ASOC_NAME* asoc) {
  for (size_t i = 0; i < asoc->capacity; i++) {
    struct ASOC_BUCKET* bucket = &asoc->array[i];
    for (size_t j = 0; j < bucket->size; j++) {
      struct ASOC_ELEMENT* element = _FUNCTION(ASOC_BUCKET, get)(bucket, j);
      #ifdef ASOC_VALUE_FREEFUN
        ASOC_VALUE_FREEFUN(&element->value);
      #endif
    }
  }
}
void ASOC_FUNCTION(free)(struct ASOC_NAME* asoc) {
  for (size_t i = 0; i < asoc->capacity; i++) {
    struct ASOC_BUCKET* bucket = &asoc->array[i];
    for (size_t j = 0; j < bucket->size; j++) {
      struct ASOC_ELEMENT* element = _FUNCTION(ASOC_BUCKET, get)(bucket, j);
      #ifdef ASOC_KEY_FREEFUN
        ASOC_KEY_FREEFUN(element->key);
      #endif
    }
    if (bucket->array != null) {
      _FUNCTION(ASOC_BUCKET, free)(bucket);
    }
  }
  A_free(asoc->array);
}
void ASOC_FUNCTION(delete)(struct ASOC_NAME* asoc) {
  ASOC_FUNCTION(free)(asoc);
  asoc->size = 0;
  asoc->capacity = 0;
  asoc->array = null;
}

#undef ASOC_BUCKET
#undef ASOC_ELEMENT
#undef ASOC_FUNCTION
