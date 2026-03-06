#include "ampParser.h"
#include "base\baseMemory.h"
#include "base\baseThreads.h"
#include "base\baseStrings.h"

AmpParserState *ampParserInitFromFile(Arena *arena, str8 filePath, bool parseWhole)
{
    AmpLexerState *ls = ampLexerInitFromFile(arena,
                                             filePath,
                                             true);

    AmpParserState *ps = arenaPushType(arena, AmpParserState);
    ps->lexed = ls;

    if (parseWhole)
    {
        ps->ast = ampParseLexedFile(arena, ps);
    }

    return ps;
}

AmpAstFile *ampParseLexedFile(Arena *arena, AmpParserState *ps)
{
    AmpAstFile *ret = arenaPushType(arena, AmpAstFile);
    if(PARSER_MATCH_TOK(ps, AMP_TOK_NAMESPACE_KW))
    {
        ret->startTok = PARSER_CURR_TOK(ps);

        PARSER_ADV_TOK(ps);

        ret->ns.expr = ampParseNamespaceExpr(arena, ps);
        // todo with block etc

        if (!PARSER_MATCH_TOK(ps, ';'))
        {
            PARSER_ERROR_EXPECTED(ps, "';' after namespace", PARSER_CURR_TOK(ps));
        }
        else
        {
            PARSER_ADV_TOK(ps);
        }
    }

    ret->decls = ampParseDeclList(arena, ps, AMP_TOK_END_INPUT);
    ret->endTok = BASE_ANY_PTR(ret->decls) ? ret->decls->last->val->endTok : AMP_EMPTY_TOK;

    return ret;
}

AmpTokList *ampParseIdenList(Arena *arena, AmpParserState *ps, AmpTokKind seperator)
{
    AmpTokList *toklist = arenaPushType(arena, AmpTokList);

    if (PARSER_MATCH_TOK(ps, AMP_TOK_IDEN))
    {
        AmpTokListPushLast(arena, toklist, PARSER_CURR_TOK(ps));
        PARSER_ADV_TOK(ps);
    }
    else
    {
        PARSER_ERROR_EXPECTED(ps, "identifier", PARSER_CURR_TOK(ps));
    }

    while(PARSER_MATCH_TOK(ps, seperator))
    {
        PARSER_ADV_TOK(ps);

        if (PARSER_MATCH_TOK(ps, AMP_TOK_IDEN))
        {
            AmpTokListPushLast(arena, toklist, PARSER_CURR_TOK(ps));
            PARSER_ADV_TOK(ps);
        }
        else
        {
            PARSER_ERROR_EXPECTED(ps, "identifier", PARSER_CURR_TOK(ps));
        }
    }

    return toklist;
}
AmpAstNamespaceExpr *ampParseNamespaceExpr(Arena *arena, AmpParserState *ps)
{
    AmpAstNamespaceExpr *ret = arenaPushType(arena, AmpAstNamespaceExpr);
    ret->idens = ampParseIdenList(arena, ps, '.');
    ret->startTok = (BASE_PTR_LL_FIRST(ret->idens, AMP_EMPTY_TOK));
    ret->endTok = (BASE_PTR_LL_LAST(ret->idens, AMP_EMPTY_TOK));

    return ret;
}
AmpAstNamespaceExprPtrList *ampParseNonEmptyNamespaceExprList(Arena *arena, AmpParserState *ps, AmpTokKind seperator)
{
    AmpAstNamespaceExprPtrList *nsexprList = arenaPushType(arena, AmpAstNamespaceExprPtrList);

    if (PARSER_MATCH_TOK(ps, AMP_TOK_IDEN))
    {
        AmpAstNamespaceExprPtrListPushLast(arena, nsexprList, ampParseNamespaceExpr(arena, ps));
    }
    else
    {
        PARSER_ERROR_EXPECTED(ps, "identifier", PARSER_CURR_TOK(ps));
    }

    while(PARSER_MATCH_TOK(ps, seperator))
    {
        PARSER_ADV_TOK(ps);

        if (PARSER_MATCH_TOK(ps, AMP_TOK_IDEN))
        {
            AmpAstNamespaceExprPtrListPushLast(arena, nsexprList, ampParseNamespaceExpr(arena, ps));
        }
        else
        {
            PARSER_ERROR_EXPECTED(ps, "identifier", PARSER_CURR_TOK(ps));
        }
    }

    return nsexprList;
}

AmpAstDirective *ampParseDirective(Arena *arena, AmpParserState *ps)
{
    AmpAstDirective *directive = AST_DIRECTIVE_ZERO;

    if (PARSER_MATCH_TOK(ps, '#'))
    {
        AmpTok start = PARSER_CURR_TOK(ps);
        PARSER_ADV_TOK(ps);

        if (PARSER_MATCH_TOK(ps, AMP_TOK_IDEN))
        {
            AmpTok iden = PARSER_CURR_TOK(ps);
            PARSER_ADV_TOK(ps);

            if (Str8Equals(iden.lexeme, AMP_DIRECTIVE_FOREIGN, 0))
            {
                // todo
            }
            else if (Str8Equals(iden.lexeme, AMP_DIRECTIVE_TYPE, 0))
            {
                bool needMatchingBracket = false;
                if (PARSER_MATCH_TOK(ps, '('))
                {
                    PARSER_ADV_TOK(ps);
                    needMatchingBracket = true;
                }

                AmpAstType *type = ampParseType(arena, ps);

                if (needMatchingBracket)
                {
                    if (PARSER_MATCH_TOK(ps, ')'))
                    {
                        PARSER_ADV_TOK(ps);
                    }
                    else
                    {
                        PARSER_ERROR_EXPECTED(ps, "matching ')'", PARSER_CURR_TOK(ps));
                        return AST_DIRECTIVE_ZERO;
                    }
                }

                directive = ampAllocAstDirective(arena, start, type->endTok, iden, type);
                
            }
            else
            {
                PARSER_ERROR_EXPECTED(ps, "a valid directive", iden);
            }
        }
        else
        {
            PARSER_ERROR_EXPECTED(ps, "an identifier for the directive name", PARSER_CURR_TOK(ps));
        }
    }
    else
    {
        PARSER_ERROR_EXPECTED(ps, "'#' to begin directive", PARSER_CURR_TOK(ps));
    }

    return directive;
}
AmpAstDirectivePtrList *ampParseDirectiveList(Arena *arena, AmpParserState *ps)
{
    AmpAstDirectivePtrList *list = arenaPushType(arena, AmpAstDirectivePtrList);
    
    while(PARSER_MATCH_TOK(ps, '#'))
    {
        AmpAstDirective *directive = ampParseDirective(arena, ps);
        AmpAstDirectivePtrListPushLast(arena, list, directive);
    }

    return list;
}

bool ampParserCouldTokenBeStartOfDecl(AmpParserState *ps, AmpTokKind kind)
{
    switch (kind)
    {
        case AMP_TOK_TYPEALIAS_KW:
        case AMP_TOK_FN_KW:
        case AMP_TOK_OPERATOR_KW:
        case AMP_TOK_STRUCT_KW:
        case AMP_TOK_UNION_KW:
        case AMP_TOK_VARIANT_KW:
        case AMP_TOK_ENUM_KW:
        case AMP_TOK_IMPORT_KW:
        case AMP_TOK_IDEN:
        case AMP_TOK_CONST_KW:
        case '#':
        case '{': return true;
        default:
        {
            return false;
        }
    }
}
bool ampParserDoesDeclNeedSemiColon(AmpParserState *ps, AmpAstDecl *decl)
{
    switch (decl->kind)
    {
        case AMP_AST_DECL_VAR:
        case AMP_AST_DECL_TYPEALIAS:
        case AMP_AST_DECL_IMPORT: return true;
        default: return false;
    }
}
bool ampParserDeclSupportsUsing(AmpParserState *ps, AmpAstDecl *decl)
{
    switch (decl->kind)
    {
        case AMP_AST_DECL_IMPORT: return true;
        default: return false;
    }
}
bool ampParserIsValidStructUnionMembDecl(AmpParserState *ps, AmpAstDecl *decl)
{
    // only var, struct, union
    switch (decl->kind)
    {
        case AMP_AST_DECL_VAR:
        case AMP_AST_DECL_STRUCT:
        case AMP_AST_DECL_UNION: return true;
        default: return false;
    }
}
AmpAstStructUnionMemb *ampParseStructUnionMemb(Arena *arena, AmpParserState *ps)
{
    AmpAstStructUnionMemb *memb = AST_STRUCTUNION_MEMB_ZERO;

    AmpAstDecl *innerDecl = ampParseDecl(arena, ps);
    if (innerDecl != AST_DECL_ZERO &&
        ampParserIsValidStructUnionMembDecl(ps, innerDecl))
    {
        memb = arenaPushType(arena, AmpAstStructUnionMemb);
        memb->startTok = innerDecl->startTok;
        memb->endTok = innerDecl->endTok;
        memb->decl = innerDecl;
    }

    return memb;
}
AmpAstDecl *ampParseDeclStructUnion(Arena *arena, AmpParserState *ps)
{
    AmpAstDecl *decl = AST_DECL_ZERO;

    AmpTok start = PARSER_CURR_TOK(ps);
    AmpTok iden = AMP_EMPTY_TOK;

    bool isStruct = false;
    bool hasName = false;

    if (PARSER_MATCH_TOK(ps, AMP_TOK_STRUCT_KW)) isStruct = true;
    else if (PARSER_MATCH_TOK(ps, AMP_TOK_UNION_KW)) isStruct = false;
    else
    {
        PARSER_ERROR_EXPECTED(ps, "'struct' or 'union' keywords to begin struct/union decl", PARSER_CURR_TOK(ps));
        return AST_DECL_ZERO;
    }

    PARSER_ADV_TOK(ps);

    if (PARSER_MATCH_TOK(ps, AMP_TOK_IDEN))
    {
        hasName = true;
        iden = PARSER_CURR_TOK(ps);
        PARSER_ADV_TOK(ps);
    }

    if (PARSER_MATCH_TOK(ps, '{'))
    {
        PARSER_ADV_TOK(ps);
        AmpAstStructUnionMembPtrList *membs = arenaPushType(arena, AmpAstStructUnionMembPtrList);
        
        while (!PARSER_MATCH_TOK(ps, '}') && !PARSER_MATCH_TOK(ps, AMP_TOK_END_INPUT))
        {
            AmpAstStructUnionMemb *memb = ampParseStructUnionMemb(arena, ps);
            if (memb != AST_STRUCTUNION_MEMB_ZERO)
            {
                AmpAstStructUnionMembPtrListPushLast(arena, membs, memb);
            }
            else break;
        }

        if (PARSER_MATCH_TOK(ps, '}'))
        {
            if (isStruct) decl = ampAllocAstDeclStruct(arena, start, PARSER_CURR_TOK(ps), iden, membs, hasName);
            else decl = ampAllocAstDeclUnion(arena, start, PARSER_CURR_TOK(ps), iden, membs, hasName);

            PARSER_ADV_TOK(ps);
        }
        else
        {
            PARSER_ERROR_EXPECTED(ps, "closing '}' to end struct/union member list", PARSER_CURR_TOK(ps));
        }
    }
    else
    {
        PARSER_ERROR_EXPECTED(ps, "opening '{' to begin struct/union member list", PARSER_CURR_TOK(ps));
    }

    return decl;
}
AmpAstEnumMemb *ampParseEnumMemb(Arena *arena, AmpParserState *ps)
{
    AmpAstEnumMemb *memb = AST_ENUM_MEMB_ZERO;

    AmpAstDirectivePtrList *directives = ampParseDirectiveList(arena, ps);

    if (PARSER_MATCH_TOK(ps, AMP_TOK_IDEN))
    {
        AmpTok name = PARSER_CURR_TOK(ps);
        PARSER_ADV_TOK(ps);

        AmpAstExpr *expr = AST_EXPR_ZERO;
        if PARSER_MATCH_TOK(ps, '=')
        {
            PARSER_ADV_TOK(ps);

            expr = ampParseExpr(arena, ps);
        }

        if (PARSER_MATCH_TOK(ps, ';'))
        {
            PARSER_ADV_TOK(ps);

            memb = arenaPushType(arena, AmpAstEnumMemb);
            memb->startTok = name;
            memb->endTok = expr->endTok;
            memb->directives = directives;
            memb->name = name;
            memb->expr = expr;
        }
        else
        {
            PARSER_ERROR_EXPECTED(ps, "';' to end enum member", PARSER_CURR_TOK(ps));
        }
    }
    else
    {
        PARSER_ERROR_EXPECTED(ps, "'identifier' to begin enum member", PARSER_CURR_TOK(ps));
    }

    return memb;
}
AmpAstDecl *ampParseDeclEnum(Arena *arena, AmpParserState *ps)
{
    AmpAstDecl *decl = AST_DECL_ZERO;

    AmpTok start = PARSER_CURR_TOK(ps);
    AmpTok iden = AMP_EMPTY_TOK;

    bool hasName = false;

    if (!PARSER_MATCH_TOK(ps, AMP_TOK_ENUM_KW))
    {
        PARSER_ERROR_EXPECTED(ps, "'enum' keyword to begin enum decl", PARSER_CURR_TOK(ps));
        return AST_DECL_ZERO;
    }

    PARSER_ADV_TOK(ps);

    if (PARSER_MATCH_TOK(ps, AMP_TOK_IDEN))
    {
        hasName = true;
        iden = PARSER_CURR_TOK(ps);
        PARSER_ADV_TOK(ps);
    }

    if (PARSER_MATCH_TOK(ps, '{'))
    {
        PARSER_ADV_TOK(ps);
        AmpAstEnumMembPtrList *membs = arenaPushType(arena, AmpAstEnumMembPtrList);
        
        while (!PARSER_MATCH_TOK(ps, '}') && !PARSER_MATCH_TOK(ps, AMP_TOK_END_INPUT))
        {
            AmpAstEnumMemb *memb = ampParseEnumMemb(arena, ps);
            if (memb != AST_ENUM_MEMB_ZERO)
            {
                AmpAstEnumMembPtrListPushLast(arena, membs, memb);
            }
            else break;
        }

        if (PARSER_MATCH_TOK(ps, '}'))
        {
            decl = ampAllocAstDeclEnum(arena, start, PARSER_CURR_TOK(ps), iden, membs, hasName);

            PARSER_ADV_TOK(ps);
        }
        else
        {
            PARSER_ERROR_EXPECTED(ps, "closing '}' to end enum member list", PARSER_CURR_TOK(ps));
        }
    }
    else
    {
        PARSER_ERROR_EXPECTED(ps, "opening '{' to begin enum member list", PARSER_CURR_TOK(ps));
    }

    return decl;
}
AmpAstVariantMemb *ampParseVariantMemb(Arena *arena, AmpParserState *ps)
{
    AmpAstVariantMemb *memb = AST_VARIANT_MEMB_ZERO;

    AmpAstDirectivePtrList *directives = ampParseDirectiveList(arena, ps);

    if (PARSER_MATCH_TOK(ps, AMP_TOK_IDEN))
    {
        AmpTok name = PARSER_CURR_TOK(ps);
        AmpAstType* type = AST_TYPE_ZERO;

        PARSER_ADV_TOK(ps);

        if (PARSER_MATCH_TOK(ps, ':') &&
            PARSER_EXPECT_TOK(ps, '=', 1))
        {
            PARSER_ADV_TOK(ps); // :
            PARSER_ADV_TOK(ps);// =

            type = ampParseType(arena, ps);

            if (PARSER_MATCH_TOK(ps, ';'))
            {
                PARSER_ADV_TOK(ps);

                memb = arenaPushType(arena, AmpAstVariantMemb);
                memb->startTok = name;
                memb->endTok = type->endTok;
                memb->directives = directives;
                memb->name = name;
                memb->type = type;
            }
            else
            {
                PARSER_ERROR_EXPECTED(ps, "';' to end variant member", PARSER_CURR_TOK(ps));
            }
        }
        else
        {
            PARSER_ERROR_EXPECTED(ps, "expected ':='", PARSER_CURR_TOK(ps));
        }
    }
    else
    {
        PARSER_ERROR_EXPECTED(ps, "'identifier' to begin variant member", PARSER_CURR_TOK(ps));
    }

    return memb;
}
AmpAstDecl *ampParseDeclVariant(Arena *arena, AmpParserState *ps)
{
    AmpAstDecl *decl = AST_DECL_ZERO;

    AmpTok start = PARSER_CURR_TOK(ps);
    AmpTok iden = AMP_EMPTY_TOK;
    AmpAstNamespaceExpr *backingEnum = AST_NAMESPACE_EXPR_ZERO;

    bool hasName = false;

    if (!PARSER_MATCH_TOK(ps, AMP_TOK_VARIANT_KW))
    {
        PARSER_ERROR_EXPECTED(ps, "'variant' keyword to begin variant decl", PARSER_CURR_TOK(ps));
        return AST_DECL_ZERO;
    }

    PARSER_ADV_TOK(ps);

    if (PARSER_MATCH_TOK(ps, AMP_TOK_IDEN))
    {
        hasName = true;
        iden = PARSER_CURR_TOK(ps);
        PARSER_ADV_TOK(ps);
    }

    if (PARSER_MATCH_TOK(ps, '('))
    {
        PARSER_ADV_TOK(ps);
        backingEnum = ampParseNamespaceExpr(arena, ps);

        if (PARSER_MATCH_TOK(ps, ')'))
        {
            PARSER_ADV_TOK(ps);
        }
        else
        {
            PARSER_ERROR_EXPECTED(ps, "closing ')'", PARSER_CURR_TOK(ps));
            return decl;
        }
    }

    if (PARSER_MATCH_TOK(ps, '{'))
    {
        PARSER_ADV_TOK(ps);
        AmpAstVariantMembPtrList *membs = arenaPushType(arena, AmpAstVariantMembPtrList);
        
        while (!PARSER_MATCH_TOK(ps, '}') && !PARSER_MATCH_TOK(ps, AMP_TOK_END_INPUT))
        {
            AmpAstVariantMemb *memb = ampParseVariantMemb(arena, ps);
            if (memb != AST_VARIANT_MEMB_ZERO)
            {
                AmpAstVariantMembPtrListPushLast(arena, membs, memb);
            }
            else break;
        }

        if (PARSER_MATCH_TOK(ps, '}'))
        {
            decl = ampAllocAstDeclVariant(arena, start, PARSER_CURR_TOK(ps), iden, backingEnum, membs, hasName);

            PARSER_ADV_TOK(ps);
        }
        else
        {
            PARSER_ERROR_EXPECTED(ps, "closing '}' to end variant member list", PARSER_CURR_TOK(ps));
        }
    }
    else
    {
        PARSER_ERROR_EXPECTED(ps, "opening '{' to begin variant member list", PARSER_CURR_TOK(ps));
    }

    return decl;
}
AmpAstDecl *ampParseDeclTypealias(Arena *arena, AmpParserState *ps)
{
    AmpAstDecl *decl = AST_DECL_ZERO;
    if (PARSER_MATCH_TOK(ps, AMP_TOK_TYPEALIAS_KW))
    {
        AmpTok startTok = PARSER_CURR_TOK(ps);

        PARSER_ADV_TOK(ps);

        if (PARSER_MATCH_TOK(ps, AMP_TOK_IDEN))
        {
            AmpTok name = PARSER_CURR_TOK(ps);

            PARSER_ADV_TOK(ps);

            if (PARSER_MATCH_TOK(ps, ':') && PARSER_EXPECT_TOK(ps, '=', 1))
            {
                PARSER_ADV_TOK(ps); // :
                PARSER_ADV_TOK(ps); // =

                AmpAstType *base = ampParseType(arena, ps);

                decl = ampAllocAstDeclTypealias(arena, startTok, PARSER_CURR_TOK(ps), name, base);
            }
            else
            {
                PARSER_ERROR_EXPECTED(ps, ":=", PARSER_CURR_TOK(ps));
            }
        }
        else
        {
            PARSER_ERROR_EXPECTED(ps, "identifier", PARSER_CURR_TOK(ps));
        }
    }
    else
    {
        PARSER_ERROR_EXPECTED(ps, "'typealias'", PARSER_CURR_TOK(ps));
    }

    return decl;
}
AmpAstDecl *ampParseDeclVar(Arena *arena, AmpParserState *ps)
{
    AmpAstDecl *decl = AST_DECL_ZERO;

    AmpTokList *idens = ampParseIdenList(arena, ps, ',');
    if (BASE_ANY_PTR(idens))
    {
        AmpAstType *type = AST_TYPE_ZERO;
        AmpAstExpr *expr = AST_EXPR_ZERO;

        if (PARSER_MATCH_TOK(ps, ':') && PARSER_EXPECT_TOK(ps, '=', 1))
        {
            PARSER_ADV_TOK(ps);
            PARSER_ADV_TOK(ps);

            type = ampAllocAstType(arena, PARSER_CURR_TOK(ps), PARSER_CURR_TOK(ps), AMP_AST_TYPE_INFER);
            expr = ampParseExpr(arena, ps);

            decl = ampAllocAstDeclVar(arena, idens->first->val, expr->endTok, idens, type, expr);
        }
        else if (PARSER_MATCH_TOK(ps, ':'))
        {
            PARSER_ADV_TOK(ps);
            
            type = ampParseType(arena, ps);
            if (PARSER_MATCH_TOK(ps, '='))
            {
                PARSER_ADV_TOK(ps);
                expr = ampParseExpr(arena, ps);
            }

            decl = ampAllocAstDeclVar(arena, idens->first->val, expr->endTok, idens, type, expr);
        }
        else
        {
            PARSER_ERROR_EXPECTED(ps, "':' or ':=' following identifier in variable decl", PARSER_CURR_TOK(ps));
        }
    }
    else
    {
        PARSER_ERROR_EXPECTED(ps, "identifier(s) for variable decl", PARSER_CURR_TOK(ps));
    }

    return decl;
}
AmpAstDecl *ampParseDeclImport(Arena *arena, AmpParserState *ps)
{
    AmpAstDecl *decl = AST_DECL_ZERO;
    if (PARSER_MATCH_TOK(ps, AMP_TOK_IMPORT_KW))
    {
        AmpTok startTok = PARSER_CURR_TOK(ps);
        AmpTok endTok = PARSER_CURR_TOK(ps);

        AmpTok iden = AMP_EMPTY_TOK;
        bool hasIden = false;
        AmpAstNamespaceExpr *importExpr = AST_NAMESPACE_EXPR_ZERO;
        AmpAstNamespaceExprPtrList *filter = null;

        PARSER_ADV_TOK(ps);

        // import name := importexpr
        // asume theres name if the token 1 over is ':'
        if (PARSER_EXPECT_TOK(ps, ':', 1))
        {
            iden = PARSER_CURR_TOK(ps);
            hasIden = true;

            PARSER_ADV_TOK(ps);

            if (PARSER_MATCH_TOK(ps, ':') && PARSER_EXPECT_TOK(ps, '=', 1))
            {
                PARSER_ADV_TOK(ps); // :
                PARSER_ADV_TOK(ps); // =
            }
            else
            {
                PARSER_ERROR_EXPECTED(ps, ":=", PARSER_CURR_TOK(ps));
                return decl;
            }
        }

    
        importExpr = ampParseNamespaceExpr(arena, ps);
        endTok = importExpr->endTok;

        if (PARSER_MATCH_TOK(ps, '{'))
        {
            PARSER_ADV_TOK(ps);

            if (!PARSER_MATCH_TOK(ps, '}'))
            {
                filter = ampParseNonEmptyNamespaceExprList(arena, ps, ',');
            }
           
            if (PARSER_MATCH_TOK(ps, '}'))
            {
                endTok = PARSER_CURR_TOK(ps);
                PARSER_ADV_TOK(ps);
            }
            else
            {
                PARSER_ERROR_EXPECTED(ps, "closing '}'", PARSER_CURR_TOK(ps));
                return decl;
            }
        }

        decl = ampAllocAstDeclImport(arena, startTok, endTok, iden, importExpr, filter, hasIden);
    }
    else
    {
        PARSER_ERROR_EXPECTED(ps, "'import'", PARSER_CURR_TOK(ps));
    }

    return decl;
}
AmpAstDecl *ampParseDecl(Arena *arena, AmpParserState *ps)
{
    AmpAstDecl *decl = AST_DECL_ZERO;

    AmpAstDirectivePtrList *directives = ampParseDirectiveList(arena, ps);

    switch (PARSER_CURR_TOK(ps).kind)
    {
        case AMP_TOK_TYPEALIAS_KW:
        {
            decl = ampParseDeclTypealias(arena, ps);
        }break;
        case AMP_TOK_IDEN:
        {
            decl = ampParseDeclVar(arena, ps);
        }break;
        case AMP_TOK_STRUCT_KW:
        case AMP_TOK_UNION_KW:
        {
            decl = ampParseDeclStructUnion(arena, ps);
        }break;
        case AMP_TOK_ENUM_KW:
        {
            decl = ampParseDeclEnum(arena, ps);
        }break;
        case AMP_TOK_VARIANT_KW:
        {
            decl = ampParseDeclVariant(arena, ps);
        }break;
        case '{':
        {
            AmpAstDeclPtrList *decls = ampParseDeclList(arena, ps, '}');
            if (PARSER_MATCH_TOK(ps, '}'))
            {
                PARSER_ADV_TOK(ps);
            }
            else
            {
                PARSER_ERROR_EXPECTED(ps, "closing '}'", PARSER_CURR_TOK(ps));
            }

            BASE_PTR_LIST_FOREACH(AmpAstDeclPtrListNode, node, decls)
            {
                if (node->val != AST_DECL_ZERO)
                {
                    BASE_PTR_LIST_FOREACH(AmpAstDirectivePtrListNode, directiveNode, directives)
                    {
                        if (directiveNode->val != AST_DIRECTIVE_ZERO)
                        {
                            AmpAstDirectivePtrListPushLast(arena, node->val->directives, directiveNode->val);
                        }
                    }
                }
            }
        }break;
        case AMP_TOK_IMPORT_KW:
        {
            decl = ampParseDeclImport(arena, ps);
        }break;
        case AMP_TOK_FN_KW:
        case AMP_TOK_OPERATOR_KW:
        case AMP_TOK_CONST_KW:
        default:
        {
            ampParserError(ps, PARSER_CURR_TOK(ps), true, "Unimplemented parse decl\n");
        }break;
    }

    if (decl != AST_DECL_ZERO)
    {
        decl->directives = directives;
    }

    if (ampParserDoesDeclNeedSemiColon(ps, decl))
    {
        if (PARSER_MATCH_TOK(ps, ';'))
        {
            PARSER_ADV_TOK(ps);
        }
        else
        {
            PARSER_ERROR_EXPECTED(ps, "';' to end decl", PARSER_CURR_TOK(ps));
        }
    }

    return decl;
}
AmpAstDeclPtrList *ampParseDeclList(Arena *arena, AmpParserState *ps, AmpTokKind endTok)
{
    AmpAstDeclPtrList *list = arenaPushType(arena, AmpAstDeclPtrList);
    
    if (ampParserCouldTokenBeStartOfDecl(ps, PARSER_CURR_TOK(ps).kind))
    {
        AmpAstDecl *decl = ampParseDecl(arena, ps);
        AmpAstDeclPtrListPushLast(arena, list, decl);

        while(!PARSER_MATCH_TOK(ps, endTok) &&
              !PARSER_MATCH_TOK(ps, AMP_TOK_END_INPUT) &&
              decl != AST_DECL_ZERO)
        {
            if (ampParserCouldTokenBeStartOfDecl(ps, PARSER_CURR_TOK(ps).kind))
            {
                decl = ampParseDecl(arena, ps);
                AmpAstDeclPtrListPushLast(arena, list, decl);
            }
            else
            {
                PARSER_ERROR_EXPECTED(ps, "start of decl", PARSER_CURR_TOK(ps));
                break;
            }
        }
    }
    else if(!PARSER_MATCH_TOK(ps, endTok))
    {
        PARSER_ERROR_EXPECTED(ps, "start of decl", PARSER_CURR_TOK(ps));
    }

    return list;
}

AmpAstStmt *ampParseStmt(Arena *arena, AmpParserState *ps)
{
    AmpAstStmt *stmt = AST_STMT_ZERO;
    
    switch(stmt->kind)
    {
        default:
        {
            ampParserError(ps, PARSER_CURR_TOK(ps), true, "Unimplemented parse stmt\n");
        }break;
    }

    return stmt;
}
AmpAstStmtPtrList *ampParseStmtList(Arena *arena, AmpParserState *ps, AmpTokKind endTok)
{
    AmpAstStmtPtrList *list = arenaPushType(arena, AmpAstStmtPtrList);
    
    AmpAstStmt *stmt = null;

    while(!PARSER_MATCH_TOK(ps, endTok) &&
          !PARSER_MATCH_TOK(ps, AMP_TOK_END_INPUT) &&
           stmt != AST_STMT_ZERO)
    {
        stmt = ampParseStmt(arena, ps);
        AmpAstStmtPtrListPushLast(arena, list, stmt);
    }

    return list;
}
AmpAstBlock *ampParseBlock(Arena *arena, AmpParserState *ps)
{
    AmpAstBlock *block = AST_BLOCK_ZERO;

    AmpTok start = AMP_EMPTY_TOK;
    AmpTok end = AMP_EMPTY_TOK;

    if (PARSER_MATCH_TOK(ps, AMP_TOK_FAT_ARROW))
    {
        start = PARSER_CURR_TOK(ps);
        PARSER_ADV_TOK(ps);

        AmpAstStmtPtrList *list = arenaPushType(arena, AmpAstStmtPtrList);
        AmpAstStmt *stmt = ampParseStmt(arena, ps);
        AmpAstStmtPtrListPushLast(arena, list, stmt);

        block = arenaPushType(arena, AmpAstBlock);
        block->startTok = start;
        block->endTok = end;
        block->stmts = list;
    }
    else if (PARSER_MATCH_TOK(ps, '{'))
    {
        start = PARSER_CURR_TOK(ps);
        PARSER_ADV_TOK(ps);

        AmpAstStmtPtrList *list = ampParseStmtList(arena, ps, '}');
        
        if (PARSER_MATCH_TOK(ps, '}'))
        {
            PARSER_ADV_TOK(ps);
            block = arenaPushType(arena, AmpAstBlock);
            block->startTok = start;
            block->endTok = end;
            block->stmts = list;
        }
        else
        {
            PARSER_ERROR_EXPECTED(ps, "closing '}'", PARSER_CURR_TOK(ps));
        }
    }
    else
    {
        PARSER_ERROR_EXPECTED(ps, "'=>' or '{' to begin block", PARSER_CURR_TOK(ps));
    }

    return block;
}

AmpAstType *ampParseType(Arena *arena, AmpParserState *ps)
{
    AmpAstType *type = AST_TYPE_ZERO;
    switch (PARSER_CURR_TOK(ps).kind)
    {
        case AMP_TOK_I8_KW: 
        case AMP_TOK_I16_KW: 
        case AMP_TOK_I32_KW: 
        case AMP_TOK_I64_KW: 
        case AMP_TOK_U8_KW: 
        case AMP_TOK_U16_KW: 
        case AMP_TOK_U32_KW: 
        case AMP_TOK_U64_KW:
        {
            type = ampAllocAstType(arena, PARSER_CURR_TOK(ps), PARSER_CURR_TOK(ps), AMP_AST_TYPE_INT);

            PARSER_ADV_TOK(ps);
        }break;

        case AMP_TOK_F32_KW:
        case AMP_TOK_F64_KW:
        {
            type = ampAllocAstType(arena, PARSER_CURR_TOK(ps), PARSER_CURR_TOK(ps), AMP_AST_TYPE_FLOAT);

            PARSER_ADV_TOK(ps);
        }break;

        case AMP_TOK_BOOL_KW:
        {
            type = ampAllocAstType(arena, PARSER_CURR_TOK(ps), PARSER_CURR_TOK(ps), AMP_AST_TYPE_BOOL);

            PARSER_ADV_TOK(ps);
        }break;
        case AMP_TOK_VOID_KW:
        {
            type = ampAllocAstType(arena, PARSER_CURR_TOK(ps), PARSER_CURR_TOK(ps), AMP_AST_TYPE_VOID);

            PARSER_ADV_TOK(ps);
        }break;
        case '[':
        {
            AmpTok start = PARSER_CURR_TOK(ps);
            AmpAstExpr *size = AST_EXPR_ZERO;
            AmpAstType *base = AST_TYPE_ZERO;

            PARSER_ADV_TOK(ps);

            if (PARSER_MATCH_TOK(ps, ']'))
            {
                PARSER_ADV_TOK(ps);
            }
            else
            {
                size = ampParseExpr(arena, ps);
                if (PARSER_MATCH_TOK(ps, ']'))
                {
                    PARSER_ADV_TOK(ps);
                }
                else
                {
                    PARSER_ERROR_EXPECTED(ps, "closing ']' for array type", PARSER_CURR_TOK(ps));
                    return type;
                }
            }

            base = ampParseType(arena, ps);

            type = ampAllocAstTypeArray(arena, start, base->endTok, size, base);
        }break;
        case '*':
        {
            AmpTok start = PARSER_CURR_TOK(ps);
            PARSER_ADV_TOK(ps);

            AmpAstType *base = ampParseType(arena, ps);
            type = ampAllocAstTypePtr(arena, start, base->endTok, base);
        }break;
        case '(':
        {
            AmpTok start = PARSER_CURR_TOK(ps);
            AmpTok end = AMP_EMPTY_TOK;
            AmpAstTypePtrList *tuple = null;

            PARSER_ADV_TOK(ps);

            if (!PARSER_MATCH_TOK(ps, ')'))
            {
                tuple = ampParseNonEmptyTypeList(arena, ps, ',');
            }
            
            if(PARSER_MATCH_TOK(ps, ')'))
            {
                end = PARSER_CURR_TOK(ps);
                PARSER_ADV_TOK(ps);
                if (tuple == null)
                {
                    tuple = arenaPushType(arena, AmpAstTypePtrList);
                }
            }
            else
            {
                PARSER_ERROR_EXPECTED(ps, "ending ')' for tuple", PARSER_CURR_TOK(ps));
                return AST_TYPE_ZERO;
            }

            type = ampAllocAstTypeTuple(arena, start, end, tuple);
        }break;
        case AMP_TOK_2_DOTS:
        {
            AmpTok start = PARSER_CURR_TOK(ps);
            PARSER_ADV_TOK(ps);

            AmpAstType *base = ampParseType(arena, ps);
            type = ampAllocAstTypeVariadic(arena, start, base->endTok, base);
        }break;
        case AMP_TOK_TYPEOF_KW:
        {
            AmpTok start = PARSER_CURR_TOK(ps);
            PARSER_ADV_TOK(ps);

            AmpAstExpr *expr = ampParseExpr(arena, ps);
            type = ampAllocAstTypeTypeof(arena, start, expr->endTok, expr);
        }break;
        case AMP_TOK_IDEN: return ampAllocAstTypeIden(arena, ampParseNamespaceExpr(arena, ps));
        case AMP_TOK_STRUCT_KW:
        case AMP_TOK_UNION_KW:
        case AMP_TOK_ENUM_KW:
        case AMP_TOK_VARIANT_KW:
        {
            AmpAstDecl *decl = ampParseDecl(arena, ps);
            return ampAllocAstTypeDecl(arena, decl->startTok, decl->endTok, decl);
        }break;
        {
            AmpAstDecl *decl = ampParseDecl(arena, ps);
            return ampAllocAstTypeDecl(arena, decl->startTok, decl->endTok, decl);
        }break;
        default:
        {
            ampParserError(ps, PARSER_CURR_TOK(ps), true, "Unimplemented parse type\n");
        }break;
    }
    
    return type;
}
AmpAstTypePtrList *ampParseNonEmptyTypeList(Arena *arena, AmpParserState *ps, AmpTokKind seperator)
{
    AmpAstTypePtrList *list = arenaPushType(arena, AmpAstTypePtrList);

    AmpAstType *expr = ampParseType(arena, ps);
    AmpAstTypePtrListPushLast(arena, list, expr);

    while (PARSER_MATCH_TOK(ps, seperator))
    {
        PARSER_ADV_TOK(ps);

        expr = ampParseType(arena, ps);
        AmpAstTypePtrListPushLast(arena, list, expr);
    }

    return list;
}

AmpAstExpr *ampParseExpr(Arena *arena, AmpParserState *ps)
{
    AmpAstExpr *expr = ampParseExprLogicalTerm(arena, ps);

    while (PARSER_MATCH_TOK(ps, '?'))
    {
        AmpTok op = PARSER_CURR_TOK(ps);

        PARSER_ADV_TOK(ps);

        AmpAstExpr *rhs = ampParseExprLogicalTerm(arena, ps);
        expr = ampAllocAstExprBinary(arena, expr->startTok, rhs->endTok, expr, rhs, op);
    }

    return expr;
}
AmpAstExprPtrList *ampParseNonEmptyExprList(Arena *arena, AmpParserState *ps, AmpTokKind seperator)
{
    AmpAstExprPtrList *list = arenaPushType(arena, AmpAstExprPtrList);

    AmpAstExpr *expr = ampParseExpr(arena, ps);
    AmpAstExprPtrListPushLast(arena, list, expr);

    while (PARSER_MATCH_TOK(ps, seperator))
    {
        PARSER_ADV_TOK(ps);

        expr = ampParseExpr(arena, ps);
        AmpAstExprPtrListPushLast(arena, list, expr);
    }

    return list;
}

AmpAstExpr *ampParseExprLogicalTerm(Arena *arena, AmpParserState *ps)
{
    AmpAstExpr *expr = ampParseExprRangeTerm(arena, ps);

    while (PARSER_CURR_TOK(ps).kind == AMP_TOK_OR_LOGOP ||
           PARSER_CURR_TOK(ps).kind == AMP_TOK_AND_LOGOP)
    {
        AmpTok op = PARSER_CURR_TOK(ps);

        PARSER_ADV_TOK(ps);

        AmpAstExpr *rhs = ampParseExprRangeTerm(arena, ps);
        expr = ampAllocAstExprBinary(arena, expr->startTok, rhs->endTok, expr, rhs, op);
    }

    return expr;
}
AmpAstExpr *ampParseExprRangeTerm(Arena *arena, AmpParserState *ps)
{
    AmpAstExpr *expr = ampParseExprRelationEqualityTerm(arena, ps);

    while (PARSER_CURR_TOK(ps).kind == AMP_TOK_2_DOTS)
    {
        AmpTok op = PARSER_CURR_TOK(ps);

        PARSER_ADV_TOK(ps);

        AmpAstExpr *rhs = ampParseExprRelationEqualityTerm(arena, ps);
        expr = ampAllocAstExprBinary(arena, expr->startTok, rhs->endTok, expr, rhs, op);
    }

    return expr;
}
AmpAstExpr *ampParseExprRelationEqualityTerm(Arena *arena, AmpParserState *ps)
{
    AmpAstExpr *expr = ampParseExprRelationTerm(arena, ps);

    while (PARSER_CURR_TOK(ps).kind == AMP_TOK_EQUAL_RELOP ||
           PARSER_CURR_TOK(ps).kind == AMP_TOK_NOT_EQUAL_RELOP)
    {
        AmpTok op = PARSER_CURR_TOK(ps);

        PARSER_ADV_TOK(ps);

        AmpAstExpr *rhs = ampParseExprRelationTerm(arena, ps);
        expr = ampAllocAstExprBinary(arena, expr->startTok, rhs->endTok, expr, rhs, op);
    }

    return expr;
}
AmpAstExpr *ampParseExprRelationTerm(Arena *arena, AmpParserState *ps)
{
    AmpAstExpr *expr = ampParseExprBitTerm(arena, ps);

    while (PARSER_CURR_TOK(ps).kind == '>' ||
           PARSER_CURR_TOK(ps).kind == '<' ||
           PARSER_CURR_TOK(ps).kind == AMP_TOK_GREAT_EQUAL_RELOP ||
           PARSER_CURR_TOK(ps).kind == AMP_TOK_LESS_EQUAL_RELOP)
    {
        AmpTok op = PARSER_CURR_TOK(ps);

        PARSER_ADV_TOK(ps);

        AmpAstExpr *rhs = ampParseExprBitTerm(arena, ps);
        expr = ampAllocAstExprBinary(arena, expr->startTok, rhs->endTok, expr, rhs, op);
    }

    return expr;
}
AmpAstExpr *ampParseExprBitTerm(Arena *arena, AmpParserState *ps)
{
    AmpAstExpr *expr = ampParseExprShiftTerm(arena, ps);

    while (PARSER_CURR_TOK(ps).kind == '&' ||
           PARSER_CURR_TOK(ps).kind == '|' ||
           PARSER_CURR_TOK(ps).kind == '^')
    {
        AmpTok op = PARSER_CURR_TOK(ps);

        PARSER_ADV_TOK(ps);

        AmpAstExpr *rhs = ampParseExprShiftTerm(arena, ps);
        expr = ampAllocAstExprBinary(arena, expr->startTok, rhs->endTok, expr, rhs, op);
    }

    return expr;
}
AmpAstExpr *ampParseExprShiftTerm(Arena *arena, AmpParserState *ps)
{
    AmpAstExpr *expr = ampParseExprAddTerm(arena, ps);

    while (PARSER_CURR_TOK(ps).kind == AMP_TOK_LSHIFT_OP ||
           PARSER_CURR_TOK(ps).kind == AMP_TOK_RSHIFT_OP)
    {
        AmpTok op = PARSER_CURR_TOK(ps);

        PARSER_ADV_TOK(ps);

        AmpAstExpr *rhs = ampParseExprAddTerm(arena, ps);
        expr = ampAllocAstExprBinary(arena, expr->startTok, rhs->endTok, expr, rhs, op);
    }

    return expr;
}
AmpAstExpr *ampParseExprAddTerm(Arena *arena, AmpParserState *ps)
{
    AmpAstExpr *expr = ampParseExprMultTerm(arena, ps);

    while (PARSER_MATCH_TOK(ps, '+') ||
           PARSER_MATCH_TOK(ps, '-'))
    {
        AmpTok op = PARSER_CURR_TOK(ps);

        PARSER_ADV_TOK(ps);

        AmpAstExpr *rhs = ampParseExprMultTerm(arena, ps);
        expr = ampAllocAstExprBinary(arena, expr->startTok, rhs->endTok, expr, rhs, op);
    }

    return expr;
}
AmpAstExpr *ampParseExprMultTerm(Arena *arena, AmpParserState *ps)
{
    AmpAstExpr *expr = ampParseExprUnaryTerm(arena, ps);

    while (PARSER_MATCH_TOK(ps, '*') ||
           PARSER_MATCH_TOK(ps, '/') ||
           PARSER_MATCH_TOK(ps, '%'))
    {
        AmpTok op = PARSER_CURR_TOK(ps);

        PARSER_ADV_TOK(ps);

        AmpAstExpr *rhs = ampParseExprUnaryTerm(arena, ps);
        expr = ampAllocAstExprBinary(arena, expr->startTok, rhs->endTok, expr, rhs, op);
    }

    return expr;
}
AmpAstExpr *ampParseExprUnaryTerm(Arena *arena, AmpParserState *ps)
{
    switch (PARSER_CURR_TOK(ps).kind)
    {
        case '+':
        case '-':
        case '@':
        case '*':
        case '!':
        case '~':
        case AMP_TOK_INC_OP:
        case AMP_TOK_DINC_OP:
        {
            AmpTok op = PARSER_CURR_TOK(ps);
            PARSER_ADV_TOK(ps);

            AmpAstExpr *term = ampParseExprPostTerm(arena, ps);
            return ampAllocAstExprUnary(arena, op, term->endTok, term, op);
        }break;

        default: return ampParseExprPostTerm(arena, ps);
    }
}
AmpAstExpr *ampParseExprPostTerm(Arena *arena, AmpParserState *ps)
{
    AmpAstExpr *expr = ampParseExprPrimaryTerm(arena, ps);

    while(true)
    {
        switch (PARSER_CURR_TOK(ps).kind)
        {
            case AMP_TOK_INC_OP:
            case AMP_TOK_DINC_OP:
            {
                expr = ampAllocAstExprPost(arena, expr->startTok, PARSER_CURR_TOK(ps), expr, PARSER_CURR_TOK(ps));
                PARSER_ADV_TOK(ps);
            }break;

            case AMP_TOK_NULL_ACCESS_OP:
            case '.':
            {
                AmpTok op = PARSER_CURR_TOK(ps);
                PARSER_ADV_TOK(ps);
                
                if (PARSER_MATCH_TOK(ps, AMP_TOK_IDEN))
                {
                    AmpAstExpr *rhs = ampAllocAstExpr(arena, PARSER_CURR_TOK(ps), PARSER_CURR_TOK(ps), AMP_AST_EXPR_IDEN);
                    expr = ampAllocAstExprBinary(arena, expr->startTok, rhs->endTok, expr, rhs, op);
                    PARSER_ADV_TOK(ps);
                }
                else
                {
                    PARSER_ERROR_EXPECTED(ps, "identifier", PARSER_CURR_TOK(ps));
                    return AST_EXPR_ZERO;
                }
            }break;
            case '[':
            {
                PARSER_ADV_TOK(ps);
                AmpAstExpr *subscript = ampParseExpr(arena, ps);
                if (PARSER_MATCH_TOK(ps, ']'))
                {
                    AmpTok endTok = PARSER_CURR_TOK(ps);
                    PARSER_ADV_TOK(ps);

                    expr = ampAllocAstExprIndex(arena, expr->startTok, endTok, expr, subscript);
                }
                else
                {
                    PARSER_ERROR_EXPECTED(ps, "closing ']'", PARSER_CURR_TOK(ps));
                    return AST_EXPR_ZERO;
                }
            }break;

            default: goto END_LOOP;
        }
    }
END_LOOP:
    return expr;
}
AmpAstExpr *ampParseExprPrimaryTerm(Arena *arena, AmpParserState *ps)
{
    AmpAstExpr *expr = AST_EXPR_ZERO;
    switch (PARSER_CURR_TOK(ps).kind)
    {
        case AMP_TOK_INT_LIT:
        case AMP_TOK_FLOAT_LIT:
        case AMP_TOK_BOOL_KW:
        case AMP_TOK_CHAR_LIT:
        case AMP_TOK_STR_LIT:
        case AMP_TOK_NULL_KW:
        {
            expr = ampAllocAstExpr(arena, PARSER_CURR_TOK(ps), PARSER_CURR_TOK(ps), AMP_AST_EXPR_LIT);
            PARSER_ADV_TOK(ps);
        }break;

        case '(':
        {
            AmpTok tupleStart = PARSER_CURR_TOK(ps);

            PARSER_ADV_TOK(ps);

            AmpAstExpr *expr = AST_EXPR_ZERO;

            if (PARSER_MATCH_TOK(ps, ')'))
            {
                expr = ampAllocAstExprTuple(arena, tupleStart, PARSER_CURR_TOK(ps), arenaPushType(arena, AmpAstExprPtrList));
                PARSER_ADV_TOK(ps);
            }
            else
            {
                expr = ampParseExpr(arena, ps);
                
                if (PARSER_MATCH_TOK(ps, ','))
                {
                    PARSER_ADV_TOK(ps);
                    AmpAstExprPtrList *exprs = ampParseNonEmptyExprList(arena, ps, ',');
                    AmpAstExprPtrListPushFirst(arena, exprs, expr);
                    expr = ampAllocAstExprTuple(arena, tupleStart, PARSER_CURR_TOK(ps), exprs);
                }

                if (PARSER_MATCH_TOK(ps, ')'))
                {
                    PARSER_ADV_TOK(ps);
                }
                else
                {
                    PARSER_ERROR_EXPECTED(ps, "closing ')'", PARSER_CURR_TOK(ps));
                    return AST_EXPR_ZERO;
                }
            }
            

            return expr;
        }break;

        default:
        {
            PARSER_ERROR_EXPECTED(ps, "expression", PARSER_CURR_TOK(ps));
        }break;
    }

    return expr;
}

void ampParserError(AmpParserState *ps, AmpTok tok, bool printSource, char *msg, ...)
{
    va_list args;
    va_start(args, msg);

    baseEPrintf("{nu}%S (%lld, %lld)", ps->lexed->filePath, tok.pos.line, tok.pos.col);
    baseEPrintf("{rn}\n        --> Parser Error:\033[0m ");

    ArenaTemp temp = baseTempBegin(null, 0);
    {
        i64 needed = stbsp_vsnprintf(null, 0, msg, args) + 1;
        i8 *buf = arenaPush(temp.arena, needed);

        stbsp_vsnprintf(buf, (int)needed, msg, args);

        baseEPrintf("%s", buf);
    }
    baseTempEnd(temp);

    va_end(args);

    if (printSource)
    {
        AST_PRINT(tok, tok);
    }

    baseEPrintf("\n");
}