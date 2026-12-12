#include <iostream>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <new>
#include "MLGameString.h"

extern const char *script_lval;
static void yy_flex_free(void *);
extern char asmBuffer[65536];
extern int asmBufferIndex;

struct yy_buffer_state {
    std::istream *yy_input_file;
    char *yy_ch_buf;
    char *yy_buf_pos;
    int yy_buf_size;
    int yy_n_chars;
    int yy_is_our_buffer;
    int yy_is_interactive;
    int yy_at_bol;
    int yy_fill_buffer;
    int yy_buffer_status;
};

class FlexLexer {
public:
    virtual ~FlexLexer() {}
    virtual void yy_switch_to_buffer(yy_buffer_state *) = 0;
    virtual yy_buffer_state *yy_create_buffer(std::istream *, int) = 0;
    virtual void yy_delete_buffer(yy_buffer_state *) = 0;
    virtual void yyrestart(std::istream *) = 0;
    virtual int yylex() = 0;
    virtual void switch_streams(std::istream *, std::ostream *) = 0;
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

static const short yy_accept[141] = {
    0, 0, 0, 63, 61, 1, 56, 58, 57, 9, 6, 18,
    19, 4, 2, 17, 3, 22, 5, 52, 52, 16, 15, 11,
    36, 10, 55, 20, 21, 55, 55, 55, 55, 55, 55, 55,
    55, 55, 55, 55, 55, 31, 7, 32, 1, 14, 25, 39,
    23, 37, 24, 38, 53, 60, 59, 53, 52, 0, 0, 13,
    8, 12, 55, 55, 55, 55, 55, 29, 55, 55, 55, 55,
    27, 55, 55, 55, 55, 55, 55, 55, 55, 55, 55, 26,
    0, 53, 0, 53, 52, 51, 55, 55, 55, 55, 55, 55,
    30, 55, 46, 55, 55, 55, 55, 55, 35, 55, 55, 0,
    53, 47, 55, 55, 33, 55, 55, 55, 55, 34, 54, 49,
    55, 48, 55, 41, 43, 44, 55, 55, 55, 28, 45, 42,
    40, 55, 55, 55, 0, 0, 0, 50, 0
};

static const int yy_ec[256] = {
    0, 1, 1, 1, 1, 1, 1, 1, 1, 2, 3, 1,
    4, 5, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 6, 7, 1, 1,
    1, 1, 8, 1, 9, 10, 11, 12, 13, 14, 15, 16,
    17, 18, 18, 18, 19, 18, 18, 18, 18, 18, 20, 21,
    22, 23, 24, 1, 1, 25, 25, 25, 25, 26, 25, 27,
    27, 27, 27, 27, 27, 27, 27, 27, 27, 27, 27, 27,
    27, 27, 27, 27, 27, 27, 27, 28, 1, 29, 1, 30,
    1, 31, 32, 33, 34, 35, 36, 37, 38, 39, 27, 40,
    41, 42, 43, 44, 45, 27, 46, 47, 48, 49, 50, 51,
    52, 27, 27, 53, 54, 55, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1
};

static const int yy_meta[56] = {
    0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 2, 2, 2, 1, 1, 1, 1,
    1, 2, 2, 3, 1, 1, 3, 2, 2, 2, 2, 2,
    2, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3,
    3, 3, 3, 3, 3, 1, 1, 1
};

static const short yy_base[143] = {
    0, 0, 0, 202, 203, 54, 203, 203, 203, 178, 192, 203,
    203, 176, 45, 203, 44, 44, 48, 54, 59, 203, 203, 175,
    174, 173, 0, 203, 203, 148, 35, 150, 149, 151, 51, 48,
    156, 37, 27, 55, 152, 203, 135, 203, 91, 203, 203, 203,
    203, 203, 203, 203, 83, 203, 203, 86, 96, 111, 0, 203,
    203, 203, 0, 146, 143, 151, 142, 0, 137, 142, 138, 135,
    0, 135, 131, 130, 142, 127, 132, 127, 127, 133, 132, 203,
    120, 203, 123, 126, 0, 0, 126, 135, 118, 129, 116, 131,
    0, 117, 0, 111, 116, 123, 109, 117, 0, 121, 113, 129,
    132, 0, 113, 104, 0, 101, 87, 87, 81, 0, 0, 0,
    89, 0, 89, 0, 0, 101, 69, 73, 67, 0, 0, 0,
    0, 73, 73, 92, 57, 45, 39, 203, 203, 167, 63
};

static const short yy_def[143] = {
    0, 140, 1, 140, 140, 140, 140, 140, 140, 140, 140, 140,
    140, 140, 140, 140, 140, 140, 140, 140, 140, 140, 140, 140,
    140, 140, 141, 140, 140, 141, 141, 141, 141, 141, 141, 141,
    141, 141, 141, 141, 141, 140, 140, 140, 140, 140, 140, 140,
    140, 140, 140, 140, 140, 140, 140, 140, 140, 140, 142, 140,
    140, 140, 141, 141, 141, 141, 141, 141, 141, 141, 141, 141,
    141, 141, 141, 141, 141, 141, 141, 141, 141, 141, 141, 140,
    140, 140, 140, 140, 142, 141, 141, 141, 141, 141, 141, 141,
    141, 141, 141, 141, 141, 141, 141, 141, 141, 141, 141, 140,
    140, 141, 141, 141, 141, 141, 141, 141, 141, 141, 141, 141,
    141, 141, 141, 141, 141, 141, 141, 141, 141, 141, 141, 141,
    141, 141, 141, 141, 140, 140, 140, 140, 0, 140, 140
};

static const short yy_nxt[259] = {
    0, 4, 5, 6, 7, 8, 5, 9, 10, 11, 12, 13,
    14, 15, 16, 17, 18, 19, 20, 20, 21, 22, 23, 24,
    25, 26, 26, 26, 27, 28, 4, 29, 30, 31, 32, 33,
    34, 26, 26, 35, 26, 26, 26, 26, 26, 26, 36, 26,
    37, 38, 39, 40, 26, 41, 42, 43, 44, 48, 50, 53,
    44, 52, 52, 52, 54, 88, 78, 51, 49, 55, 79, 56,
    56, 56, 55, 76, 56, 56, 56, 64, 57, 65, 69, 77,
    72, 57, 80, 139, 138, 57, 73, 74, 70, 44, 57, 71,
    137, 44, 136, 81, 52, 52, 52, 52, 52, 52, 58, 135,
    134, 84, 133, 55, 57, 56, 56, 56, 132, 131, 84, 85,
    130, 57, 57, 86, 129, 86, 128, 127, 87, 87, 87, 57,
    107, 126, 107, 125, 118, 108, 108, 108, 87, 87, 87, 87,
    87, 87, 108, 108, 108, 108, 108, 108, 124, 123, 122, 121,
    120, 119, 118, 117, 116, 115, 114, 113, 112, 111, 110, 109,
    85, 62, 62, 106, 105, 104, 103, 102, 101, 100, 99, 98,
    97, 96, 95, 94, 93, 92, 91, 90, 89, 83, 82, 75,
    68, 67, 66, 63, 61, 60, 59, 47, 46, 45, 140, 3,
    140, 140, 140, 140, 140, 140, 140, 140, 140, 140, 140, 140,
    140, 140, 140, 140, 140, 140, 140, 140, 140, 140, 140, 140,
    140, 140, 140, 140, 140, 140, 140, 140, 140, 140, 140, 140,
    140, 140, 140, 140, 140, 140, 140, 140, 140, 140, 140, 140,
    140, 140, 140, 140, 140, 140, 140
};

static const short yy_chk[259] = {
    0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 5, 14, 16, 18,
    5, 17, 17, 17, 18, 142, 38, 16, 14, 19, 38, 19,
    19, 19, 20, 37, 20, 20, 20, 30, 19, 30, 34, 37,
    35, 20, 39, 138, 137, 19, 35, 35, 34, 44, 20, 34,
    136, 44, 135, 39, 52, 52, 52, 55, 55, 55, 19, 134,
    133, 52, 128, 56, 55, 56, 56, 56, 127, 126, 52, 52,
    125, 55, 56, 57, 122, 57, 120, 116, 57, 57, 57, 56,
    84, 115, 84, 114, 113, 84, 84, 84, 86, 86, 86, 87,
    87, 87, 107, 107, 107, 108, 108, 108, 111, 110, 106, 105,
    103, 102, 101, 100, 99, 97, 95, 94, 93, 92, 91, 90,
    108, 141, 141, 82, 81, 80, 79, 78, 77, 76, 75, 74,
    73, 71, 70, 69, 68, 66, 65, 64, 63, 42, 40, 36,
    33, 32, 31, 29, 25, 24, 23, 13, 10, 9, 3, 140,
    140, 140, 140, 140, 140, 140, 140, 140, 140, 140, 140, 140,
    140, 140, 140, 140, 140, 140, 140, 140, 140, 140, 140, 140,
    140, 140, 140, 140, 140, 140, 140, 140, 140, 140, 140, 140,
    140, 140, 140, 140, 140, 140, 140, 140, 140, 140, 140, 140,
    140, 140, 140, 140, 140, 140, 140
};

int yyFlexLexer::yylex()
{
    int yy_current_state;
    char *yy_cp, *yy_bp;
    int yy_act;
    if (yy_init) {
        yy_init=0;
        if (!yy_start) yy_start=1;
        if (!yyin) yyin=&std::cin;
        if (!yyout) yyout=&std::cout;
        if (!yy_current_buffer) yy_current_buffer=yy_create_buffer(yyin,16384);
        yy_load_buffer_state();
    }
    for (;;) {
        yy_cp=yy_c_buf_p;
        *yy_cp=yy_hold_char;
        yy_bp=yy_cp;
        yy_current_state=yy_start;
yy_match:
        do {
            unsigned char yy_c=yy_ec[(unsigned char)*yy_cp];
            if (yy_accept[yy_current_state]) {
                yy_last_accepting_state=yy_current_state;
                yy_last_accepting_cpos=yy_cp;
            }
            while (yy_chk[yy_base[yy_current_state]+yy_c]!=yy_current_state) {
                yy_current_state=yy_def[yy_current_state];
                if (yy_current_state>140) yy_c=yy_meta[yy_c];
            }
            yy_current_state=yy_nxt[yy_base[yy_current_state]+yy_c];
            ++yy_cp;
        } while (yy_base[yy_current_state]!=203);
yy_find_action:
        yy_act=yy_accept[yy_current_state];
        if (!yy_act) {
            yy_cp=yy_last_accepting_cpos;
            yy_current_state=yy_last_accepting_state;
            yy_act=yy_accept[yy_current_state];
        }
        yytext=yy_bp;
        yyleng=yy_cp-yy_bp;
        yy_hold_char=*yy_cp;
        *yy_cp=0;
        yy_c_buf_p=yy_cp;
yy_do_action:
        switch (yy_act) {
        case 0:
            *yy_cp=yy_hold_char;
            yy_cp=yy_last_accepting_cpos;
            yy_current_state=yy_last_accepting_state;
            goto yy_find_action;
        case 1: break;
        case 2: return '+';
        case 3: return '-';
        case 4: return '*';
        case 5: return '/';
        case 6: return '&';
        case 7: return '|';
        case 8: return 0x121;
        case 9: return '!';
        case 10: return '>';
        case 11: return '<';
        case 12: return 0x126;
        case 13: return 0x127;
        case 14: return 0x122;
        case 15: return ';';
        case 16: return ':';
        case 17: return ',';
        case 18: return '(';
        case 19: return ')';
        case 20: return '[';
        case 21: return ']';
        case 22: return '.';
        case 23: return 0x11e;
        case 24: return 0x11f;
        case 25: return 0x124;
        case 26: return 0x123;
        case 27: return 0x101;
        case 28: return 0x119;
        case 29: return 0x102;
        case 30: return 0x103;
        case 31: return 0x104;
        case 32: return 0x105;
        case 33: return 0x106;
        case 34: return 0x107;
        case 35: return 0x108;
        case 36: return 0x109;
        case 37: return 0x10a;
        case 38: return 0x10b;
        case 39: return 0x10c;
        case 40: return 0x11a;
        case 41: return 0x11d;
        case 42: return 0x11b;
        case 43: return 0x11c;
        case 44: return 0x111;
        case 45: return 0x112;
        case 46: return 0x113;
        case 47: return 0x115;
        case 48: return 0x116;
        case 49: return 0x114;
        case 50: return 0x114;
        case 51: {
            int c;
            while ((c=yyinput())!=0) {
                if (c=='\n') ++yylineno;
                if (c=='{') {
                    asmBufferIndex=0;
                    while ((c=yyinput())!=0) {
                        if (c=='\n') ++yylineno;
                        if (c=='}') {
                            asmBuffer[asmBufferIndex]=0;
                            break;
                        }
                        asmBuffer[asmBufferIndex++]=c;
                    }
                    break;
                }
            }
            return 0x120;
        }
        case 52: {
            const char *text=yytext;
            script_lval=MLGameString(text,false).c_str();
            return 0x10f;
        }
        case 53: {
            const char *text=yytext;
            script_lval=MLGameString(text,false).c_str();
            return 0x10d;
        }
        case 54: {
            const char *text=yytext;
            script_lval=MLGameString(text,false).c_str();
            return 0x10e;
        }
        case 55: {
            const char *text=yytext;
            script_lval=MLGameString(text,false).c_str();
            return 0x110;
        }
        case 56: ++yylineno; break;
        case 57: break;
        case 58: break;
        case 59: while (yyinput()!='\n') {} ++yylineno; break;
        case 60: {
            int depth=1;
            int c;
            while ((c=yyinput())!=0) {
                if (c=='\n') ++yylineno;
                else if (c=='*') {
                    c=yyinput();
                    if(c=='/') { if(--depth==0) break; }
                    else yyunput(c,yytext);
                } else if(c=='/') {
                    c=yyinput();
                    if(c=='*') ++depth;
                    else yyunput(c,yytext);
                } else if(c==-1) {
                    std::cerr << "Error: not closing nested comments! nesting depth is still " << depth << std::endl;
                    std::exit(0);
                }
            }
            break;
        }
        case 61: return 0x118;
        case 62: LexerOutput(yytext,yyleng); break;
        case 63: {
            int yy_amount_of_matched_text=yy_cp-yytext-1;
            *yy_cp=yy_hold_char;
            if (yy_current_buffer->yy_buffer_status==0) {
                yy_n_chars=yy_current_buffer->yy_n_chars;
                yy_current_buffer->yy_input_file=yyin;
                yy_current_buffer->yy_buffer_status=1;
            }
            if (yy_c_buf_p<=&yy_current_buffer->yy_ch_buf[yy_n_chars]) {
                yy_c_buf_p=yytext+yy_amount_of_matched_text;
                yy_current_state=yy_get_previous_state();
                int yy_next_state=yy_try_NUL_trans(yy_current_state);
                yy_bp=yytext;
                if (yy_next_state) {
                    yy_cp=++yy_c_buf_p;
                    yy_current_state=yy_next_state;
                    goto yy_match;
                }
                yy_cp=yy_c_buf_p;
                goto yy_find_action;
            }
            switch (yy_get_next_buffer()) {
            case 1:
                yy_did_buffer_switch_on_eof=0;
                yy_c_buf_p=yytext;
                yy_act=64+(yy_start-1)/2;
                goto yy_do_action;
            case 0:
                yy_c_buf_p=yytext+yy_amount_of_matched_text;
                yy_current_state=yy_get_previous_state();
                yy_cp=yy_c_buf_p;
                yy_bp=yytext;
                goto yy_match;
            case 2:
                yy_c_buf_p=&yy_current_buffer->yy_ch_buf[yy_n_chars];
                yy_current_state=yy_get_previous_state();
                yy_cp=yy_c_buf_p;
                yy_bp=yytext;
                goto yy_find_action;
            }
            break;
        }
        case 64: return 0;
        default:
            LexerError("fatal flex scanner internal error--no action found");
            break;
        }
    }
}


yyFlexLexer::yyFlexLexer(std::istream *arg_yyin, std::ostream *arg_yyout)
{
    yyin = arg_yyin;
    yyout = arg_yyout;
    yy_c_buf_p = 0;
    yy_init = 1;
    yy_start = 0;
    yy_flex_debug = 0;
    yylineno = 1;
    yy_did_buffer_switch_on_eof = 0;
    yy_looking_for_trail_begin = 0;
    yy_more_flag = 0;
    yy_more_len = 0;
    yy_more_offset = yy_prev_more_offset = 0;
    yy_start_stack_ptr = yy_start_stack_depth = 0;
    yy_start_stack = 0;
    yy_current_buffer = 0;
    yy_state_buf = 0;
}

yyFlexLexer::~yyFlexLexer()
{
    ::operator delete(yy_state_buf);
    yy_delete_buffer(yy_current_buffer);
}

void yyFlexLexer::switch_streams(std::istream *new_in, std::ostream *new_out)
{
    if (new_in) {
        yy_delete_buffer(yy_current_buffer);
        yy_switch_to_buffer(yy_create_buffer(new_in, 16384));
    }
    if (new_out)
        yyout = new_out;
}

int yyFlexLexer::LexerInput(char *buf, int max_size)
{
    if (yyin->eof() || yyin->fail())
        return 0;
    yyin->get(buf[0]);
    if (yyin->eof())
        return 0;
    if (yyin->bad())
        return -1;
    else
        return 1;
}

void yyFlexLexer::LexerOutput(const char *buf, int size)
{
    yyout->write(buf, size);
}

static inline void *yy_flex_realloc(void *p, unsigned size)
{
    return std::realloc(p, size);
}

int yyFlexLexer::yy_get_next_buffer()
{
    char *dest = yy_current_buffer->yy_ch_buf;
    char *source = yytext;
    int number_to_move, i;
    int ret_val;
    if (yy_c_buf_p > &yy_current_buffer->yy_ch_buf[yy_n_chars + 1])
        LexerError("fatal flex scanner internal error--end of buffer missed");
    if (yy_current_buffer->yy_fill_buffer == 0) {
        if (yy_c_buf_p - yytext == 1)
            return 1;
        else
            return 2;
    }
    number_to_move = (int)(yy_c_buf_p - yytext) - 1;
    for (i = 0; i < number_to_move; ++i)
        *(dest++) = *(source++);
    if (yy_current_buffer->yy_buffer_status == 2)
        yy_current_buffer->yy_n_chars = yy_n_chars = 0;
    else {
        int num_to_read = yy_current_buffer->yy_buf_size - number_to_move - 1;
        while (num_to_read <= 0) {
            yy_buffer_state *b = yy_current_buffer;
            int current_offset = yy_c_buf_p - b->yy_ch_buf;
            if (b->yy_is_our_buffer) {
                if (2 * b->yy_buf_size <= 0)
                    b->yy_buf_size += ((unsigned)b->yy_buf_size >> 3);
                else
                    b->yy_buf_size *= 2;
                b->yy_ch_buf = (char*) yy_flex_realloc(b->yy_ch_buf, b->yy_buf_size + 2);
            } else
                b->yy_ch_buf = 0;
            if (!b->yy_ch_buf)
                LexerError("fatal error - scanner input buffer overflow");
            yy_c_buf_p = &b->yy_ch_buf[current_offset];
            num_to_read = yy_current_buffer->yy_buf_size - number_to_move - 1;
        }
        if (num_to_read > 8192)
            num_to_read = 8192;
        yy_n_chars = LexerInput(&yy_current_buffer->yy_ch_buf[number_to_move], num_to_read);
        if (yy_n_chars < 0)
            LexerError("input in flex scanner failed");
        yy_current_buffer->yy_n_chars = yy_n_chars;
    }
    if (yy_n_chars == 0) {
        if (number_to_move == 0) {
            ret_val = 1;
            yyrestart(yyin);
        } else {
            ret_val = 2;
            yy_current_buffer->yy_buffer_status = 2;
        }
    } else
        ret_val = 0;
    yy_n_chars += number_to_move;
    yy_current_buffer->yy_ch_buf[yy_n_chars] = 0;
    yy_current_buffer->yy_ch_buf[yy_n_chars + 1] = 0;
    yytext = &yy_current_buffer->yy_ch_buf[0];
    return ret_val;
}


int yyFlexLexer::yy_get_previous_state()
{
    int yy_current_state = yy_start;
    for (char *yy_cp = yytext; yy_cp < yy_c_buf_p; ++yy_cp) {
        unsigned char yy_ch = *yy_cp;
        unsigned char yy_c = 1;
        if (yy_ch)
            yy_c = yy_ec[yy_ch];
        if (yy_accept[yy_current_state]) {
            yy_last_accepting_state = yy_current_state;
            yy_last_accepting_cpos = yy_cp;
        }
        while (yy_chk[yy_base[yy_current_state] + yy_c] != yy_current_state) {
            yy_current_state = yy_def[yy_current_state];
            if (yy_current_state > 140)
                yy_c = yy_meta[yy_c];
        }
        yy_current_state = yy_nxt[yy_base[yy_current_state] + yy_c];
    }
    return yy_current_state;
}

int yyFlexLexer::yy_try_NUL_trans(int yy_current_state)
{
    unsigned char yy_c = 1;
    char *yy_cp = yy_c_buf_p;
    if (yy_accept[yy_current_state]) {
        yy_last_accepting_state = yy_current_state;
        yy_last_accepting_cpos = yy_cp;
    }
    while (yy_chk[yy_base[yy_current_state] + yy_c] != yy_current_state) {
        yy_current_state = yy_def[yy_current_state];
        if (yy_current_state > 140)
            yy_c = yy_meta[yy_c];
    }
    yy_current_state = yy_nxt[yy_base[yy_current_state] + yy_c];
    return yy_current_state == 140 ? 0 : yy_current_state;
}

void yyFlexLexer::yyunput(int c, char *yy_bp)
{
    char *yy_cp = yy_c_buf_p;
    *yy_cp = yy_hold_char;
    if (yy_cp < yy_current_buffer->yy_ch_buf + 2) {
        int number_to_move = yy_n_chars + 2;
        char *dest = &yy_current_buffer->yy_ch_buf[yy_current_buffer->yy_buf_size + 2];
        char *source = &yy_current_buffer->yy_ch_buf[number_to_move];
        while (source > yy_current_buffer->yy_ch_buf)
            *--dest = *--source;
        yy_cp += (dest - source);
        yy_bp += (dest - source);
        yy_n_chars = yy_current_buffer->yy_buf_size;
        yy_current_buffer->yy_n_chars = yy_n_chars;
        if (yy_cp < yy_current_buffer->yy_ch_buf + 2)
            LexerError("flex scanner push-back overflow");
    }
    *--yy_cp = c;
    yytext = yy_bp;
    yy_hold_char = *yy_cp;
    yy_c_buf_p = yy_cp;
}

int yyFlexLexer::yyinput()
{
    int c;
    *yy_c_buf_p = yy_hold_char;
    if (*yy_c_buf_p == 0) {
        if (yy_c_buf_p < &yy_current_buffer->yy_ch_buf[yy_n_chars]) {
            *yy_c_buf_p = 0;
        } else {
            int offset = yy_c_buf_p - yytext;
            ++yy_c_buf_p;
            switch (yy_get_next_buffer()) {
            case 2:
                yyrestart(yyin);
            case 1:
                return -1;
            case 0:
                yy_c_buf_p = yytext + offset;
                break;
            }
        }
    }
    c = (unsigned char)*yy_c_buf_p;
    *yy_c_buf_p = 0;
    yy_hold_char = *++yy_c_buf_p;
    return c;
}

void yyFlexLexer::yyrestart(std::istream *input_file)
{
    if (!yy_current_buffer)
        yy_current_buffer = yy_create_buffer(yyin, 16384);
    yy_init_buffer(yy_current_buffer, input_file);
    yy_load_buffer_state();
}

void yyFlexLexer::yy_switch_to_buffer(yy_buffer_state *new_buffer)
{
    if (yy_current_buffer == new_buffer)
        return;
    if (yy_current_buffer) {
        *yy_c_buf_p = yy_hold_char;
        yy_current_buffer->yy_buf_pos = yy_c_buf_p;
        yy_current_buffer->yy_n_chars = yy_n_chars;
    }
    yy_current_buffer = new_buffer;
    yy_load_buffer_state();
    yy_did_buffer_switch_on_eof = 1;
}

void yyFlexLexer::yy_load_buffer_state()
{
    yy_n_chars = yy_current_buffer->yy_n_chars;
    yytext = yy_c_buf_p = yy_current_buffer->yy_buf_pos;
    yyin = yy_current_buffer->yy_input_file;
    yy_hold_char = *yy_c_buf_p;
}

yy_buffer_state *yyFlexLexer::yy_create_buffer(std::istream *file, int size)
{
    yy_buffer_state *b = (yy_buffer_state *)std::malloc(sizeof(yy_buffer_state));
    if (!b)
        LexerError("out of dynamic memory in yy_create_buffer()");
    b->yy_buf_size = size;
    b->yy_ch_buf = (char *)std::malloc(b->yy_buf_size + 2);
    if (!b->yy_ch_buf)
        LexerError("out of dynamic memory in yy_create_buffer()");
    b->yy_is_our_buffer = 1;
    yy_init_buffer(b, file);
    return b;
}

void yyFlexLexer::yy_delete_buffer(yy_buffer_state *b)
{
    if (!b)
        return;
    if (b == yy_current_buffer)
        yy_current_buffer = 0;
    if (b->yy_is_our_buffer)
        yy_flex_free(b->yy_ch_buf);
    yy_flex_free(b);
}

void yyFlexLexer::yy_init_buffer(yy_buffer_state *b, std::istream *file)
{
    yy_flush_buffer(b);
    b->yy_input_file = file;
    b->yy_fill_buffer = 1;
    b->yy_is_interactive = 0;
}

void yyFlexLexer::yy_flush_buffer(yy_buffer_state *b)
{
    if (!b)
        return;
    b->yy_n_chars = 0;
    b->yy_ch_buf[yy_more_len] = 0;
    b->yy_ch_buf[yy_more_len + 1] = 0;
    b->yy_buf_pos = &b->yy_ch_buf[0];
    b->yy_at_bol = 1;
    b->yy_buffer_status = 0;
    if (b == yy_current_buffer)
        yy_load_buffer_state();
}

void yyFlexLexer::LexerError(const char *msg)
{
    std::cerr << msg << '\n';
    std::exit(2);
}


static void yy_flex_free(void *ptr)
{
    std::free(ptr);
}
