// Hacky tagged unions using the empty bits of pointers.

#include <stdio.h>
#include <stdlib.h>

typedef union {
	double *n;
	char *s;
} object_t;

typedef enum {
	STRING = 0b00,
	NUMBER = 0b01,
} tag_t;

void object_set_tag(object_t *this, tag_t tag) {
	size_t size = sizeof(this);
	*(tag_t *) (this + size) |= (0 << (size + 2)) + tag;
}

tag_t object_get_tag(object_t *this) {
	return *(tag_t *) (this + sizeof(this));
}

object_t *object_new_string(char *s) {
	object_t *obj = malloc(sizeof(object_t));
	object_set_tag(obj, STRING);
	obj->s = s;
	return obj;
}

object_t *object_new_number(double n) {
	object_t *obj = malloc(sizeof(object_t));
	object_set_tag(obj, NUMBER);
	obj->n = &n;
	return obj;
}

#define object_new(T) _Generic((T), \
	double : object_new_number, \
	char* : object_new_string)(T)

int main(void) {
	object_t *mystring = object_new("Hello, world!");

	if (object_get_tag(mystring) == STRING) {
		printf("char *mystring->s = %s\n", mystring->s);
	}

	object_t *mynumber = object_new(8.0);

	if (object_get_tag(mynumber) == NUMBER) {
		printf("double *mynumber->n = %.2f\n", *mynumber->n);
	}

	return EXIT_SUCCESS;
}

