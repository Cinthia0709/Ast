#include "checker.h"
#include "error.h"
#include "symtable.h"
#include "ast.h"

extern SymbolTable symTable;

bool compatibleTypes(Type* t1, Type* t2) {
    if (t1 == t2) return true;

    if ((t1 == Type::IntType  && t2 == Type::BoolType) ||
        (t1 == Type::BoolType && t2 == Type::IntType))
        return true;

    return false;
}

void Checker::checkProgram(Program* p) {
    for (auto decl : p->decls)
        checkDecl(decl);
}

void Checker::checkDecl(Decl* d) {

    // Variable declaration
    if (VarDecl* v = dynamic_cast<VarDecl*>(d)) {
        if (v->init) {
            checkExpr(v->init);
            if (!compatibleTypes(v->type, v->init->type))
                error("Tipo incompatible en inicialización");
        }
    }

    // Function declaration
    if (FuncDecl* f = dynamic_cast<FuncDecl*>(d)) {
        currentFunction = f;
        for (auto s : f->stmts)
            checkStmt(s);
    }
}

void Checker::checkStmt(Stmt* s) {

    // Assignment
    if (AssignStmt* a = dynamic_cast<AssignStmt*>(s)) {
        checkExpr(a->expr);
        Type* tvar = a->var->decl->type;
        Type* tval = a->expr->type;

        if (!compatibleTypes(tvar, tval))
            error("Tipo incompatible en asignación");
    }

    // If statement
    if (IfStmt* i = dynamic_cast<IfStmt*>(s)) {
        checkExpr(i->cond);
        // condición puede ser int o bool debido a la conversión
        if (!(i->cond->type == Type::BoolType || i->cond->type == Type::IntType))
            error("La condición debe ser int o bool");

        checkStmt(i->thenStmt);
        if (i->elseStmt)
            checkStmt(i->elseStmt);
    }

    // While statement
    if (WhileStmt* w = dynamic_cast<WhileStmt*>(s)) {
        checkExpr(w->cond);
        if (!(w->cond->type == Type::BoolType || w->cond->type == Type::IntType))
            error("La condición debe ser int o bool");

        checkStmt(w->stmt);
    }
}

void Checker::checkExpr(Expr* e) {

    // Integer literal
    if (IntExpr* i = dynamic_cast<IntExpr*>(e)) {
        e->type = Type::IntType;
        return;
    }

    // Boolean literal
    if (BoolExpr* b = dynamic_cast<BoolExpr*>(e)) {
        e->type = Type::BoolType;
        return;
    }

    // Variable expression
    if (VarExpr* v = dynamic_cast<VarExpr*>(e)) {
        e->type = v->decl->type;
        return;
    }

    // Binary expression
    if (BinaryExpr* b = dynamic_cast<BinaryExpr*>(e)) {
        checkExpr(b->left);
        checkExpr(b->right);

        if (!compatibleTypes(b->left->type, b->right->type))
            error("Operación entre tipos incompatibles");

        // Resultado de operaciones lógicas/comparación es bool
        switch (b->op) {
            case AND: case OR:
            case EQ:  case NE:
            case LT:  case LE:
            case GT:  case GE:
                e->type = Type::BoolType;
                break;

            default:
                e->type = Type::IntType;
        }
        return;
    }
}

