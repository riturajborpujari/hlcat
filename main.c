#include <ctype.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SV_IMPLEMENTATION
#include "sv.h"
#define UTILS_IMPLEMENTATION
#include "utils.h"
#define TOKENIZER_IMPLEMENTATION
#include "tokenizer.h"

#include "keywords.h"

#define color_reset     "\e[0m"
#define color_literal   "\e[92m"
#define color_operator  "\e[38;2;255;120;42m"
#define color_keyword   "\e[38;2;253;192;75m"
#define color_comment   "\e[38;2;120;120;120m"

da_type_init(Keywords, sv);
Keywords keywords;

void initialize_keywords(const char **identifiers, size_t nidentifiers);
bool is_keyword(sv identifier);

int main(int argc, char **argv)
{
	if (argc != 2) {
		fprintf(stderr, "ERROR: Invalid Usage\n");
		fprintf(stderr, "Usage: %s FILEPATH\n", argv[0]);
		return -1;
	}
	
	char *buffer = NULL;
	if (read_file_into_buffer(argv[1], &buffer) < 0) {
		fprintf(stderr, "ERROR: Could not read file: %s: %m\n", argv[1]);
		return -1;
	}

	size_t nkeywords = sizeof(keywords_c) / sizeof(*keywords_c);
	initialize_keywords((const char**)keywords_c, nkeywords);

	sv contents = sv_from_cstr(buffer);
	while (true) {
		token_t token = tk_token_next(&contents);
		if (token.type == token_eof) {
			break;
		}

		//printf("Token: \e[94m%.*s\e[92m %s\e[0m\n",
		//	   sv_data(token.value),
		//	   token_type_str[token.type]);
		
		switch(token.type) {
		case token_newline:
			printf("\n");
			break;
		case token_number:
		case token_string:
			printf(color_literal"%.*s"color_reset, sv_data(token.value));
			break;
		case token_operator:
			printf(color_operator"%.*s"color_reset, sv_data(token.value));
			break;
		case token_identifier:
			if (is_keyword(token.value)) {
				printf(color_keyword"%.*s"color_reset, sv_data(token.value));
			} else {
				printf("%.*s", sv_data(token.value));
			}
			break;
		case token_comment:
			printf(color_comment"%.*s"color_reset, sv_data(token.value));
			break;
		default:
			printf("%.*s", sv_data(token.value));
		}
	}

	free(buffer);
	da_free(keywords);
	return 0;
}

void initialize_keywords(const char **identifiers, size_t nidentifiers)
{
	for (size_t i = 0; i < nidentifiers; ++i) {
		da_push(keywords, sv_from_cstr(identifiers[i]));
	}
}

bool is_keyword(sv identifier)
{
	for (size_t i = 0; i < keywords.len; ++i) {
		if (sv_comp_sv(keywords.items[i], identifier)) {
			return true;
		}
	}
	return false;
}
