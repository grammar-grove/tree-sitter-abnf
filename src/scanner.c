#include "tree_sitter/parser.h"

enum TokenType { RULE_INDENT, END_OF_INPUT, ERROR_SENTINEL };

void *tree_sitter_abnf_external_scanner_create(void) { return NULL; }
void tree_sitter_abnf_external_scanner_destroy(void *payload) {}
unsigned tree_sitter_abnf_external_scanner_serialize(void *payload, char *buffer) { return 0; }
void tree_sitter_abnf_external_scanner_deserialize(void *payload, const char *buffer, unsigned length) {}

static bool is_wsp(int32_t c) { return c == ' ' || c == '\t'; }

static bool is_alpha(int32_t c) { return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z'); }

static bool is_name_char(int32_t c) { return is_alpha(c) || (c >= '0' && c <= '9') || c == '-'; }

// A rule list is often indented as a whole, as in an RFC. `=` cannot occur in the elements of a rule, so an indented
// line that starts with `name =` is a new rule and not a continuation of the previous one.
bool tree_sitter_abnf_external_scanner_scan(void *payload, TSLexer *lexer, const bool *valid_symbols) {
    if (valid_symbols[ERROR_SENTINEL]) {
        return false;
    }
    if (valid_symbols[END_OF_INPUT] && lexer->eof(lexer)) {
        lexer->result_symbol = END_OF_INPUT;
        return true;
    }
    if (!valid_symbols[RULE_INDENT] || !is_wsp(lexer->lookahead)) {
        return false;
    }
    while (is_wsp(lexer->lookahead)) {
        lexer->advance(lexer, false);
    }
    lexer->mark_end(lexer);
    if (!is_alpha(lexer->lookahead)) {
        return false;
    }
    while (is_name_char(lexer->lookahead)) {
        lexer->advance(lexer, false);
    }
    while (is_wsp(lexer->lookahead)) {
        lexer->advance(lexer, false);
    }
    lexer->result_symbol = RULE_INDENT;
    return lexer->lookahead == '=';
}
