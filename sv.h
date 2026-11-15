#ifndef __SV_H__
#define __SV_H__

#include <assert.h>

typedef struct {
	char *data;
	size_t len;
} sv;

#define sv_data(x) x.len, x.data

sv sv_from_cstr(const char *str);
sv sv_chop(sv *contents, size_t len);
sv sv_chop_by_match(sv *contents, int (*match)(int));
bool sv_comp_sv(sv a, sv b);

#ifdef SV_IMPLEMENTATION

sv sv_from_cstr(const char *str)
{
	return (sv) {
		.data = (char*)str,
		.len = strlen(str),
	};
}

sv sv_chop(sv *contents, size_t len)
{
	assert(len <= contents->len);
	
	sv item = {
		.data = contents->data,
		.len = len,
	};
	contents->len -= len;
	contents->data += len;
	
	return item;
}

sv sv_chop_by_match(sv *contents, int (*match)(int))
{
	assert(contents->len > 0);
	
	size_t len = 0;
	for (; len<contents->len && match(contents->data[len]); ++len);

	return sv_chop(contents, len);
}

bool sv_comp_sv(sv a, sv b)
{
	if (a.len != b.len) {
		return false;
	}

	for (size_t i = 0; i < a.len; ++i) {
		if (a.data[i] != b.data[i]) {
			return false;
		}
	}
	return true;
}

#endif // SV_IMPLEMENTATION
#endif // __SV_H__
