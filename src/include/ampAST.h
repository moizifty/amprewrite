#ifndef AMP_AST_H
#define AMP_AST_H

#include "ampCore.h"

#define AST_POS_TYPE struct {AmpTok startTok; AmpTok endTok;}
#define AST_MATCH_KIND(AST, KIND)   ((AST)->kind == (KIND))
#define AST_PRINT(start, end)  (ampPrintTokenRange(start, end))

#define AST_NAMESPACE_EXPR_ZERO (&gAmpAstNamespaceExprEmpty)
#define AST_DECL_ZERO (&gAmpAstDeclEmpty)
#define AST_STMT_ZERO (&gAmpAstStmtEmpty)
#define AST_BLOCK_ZERO (&gAmpAstBlockEmpty)
#define AST_EXPR_ZERO (&gAmpAstExprEmpty)
#define AST_TYPE_ZERO (&gAmpAstTypeEmpty)
#define AST_DIRECTIVE_ZERO (&gAmpAstDirectiveEmpty)
#define AST_STRUCTUNION_MEMB_ZERO (&gAmpAstStructUnionMembEmpty)
#define AST_ENUM_MEMB_ZERO (&gAmpAstEnumMembEmpty)
#define AST_VARIANT_MEMB_ZERO (&gAmpAstVariantMembEmpty)
#define AST_FUNC_PARAM_ZERO (&gAmpAstFuncParamEmpty)

typedef struct AmpAstFile AmpAstFile;
typedef struct AmpAstDecl AmpAstDecl;
typedef struct AmpAstBlock AmpAstBlock;
typedef struct AmpAstStmt AmpAstStmt;
typedef struct AmpAstMatchArm AmpAstMatchArm;

typedef struct AmpAstStructUnionMemb AmpAstStructUnionMemb;
typedef struct AmpAstEnumMemb AmpAstEnumMemb;
typedef struct AmpAstVariantMemb AmpAstVariantMemb;

typedef struct AmpAstFuncParam AmpAstFuncParam;
typedef struct AmpAstFuncSig AmpAstFuncSig;
typedef struct AmpAstType AmpAstType;

typedef struct AmpAstNamespaceExpr AmpAstNamespaceExpr;

typedef struct AmpAstNamespaceWithBlock AmpAstNamespaceWithBlock;
typedef struct AmpAstNamespaceWithStmt AmpAstNamespaceWithStmt;
typedef struct AmpAstNamespaceWithExpr AmpAstNamespaceWithExpr;

typedef struct AmpAstDirective AmpAstDirective;

typedef struct AmpAstExpr AmpAstExpr;
typedef struct AmpAstNamedExpr AmpAstNamedExpr;

typedef enum AmpAstDeclKind
{
    AMP_AST_DECL_VAR,
    AMP_AST_DECL_IMPORT,
    AMP_AST_DECL_BLOCK,
    AMP_AST_DECL_FUNCTION,
    AMP_AST_DECL_STRUCT,
    AMP_AST_DECL_UNION,
    AMP_AST_DECL_ENUM,
    AMP_AST_DECL_VARIANT,
    AMP_AST_DECL_OPERATOR_BLOCK,
    AMP_AST_DECL_TYPEALIAS,
}AmpAstDeclKind;

typedef enum AmpAstStmtKind
{
    AMP_AST_STMT_DECL,
    AMP_AST_STMT_EXPR,
    AMP_AST_STMT_ASSIGN,
    // if and match and block stmts are gona be expressions instead
    AMP_AST_STMT_FOR,
    AMP_AST_STMT_WHILE,
    AMP_AST_STMT_RET,
    AMP_AST_STMT_BREAK,
    AMP_AST_STMT_CONTINUE,
    AMP_AST_STMT_DEFER,
}AmpAstStmtKind;

typedef enum AmpAstTypeKind
{
    AMP_AST_TYPE_IDEN,
    AMP_AST_TYPE_VOID,
    AMP_AST_TYPE_INT,
    AMP_AST_TYPE_FLOAT,
    AMP_AST_TYPE_BOOL,

    AMP_AST_TYPE_ARRAY,
    AMP_AST_TYPE_POINTER,
    AMP_AST_TYPE_FUNCTION,
    AMP_AST_TYPE_DECL,
    AMP_AST_TYPE_TUPLE,
    AMP_AST_TYPE_VARIADIC,
    AMP_AST_TYPE_TYPEOF,
    AMP_AST_TYPE_INFER,
}AmpAstTypeKind;

typedef enum AmpAstExprKind
{
    AMP_AST_EXPR_LIT,              //
    AMP_AST_EXPR_ENUM_INFER_LIT,   //
    AMP_AST_EXPR_IDEN,             //
    AMP_AST_EXPR_FUNC_CALL,        //
    AMP_AST_EXPR_IF,               //
    AMP_AST_EXPR_MATCH,
    AMP_AST_EXPR_INDEX,            //
    AMP_AST_EXPR_UNARY,            //
    AMP_AST_EXPR_BINARY,           //
    AMP_AST_EXPR_RANGE,            //
    AMP_AST_EXPR_DOT_ACCESS,       //
    AMP_AST_EXPR_DOT_NULL_ACCESS,  //
    AMP_AST_EXPR_DIRECTIVE,        //
    AMP_AST_EXPR_BLOCK,            //
    AMP_AST_EXPR_CAST,             //
    AMP_AST_EXPR_TYPEOF,           //
    AMP_AST_EXPR_SIZEOF,           //
    AMP_AST_EXPR_DEFAULT,          //
    AMP_AST_EXPR_POST,             //
    AMP_AST_EXPR_TUPLE_LITERAL,    //
    AMP_AST_EXPR_COMPOUND_LITERAL, //
    AMP_AST_EXPR_TYPE,
}AmpAstExprKind;

typedef struct AmpAstNamespaceExpr
{
    AST_POS_TYPE;

    AmpTokList *idens;
}AmpAstNamespaceExpr;

typedef struct AmpAstNamespaceWithBlock
{
    AST_POS_TYPE;

    struct AstNamespaceWithStmtList *stmts;
}AmpAstNamespaceWithBlock;

typedef struct AmpAstNamespaceWithStmt
{
    AST_POS_TYPE;

    AmpTok iden;
    AmpAstNamespaceWithExpr *expr;
}AmpAstNamespaceWithStmt;

typedef struct AmpAstNamespaceWithExpr
{
    AST_POS_TYPE;

    struct AmpAstExprList *exprs;
}AmpAstNamespaceWithExpr;

typedef struct AmpAstFile
{
    AST_POS_TYPE;

    struct
    {
        AmpAstNamespaceExpr *expr;
        AmpAstNamespaceWithBlock *withBlock;
    }ns;

    struct AmpAstDeclPtrList *decls;
}AmpAstFile;

typedef struct AmpAstDirective
{
    AST_POS_TYPE;

    AmpTok iden;
    void *data;
}AmpAstDirective;

typedef struct AmpAstDecl
{
    AST_POS_TYPE;

    AmpAstDeclKind kind;

    struct AmpAstDirectivePtrList *directives;
    union
    {
        struct
        {
            AmpTokList *idens;
            AmpAstType *type;
            AmpAstExpr *expr;
        }var;
        struct
        {
            AmpTok name;
            struct AmpAstType *base;
        }alias;
        struct
        {
            AmpTok name;
            bool hasName;
            struct AmpAstStructUnionMembPtrList *membs;
        }structUnion;
        struct
        {
            AmpTok name;
            bool hasName;
            struct AmpAstEnumMembPtrList *membs;
        }enumDecl;
        struct
        {
            AmpTok name;
            bool hasName;
            AmpAstNamespaceExpr *backingEnum;

            struct AmpAstVariantMembPtrList *membs;
        }variant;
        struct
        {
            AmpTok name;
            bool hasName;

            AmpAstNamespaceExpr *importExpr;

            struct AmpAstNamespaceExprPtrList *filter;
        }import;
        struct
        {
            AmpTok name;
            AmpAstFuncSig *sig;
            AmpAstBlock *block;
        }fn;
    };
}AmpAstDecl;

typedef struct AmpAstType
{
    AST_POS_TYPE;

    AmpAstTypeKind kind;

    union
    {
        struct AmpAstNamespaceExpr *iden;
        struct AmpAstTypePtrList *tuple;
        AmpAstDecl *declType;

        struct
        {
            struct AmpAstExpr *size;
            struct AmpAstType *base;
        }array, ptr, variadic;
        struct
        {
            struct AmpAstExpr *expr;
        }typeof;
    };
}AmpAstType;

typedef struct AmpAstExpr
{
    AST_POS_TYPE;

    AmpAstExprKind kind;
    union
    {
        struct AmpAstExprPtrList *tuple;
        struct
        {
            struct AmpAstExpr *expr;
            AmpTok op;
        }post, unary;

        struct
        {
            struct AmpAstExpr *lhs;
            struct AmpAstExpr *rhs;
            AmpTok op;
        }binary, dotAccess;

        struct
        {
            struct AmpAstExpr *container;
            struct AmpAstExpr *index;
        }index;
    };
    
}AmpAstExpr;

typedef struct AmpAstStmt
{
    AST_POS_TYPE;

    AmpAstStmtKind kind;
    union
    {
        AmpAstDecl *decl;
        AmpAstExpr *expr;
        struct
        {
            AmpAstExpr *lhs;
            AmpAstExpr *rhs;
        }assign;
        struct
        {
            AmpTok iden;
            AmpAstExpr *container;
            AmpAstBlock *block;
        }forStmt;
        struct
        {
            AmpAstExpr *cond;
            AmpAstBlock *block;
        }whileStmt;
        struct
        {
            struct AmpAstStmt *stmt;
        }defer;
    };
}AmpAstStmt;

typedef struct AmpAstStructUnionMemb
{
    AST_POS_TYPE;

    AmpAstDecl *decl;
}AmpAstStructUnionMemb;

typedef struct AmpAstEnumMemb
{
    AST_POS_TYPE;

    struct AmpAstDirectivePtrList *directives;
    AmpTok name;
    AmpAstExpr *expr;
}AmpAstEnumMemb;

typedef struct AmpAstVariantMemb
{
    AST_POS_TYPE;

    struct AmpAstDirectivePtrList *directives;
    AmpTok name;
    AmpAstType *type;
}AmpAstVariantMemb;

typedef struct AmpAstFuncParam
{
    AST_POS_TYPE;
    AmpAstDecl *decl;
}AmpAstFuncParam;

typedef struct AmpAstFuncSig
{
    AST_POS_TYPE;

    struct AmpAstFuncParamPtrList *params;
    AmpAstType *retType;
}AmpAstFuncSig;

typedef struct AmpAstBlock
{
    AST_POS_TYPE;
    struct AmpAstStmtPtrList *stmts;
}AmpAstBlock;

BASE_CREATE_LL_DECLS(AmpAstNamespaceExprPtrList, AmpAstNamespaceExpr*);
BASE_CREATE_LL_DECLS(AmpAstDeclPtrList, AmpAstDecl*);
BASE_CREATE_LL_DECLS(AmpAstStmtPtrList, AmpAstStmt*);
BASE_CREATE_LL_DECLS(AmpAstExprPtrList, AmpAstExpr*);
BASE_CREATE_LL_DECLS(AmpAstTypePtrList, AmpAstType*);
BASE_CREATE_LL_DECLS(AmpAstDirectivePtrList, AmpAstDirective*);
BASE_CREATE_LL_DECLS(AmpAstStructUnionMembPtrList, AmpAstStructUnionMemb*);
BASE_CREATE_LL_DECLS(AmpAstEnumMembPtrList, AmpAstEnumMemb*);
BASE_CREATE_LL_DECLS(AmpAstVariantMembPtrList, AmpAstVariantMemb*);
BASE_CREATE_LL_DECLS(AmpAstFuncParamPtrList, AmpAstFuncParam*);

global AmpAstNamespaceExpr gAmpAstNamespaceExprEmpty;
global AmpAstDecl gAmpAstDeclEmpty;
global AmpAstStmt gAmpAstStmtEmpty;
global AmpAstBlock gAmpAstBlockEmpty;
global AmpAstExpr gAmpAstExprEmpty;
global AmpAstType gAmpAstTypeEmpty;
global AmpAstDirective gAmpAstDirectiveEmpty;
global AmpAstStructUnionMemb gAmpAstStructUnionMembEmpty;
global AmpAstEnumMemb gAmpAstEnumMembEmpty;
global AmpAstVariantMemb gAmpAstVariantMembEmpty;
global AmpAstFuncParam gAmpAstFuncParamEmpty;

AmpAstDirective *ampAllocAstDirective(Arena *arena, AmpTok start, AmpTok end, AmpTok iden, void *data);

AmpAstDecl *ampAllocAstDecl(Arena *arena, AmpTok start, AmpTok end, AmpAstDeclKind kind);
AmpAstDecl *ampAllocAstDeclVar(Arena *arena, AmpTok start, AmpTok end, AmpTokList *idens, AmpAstType *type, AmpAstExpr *expr);
AmpAstDecl *ampAllocAstDeclTypealias(Arena *arena, AmpTok start, AmpTok end, AmpTok name, AmpAstType *base);
AmpAstDecl *ampAllocAstDeclStruct(Arena *arena, AmpTok start, AmpTok end, AmpTok name, AmpAstStructUnionMembPtrList *membs, bool hasName);
AmpAstDecl *ampAllocAstDeclUnion(Arena *arena, AmpTok start, AmpTok end, AmpTok name, AmpAstStructUnionMembPtrList *membs, bool hasName);
AmpAstDecl *ampAllocAstDeclEnum(Arena *arena, AmpTok start, AmpTok end, AmpTok name, AmpAstEnumMembPtrList *membs, bool hasName);
AmpAstDecl *ampAllocAstDeclVariant(Arena *arena, AmpTok start, AmpTok end, AmpTok name, AmpAstNamespaceExpr *backingEnum, AmpAstVariantMembPtrList *membs, bool hasName);
AmpAstDecl *ampAllocAstDeclImport(Arena *arena, AmpTok start, AmpTok end, AmpTok name, AmpAstNamespaceExpr *importExpr, AmpAstNamespaceExprPtrList *filter, bool hasName);

AmpAstStmt *ampAllocAstStmt(Arena *arena, AmpTok start, AmpTok end, AmpAstStmtKind kind);
AmpAstStmt *ampAllocAstStmtDecl(Arena *arena, AmpTok start, AmpTok end, AmpAstDecl *decl);
AmpAstStmt *ampAllocAstStmtExpr(Arena *arena, AmpTok start, AmpTok end, AmpAstExpr *expr);
AmpAstStmt *ampAllocAstStmtAssign(Arena *arena, AmpTok start, AmpTok end, AmpAstExpr *lhs, AmpAstExpr *rhs);
AmpAstStmt *ampAllocAstStmtFor(Arena *arena, AmpTok start, AmpTok end, AmpTok iden, AmpAstExpr *container, AmpAstBlock *block);
AmpAstStmt *ampAllocAstStmtWhile(Arena *arena, AmpTok start, AmpTok end, AmpAstExpr *cond, AmpAstBlock *block);
AmpAstStmt *ampAllocAstStmtRet(Arena *arena, AmpTok start, AmpTok end, AmpAstExpr *expr);
AmpAstStmt *ampAllocAstStmtDefer(Arena *arena, AmpTok start, AmpTok end, AmpAstStmt *stmt);

AmpAstType *ampAllocAstType(Arena *arena, AmpTok start, AmpTok end, AmpAstTypeKind kind);
AmpAstType *ampAllocAstTypeIden(Arena *arena, AmpAstNamespaceExpr *iden);
AmpAstType *ampAllocAstTypeArray(Arena *arena, AmpTok start, AmpTok end, AmpAstExpr *size, AmpAstType *base);
AmpAstType *ampAllocAstTypePtr(Arena *arena, AmpTok start, AmpTok end, AmpAstType *base);
AmpAstType *ampAllocAstTypeVariadic(Arena *arena, AmpTok start, AmpTok end, AmpAstType *base);
AmpAstType *ampAllocAstTypeTypeof(Arena *arena, AmpTok start, AmpTok end, AmpAstExpr *expr);
AmpAstType *ampAllocAstTypeTuple(Arena *arena, AmpTok start, AmpTok end, AmpAstTypePtrList *tuple);
AmpAstType *ampAllocAstTypeDecl(Arena *arena, AmpTok start, AmpTok end, AmpAstDecl *decl);

AmpAstExpr *ampAllocAstExpr(Arena *arena, AmpTok start, AmpTok end, AmpAstExprKind kind);
AmpAstExpr *ampAllocAstExprBinary(Arena *arena, AmpTok start, AmpTok end, AmpAstExpr *lhs, AmpAstExpr *rhs, AmpTok op);
AmpAstExpr *ampAllocAstExprUnary(Arena *arena, AmpTok start, AmpTok end, AmpAstExpr *expr, AmpTok op);
AmpAstExpr *ampAllocAstExprPost(Arena *arena, AmpTok start, AmpTok end, AmpAstExpr *expr, AmpTok op);
AmpAstExpr *ampAllocAstExprIndex(Arena *arena, AmpTok start, AmpTok end, AmpAstExpr *container, AmpAstExpr *index);
AmpAstExpr *ampAllocAstExprTuple(Arena *arena, AmpTok start, AmpTok end, AmpAstExprPtrList *exprs);
#endif