#include "ampAST.h"

readonly AmpAstNamespaceExpr gAmpAstNamespaceExprEmpty = {0};
readonly AmpAstDecl gAmpAstDeclEmpty = {0};
readonly AmpAstStmt gAmpAstStmtEmpty = {0};
readonly AmpAstBlock gAmpAstBlockEmpty = {0};
readonly AmpAstExpr gAmpAstExprEmpty = {0};
readonly AmpAstType gAmpAstTypeEmpty = {0};
readonly AmpAstDirective gAmpAstDirectiveEmpty = {0};
readonly AmpAstStructUnionMemb gAmpAstStructUnionMembEmpty = {0};
readonly AmpAstEnumMemb gAmpAstEnumMembEmpty = {0};
readonly AmpAstVariantMemb gAmpAstVariantMembEmpty = {0};
readonly AmpAstFuncParam gAmpAstFuncParamEmpty = {0};

BASE_CREATE_LL_DEFS(AmpAstNamespaceExprPtrList, AmpAstNamespaceExpr*);
BASE_CREATE_LL_DEFS(AmpAstDeclPtrList, AmpAstDecl*);
BASE_CREATE_LL_DEFS(AmpAstStmtPtrList, AmpAstStmt*);
BASE_CREATE_LL_DEFS(AmpAstExprPtrList, AmpAstExpr*);
BASE_CREATE_LL_DEFS(AmpAstTypePtrList, AmpAstType*);
BASE_CREATE_LL_DEFS(AmpAstDirectivePtrList, AmpAstDirective*);
BASE_CREATE_LL_DEFS(AmpAstStructUnionMembPtrList, AmpAstStructUnionMemb*);
BASE_CREATE_LL_DEFS(AmpAstEnumMembPtrList, AmpAstEnumMemb*);
BASE_CREATE_LL_DEFS(AmpAstVariantMembPtrList, AmpAstVariantMemb*);
BASE_CREATE_LL_DEFS(AmpAstFuncParamPtrList, AmpAstFuncParam*);

AmpAstDirective *ampAllocAstDirective(Arena *arena, AmpTok start, AmpTok end, AmpTok iden, void *data)
{
    AmpAstDirective *ast = arenaPushType(arena, AmpAstDirective);
    ast->startTok = start;
    ast->endTok = end;
    ast->iden = iden;
    ast->data = data;

    return ast;
}

AmpAstDecl *ampAllocAstDecl(Arena *arena, AmpTok start, AmpTok end, AmpAstDeclKind kind)
{
    AmpAstDecl *ast = arenaPushType(arena, AmpAstDecl);
    ast->startTok = start;
    ast->endTok = end;
    ast->kind = kind;

    return ast;
}
AmpAstDecl *ampAllocAstDeclVar(Arena *arena, AmpTok start, AmpTok end, AmpTokList *idens, AmpAstType *type, AmpAstExpr *expr)
{
    AmpAstDecl *ast = ampAllocAstDecl(arena, start, end, AMP_AST_DECL_VAR);
    ast->var.idens = idens;
    ast->var.type = type;
    ast->var.expr = expr;

    return ast;
}
AmpAstDecl *ampAllocAstDeclTypealias(Arena *arena, AmpTok start, AmpTok end, AmpTok name, AmpAstType *base)
{
    AmpAstDecl *ast = ampAllocAstDecl(arena, start, end, AMP_AST_DECL_TYPEALIAS);
    ast->alias.name = name;
    ast->alias.base = base;

    return ast;
}
AmpAstDecl *ampAllocAstDeclStruct(Arena *arena, AmpTok start, AmpTok end, AmpTok name, AmpAstStructUnionMembPtrList *membs, bool hasName)
{
    AmpAstDecl *ast = ampAllocAstDecl(arena, start, end, AMP_AST_DECL_STRUCT);
    ast->structUnion.name = name;
    ast->structUnion.hasName = hasName;
    ast->structUnion.membs = membs;

    return ast;
}
AmpAstDecl *ampAllocAstDeclUnion(Arena *arena, AmpTok start, AmpTok end, AmpTok name, AmpAstStructUnionMembPtrList *membs, bool hasName)
{
    AmpAstDecl *ast = ampAllocAstDecl(arena, start, end, AMP_AST_DECL_UNION);
    ast->structUnion.name = name;
    ast->structUnion.hasName = hasName;
    ast->structUnion.membs = membs;

    return ast;
}
AmpAstDecl *ampAllocAstDeclEnum(Arena *arena, AmpTok start, AmpTok end, AmpTok name, AmpAstEnumMembPtrList *membs, bool hasName)
{
    AmpAstDecl *ast = ampAllocAstDecl(arena, start, end, AMP_AST_DECL_ENUM);
    ast->enumDecl.name = name;
    ast->enumDecl.hasName = hasName;
    ast->enumDecl.membs = membs;

    return ast;
}
AmpAstDecl *ampAllocAstDeclVariant(Arena *arena, AmpTok start, AmpTok end, AmpTok name, AmpAstNamespaceExpr *backingEnum, AmpAstVariantMembPtrList *membs, bool hasName)
{
    AmpAstDecl *ast = ampAllocAstDecl(arena, start, end, AMP_AST_DECL_VARIANT);
    ast->variant.name = name;
    ast->variant.hasName = hasName;
    ast->variant.membs = membs;
    ast->variant.backingEnum = backingEnum;

    return ast;
}
AmpAstDecl *ampAllocAstDeclImport(Arena *arena, AmpTok start, AmpTok end, AmpTok name, AmpAstNamespaceExpr *importExpr, AmpAstNamespaceExprPtrList *filter, bool hasName)
{
    AmpAstDecl *ast = ampAllocAstDecl(arena, start, end, AMP_AST_DECL_IMPORT);
    ast->import.name = name;
    ast->import.hasName = hasName;
    ast->import.importExpr = importExpr;
    ast->import.filter = filter;

    return ast;
}

AmpAstStmt *ampAllocAstStmt(Arena *arena, AmpTok start, AmpTok end, AmpAstStmtKind kind)
{
    AmpAstStmt *ast = arenaPushType(arena, AmpAstStmt);
    ast->startTok = start;
    ast->endTok = end;
    ast->kind = kind;

    return ast;
}
AmpAstStmt *ampAllocAstStmtDecl(Arena *arena, AmpTok start, AmpTok end, AmpAstDecl *decl)
{
    AmpAstStmt *ast = ampAllocAstStmt(arena, start, end, AMP_AST_STMT_DECL);
    ast->decl = decl;

    return ast;
}
AmpAstStmt *ampAllocAstStmtExpr(Arena *arena, AmpTok start, AmpTok end, AmpAstExpr *expr)
{
    AmpAstStmt *ast = ampAllocAstStmt(arena, start, end, AMP_AST_STMT_EXPR);
    ast->expr = expr;

    return ast;
}
AmpAstStmt *ampAllocAstStmtAssign(Arena *arena, AmpTok start, AmpTok end, AmpAstExpr *lhs, AmpAstExpr *rhs)
{
    AmpAstStmt *ast = ampAllocAstStmt(arena, start, end, AMP_AST_STMT_ASSIGN);
    ast->assign.lhs = lhs;
    ast->assign.rhs = rhs;

    return ast;
}
AmpAstStmt *ampAllocAstStmtFor(Arena *arena, AmpTok start, AmpTok end, AmpTok iden, AmpAstExpr *container, AmpAstBlock *block)
{
    AmpAstStmt *ast = ampAllocAstStmt(arena, start, end, AMP_AST_STMT_FOR);
    ast->forStmt.iden = iden;
    ast->forStmt.container = container;
    ast->forStmt.block = block;

    return ast;
}
AmpAstStmt *ampAllocAstStmtWhile(Arena *arena, AmpTok start, AmpTok end, AmpAstExpr *cond, AmpAstBlock *block)
{
    AmpAstStmt *ast = ampAllocAstStmt(arena, start, end, AMP_AST_STMT_WHILE);
    ast->whileStmt.cond = cond;
    ast->whileStmt.block = block;

    return ast;
}
AmpAstStmt *ampAllocAstStmtRet(Arena *arena, AmpTok start, AmpTok end, AmpAstExpr *expr)
{
    AmpAstStmt *ast = ampAllocAstStmt(arena, start, end, AMP_AST_STMT_RET);
    ast->expr = expr;

    return ast;
}
AmpAstStmt *ampAllocAstStmtDefer(Arena *arena, AmpTok start, AmpTok end, AmpAstStmt *stmt)
{
    AmpAstStmt *ast = ampAllocAstStmt(arena, start, end, AMP_AST_STMT_DEFER);
    ast->defer.stmt = stmt;

    return ast;
}

AmpAstType *ampAllocAstType(Arena *arena, AmpTok start, AmpTok end, AmpAstTypeKind kind)
{
    AmpAstType *ast = arenaPushType(arena, AmpAstType);
    ast->startTok = start;
    ast->endTok = end;
    ast->kind = kind;

    return ast;
}
AmpAstType *ampAllocAstTypeIden(Arena *arena, AmpAstNamespaceExpr *iden)
{
    AmpAstType *ast = ampAllocAstType(arena, iden->startTok, iden->endTok, AMP_AST_TYPE_IDEN);
    ast->iden = iden;

    return ast;
}
AmpAstType *ampAllocAstTypeArray(Arena *arena, AmpTok start, AmpTok end, AmpAstExpr *size, AmpAstType *base)
{
    AmpAstType *ast = ampAllocAstType(arena, start, end, AMP_AST_TYPE_ARRAY);
    ast->array.base = base;
    ast->array.size = size;

    return ast;
}
AmpAstType *ampAllocAstTypePtr(Arena *arena, AmpTok start, AmpTok end, AmpAstType *base)
{
    AmpAstType *ast = ampAllocAstType(arena, start, end, AMP_AST_TYPE_POINTER);
    ast->ptr.base = base;

    return ast;
}
AmpAstType *ampAllocAstTypeVariadic(Arena *arena, AmpTok start, AmpTok end, AmpAstType *base)
{
    AmpAstType *ast = ampAllocAstType(arena, start, end, AMP_AST_TYPE_VARIADIC);
    ast->variadic.base = base;

    return ast;
}
AmpAstType *ampAllocAstTypeTypeof(Arena *arena, AmpTok start, AmpTok end, AmpAstExpr *expr)
{
    AmpAstType *ast = ampAllocAstType(arena, start, end, AMP_AST_TYPE_TYPEOF);
    ast->typeof.expr = expr;

    return ast;
}
AmpAstType *ampAllocAstTypeTuple(Arena *arena, AmpTok start, AmpTok end, AmpAstTypePtrList *tuple)
{
    AmpAstType *ast = ampAllocAstType(arena, start, end, AMP_AST_TYPE_TUPLE);
    ast->tuple = tuple;

    return ast;
}
AmpAstType *ampAllocAstTypeDecl(Arena *arena, AmpTok start, AmpTok end, AmpAstDecl *decl)
{
    AmpAstType *ast = ampAllocAstType(arena, start, end, AMP_AST_TYPE_DECL);
    ast->declType = decl;

    return ast;
}

AmpAstExpr *ampAllocAstExpr(Arena *arena, AmpTok start, AmpTok end, AmpAstExprKind kind)
{
    AmpAstExpr *ast = arenaPushType(arena, AmpAstExpr);
    ast->startTok = start;
    ast->endTok = end;
    ast->kind = kind;

    return ast;
}
AmpAstExpr *ampAllocAstExprBinary(Arena *arena, AmpTok start, AmpTok end, AmpAstExpr *lhs, AmpAstExpr *rhs, AmpTok op)
{
    AmpAstExpr *ast = ampAllocAstExpr(arena, start, end, AMP_AST_EXPR_BINARY);
    ast->binary.lhs = lhs;
    ast->binary.rhs = rhs;
    ast->binary.op = op;

    return ast;
}
AmpAstExpr *ampAllocAstExprUnary(Arena *arena, AmpTok start, AmpTok end, AmpAstExpr *expr, AmpTok op)
{
    AmpAstExpr *ast = ampAllocAstExpr(arena, start, end, AMP_AST_EXPR_UNARY);
    ast->post.expr = expr;
    ast->post.op = op;

    return ast;
}
AmpAstExpr *ampAllocAstExprPost(Arena *arena, AmpTok start, AmpTok end, AmpAstExpr *expr, AmpTok op)
{
    AmpAstExpr *ast = ampAllocAstExpr(arena, start, end, AMP_AST_EXPR_POST);
    ast->unary.expr = expr;
    ast->unary.op = op;

    return ast;
}
AmpAstExpr *ampAllocAstExprIndex(Arena *arena, AmpTok start, AmpTok end, AmpAstExpr *container, AmpAstExpr *index)
{
    AmpAstExpr *ast = ampAllocAstExpr(arena, start, end, AMP_AST_EXPR_INDEX);
    ast->index.container = container;
    ast->index.index = index;

    return ast;
}
AmpAstExpr *ampAllocAstExprTuple(Arena *arena, AmpTok start, AmpTok end, AmpAstExprPtrList *exprs)
{
    AmpAstExpr *ast = ampAllocAstExpr(arena, start, end, AMP_AST_EXPR_TUPLE_LITERAL);
    ast->tuple = exprs;

    return ast;
}
