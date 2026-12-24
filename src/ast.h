#pragma once
#include <memory>
#include <vector>
#include "token.h"
#include "value.h"

// ---------- Expressions ----------
struct Expr
{
    virtual ~Expr() = default;
};
using ExprPtr = std::unique_ptr<Expr>;

struct LiteralExpr : Expr
{
    Value value;
    explicit LiteralExpr(Value v) : value(std::move(v)) {}
};

struct VariableExpr : Expr
{
    Token name;
    explicit VariableExpr(Token n) : name(std::move(n)) {}
};

struct AssignExpr : Expr
{
    Token name;
    ExprPtr value;
    AssignExpr(Token n, ExprPtr v) : name(std::move(n)), value(std::move(v)) {}
};

struct UnaryExpr : Expr
{
    Token op;
    ExprPtr right;
    UnaryExpr(Token o, ExprPtr r) : op(std::move(o)), right(std::move(r)) {}
};

struct BinaryExpr : Expr
{
    ExprPtr left;
    Token op;
    ExprPtr right;
    BinaryExpr(ExprPtr l, Token o, ExprPtr r)
        : left(std::move(l)), op(std::move(o)), right(std::move(r)) {}
};

// "and" / "or": separate from Binary because they short-circuit
struct LogicalExpr : Expr
{
    ExprPtr left;
    Token op;
    ExprPtr right;
    LogicalExpr(ExprPtr l, Token o, ExprPtr r)
        : left(std::move(l)), op(std::move(o)), right(std::move(r)) {}
};

struct GroupingExpr : Expr
{
    ExprPtr expression;
    explicit GroupingExpr(ExprPtr e) : expression(std::move(e)) {}
};

// ---------- Statements ----------
struct Stmt
{
    virtual ~Stmt() = default;
};
using StmtPtr = std::unique_ptr<Stmt>;

struct ExprStmt : Stmt
{
    ExprPtr expression;
    explicit ExprStmt(ExprPtr e) : expression(std::move(e)) {}
};

struct PrintStmt : Stmt
{
    ExprPtr expression;
    explicit PrintStmt(ExprPtr e) : expression(std::move(e)) {}
};

struct LetStmt : Stmt
{
    Token name;
    ExprPtr initializer; // may be nullptr (then the variable is null)
    LetStmt(Token n, ExprPtr init) : name(std::move(n)), initializer(std::move(init)) {}
};

struct BlockStmt : Stmt
{
    std::vector<StmtPtr> statements;
    explicit BlockStmt(std::vector<StmtPtr> s) : statements(std::move(s)) {}
};

struct IfStmt : Stmt
{
    ExprPtr condition;
    StmtPtr thenBranch;
    StmtPtr elseBranch; // may be nullptr
    IfStmt(ExprPtr c, StmtPtr t, StmtPtr e)
        : condition(std::move(c)), thenBranch(std::move(t)), elseBranch(std::move(e)) {}
};

struct WhileStmt : Stmt
{
    ExprPtr condition;
    StmtPtr body;
    WhileStmt(ExprPtr c, StmtPtr b) : condition(std::move(c)), body(std::move(b)) {}
};