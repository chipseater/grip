#ifndef VECTOR
#define VECTOR
#include <stdint.h>
#include <stdio.h>
#include <stddef.h>
#include <assert.h>

typedef struct Vector {
  uint8_t* items;
  size_t item_size;
  size_t capacity;
  size_t length;
} vector;

vector* _vect_new(size_t item_size);
vector* _vect_new_with_capa(size_t item_size, size_t capa);
void vect_copy(vector* src, vector* dest);
vector* string_to_vect(char* string);
void _vect_to_string(vector* vect, char* recipient);
void vect_resize(vector* arr);
void _vect_at(vector* arr, size_t i, void* recipient);
void _vect_push(vector* arr, void* element);
void _vect_pop(vector* arr, void* element);
void vect_set(vector* arr, size_t i, void* element);
void vect_concat(vector* arr1, vector* arr2);
void vect_free(vector* arr);

#define vect_new(type) _vect_new(sizeof(type))
#define vect_new_with_capa(type, capa) _vect_new_with_capa(sizeof(type), capa)
#define vect_at(type, arr, i) ({ \
  size_t _i = i; \
  assert(_i < (arr)->length); \
  type _recipient; \
  _vect_at((arr), _i, &_recipient); \
  _recipient; \
})

#define vect_print(type, arr, print_fn, sep) do { \
  if (((arr) != NULL) && (arr)->length != 0) { \
    print_fn(vect_at(type, (arr), 0)); \
    for (size_t i = 1; i < (arr)->length; i++) { \
      printf("%s", sep); \
      print_fn(vect_at(type, (arr), i)); \
    } \
    printf("\n"); \
  } \
} while (0)

#define vect_print_1_arg(type, arr, print_fn, sep, arg) do { \
  if (((arr) != NULL) && (arr)->length != 0) { \
    print_fn(arg, vect_at(type, (arr), 0)); \
    for (size_t i = 1; i < (arr)->length; i++) { \
      printf("%s", sep); \
      print_fn(arg, vect_at(type, (arr), i)); \
    } \
    printf("\n"); \
  } \
} while (0)

#define vect_push(type, arr, el) ({ \
    type _el = el; \
    _vect_push(arr, (void*)&_el); \
})

#define vect_pop(type, arr) ({ \
    type _el; \
    _vect_pop(arr, (void*)&_el); \
    _el; \
})

#define vect_free_with_items(type, arr, free_fnct) do { \
  if (arr) { \
    for (size_t i = 0; i < arr->length; i++) { \
      free_fnct(vect_at(type, arr, i)); \
    } \
    vect_free(arr); \
  } \
} while (0)
#endif
