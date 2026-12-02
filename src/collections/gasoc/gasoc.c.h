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
// #define ASOC_TYPEDEFS ... (true/false) [-]
// #define ASOC_VALUE_BEFORE_KEY ... (true/false) [-]
// #define ASOC_ONLY_2_POW_CAPACITY ... (true/false)
// #define ASOC_PREPARE_ELEMENT_IN_BUCKET ... (true/false)
// #include "gasoc.h"
// #undef ASOC_NAME
// #undef ASOC_VALUE_TYPE
// #undef ASOC_VALUE_NULLV
// #undef ASOC_VALUE_FREEFUN
// #undef ASOC_KEY_TYPE
// #undef ASOC_KEY_NULLV [-]
// #undef ASOC_KEY_FREEFUN
// #undef ASOC_KEY_HASHFUN
// #undef ASOC_KEY_EQLSFUN
// #undef ASOC_KEY_COPYFUN
// #undef ASOC_TYPEDEFS [-]
// #undef ASOC_VALUE_BEFORE_KEY [-]
// #undef ASOC_ONLY_2_POW_CAPACITY
// #undef ASOC_PREPARE_ELEMENT_IN_BUCKET

// logic for generate names for structs
#define ASOC_BUCKET CONCAT(ASOC_NAME, bucket)
#define ASOC_ELEMENT CONCAT(ASOC_NAME, element)
#define ASOC_FUNCTION(fun) _FUNCTION(ASOC_NAME, fun)


void ASOC_FUNCTION(init)(struct ASOC_NAME* asoc, size_t capacity) {
  asoc->size = 0;
  asoc->capacity = capacity;
  asoc->array = A_xloc(sizeof(struct ASOC_BUCKET) * capacity);
  Utils_memset(asoc->array, 0, sizeof(struct ASOC_BUCKET) * capacity);
}
void ASOC_FUNCTION(setCapacity)(struct ASOC_NAME* asoc, size_t capacity) {
  // TODO:
}
struct ASOC_BUCKET_HEAD* ASOC_FUNCTION(getBucketByHash)(struct ASOC_NAME* asoc, int hash) {
  #if ASOC_ONLY_2_POW_CAPACITY
    size_t addr = (size_t) hash & (asoc->capacity-1);
  #else
    size_t addr = (size_t) hash % asoc->capacity;
  #endif
  return &asoc->array[addr];
}
struct ASOC_BUCKET_HEAD* ASOC_FUNCTION(getBucket)(struct ASOC_NAME* asoc, const ASOC_KEY_TYPE key) {
  int hash = ASOC_KEY_HASHFUN(key);
  return ASOC_FUNCTION(getBucketByHash)(asoc, hash);
}
type_errno(struct ASOC_ELEMENT*) ASOC_FUNCTION(getElement)(struct ASOC_NAME* asoc, const ASOC_KEY_TYPE key) {
  struct ASOC_BUCKET_HEAD* bucket = ASOC_FUNCTION(getBucket)(asoc, key);
  struct ASOC_ELEMENT* element; ASOC_BUCKET_HEAD_foreach(ASOC_NAME, element, bucket) {
    if (ASOC_KEY_EQLSFUN(key, element->key)) {
      errno = 0; return element;
    }
  }
  errno = 1; return null;
}
type_errno(ASOC_VALUE_TYPE) ASOC_FUNCTION(get)(struct ASOC_NAME* asoc, const ASOC_KEY_TYPE key) {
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
  return asoc->array[addr].active;
}
bool ASOC_FUNCTION(containsBucket)(struct ASOC_NAME* asoc, const ASOC_KEY_TYPE key) {
  int hash = ASOC_KEY_HASHFUN(key);
  return ASOC_FUNCTION(containsBucketByHash)(asoc, hash);
}
bool ASOC_FUNCTION(contains)(struct ASOC_NAME* asoc, const ASOC_KEY_TYPE key) {
  struct ASOC_ELEMENT* element = ASOC_FUNCTION(getElement)(asoc, key);
  return element != null;
}
type_errno(owner ASOC_VALUE_TYPE) ASOC_FUNCTION(set)(struct ASOC_NAME* asoc, const ASOC_KEY_TYPE key, owner ASOC_VALUE_TYPE value) {
  struct ASOC_BUCKET_HEAD* bucket = ASOC_FUNCTION(getBucket)(asoc, key);
  struct ASOC_BUCKET* lastBucket;
  struct ASOC_ELEMENT* element; ASOC_BUCKET_HEAD_withCurr_foreach(ASOC_NAME, element, bucket, lastBucket) {
    if (ASOC_KEY_EQLSFUN(key, element->key)) {
      ASOC_VALUE_TYPE oldValue = element->value;
      element->value = value;
      errno = 0; return oldValue;
    }
  }
  struct ASOC_ELEMENT newElement = (struct ASOC_ELEMENT) {
    .key = ASOC_KEY_COPYFUN(key),
    .value = value,
  };
  struct ASOC_BUCKET* newBucket = A_xloc(sizeof(struct ASOC_BUCKET));
  #if ASOC_PREPARE_ELEMENT_IN_BUCKET
    newBucket->element = bucket->element;
    newBucket->next = bucket->next;
    bucket->next = newBucket;
    bucket->element = newElement;
  #else
    newBucket->element = newElement;
    newBucket->next = null;
    lastBucket->next = newBucket;
  #endif
  errno = 1; return (ASOC_VALUE_NULLV);
}
type_errno(owner ASOC_VALUE_TYPE) ASOC_FUNCTION(setByOwnKey)(struct ASOC_NAME* asoc, owner ASOC_KEY_TYPE key, owner ASOC_VALUE_TYPE value) {
  struct ASOC_BUCKET_HEAD* bucket = ASOC_FUNCTION(getBucket)(asoc, key);
  struct ASOC_BUCKET* lastBucket;
  struct ASOC_ELEMENT* element; ASOC_BUCKET_HEAD_withCurr_foreach(ASOC_NAME, element, bucket, lastBucket) {
    if (ASOC_KEY_EQLSFUN(key, element->key)) {
      ASOC_VALUE_TYPE oldValue = element->value;
      element->value = value;
      #ifdef ASOC_KEY_FREEFUN
        ASOC_KEY_FREEFUN(&key);
      #endif
      errno = 0; return oldValue;
    }
  }
  struct ASOC_ELEMENT newElement = (struct ASOC_ELEMENT) {
    .key = key,
    .value = value,
  };
  struct ASOC_BUCKET* newBucket = A_xloc(sizeof(struct ASOC_BUCKET));
  #if ASOC_PREPARE_ELEMENT_IN_BUCKET
    newBucket->element = bucket->element;
    newBucket->next = bucket->next;
    bucket->next = newBucket;
    bucket->element = newElement;
  #else
    newBucket->element = newElement;
    newBucket->next = null;
    lastBucket->next = newBucket;
  #endif
  errno = 1; return (ASOC_VALUE_NULLV);
}
type_errno(owner ASOC_VALUE_TYPE) ASOC_FUNCTION(remove)(struct ASOC_NAME* asoc, const ASOC_KEY_TYPE key) {
  struct ASOC_BUCKET_HEAD* bucket = ASOC_FUNCTION(getBucket)(asoc, key);
  if (!bucket->active) {
    errno  = 1; return (ASOC_VALUE_NULLV);
  }

  struct ASOC_ELEMENT* element = &bucket->element;

  if (ASOC_KEY_EQLSFUN(key, element->key)) {
    ASOC_VALUE_TYPE oldValue = element->value;
    #ifdef ASOC_KEY_FREEFUN
      ASOC_KEY_FREEFUN(&element->key);
    #endif

    nullable struct ASOC_BUCKET* next = bucket->next;
    if (next != null) {
      bucket->element = next->element;
      bucket->next = next->next;
      A_free(next);
    }
    else {
      bucket->active = false;
    }
    errno = 0; return oldValue;
  }

  struct ASOC_BUCKET* prevBucket = (struct ASOC_BUCKET*) bucket;
  struct ASOC_BUCKET* currBucket = bucket->next;
  ASOC_BUCKET_withCurr_foreach(ASOC_NAME, element, currBucket, currBucket) {
    if (ASOC_KEY_EQLSFUN(key, element->key)) {
      ASOC_VALUE_TYPE oldValue = element->value;
      #ifdef ASOC_KEY_FREEFUN
        ASOC_KEY_FREEFUN(&element->key);
      #endif
      prevBucket->next = currBucket->next;
      A_free(currBucket);
      errno = 0; return oldValue;
    }
    prevBucket = currBucket;
  }
  errno = 1; return (ASOC_VALUE_NULLV);
}
void_errno ASOC_FUNCTION(removeAndFree)(struct ASOC_NAME* asoc, const ASOC_KEY_TYPE key) {
  owner ASOC_VALUE_TYPE removed = ASOC_FUNCTION(remove)(asoc, key);
  #ifdef ASOC_VALUE_FREEFUN
    int errno1 = errno;
    if (!errno1) ASOC_VALUE_FREEFUN(&removed);
    errno = errno1;
  #endif
}
void ASOC_FUNCTION(freeElements)(struct ASOC_NAME* asoc) {
  #ifdef ASOC_VALUE_FREEFUN
    for (size_t i = 0; i < asoc->capacity; i++) {
      struct ASOC_BUCKET_HEAD* bucket = &asoc->array[i];
      struct ASOC_ELEMENT* element; ASOC_BUCKET_HEAD_foreach(ASOC_NAME, element, bucket) {
        ASOC_VALUE_FREEFUN(&element->value);
      }
    }
  #endif
}
void ASOC_FUNCTION(free)(freeowner struct ASOC_NAME* asoc) {
  for (size_t i = 0; i < asoc->capacity; i++) {
    struct ASOC_BUCKET_HEAD* bucket = &asoc->array[i];
    nullable struct ASOC_BUCKET* currBucket = bucket->next;
    while (currBucket != null) {
      #ifdef ASOC_KEY_FREEFUN
        ASOC_KEY_FREEFUN(&currBucket->element.key);
      #endif
      nullable struct ASOC_BUCKET* nextBucket = currBucket->next;
      A_free(currBucket);
      currBucket = nextBucket;
    }
  }
  A_free(asoc->array);
}
void ASOC_FUNCTION(delete)(freeowner struct ASOC_NAME* asoc) {
  ASOC_FUNCTION(free)(asoc);
  asoc->size = 0;
  asoc->capacity = 0;
  asoc->array = null;
}

#undef ASOC_BUCKET
#undef ASOC_ELEMENT
#undef ASOC_FUNCTION
