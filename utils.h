#ifndef __UTILS_H__
#define __UTILS_H__

#include <stdlib.h>
#include <sys/types.h>

#define DA_INITIAL_CAP 256

#define da_type_init(xs, type_t)					\
	typedef struct {								\
		type_t *items;								\
		size_t len;									\
		size_t cap;									\
	} xs;											\

#define da_push(list, item)												    \
	do {																    \
		if (list.len >= list.cap) {										    \
			if (list.cap == 0) list.cap = DA_INITIAL_CAP;				    \
			else list.cap *= 2;											    \
			list.items = realloc(list.items, list.cap*sizeof(*list.items)); \
		}																    \
		list.items[list.len++] = item;									    \
	} while(0);															    \

#define dq_type_init(xs, type_t) \
	typedef struct {			 \
		type_t *items;			 \
		size_t len;				 \
		size_t cap;				 \
		size_t index;			 \
	} xs;						 \

#define da_free(xs)								\
	do {										\
		if (xs.items) {							\
			free(xs.items);						\
			xs.items = NULL;					\
			xs.len = 0;							\
			xs.cap = 0;							\
		}										\
	} while(0);									\

ssize_t read_file_into_buffer(const char *filepath, char **contents);

#ifdef UTILS_IMPLEMENTATION

ssize_t read_file_into_buffer(const char *filepath, char **contents)
{
	FILE *file = fopen(filepath, "rb");
	if (!file) {
		return -1;
	}

	if (fseek(file, 0, SEEK_END) < 0) {
		return -1;
	}
	const size_t size = ftell(file);
	if (size == 0) {
		return -1;
	}
	if (fseek(file, 0, SEEK_SET) < 0) {
		return -1;
	}
	
	*contents = malloc(size);
	if (!contents) {
		return -1;
	}

	size_t nread = fread(*contents, 1, size, file);
	if (nread != size) {
		const int l = errno;
		fclose(file);
		errno = l;
		return -1;
	}

	return nread;
}

#endif // UTILS_IMPLEMENTATION
#endif // __UTILS_H__
