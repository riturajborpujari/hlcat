#ifndef __TOKENIZER_H__
#define __TOKENIZER_H__

#include "sv.h"

typedef enum {
	token_unknown = 0,
	token_identifier,
	token_number,
	token_string,
	token_whitespace,
	token_newline,
	token_operator,
	token_st_delim,
	token_comment,
	token_comma,
	token_eof,
} token_type;

char *token_type_str[] = {
	"token_unknown",
	"token_identifier",
	"token_number",
	"token_string",
	"token_whitespace",
	"token_newline",
	"token_operator",
	"token_st_delim",
	"token_comment",
	"token_comma",
	"token_eof",
};

typedef struct {
	sv value;
	token_type type;
} token_t;

token_t tk_token_next(sv *buffer);

#ifdef TOKENIZER_IMPLEMENTATION

int isidentifier(int c)
{
	return isalpha(c) || isdigit(c) || c == '_';
}

token_t tk_token_next(sv *buffer)
{
	if (buffer->len == 0) {
		return (token_t) {
			.type = token_eof,
		};
	}

	size_t len = 1;
	switch(buffer->data[0]) {
	case '+':
	case '-':
	case '*':
	case '!':
	case '<':
	case '>':
	case '?':
	case '&':
	case '|':
	case '~':
	case '^':
	case '=':
		return (token_t) {
			.type = token_operator,
			.value = sv_chop(buffer, 1),
		};
	case '/':
		len = 1;
		token_type type = token_operator;
		if (buffer->len > 1) {
			if (buffer->data[1] == '/') {
				// single line comment
				type = token_comment;
				while (buffer->len > len) {
					if (buffer->data[len] == '\n') {
						break;
					}
					len++;
				}
			} else if (buffer->data[1] == '*') {
				// multi line comment
				type = token_comment;
				bool possible_delim = false;
				while (buffer->len > len) {
					if (buffer->data[len] == '*') {
						possible_delim = true;
					} else if (possible_delim && buffer->data[len] == '/') {
						len++;
						break;
					} else {
						possible_delim = false;
					}
					len++;
				}
			}
		}
		
		return (token_t) {
			.type = type,
			.value = sv_chop(buffer, len),
		};
	case ',':
		return (token_t) {
			.type = token_comma,
			.value = sv_chop(buffer, 1),
		};
	case ';':
		return (token_t) {
			.type = token_st_delim,
			.value = sv_chop(buffer, 1),
		};
	case '"':
	case '\'':
	case '`':
		const char quote_delim = buffer->data[0];
		bool is_escaped = false;
		while (buffer->len > len) {
			if (buffer->data[len] == '\\') {
				is_escaped = !is_escaped;
			} else if (buffer->data[len] == quote_delim && !is_escaped) {
				len++;
				break;
			} else if (is_escaped) {
				is_escaped = false;
			}
			len++;
		}
		return (token_t) {
			.type = token_string,
			.value = sv_chop(buffer, len),
		};
	}

	if (isdigit(buffer->data[0])) {
		return (token_t) {
			.type = token_identifier,
			.value = sv_chop_by_match(buffer, isdigit),
		};
	} else if (isalpha(buffer->data[0])) {
		return (token_t) {
			.type = token_identifier,
			.value = sv_chop_by_match(buffer, isidentifier),
		};
	} else {
		return (token_t) {
			.type = token_unknown,
			.value = sv_chop(buffer, 1),
		};
	}
}

#endif // TOKEN_IMPLEMENTATION
#endif // __TOKEN_H__
