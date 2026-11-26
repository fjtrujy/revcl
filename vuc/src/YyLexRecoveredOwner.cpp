// Byte-exact scanner body in a historical match-only source unit.
// The genuine NUL transition precedes yylex to recover GCC 3.3 register allocation.
// The DFA tables are external original data, not instruction substitutions.
#include <iostream>
#include <cstdlib>
#include "../src/MLGameString.h"
extern const short yy_accept[], yy_base[], yy_def[], yy_chk[], yy_nxt[];
extern const int yy_ec[], yy_meta[];
extern char asmBuffer[];
extern int asmBufferIndex;
extern const char *script_lval;
struct yy_buffer_state {
    std::istream *yy_input_file;
    char *yy_ch_buf, *yy_buf_pos;
    int yy_buf_size, yy_n_chars, yy_is_our_buffer, yy_is_interactive;
    int yy_at_bol, yy_fill_buffer, yy_buffer_status;
};
class yyFlexLexer {
public:
    virtual ~yyFlexLexer();
    virtual void yy_switch_to_buffer(yy_buffer_state *);
    virtual yy_buffer_state *yy_create_buffer(std::istream *,int);
    virtual void yy_delete_buffer(yy_buffer_state *);
    virtual void yyrestart(std::istream *);
    virtual int yylex();
    virtual void switch_streams(std::istream *,std::ostream *);
    virtual int LexerInput(char *,int);
    virtual void LexerOutput(const char *,int);
    virtual void LexerError(const char *);
    int yyinput();
    void yyunput(int,char *);
    int yy_get_previous_state();
    int yy_try_NUL_trans(int);
    int yy_get_next_buffer();
    void yy_load_buffer_state();
private:
    char *yytext;
    int yyleng, yylineno;
    char reserved[16];
    std::istream *yyin;
    std::ostream *yyout;
    yy_buffer_state *yy_current_buffer;
    char yy_hold_char;
    int yy_n_chars;
    char *yy_c_buf_p;
    int yy_init, yy_start, yy_did_buffer_switch_on_eof;
    int yy_last_accepting_state;
    char *yy_last_accepting_cpos;
};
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
