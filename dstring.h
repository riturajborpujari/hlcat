#ifndef __D_STRING__H__
#define __D_STRING__H__

#include <string.h>
#include <stdlib.h>

#define DSTRING_INIT_CAP	16

typedef struct {
	char    *buf;
	size_t  len;
	size_t  cap;
} DString;

typedef struct {
	char	*data;
	size_t	 len;
} StringView;

int		dstring_init(DString *s);
size_t	dstring_append(DString *s, const char *str);
size_t	dstring_append_char(DString *s, const char c);
size_t	dstring_append_n(DString *s, const char *str, size_t n);
size_t  dstring_append_sv(DString *s, StringView sv);
void	dstring_clear(DString *str);
void	dstring_free(DString *s);

static inline StringView sv_from_cstr(const char *str)
{
	return (StringView){ (char *)str, strlen(str) };
}

static inline StringView sv_from_buf(const char *buf, size_t len)
{
	return (StringView){ (char *)buf, len };
}

static inline StringView sv_from_dstring(const DString *dstr)
{
	return (StringView){ dstr->buf, dstr->len };
}

int         sv_eq(StringView a, StringView b);
int         sv_starts_with(StringView a, StringView prefix);
int         sv_ends_with(StringView a, StringView suffix);
StringView  sv_slice(StringView s, size_t start, size_t end);

#endif	/* __D_STRING__H__ */

#ifdef DSTRING_IMPLEMENTATION

int dstring_init(DString *s)
{
	s->cap = DSTRING_INIT_CAP;
	s->len = 0;
	s->buf = malloc(DSTRING_INIT_CAP * sizeof(char));
	if (s->buf == NULL) {
		return -1;
	}
	s->buf[0] = '\0';
	return 0;
}

size_t dstring_append_n(DString *s, const char *str, size_t n)
{
	size_t newlen = s->len + n;
	size_t cap    = s->cap;
	while (newlen + 1 > cap) {
		cap = cap * 2;
	}
	if (cap != s->cap) {
		s->buf = realloc(s->buf, cap * sizeof (char));
		s->cap = cap;
	}
	memcpy(s->buf + s->len, str, n);
	s->len = newlen;
	s->buf[newlen + 1] = '\0';
	return newlen;
}

size_t dstring_append(DString *s, const char *str)
{
	return dstring_append_n(s, str, strlen(str));
}

size_t	dstring_append_char(DString *s, const char c)
{
	size_t newlen = s->len + 1;
	size_t cap    = s->cap;
	if (newlen + 1 > cap) {
		cap = cap * 2;
	}
	if (cap != s->cap) {
		s->buf = realloc(s->buf, cap * sizeof (char));
		s->cap = cap;
	}
	s->buf[s->len] = c;
	s->len = newlen;
	s->buf[newlen + 1] = '\0';
	return newlen;
}

size_t  dstring_append_sv(DString *s, StringView sv)
{
	return dstring_append_n(s, sv.data, sv.len);
}

void	dstring_clear(DString *str)
{
	str->len = 0;
}

void dstring_free(DString *str)
{
	free(str->buf);
	str->buf = NULL;
	str->cap = 0;
	str->len = 0;
}

int sv_eq(StringView a, StringView b)
{
	if (a.len != b.len) return 0;
	if (a.len == 0) return 1;
	return memcmp(a.data, b.data, a.len) == 0;
}

int sv_starts_with(StringView a, StringView prefix)
{
	if (prefix.len > a.len) return 0;
	return memcmp(a.data, prefix.data, prefix.len) == 0;
}

int sv_ends_with(StringView a, StringView suffix)
{
	if (suffix.len > a.len) return 0;
	return memcmp(a.data + a.len - suffix.len, suffix.data, suffix.len) == 0;
}

StringView  sv_slice(StringView s, size_t start, size_t len)
{
	if (start >= s.len) {
		return (StringView) { NULL, 0 };
	}
	if (start + len > s.len) {
		len = s.len - start;
	}
	return (StringView){ s.data + start, len };
}

#endif	/* DSTRING_IMPLEMENTATION */
