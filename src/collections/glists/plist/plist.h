#include "utils.h"

// #define PNAME ...
// #define PTYPE ...
// #define PFREEFUN ...
// #define BASE_LIST ...

#define FUNCTION(fun) _FUNCTION(PNAME, fun)
#define BASE_FUNCTION(fun) _FUNCTION(BASE_LIST, fun)

typedef BASE_LIST PNAME;

static inline void FUNCTION(init)(PNAME* list, size_t capacity) {
  BASE_FUNCTION(init)(list, capacity);
}
static inline void FUNCTION(setCapacity)(PNAME* list, size_t capacity) {
  BASE_FUNCTION(setCapacity)(list, capacity);
}
static inline PTYPE* FUNCTION(add)(PNAME* list, OWNER(PTYPE*) value) {
  return (PTYPE*) *BASE_FUNCTION(add)(list, value);
}
static inline void_errno FUNCTION(insert)(PNAME* list, OWNER(PTYPE*) value, size_t index) {
  BASE_FUNCTION(insert)(list, value, index);
}
static inline type_errno(PTYPE*) FUNCTION(set)(PNAME* list, OWNER(PTYPE*) value, size_t index) {
  return (PTYPE*) BASE_FUNCTION(set)(list, value, index);
}
static inline type_errno(PTYPE*) FUNCTION(remove)(PNAME* list, size_t index) {
  return (PTYPE*) BASE_FUNCTION(remove)(list, index);
}
static inline type_errno(PTYPE*) FUNCTION(get)(BORROW(PNAME*) list, size_t index) {
  return (PTYPE*) *BASE_FUNCTION(get)(list, index);
}
void FUNCTION(freeElements)(PNAME* list);
static inline void FUNCTION(free)(PNAME* list) {
  BASE_FUNCTION(free)(list);
}
static inline void FUNCTION(delete)(PNAME* list) {
  BASE_FUNCTION(delete)(list);
}

#undef FUNCTION
#undef BASE_FUNCTION
