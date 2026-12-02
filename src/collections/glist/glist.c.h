#include "allocator.h"

// #define LIST_NAME ...
// #define LIST_TYPE ...
// #define LIST_NULLV ...
// #define LIST_FREEFUN ...
// #define LIST_TYPEDEFS ...
// #include "glist.c.h"
// #undef LIST_NAME
// #undef LIST_TYPE
// #undef LIST_NULLV
// #undef LIST_FREEFUN
// #undef LIST_TYPEDEFS

// logic for generate names for structs
#define LIST_FUNCTION(fun) _FUNCTION(LIST_NAME, fun)

void LIST_FUNCTION(doubleCapacity)(struct LIST_NAME* list) {
  if (list->capacity == 0) LIST_FUNCTION(setCapacity)(list, 1);
  else LIST_FUNCTION(setCapacity)(list, 2 * list->capacity);
}

void LIST_FUNCTION(init)(struct LIST_NAME* list, size_t capacity) {
  list->size = 0;
  list->capacity = capacity;
  list->array = (LIST_TYPE*) A_xloc(sizeof(LIST_TYPE)*capacity);
}
void LIST_FUNCTION(setCapacity)(struct LIST_NAME* list, size_t capacity) {
  if (capacity == 0) {
    A_free((void*) list->array);
    list->array = null;
  }
  else {
    list->array = (LIST_TYPE*) A_xreloc((void*) list->array, sizeof(LIST_TYPE)*capacity);
  }
  list->capacity = capacity;
}
type_errno(LIST_TYPE*) LIST_FUNCTION(get)(const struct LIST_NAME* list, size_t index) {
  if (index >= list->size) {
    errno = 1; return null;
  }
  errno = 0; return & list->array[index];
}
type_errno(owner LIST_TYPE) LIST_FUNCTION(set)(struct LIST_NAME* list, owner LIST_TYPE value, size_t index) {
  if (index >= list->size) {
    errno = 1; return LIST_NULLV;
  }
  LIST_TYPE oldValue = list->array[index];
  list->array[index] = value;

  errno = 0; return oldValue;
}
void LIST_FUNCTION(add)(struct LIST_NAME* list, owner LIST_TYPE value) {
  if (list->size == list->capacity) {
    LIST_FUNCTION(doubleCapacity)(list);
  }
  list->array[list->size] = value;
  list->size++;
}
void_errno LIST_FUNCTION(insert)(struct LIST_NAME* list, owner LIST_TYPE value, size_t index) {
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
type_errno(owner LIST_TYPE) LIST_FUNCTION(remove)(struct LIST_NAME* list, size_t index) {
  if (index >= list->size) {
    errno = 1; return LIST_NULLV;
  }

  LIST_TYPE value = list->array[index];
  for (size_t i = index; i < list->size - 1; i++) {
    list->array[i] = list->array[i + 1];
  }
  list->size--;
  errno = 0; return value;
}
void_errno LIST_FUNCTION(removeAndFree)(struct LIST_NAME* list, size_t index) {
  owner LIST_TYPE oldValue = LIST_FUNCTION(remove)(list, index);
  #ifdef LIST_FREEFUN
    if (errno == 0) LIST_FREEFUN(&oldValue);
  #endif
}
void LIST_FUNCTION(freeElements)(struct LIST_NAME* list) {
  #ifdef LIST_FREEFUN
    for (size_t i = 0; i < list->size; i++) {
      LIST_FREEFUN(&list->array[i]);
    }
  #endif
}
void LIST_FUNCTION(free)(freeowner struct LIST_NAME* list) {
  A_free((void*) list->array);
}
void LIST_FUNCTION(delete)(freeowner struct LIST_NAME* list) {
  A_free((void*) list->array);
  list->size = 0;
  list->capacity = 0;
  list->array = null;
}

#undef LIST_FUNCTION
