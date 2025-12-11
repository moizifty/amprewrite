#ifndef AMP_PARSER_H
#define AMP_PARSER_H

#include "ampCore.h"
#include "ampLexer.h"
#include "ampAST.h"

#define PARSER_MATCH_TOK(PS, KIND)    ((PARSER_CURR_TOK(PS)).kind == (KIND))
#define PARSER_CURR_TOK(PS)    ((PS)->lexed->tok)
#define PARSER_ADV_TOK(PS)    ((PARSER_CURR_TOK(PS)) = ampLexerNext((PS)->lexed))
#define PARSER_EXPECT_TOK(PS, EXPECTED, PEEKAMOUNT)    (ampLexerPeekEx((PS)->lexed, (PEEKAMOUNT)).kind == (EXPECTED))
            
#define PARSER_ERROR_EXPECTED(PS, EXPECTED, GOT) (ampParserError((PS), GOT, true, "Expected '%s' instead got '%S'\n", (EXPECTED), (GOT).lexeme))

AmpParserState *ampParserInitFromFile(Arena *arena, str8 filePath, bool parseWhole);
AmpAstFile *ampParseLexedFile(Arena *arena, AmpParserState *ps);

AmpTokList *ampParseIdenList(Arena *arena, AmpParserState *ps, AmpTokKind seperator);
AmpAstNamespaceExpr *ampParseNamespaceExpr(Arena *arena, AmpParserState *ps);
AmpAstNamespaceExprPtrList *ampParseNonEmptyNamespaceExprList(Arena *arena, AmpParserState *ps, AmpTokKind seperator);

AmpAstDirective *ampParseDirective(Arena *arena, AmpParserState *ps);
AmpAstDirectivePtrList *ampParseDirectiveList(Arena *arena, AmpParserState *ps);

bool ampParserCouldTokenBeStartOfDecl(AmpParserState *ps, AmpTokKind kind);
bool ampParserDeclSupportsUsing(AmpParserState *ps, AmpAstDecl *decl);
AmpAstStructUnionMemb *ampParseStructUnionMemb(Arena *arena, AmpParserState *ps);
AmpAstDecl *ampParseDeclStructUnion(Arena *arena, AmpParserState *ps);
AmpAstEnumMemb *ampParseEnumMemb(Arena *arena, AmpParserState *ps);
AmpAstDecl *ampParseDeclEnum(Arena *arena, AmpParserState *ps);
AmpAstVariantMemb *ampParseVariantMemb(Arena *arena, AmpParserState *ps);
AmpAstDecl *ampParseDeclVariant(Arena *arena, AmpParserState *ps);
AmpAstDecl *ampParseDeclTypealias(Arena *arena, AmpParserState *ps);
AmpAstDecl *ampParseDeclImport(Arena *arena, AmpParserState *ps);
AmpAstDecl *ampParseDecl(Arena *arena, AmpParserState *ps);
AmpAstDeclPtrList *ampParseDeclList(Arena *arena, AmpParserState *ps, AmpTokKind endTok);

AmpAstType *ampParseType(Arena *arena, AmpParserState *ps);
AmpAstTypePtrList *ampParseNonEmptyTypeList(Arena *arena, AmpParserState *ps, AmpTokKind seperator);

AmpAstExpr *ampParseExpr(Arena *arena, AmpParserState *ps);
// it's non empty as it is kind of useless to have an empty expression list, accept for maybe a 0-tuple
// or empty tuple, but thats a pretty trivial thing and can be done elseways easily.
AmpAstExprPtrList *ampParseNonEmptyExprList(Arena *arena, AmpParserState *ps, AmpTokKind seperator);

AmpAstExpr *ampParseExprLogicalTerm(Arena *arena, AmpParserState *ps);
AmpAstExpr *ampParseExprRangeTerm(Arena *arena, AmpParserState *ps);
AmpAstExpr *ampParseExprRelationEqualityTerm(Arena *arena, AmpParserState *ps);
AmpAstExpr *ampParseExprRelationTerm(Arena *arena, AmpParserState *ps);
AmpAstExpr *ampParseExprBitTerm(Arena *arena, AmpParserState *ps);
AmpAstExpr *ampParseExprShiftTerm(Arena *arena, AmpParserState *ps);
AmpAstExpr *ampParseExprAddTerm(Arena *arena, AmpParserState *ps);
AmpAstExpr *ampParseExprMultTerm(Arena *arena, AmpParserState *ps);
AmpAstExpr *ampParseExprUnaryTerm(Arena *arena, AmpParserState *ps);
AmpAstExpr *ampParseExprPostTerm(Arena *arena, AmpParserState *ps);
AmpAstExpr *ampParseExprPrimaryTerm(Arena *arena, AmpParserState *ps);

void ampParserError(AmpParserState *ps, AmpTok tok, bool printSource, char *msg, ...);

#endif