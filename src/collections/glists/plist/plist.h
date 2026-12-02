#include "utils.h"

// #define PLIST_NAME ...
// #define PLIST_TYPE ...
// #define PLIST_FREEFUN ...
// #define PLIST_BASE_LIST ...
// #include "plist.h"
// #undef PLIST_NAME
// #undef PLIST_TYPE
// #undef PLIST_FREEFUN
// #undef PLIST_BASE_LIST

#define FUNCTION(fun) _FUNCTION(PLIST_NAME, fun)
#define BASE_FUNCTION(fun) _FUNCTION(PLIST_BASE_LIST, fun)

typedef PLIST_BASE_LIST PLIST_NAME;

static inline void FUNCTION(init)(PLIST_NAME* list, size_t capacity) {
  BASE_FUNCTION(init)(list, capacity);
}
static inline void FUNCTION(setCapacity)(PLIST_NAME* list, size_t capacity) {
  BASE_FUNCTION(setCapacity)(list, capacity);
}
static inline type_errno(PLIST_TYPE*) FUNCTION(get)(PLIST_NAME* list, size_t index) {
  return (PLIST_TYPE*) *BASE_FUNCTION(get)(list, index);
}
static inline type_errno(PLIST_TYPE*) FUNCTION(set)(PLIST_NAME* list, owner PLIST_TYPE* value, size_t index) {
  return (PLIST_TYPE*) BASE_FUNCTION(set)(list, value, index);
}
static inline void FUNCTION(add)(PLIST_NAME* list, owner PLIST_TYPE* value) {
  BASE_FUNCTION(add)(list, value);
}
static inline void_errno FUNCTION(insert)(PLIST_NAME* list, owner PLIST_TYPE* value, size_t index) {
  BASE_FUNCTION(insert)(list, value, index);
}
static inline type_errno(PLIST_TYPE*) FUNCTION(remove)(PLIST_NAME* list, size_t index) {
  return (PLIST_TYPE*) BASE_FUNCTION(remove)(list, index);
}
static inline void_errno FUNCTION(removeAndFree)(PLIST_NAME* list, size_t index) {
  BASE_FUNCTION(removeAndFree)(list, index);
}
void FUNCTION(freeElements)(PLIST_NAME* list);
static inline void FUNCTION(free)(PLIST_NAME* list) {
  BASE_FUNCTION(free)(list);
}
static inline void FUNCTION(delete)(PLIST_NAME* list) {
  BASE_FUNCTION(delete)(list);
}

#undef FUNCTION
#undef BASE_FUNCTION
