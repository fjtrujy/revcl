#ifndef VUC_FLEX_LEXER_H
#define VUC_FLEX_LEXER_H
#include <iosfwd>

struct yy_buffer_state;
class FlexLexer {
public:
    virtual ~FlexLexer() {}
    virtual void yy_switch_to_buffer(yy_buffer_state *) = 0;
    virtual yy_buffer_state *yy_create_buffer(std::istream *, int) = 0;
    virtual void yy_delete_buffer(yy_buffer_state *) = 0;
    virtual void yyrestart(std::istream *) = 0;
    virtual int yylex() = 0;
    virtual void switch_streams(std::istream *, std::ostream *) = 0;
    int lineno() const { return yylineno; }
protected:
    char *yytext;             // +0x04
    int yyleng;               // +0x08
    int yylineno;             // +0x0c
    int yy_flex_debug;        // +0x10
};

class yyFlexLexer : public FlexLexer {
public:
    yyFlexLexer(std::istream *arg_yyin = 0, std::ostream *arg_yyout = 0);
    virtual ~yyFlexLexer();
    virtual void yy_switch_to_buffer(yy_buffer_state *new_buffer);
    virtual yy_buffer_state *yy_create_buffer(std::istream *s, int size);
    virtual void yy_delete_buffer(yy_buffer_state *b);
    virtual void yyrestart(std::istream *s);
    virtual int yylex();
    virtual void switch_streams(std::istream *new_in = 0, std::ostream *new_out = 0);
protected:
    virtual int LexerInput(char *buf, int max_size);
    virtual void LexerOutput(const char *buf, int size);
    virtual void LexerError(const char *msg);
    void yyunput(int c, char *buf_ptr);
    int yyinput();
    void yy_load_buffer_state();
    void yy_init_buffer(yy_buffer_state *b, std::istream *s);
    void yy_flush_buffer(yy_buffer_state *b);
    int yy_get_next_buffer();
    int yy_get_previous_state();
    int yy_try_NUL_trans(int current_state);

    int yy_start_stack_ptr;       // +0x14
    int yy_start_stack_depth;     // +0x18
    int *yy_start_stack;          // +0x1c
    std::istream *yyin;           // +0x20
    std::ostream *yyout;          // +0x24
    yy_buffer_state *yy_current_buffer; // +0x28
    char yy_hold_char;            // +0x2c
    int yy_n_chars;               // +0x30
    char *yy_c_buf_p;             // +0x34
    int yy_init;                  // +0x38
    int yy_start;                 // +0x3c
    int yy_did_buffer_switch_on_eof; // +0x40
    int yy_last_accepting_state;  // +0x44
    char *yy_last_accepting_cpos; // +0x48
    int *yy_state_buf;            // +0x4c
    int *yy_state_ptr;            // +0x50
    char *yy_full_match;          // +0x54
    int *yy_full_state;           // +0x58
    int yy_full_lp;               // +0x5c
    int yy_lp;                    // +0x60
    int yy_looking_for_trail_begin; // +0x64
    int yy_more_flag;             // +0x68
    int yy_more_len;              // +0x6c
    int yy_more_offset;           // +0x70
    int yy_prev_more_offset;      // +0x74
};
#endif
