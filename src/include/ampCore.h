#ifndef AMP_CORE_H
#define AMP_CORE_H

#include "base\baseCore.h"
#include "base\baseMemory.h"
#include "base\baseStrings.h"

#define AMP_EMPTY_TOK ((AmpTok){0})

#define AMP_DIRECTIVE_FOREIGN STR8_LIT_COMP("foreign")
#define AMP_DIRECTIVE_TYPE STR8_LIT_COMP("type")

typedef enum AmpTokKind
{
    AMP_TOK_KIND_START = 257,
    AMP_TOK_INT_LIT = AMP_TOK_KIND_START,
    AMP_TOK_FLOAT_LIT,
    AMP_TOK_BOOL_LIT,
    AMP_TOK_STR_LIT,
    AMP_TOK_CHAR_LIT,
    
    AMP_TOK_IDEN,

    AMP_TOK_NULL_KW,
    AMP_TOK_IF_KW,
    AMP_TOK_ELSE_KW,
    AMP_TOK_WHILE_KW,
    AMP_TOK_FOR_KW,
    AMP_TOK_IN_KW,
    AMP_TOK_DEFER_KW,
    AMP_TOK_FN_KW,
    AMP_TOK_RET_KW,
    AMP_TOK_BREAK_KW,
    AMP_TOK_CONTINUE_KW,
    AMP_TOK_OPERATOR_KW,
    AMP_TOK_MATCH_KW,
    AMP_TOK_CAST_KW,
    AMP_TOK_NAMESPACE_KW,
    AMP_TOK_IMPORT_KW,
    AMP_TOK_USING_KW,
    AMP_TOK_IMMUT_KW,
    AMP_TOK_CONST_KW,
    AMP_TOK_STRUCT_KW,
    AMP_TOK_UNION_KW,
    AMP_TOK_ENUM_KW,
    AMP_TOK_VARIANT_KW,
    AMP_TOK_WITH_KW,
    AMP_TOK_TYPEOF_KW,
    AMP_TOK_SIZEOF_KW,
    AMP_TOK_DEFAULT_KW,
    AMP_TOK_TYPEALIAS_KW,

    AMP_TOK_VOID_KW,
    AMP_TOK_BOOL_KW,
    AMP_TOK_I8_KW,
    AMP_TOK_I16_KW,
    AMP_TOK_I32_KW,
    AMP_TOK_I64_KW,
    AMP_TOK_U8_KW,
    AMP_TOK_U16_KW,
    AMP_TOK_U32_KW,
    AMP_TOK_U64_KW,
    AMP_TOK_F32_KW,
    AMP_TOK_F64_KW,

    AMP_TOK_INC_OP, // ++
    AMP_TOK_DINC_OP, //--
    AMP_TOK_LSHIFT_OP, // <<
    AMP_TOK_RSHIFT_OP, // >>
    AMP_TOK_NULL_CHECK_OP, // ??
    AMP_TOK_NULL_ACCESS_OP, // ?.

    AMP_TOK_AND_LOGOP, // &&
    AMP_TOK_OR_LOGOP, // ||
    AMP_TOK_LESS_EQUAL_RELOP, // <=
    AMP_TOK_GREAT_EQUAL_RELOP, // >=
    AMP_TOK_EQUAL_RELOP, // ==
    AMP_TOK_NOT_EQUAL_RELOP, // !=

    AMP_TOK_MULT_ASSIGN, // *=
    AMP_TOK_DIV_ASSIGN, // /=
    AMP_TOK_MOD_ASSIGN, // %=
    AMP_TOK_PLUS_ASSIGN, // +=
    AMP_TOK_MINUS_ASSIGN, // -=
    AMP_TOK_BIT_AND_ASSIGN, // &=
    AMP_TOK_BIT_OR_ASSIGN, // |=
    AMP_TOK_BIT_XOR_ASSIGN, // ^=
    AMP_TOK_BIT_NOT_ASSIGN, // ~=

    AMP_TOK_FAT_ARROW, // =>
    AMP_TOK_SKINNY_ARROW, // ->
    AMP_TOK_2_DOTS, // ..
    
    AMP_TOK_END_INPUT,
}AmpTokKind;

typedef struct AmpTokPos
{
    struct AmpLexerState *ownerLexer;
    u64 line;
    u64 col;

    U8Array tokRange;
}AmpTokPos;

typedef struct AmpTok
{
    AmpTokKind kind;
    AmpTokPos pos;

    str8 lexeme;
}AmpTok;

BASE_CREATE_LL_DECLS(AmpTokList, AmpTok);
BASE_CREATE_ARRAY_VIEW_DECLS_DEFS(AmpTokArray, AmpTok);

typedef struct AmpTokChunkListNode
{
    struct AmpTokChunkListNode *next;
    struct AmpTokChunkListNode *prev;

    AmpTokArray chunk;
    u64 cap;
}AmpTokChunkListNode;

typedef struct AmpTokChunkList
{
    struct AmpTokChunkListNode *first;
    struct AmpTokChunkListNode *last;

    u64 len;
    u64 totalLen;
}AmpTokChunkList;

typedef struct AmpLexerState
{
    struct CLexerState *next;
    struct CLexerState *prev;

    str8 filePath;
    U8Array buffer;
    AmpTokArray lexedToks;

    AmpTok tok;
    u64 nextTokIndex;

    u8 ch;
    u64 line;
    u64 col;
    u8 *currLocInBuffer;
}AmpLexerState;

typedef struct AmpParserState
{
    struct AmpLexerState* lexed;
    struct AmpAstFile *ast;
}AmpParserState;

AmpTokArray AmpTokArraySkip(AmpTokArray arr, u64 amount);

void AmpTokChunkListPushLast(Arena *arena, AmpTokChunkList *l, AmpTok tok);
AmpTokArray AmpTokChunkListFlattenToArray(Arena *arena, AmpTokChunkList *l);

i64 ampGetEscapeCharValue(str8 escapeCharString);
str8 ampGetStr8RepFromTokLexeme(Arena *arena, AmpTok tok);

void ampPrintTokenRange(AmpTok start, AmpTok end);
#endif