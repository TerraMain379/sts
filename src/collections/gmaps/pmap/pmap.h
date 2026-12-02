#include "utils.h"

// #define PMAP_NAME ...
// #define PMAP_TYPE ...
// #define PMAP_FREEFUN ...
// #define PMAP_BASE_MAP ...
// #include "pmap.h"
// #undef PMAP_NAME
// #undef PMAP_TYPE
// #undef PMAP_FREEFUN
// #undef PMAP_BASE_MAP

#define FUNCTION(fun) _FUNCTION(PMAP_NAME, fun)
#define BASE_FUNCTION(fun) _FUNCTION(PMAP_BASE_MAP, fun)

#define BUCKET_HEAD CONCAT(PMAP_BASE_MAP, bucket_head)
#define BUCKET CONCAT(PMAP_BASE_MAP, bucket)
#define ELEMENT CONCAT(PMAP_BASE_MAP, element)

typedef PMAP_BASE_MAP PMAP_NAME;
typedef struct BUCKET_HEAD CONCAT(PMAP_NAME, bucket_head);
typedef struct BUCKET CONCAT(PMAP_NAME, bucket);
typedef struct ELEMENT CONCAT(PMAP_NAME, element);

static inline void FUNCTION(init)(PMAP_NAME* map, size_t capacity) {
  BASE_FUNCTION(init)(map, capacity);
}
static inline void FUNCTION(setCapacity)(PMAP_NAME* map, size_t capacity) {
  BASE_FUNCTION(setCapacity)(map, capacity);
}
static inline struct BUCKET_HEAD* FUNCTION(getBucketByHash)(PMAP_NAME* map, int hash) {
  return BASE_FUNCTION(getBucketByHash)(map, hash);
}
static inline struct BUCKET_HEAD* FUNCTION(getBucket)(PMAP_NAME* map, const ConstString key) {
  return BASE_FUNCTION(getBucket)(map, key);
}
static inline type_errno(struct ELEMENT*) FUNCTION(getElement)(PMAP_NAME* map, const ConstString key) {
  return BASE_FUNCTION(getElement)(map, key);
}
static inline type_errno(PMAP_TYPE*) FUNCTION(get)(PMAP_NAME* map, const ConstString key) {
  return (PMAP_TYPE*) BASE_FUNCTION(get)(map, key);
}
static inline bool FUNCTION(containsBucketByHash)(PMAP_NAME* map, int hash) {
  return BASE_FUNCTION(containsBucketByHash)(map, hash);
}
static inline bool FUNCTION(containsBucket)(PMAP_NAME* map, const ConstString key) {
  return BASE_FUNCTION(containsBucket)(map, key);
}
static inline bool FUNCTION(contains)(PMAP_NAME* map, const ConstString key) {
  return BASE_FUNCTION(contains)(map, key);
}
static inline type_errno(owner PMAP_TYPE*) FUNCTION(set)(PMAP_NAME* map, const ConstString key, owner PMAP_TYPE* value) {
  return (PMAP_TYPE*) BASE_FUNCTION(set)(map, key, value);
}
static inline type_errno(owner PMAP_TYPE*) FUNCTION(setByOwnKey)(PMAP_NAME* map, owner ConstString key, owner PMAP_TYPE* value) {
  return (PMAP_TYPE*) BASE_FUNCTION(setByOwnKey)(map, key, value);
}
static inline type_errno(owner PMAP_TYPE*) FUNCTION(remove)(PMAP_NAME* map, const ConstString key) {
  return (PMAP_TYPE*) BASE_FUNCTION(remove)(map, key);
}
static inline void_errno FUNCTION(removeAndFree)(PMAP_NAME* map, const ConstString key) {
  BASE_FUNCTION(removeAndFree)(map, key);
}
void FUNCTION(freeElements)(PMAP_NAME* map);
static inline void FUNCTION(free)(PMAP_NAME* map) {
  BASE_FUNCTION(free)(map);
}
static inline void FUNCTION(delete)(PMAP_NAME* map) {
  BASE_FUNCTION(delete)(map);
}

#undef FUNCTION
#undef BASE_FUNCTION
