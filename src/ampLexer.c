#include "ampLexer.h"
#include "base\baseStrings.h"
#include "base\baseThreads.h"

#include "os\core\osCore.h"

str8 gAmpTokLexemeTable[] =
{
    [AMP_TOK_NULL_KW] = STR8_LIT_COMP_CONST("null"),
    [AMP_TOK_IF_KW] = STR8_LIT_COMP_CONST("if"),
    [AMP_TOK_ELSE_KW] = STR8_LIT_COMP_CONST("else"),
    [AMP_TOK_WHILE_KW] = STR8_LIT_COMP_CONST("while"),
    [AMP_TOK_FOR_KW] = STR8_LIT_COMP_CONST("for"),
    [AMP_TOK_IN_KW] = STR8_LIT_COMP_CONST("in"),
    [AMP_TOK_DEFER_KW] = STR8_LIT_COMP_CONST("defer"),
    [AMP_TOK_FN_KW] = STR8_LIT_COMP_CONST("fn"),
    [AMP_TOK_RET_KW] = STR8_LIT_COMP_CONST("return"),
    [AMP_TOK_BREAK_KW] = STR8_LIT_COMP_CONST("break"),
    [AMP_TOK_CONTINUE_KW] = STR8_LIT_COMP_CONST("continue"),
    [AMP_TOK_OPERATOR_KW] = STR8_LIT_COMP_CONST("operator"),
    [AMP_TOK_MATCH_KW] = STR8_LIT_COMP_CONST("match"),
    [AMP_TOK_CAST_KW] = STR8_LIT_COMP_CONST("cast"),
    [AMP_TOK_NAMESPACE_KW] = STR8_LIT_COMP_CONST("namespace"),
    [AMP_TOK_IMPORT_KW] = STR8_LIT_COMP_CONST("import"),
    [AMP_TOK_USING_KW] = STR8_LIT_COMP_CONST("using"),
    [AMP_TOK_IMMUT_KW] = STR8_LIT_COMP_CONST("immut"),
    [AMP_TOK_CONST_KW] = STR8_LIT_COMP_CONST("const"),
    [AMP_TOK_STRUCT_KW] = STR8_LIT_COMP_CONST("struct"),
    [AMP_TOK_UNION_KW] = STR8_LIT_COMP_CONST("union"),
    [AMP_TOK_ENUM_KW] = STR8_LIT_COMP_CONST("enum"),
    [AMP_TOK_VARIANT_KW] = STR8_LIT_COMP_CONST("variant"),
    [AMP_TOK_WITH_KW] = STR8_LIT_COMP_CONST("with"),
    [AMP_TOK_TYPEOF_KW] = STR8_LIT_COMP_CONST("typeof"),
    [AMP_TOK_SIZEOF_KW] = STR8_LIT_COMP_CONST("sizeof"),
    [AMP_TOK_DEFAULT_KW] = STR8_LIT_COMP_CONST("default"),
    [AMP_TOK_TYPEALIAS_KW] = STR8_LIT_COMP_CONST("typealias"),

    [AMP_TOK_VOID_KW] = STR8_LIT_COMP_CONST("void"),
    [AMP_TOK_BOOL_KW] = STR8_LIT_COMP_CONST("bool"),
    [AMP_TOK_I8_KW] = STR8_LIT_COMP_CONST("i8"),
    [AMP_TOK_I16_KW] = STR8_LIT_COMP_CONST("i16"),
    [AMP_TOK_I32_KW] = STR8_LIT_COMP_CONST("i32"),
    [AMP_TOK_I64_KW] = STR8_LIT_COMP_CONST("i64"),
    [AMP_TOK_U8_KW] = STR8_LIT_COMP_CONST("u8"),
    [AMP_TOK_U16_KW] = STR8_LIT_COMP_CONST("u16"),
    [AMP_TOK_U32_KW] = STR8_LIT_COMP_CONST("u32"),
    [AMP_TOK_U64_KW] = STR8_LIT_COMP_CONST("u64"),
    [AMP_TOK_F32_KW] = STR8_LIT_COMP_CONST("f64"),
    [AMP_TOK_F64_KW] = STR8_LIT_COMP_CONST("f664"),

    [AMP_TOK_INC_OP] = STR8_LIT_COMP_CONST("++"), // ++
    [AMP_TOK_DINC_OP] = STR8_LIT_COMP_CONST("--"), //--
    [AMP_TOK_LSHIFT_OP] = STR8_LIT_COMP_CONST("<<"), // <<
    [AMP_TOK_RSHIFT_OP] = STR8_LIT_COMP_CONST(">>"), // >>
    [AMP_TOK_NULL_CHECK_OP] = STR8_LIT_COMP_CONST("??"), // ??
    [AMP_TOK_NULL_ACCESS_OP] = STR8_LIT_COMP_CONST("?."), // ?.

    [AMP_TOK_AND_LOGOP] = STR8_LIT_COMP_CONST("&&"), // &&
    [AMP_TOK_OR_LOGOP] = STR8_LIT_COMP_CONST("||"), // ||
    [AMP_TOK_LESS_EQUAL_RELOP] = STR8_LIT_COMP_CONST("<="), // <=
    [AMP_TOK_GREAT_EQUAL_RELOP] = STR8_LIT_COMP_CONST(">="), // >=
    [AMP_TOK_EQUAL_RELOP] = STR8_LIT_COMP_CONST("=="), // ==
    [AMP_TOK_NOT_EQUAL_RELOP] = STR8_LIT_COMP_CONST("!="), // !=

    [AMP_TOK_MULT_ASSIGN] = STR8_LIT_COMP_CONST("*="), // *=
    [AMP_TOK_DIV_ASSIGN] = STR8_LIT_COMP_CONST("/="), // /=
    [AMP_TOK_MOD_ASSIGN] = STR8_LIT_COMP_CONST("%="), // %=
    [AMP_TOK_PLUS_ASSIGN] = STR8_LIT_COMP_CONST("+="), // +=
    [AMP_TOK_MINUS_ASSIGN] = STR8_LIT_COMP_CONST("-="), // -=
    [AMP_TOK_BIT_AND_ASSIGN] = STR8_LIT_COMP_CONST("&="), // &=
    [AMP_TOK_BIT_OR_ASSIGN] = STR8_LIT_COMP_CONST("|="), // |=
    [AMP_TOK_BIT_XOR_ASSIGN] = STR8_LIT_COMP_CONST("^="), // ^=
    [AMP_TOK_BIT_NOT_ASSIGN] = STR8_LIT_COMP_CONST("~="), // ~=

    [AMP_TOK_FAT_ARROW] = STR8_LIT_COMP_CONST("=>"), // =>
    [AMP_TOK_SKINNY_ARROW] = STR8_LIT_COMP_CONST("->"), // ->
    [AMP_TOK_2_DOTS] = STR8_LIT_COMP_CONST(".."), // ..
    [AMP_TOK_END_INPUT] = STR8_LIT_COMP_CONST("END OF INPUT"),
};

AmpLexerState *ampLexerInitFromFile(Arena *arena, str8 filePath, bool lexWhole)
{
    AmpLexerState *ret = arenaPushType(arena, AmpLexerState);

    ret->buffer = OSFileReadAll(arena, filePath);
    ret->ch = ' ';
    ret->currLocInBuffer = ret->buffer.data;
    ret->line = 1;
    ret->col = 1;
    ret->nextTokIndex = 0;
    ret->filePath = filePath;

    if (lexWhole)
    {
        ampLexerLexWholeBuffer(arena, ret);
    }

    return ret;
}
bool ampLexerLexWholeBuffer(Arena *arena, AmpLexerState *lexer)
{
    AmpTokChunkList tokChunks = {0};

    ArenaTemp temp = baseTempBegin(&arena, 1);
    {
        while((lexer->tok = ampLexerNextFromBuffer(lexer)).kind != AMP_TOK_END_INPUT)
        {
            AmpTokChunkListPushLast(arena, &tokChunks, lexer->tok);
        }

        AmpTokChunkListPushLast(arena, &tokChunks, lexer->tok);
    }
    baseTempEnd(temp);

    lexer->lexedToks = AmpTokChunkListFlattenToArray(arena, &tokChunks);
    lexer->tok = ampLexerNext(lexer);

    return true;
}

bool ampLexerAdvanceChar(AmpLexerState *lexerState)
{
    return ampLexerAdvanceCharEx(lexerState, 1);
}
bool ampLexerAdvanceCharEx(AmpLexerState *lexerState, u64 amount)
{
    while (amount-- > 0)
    {
        if(lexerState->currLocInBuffer > (lexerState->buffer.data + lexerState->buffer.len))
        {
            return false;
        }

        if(lexerState->ch == '\n')
        {
        lexerState->line++;
        lexerState->col = 0;
        }

        if((lexerState->ch != '\n') && (lexerState->ch != '\f') && (lexerState->ch != '\r'))
            lexerState->col++;

        lexerState->ch = *lexerState->currLocInBuffer;
        lexerState->currLocInBuffer++;
    }

    return true;
}
u8 ampLexerPeekChar(AmpLexerState *lexerState)
{
    return ampLexerPeekCharEx(lexerState, 1);
}
u8 ampLexerPeekCharEx(AmpLexerState *lexerState, u64 amount)
{
    return *((lexerState->currLocInBuffer - 1) + amount);
}

AmpTok ampLexerNextFromBuffer(AmpLexerState *lexerState)
{
LEX_START:
    while(lexerState->currLocInBuffer <= (lexerState->buffer.data + lexerState->buffer.len) 
          && (isspace(lexerState->ch) || lexerState->ch == '\0'))
    {
        ampLexerAdvanceChar(lexerState);
    }

    AmpTokPos pos = {.line = lexerState->line, .col = lexerState->col, .ownerLexer = lexerState, .tokRange.data = lexerState->currLocInBuffer - 1};
    AmpTok tok = {.pos = pos};

    if(lexerState->currLocInBuffer > (lexerState->buffer.data + lexerState->buffer.len))
    {
        tok.pos.tokRange.len = 0;
        tok.kind = AMP_TOK_END_INPUT;
        tok.lexeme = gAmpTokLexemeTable[AMP_TOK_END_INPUT];
    }
    else if(lexerState->ch == '/' && ampLexerPeekChar(lexerState) == '/')
    {
        while(lexerState->currLocInBuffer <= (lexerState->buffer.data + lexerState->buffer.len) 
              && (lexerState->ch != '\n' || lexerState->ch == '\0' ))
        {
            ampLexerAdvanceChar(lexerState);
        }

        goto LEX_START;
    }

    else if(lexerState->ch == '/' && ampLexerPeekChar(lexerState) == '*')
    {
        ampLexerAdvanceCharEx(lexerState, 2);

        u64 seen = 1;
        while (seen != 0 && 
               lexerState->currLocInBuffer <= (lexerState->buffer.data + lexerState->buffer.len))
        {
            u64 amountToAdv = 1;
            if(lexerState->ch == '/' && ampLexerPeekChar(lexerState) == '*')
            {
                seen++;
                amountToAdv = 2;
            }
            else if(lexerState->ch == '*' && ampLexerPeekChar(lexerState) == '/')
            {
                seen--;
                amountToAdv = 2;
            }

            ampLexerAdvanceCharEx(lexerState, amountToAdv);
        }
    }
    else if(lexerState->ch == '\'')
    {
        u64 tokLen = 1;
        if(!ampLexerAdvanceChar(lexerState)) goto LEX_START;

        if (lexerState->ch == '\\')
        {
            str8 charLitStr = {0};
            charLitStr.data = lexerState->currLocInBuffer - 1;
            charLitStr.len = 2;

            if(ampGetEscapeCharValue(charLitStr) == -1)
            {
                ampLexerError(lexerState, "Unregognised escape character '%S'\n", charLitStr);
            }
            
            tokLen += charLitStr.len;
            ampLexerAdvanceCharEx(lexerState, 2);
        }
        else
        {
            tokLen++;
            if(!ampLexerAdvanceChar(lexerState))
            {
                goto LEX_START;
            }
        }

        if (lexerState->ch != '\'')
        {
            ampLexerError(lexerState, "Expected closing qoute ' to end character literal\n");
        }

        ampLexerAdvanceChar(lexerState);
        tokLen += 1;

        str8 lexeme = {0};
        lexeme.data =  lexerState->currLocInBuffer - 1 - tokLen;
        lexeme.len = tokLen;

        tok.pos.tokRange.len = tokLen;
        tok.kind = AMP_TOK_CHAR_LIT;
        tok.lexeme = lexeme;
    }
    else if(lexerState->ch == '\"')
    {
        u64 tokLen = 1;
        if(!ampLexerAdvanceChar(lexerState)) goto LEX_START;

        while(lexerState->ch != '\"')
        {
            if (lexerState->ch == '\\')
            {
                str8 charLitStr = {0};
                charLitStr.data = lexerState->currLocInBuffer - 1;
                charLitStr.len = 2;

                if(ampGetEscapeCharValue(charLitStr) == '\"')
                {
                    tokLen++;
                    ampLexerAdvanceChar(lexerState);
                }
            }

            tokLen++;
            if(!ampLexerAdvanceChar(lexerState))
            {
                goto LEX_START;
            }
        }

        ampLexerAdvanceChar(lexerState);
        tokLen += 1;

        str8 lexeme = {0};
        lexeme.data =  lexerState->currLocInBuffer - 1 - tokLen;
        lexeme.len = tokLen;

        tok.pos.tokRange.len = tokLen;
        tok.kind = AMP_TOK_STR_LIT;
        tok.lexeme = lexeme;
    }
    else if(BASE_ISDIGIT(lexerState->ch))
    {
        u64 tokLen = 0;
        
        while(BASE_ISDIGIT(lexerState->ch) ||
              lexerState->ch == '_' ||
              lexerState->ch == '.')
        {
            tokLen++;
            ampLexerAdvanceChar(lexerState);
        }

        str8 lexeme = {0};
        lexeme.data =  lexerState->currLocInBuffer - 1 - tokLen;
        lexeme.len = tokLen;

        tok.kind = AMP_TOK_INT_LIT;
        tok.pos.tokRange.len = tokLen;
        tok.lexeme = lexeme;

        u64 containsDots = Str8CountOccurance(lexeme, STR8("."), 0);
        if (containsDots > 1)
        {
            ampLexerError(lexerState, "Invalid token, floating point number cant have multiple '.'\n");
        }
        else if(containsDots)
        {
            tok.kind = AMP_TOK_FLOAT_LIT;
        }
    }
    else
    {
        str8 lexeme = STR8_LIT("");
        u64 tokKind = 0;
        for(u64 i = AMP_TOK_KIND_START; i < BASE_ARRAY_SIZE(gAmpTokLexemeTable); i++)
        {
            u64 longestMatch = 0;
            if (gAmpTokLexemeTable[i].len > 0 && lexerState->ch == gAmpTokLexemeTable[i].data[0])
            {
                u64 charsLeftInBuffer = (lexerState->currLocInBuffer - 1) - lexerState->buffer.data + lexerState->buffer.len;
                if(charsLeftInBuffer >= gAmpTokLexemeTable[i].len)
                {
                    str8 l = baseStr8(lexerState->currLocInBuffer - 1, gAmpTokLexemeTable[i].len);
                    if(Str8Equals(l, gAmpTokLexemeTable[i], 0) && (l.len > longestMatch))
                    {
                        // for it to match with a keyword identifier,
                        // it should be a token, forexample
                        // fornite should not match with the keyword for, but for tnite should.
                        u8 nxtchar = ampLexerPeekCharEx(lexerState, l.len);
                        if ((isalnum(l.data[0]) || (l.data[0] == '_')) && (isalnum(nxtchar) || (nxtchar == '_')))
                        {
                            continue;
                        }

                        longestMatch = l.len;
                        lexeme = l;
                        tokKind = i;
                    }
                }
            }
        }

        // couldnt find one
        if (lexeme.len == 0)
        {
            u64 tokLen = 0;
            if(isalnum(lexerState->ch) || lexerState->ch == '_')
            {
                u8 nxtchar = ampLexerPeekCharEx(lexerState, tokLen);
                while(isalnum(nxtchar) || nxtchar == '_')
                {
                    tokLen++;
                    nxtchar = ampLexerPeekCharEx(lexerState, tokLen);
                }

                tokKind = AMP_TOK_IDEN;
            }
            else
            {
                tokKind = lexerState->ch;
                tokLen = 1;
            }

            lexeme.data =  lexerState->currLocInBuffer - 1;
            lexeme.len = tokLen;

            if(Str8Equals(STR8_LIT("false"), lexeme, 0) || Str8Equals(STR8_LIT("true"), lexeme, 0))
            {
                tokKind = AMP_TOK_BOOL_LIT;
            }
        }

        tok.kind = tokKind;
        tok.lexeme = lexeme;
        tok.pos.tokRange.len = lexeme.len;

        lexerState->ch = *((lexerState->currLocInBuffer += lexeme.len) - 1);
    }

    return tok;
}
AmpTok ampLexerNext(AmpLexerState *lexerState)
{
    return lexerState->tok = lexerState->lexedToks.data[lexerState->nextTokIndex++];
}
AmpTok ampLexerPeekEx(AmpLexerState *lexerState, u64 amount)
{
    if ((lexerState->nextTokIndex + (amount - 1)) >= lexerState->lexedToks.len)
    {
        return lexerState->lexedToks.data[lexerState->lexedToks.len - 1];
    }

    return lexerState->lexedToks.data[lexerState->nextTokIndex + (amount - 1)];
}
AmpTok ampLexerPeek(AmpLexerState *lexerState)
{
    return ampLexerPeekEx(lexerState, 1);
}

void ampLexerError(AmpLexerState *lexerState, char *fmt, ...)
{
    va_list args;
    va_start(args, fmt);

    baseEPrintf("{nu}%S (%lld, %lld)", lexerState->filePath, lexerState->line, lexerState->col);
    baseEPrintf("{rn}\n        --> Lexer Error:\033[0m ");
   
    ArenaTemp temp = baseTempBegin(null, 0);
    {
        i64 needed = stbsp_vsnprintf(null, 0, fmt, args) + 1;
        i8 *buf = arenaPush(temp.arena, needed);

        stbsp_vsnprintf(buf, (int)needed, fmt, args);

        baseEPrintf("%s", buf);
    }
    baseTempEnd(temp);
    
    va_end(args);
}