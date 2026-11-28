#include "utils.h"

// #define PNAME ...
// #define PTYPE ... (only pointer)
// #define PFREEFUN ...
// #define BASE_MAP ... (Map / ConstMap)

#define ELEMENT(name) CONCAT(name, element)
#define FUNCTION(fun) _FUNCTION(PNAME, fun)
#define BASE_FUNCTION(fun) _FUNCTION(BASE_MAP, fun)

typedef BASE_MAP PNAME;
typedef ELEMENT(BASE_MAP) ELEMENT(PNAME);

static inline void FUNCTION(init)(PNAME* map) {
  BASE_FUNCTION(init)(map);
}
static inline BORROW(ELEMENT(PNAME)*) FUNCTION(getElementByHash)(BORROW(PNAME*) map, int hash) {
  return BASE_FUNCTION(getElementByHash)(map, hash);
}
static inline BORROW(ELEMENT(PNAME)*) FUNCTION(getElement)(BORROW(PNAME*) map, BORROW(ViewString) key) {
  return BASE_FUNCTION(getElement)(map, key);
}
static inline type_errno(PTYPE*) FUNCTION(get)(BORROW(PNAME*) map, BORROW(ViewString) key) {
  PTYPE** ptr = (PTYPE**) BASE_FUNCTION(get)(map, key);
  if (ptr == 0) {
    errno = 1;
    return 0;
  }
  errno = 0;
  return *ptr;
}
static inline bool FUNCTION(contains)(BORROW(PNAME*) map, BORROW(ViewString) key) {
  return BASE_FUNCTION(contains)(map, key);
}
static inline type_errno(PTYPE*) FUNCTION(set)(PNAME* map, BORROW(ViewString) key, OWNER(PTYPE*) value) {
  return (PTYPE*) BASE_FUNCTION(set)(map, key, value);
}
static inline type_errno(PTYPE*) FUNCTION(remove)(PNAME* map, BORROW(ViewString) key) {
  return (PTYPE*) BASE_FUNCTION(remove)(map, key);
}
void FUNCTION(freeElements)(PNAME* map);
static inline void FUNCTION(free)(PNAME* map) {
  BASE_FUNCTION(free)(map);
}
static inline void FUNCTION(delete)(PNAME* map) {
  BASE_FUNCTION(delete)(map);
}

#undef ELEMENT
#undef FUNCTION
#undef BASE_FUNCTION
