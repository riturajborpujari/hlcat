#include <stdio.h>
#include <string.h>
#define DSTRING_IMPLEMENTATION
#include "dstring.h"

#define TAB_WIDTH 4

typedef enum TokenType {
	TokenTypeUnknown = 0,
	TokenTypeWhitespace,
	TokenTypeLinefeed,
	TokenTypeSeparator,
	TokenTypeString,
	TokenTypeOperator,
	TokenTypeIdentifier,
} TokenType;

typedef struct Token {
	TokenType type;
	DString    val;
} Token;

typedef struct Color {
	unsigned char r;
	unsigned char g;
	unsigned char b;
} Color;

char *get_token_type_str(TokenType tt)
{
	switch(tt) {
		case TokenTypeWhitespace:
			return "TokenTypeWhitespace";
		case TokenTypeLinefeed: 
			return "TokenTypeLinefeed";
		case TokenTypeSeparator: 
			return "TokenTypeSeparator";
		case TokenTypeString:
			return "TokenTypeString";
		case TokenTypeOperator: 
			return "TokenTypeOperator";
		case TokenTypeIdentifier: 
			return "TokenTypeIdentifier";
	}
}

TokenType get_token_type(char val)
{
	switch(val) {
		case ' ':
		case '\t':
			return TokenTypeWhitespace;
		case '\n':
			return TokenTypeLinefeed;
		case '(':
		case ')':
		case '{':
		case '}':
		case '[':
		case ']':
		case ';':
		case ',':
		case '\\':
		case '|':
			return TokenTypeSeparator;
		case '"':
		case '\'':
			return TokenTypeString;
		case '+':
		case '-':
		case '*':
		case '/':
		case '!':
		case '%':
		case '&':
		case '>':
		case '<':
		case '=':
			return TokenTypeOperator;
		default:
			return TokenTypeIdentifier;
	}
}

bool is_token_keyword(Token token)
{
	StringView token_val = sv_from_dstring(&token.val);
	if (
			sv_eq(token_val, sv_from_cstr("int")) ||
			sv_eq(token_val, sv_from_cstr("char")) ||
			sv_eq(token_val, sv_from_cstr("float")) ||
			sv_eq(token_val, sv_from_cstr("double")) ||
			sv_eq(token_val, sv_from_cstr("void")) ||
			sv_eq(token_val, sv_from_cstr("long")) ||
			sv_eq(token_val, sv_from_cstr("short")) ||
			sv_eq(token_val, sv_from_cstr("const")) ||
			sv_eq(token_val, sv_from_cstr("signed")) ||
			sv_eq(token_val, sv_from_cstr("unsigned")) ||
			sv_eq(token_val, sv_from_cstr("return")) ||
			sv_eq(token_val, sv_from_cstr("break")) ||
			sv_eq(token_val, sv_from_cstr("continue")) ||
			sv_eq(token_val, sv_from_cstr("if")) ||
			sv_eq(token_val, sv_from_cstr("else")) ||
			sv_eq(token_val, sv_from_cstr("for")) ||
			sv_eq(token_val, sv_from_cstr("while")) ||
			sv_eq(token_val, sv_from_cstr("goto")) ||
			sv_eq(token_val, sv_from_cstr("do")) ||
			sv_eq(token_val, sv_from_cstr("switch")) ||
			sv_eq(token_val, sv_from_cstr("case")) ||
			sv_eq(token_val, sv_from_cstr("default")) || 
			sv_eq(token_val, sv_from_cstr("#define")) || 
			sv_eq(token_val, sv_from_cstr("#include")) || 
			sv_eq(token_val, sv_from_cstr("#ifdef")) || 
			sv_eq(token_val, sv_from_cstr("#ifndef")) || 
			sv_eq(token_val, sv_from_cstr("#if")) || 
			sv_eq(token_val, sv_from_cstr("#else")) ||
			sv_eq(token_val, sv_from_cstr("try")) ||
			sv_eq(token_val, sv_from_cstr("catch")) ||
			sv_eq(token_val, sv_from_cstr("function")) ||
			sv_eq(token_val, sv_from_cstr("async")) ||
			sv_eq(token_val, sv_from_cstr("await"))
			) {
		return true;
	}
}

void print_token(Token token)
{
	Color color = {0xef, 0xef, 0xef};
	switch(token.type) {
		case TokenTypeOperator:
			color = (Color){0xe0, 0x80, 0x30};
			break;
		case TokenTypeSeparator:
			color = (Color){0xd0, 0xe0, 0xd0};
			break;
		case TokenTypeString:
			color = (Color){0x30, 0xd0, 0x20};
			break;
	}

	if (token.type == TokenTypeIdentifier && is_token_keyword(token)) {
		color = (Color){0xf5, 0xc0, 0x4d};
	}

	if (token.type == TokenTypeWhitespace) {
		int len_multiplier = 1;
		if (token.val.buf[0] == '\t') len_multiplier = TAB_WIDTH;
		printf("\x1b[38;2;%d;%d;%dm%*s\x1b[0m",
				color.r, color.g, color.b,
				len_multiplier * token.val.len, " ");
		return;
	}

	printf("\x1b[38;2;%d;%d;%dm%.*s\x1b[0m",
			color.r, color.g, color.b,
			token.val.len, token.val.buf);
}

void find_tokens(FILE *file, const char *filepath)
{
	char buf[256] = {0};
	size_t n      = 0;
	Token token   = {0};
	bool escape_next_char = false;

	dstring_init(&token.val);
	while(!feof(file)) {
		n = fread(buf, 1, 256, file);
		if (n == 0) {
			if (ferror(file)) {
				fprintf(stderr, "ERROR: %s:%d: %m\n", filepath, index);
			}
			break;
		}

		for (size_t i = 0; i < n; ++i) {
			TokenType type = get_token_type(buf[i]);

			if (token.type == TokenTypeString) {
				type = TokenTypeString;
				if (buf[i] == '\\') {
					if (escape_next_char != true) escape_next_char = true;
					else escape_next_char = false;
				}

				if (buf[i] == token.val.buf[0] && escape_next_char != true) {
					dstring_append_char(&token.val, buf[i]);
					print_token(token);
					dstring_clear(&token.val);
					token.type = TokenTypeUnknown;
					continue;
				}
				if (buf[i] != '\\') escape_next_char = false;
			}

			if (type != token.type) {
				print_token(token);
				dstring_clear(&token.val);
				token.type = type;
			}

			dstring_append_char(&token.val, buf[i]);
		}
	}
	printf("\n");
}

int print_file(const char *filepath)
{
	FILE *file           = 0;
	if (strcmp(filepath, "-") == 0) file = stdin;
	else file = fopen(filepath, "rb");
	if (file == NULL) return -1;

	find_tokens(file, filepath);
	if (file != stdin) fclose(file);
	return 0;
}

void print_help(const char *program)
{
	printf("Usage: %s FILE ...\n"
			"Concatenate highlighted FILE(s) to standard output\n"
			"\n"
			"With no FILE, or when FILE is -, read standard input.\n"
			"\n"
			"Examples:\n"
			"%1$s f - g  Output f's contents, then standard input, then g's contents.\n"
			"%1$s        Copy standard input to standard output.\n", program);
}

int main(int argc, char **argv)
{
	if (argc == 2 && (
				strcmp(argv[1], "-h") == 0 ||
				strcmp(argv[1], "--help") == 0))
	{
		print_help(argv[0]);
		return 0;
	}
	if (argc == 1) {
		print_file("-");
	}
	for (int i = 1; i < argc; ++i) {
		if (print_file(argv[i]) < 0) {
			fprintf(stderr, "%s: %s: %m\n", argv[0], argv[i]);
			continue;
		}
	}
	return 0;
}
