// Original script_parser.cpp, script_scanner.cpp, and vuc_compiler.cpp .bss globals.
struct ASTProgram;
class FlexLexer;

int script_char;
void *script_lval;
int script_nerrs;
int script_line;
int asmBufferIndex;
ASTProgram *result;

static FlexLexer *lexer;

void vuc_lexer_bss_anchor(FlexLexer *p) {
    lexer = p;
}
