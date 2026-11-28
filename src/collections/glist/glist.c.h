#include "allocator.h"

// #define NAME ...
// #define TYPE ...
// #define NULLV ...
// #define FREEFUN ...
// #define TYPEDEFS ...
// #include "glist.c.h"
// #undef NAME
// #undef TYPE
// #undef NULLV
// #undef FREEFUN
// #undef TYPEDEFS

// logic for generate names for structs
#define LIST_FUNCTION(fun) _FUNCTION(NAME, fun)

void LIST_FUNCTION(doubleCapacity)(struct NAME* list) {
  if (list->capacity == 0) LIST_FUNCTION(setCapacity)(list, 1);
  else LIST_FUNCTION(setCapacity)(list, 2 * list->capacity);
}

void LIST_FUNCTION(init)(struct NAME* list, size_t capacity) {
  list->size = 0;
  list->capacity = capacity;
  list->array = (OWNER(TYPE*)) A_xloc(sizeof(TYPE)*capacity);
}
void LIST_FUNCTION(setCapacity)(struct NAME* list, size_t capacity) {
  if (capacity == 0) {
    A_free((void*) list->array);
    list->array = null;
  }
  else {
    list->array = (OWNER(TYPE*)) A_xreloc((void*) list->array, sizeof(TYPE)*capacity);
  }
  list->capacity = capacity;
}
MUT_BORROW(TYPE*) LIST_FUNCTION(add)(struct NAME* list, OWNER(TYPE) value) {
  if (list->size == list->capacity) {
    LIST_FUNCTION(doubleCapacity)(list);
  }
  list->array[list->size] = value;
  TYPE* ptr = &list->array[list->size];
  list->size++;
  return ptr;
}
void_errno LIST_FUNCTION(insert)(struct NAME* list, OWNER(TYPE) value, size_t index) {
  if (index > list->size) {
    errno = 1; return;
  }
  else if (index == list->size) {
    LIST_FUNCTION(add)(list, value);
    return;
  }
  if (list->capacity == list->size) {
    LIST_FUNCTION(doubleCapacity)(list);
  }
  for (size_t i = list->size; i > index; i--) {
    list->array[i] = list->array[i - 1];
  }
  list->array[index] = value;
  list->size++;
  
  errno = 0; return;
}
type_errno(OWNER(TYPE)) LIST_FUNCTION(set)(struct NAME* list, OWNER(TYPE) value, size_t index) {
  if (index >= list->size) {
    errno = 1; return NULLV;
  }
  OWNER(TYPE) oldValue = list->array[index];
  list->array[index] = value;

  errno = 0; return oldValue;
}
type_errno(OWNER(TYPE)) LIST_FUNCTION(remove)(struct NAME* list, size_t index) {
  if (index >= list->size) {
    errno = 1; return NULLV;
  }

  OWNER(TYPE) value = list->array[index];
  for (size_t i = index; i < list->size - 1; i++) {
    list->array[i] = list->array[i + 1];
  }
  list->size--;
  errno = 0; return value;
}
type_errno(MUT_BORROW(TYPE*)) LIST_FUNCTION(get)(BORROW(struct NAME*) list, size_t index) {
  if (index >= list->size) {
    errno = 1; return null;
  }
  errno = 0; return & list->array[index];
}
void LIST_FUNCTION(freeElements)(struct NAME* list) {
  #ifdef FREEFUN
    for (size_t i = 0; i < list->size; i++) {
      FREEFUN(&list->array[i]);
    }
  #endif
}
void LIST_FUNCTION(free)(struct NAME* list) {
  A_free((void*) list->array);
}
void LIST_FUNCTION(delete)(struct NAME* list) {
  A_free((void*) list->array);
  list->size = 0;
  list->capacity = 0;
  list->array = null;
}

#undef LIST_FUNCTION
