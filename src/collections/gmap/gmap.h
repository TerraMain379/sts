#include "utils.h"
#include "strings.h"

// #define NAME ...
// #define TYPE ...
// #define NULLV ...
// #define FREEFUN ...
// #define TYPEDEFS ...
// #include "gmap.h"
// #undef NAME
// #undef TYPE
// #undef NULLV
// #undef FREEFUN
// #undef TYPEDEFS

// logic for generate names for structs
#define ELEMENT CONCAT(NAME, element)
#define MAP_FUNCTION(fun) _FUNCTION(NAME, fun)

#if TYPEDEFS
  typedef struct NAME NAME;
  typedef struct ELEMENT ELEMENT;
#endif

// gmap
struct NAME {
  size_t size;
  OWNER(struct ELEMENT*) first;
  MUT_WEAK(struct ELEMENT*) last;
};

// gmap_element
struct ELEMENT {
  OWNER(String) key;
  int hash;
  OWNER(TYPE) value;
  OWNER(struct ELEMENT*) next;
};

int MAP_FUNCTION(getHash)(BORROW(char*) key);

void MAP_FUNCTION(init)(struct NAME* map);
MUT_WEAK(struct ELEMENT*) MAP_FUNCTION(getElementByHash)(BORROW(struct NAME*) map, int hash);
MUT_WEAK(struct ELEMENT*) MAP_FUNCTION(getElement)(BORROW(struct NAME*) map, BORROW(ViewString) key);
type_errno(TYPE*) MAP_FUNCTION(get)(BORROW(struct NAME*) map, BORROW(ViewString) key);
bool MAP_FUNCTION(contains)(BORROW(struct NAME*) map, BORROW(ViewString) key);
type_errno(OWNER(TYPE)) MAP_FUNCTION(set)(struct NAME* map, BORROW(ViewString) key, OWNER(TYPE) value);
type_errno(OWNER(TYPE)) MAP_FUNCTION(setByOwnKey)(struct NAME* map, OWNER(String) key, OWNER(TYPE) value);
type_errno(OWNER(TYPE)) MAP_FUNCTION(remove)(struct NAME* map, BORROW(ViewString) key);
void MAP_FUNCTION(freeElements)(struct NAME* map);
void MAP_FUNCTION(free)(struct NAME* map);
void MAP_FUNCTION(delete)(struct NAME* map);

#undef ELEMENT
#undef FUNCTION
