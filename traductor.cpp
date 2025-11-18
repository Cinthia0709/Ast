#include "traductor.h"
#include "ast.h"

string intToBool(string v) {
    return "(" + v + " != 0)";
}

string boolToInt(string v) {
    return "(" + v + " ? 1 : 0)";
}

string Traductor::traducirPrograma(Program* p) {
    string out = "#include <stdio.h>\nint main(){\n";
    for (auto d : p->decls)
        out += traducirDecl(d);
    out += "return 0;\n}";
    return out;
}

string Traductor::traducirDecl(Decl* d) {

    if (VarDecl* v = dynamic_cast<VarDecl*>(d)) {
        string out;
        // bool también se maneja como int en C
        string type = (v->type == Type::IntType ? "int" : "int");

        out += type + " " + v->name;

        if (v->init) {
            string val = traducirExpr(v->init);

            if (v->type == Type::BoolType && v->init->type == Type::IntType)
                val = intToBool(val);

            if (v->type == Type::IntType && v->init->type == Type::BoolType)
                val = boolToInt(val);

            out += " = " + val;
        }

        out += ";\n";
        return out;
    }

    return "";
}

string Traductor::traducirStmt(Stmt* s) {

    if (AssignStmt* a = dynamic_cast<AssignStmt*>(s)) {
        string val = traducirExpr(a->expr);

        Type* tvar = a->var->decl->type;
        Type* tval = a->expr->type;

        if (tvar == Type::BoolType && tval == Type::IntType)
            val = intToBool(val);

        if (tvar == Type::IntType && tval == Type::BoolType)
            val = boolToInt(val);

        return a->var->name + " = " + val + ";\n";
    }

    if (IfStmt* i = dynamic_cast<IfStmt*>(s)) {
        string cond = traducirExpr(i->cond);

        // condición siempre debe verse como bool
        if (i->cond->type == Type::IntType)
            cond = intToBool(cond);

        string out = "if(" + cond + "){\n";
        out += traducirStmt(i->thenStmt) + "}\n";

        if (i->elseStmt)
            out += "else{\n" + traducirStmt(i->elseStmt) + "}\n";

        return out;
    }

    if (WhileStmt* w = dynamic_cast<WhileStmt*>(s)) {
        string cond = traducirExpr(w->cond);

        if (w->cond->type == Type::IntType)
            cond = intToBool(cond);

        return "while(" + cond + "){\n"
             + traducirStmt(w->stmt) + "}\n";
    }

    return "";
}

string Traductor::traducirExpr(Expr* e) {

    if (IntExpr* i = dynamic_cast<IntExpr*>(e))
        return to_string(i->value);

    if (BoolExpr* b = dynamic_cast<BoolExpr*>(e))
        return b->value ? "1" : "0";

    if (VarExpr* v = dynamic_cast<VarExpr*>(e))
        return v->name;

    if (BinaryExpr* b = dynamic_cast<BinaryExpr*>(e)) {
        string l = traducirExpr(b->left);
        string r = traducirExpr(b->right);

        Type* tl = b->left->type;
        Type* tr = b->right->type;

        // Automatizamos int ↔ bool según operación
        if (tl == Type::IntType && tr == Type::BoolType)
            r = boolToInt(r);

        if (tl == Type::BoolType && tr == Type::IntType)
            l = boolToInt(l);

        string op;
        switch (b->op) {
            case PLUS:  op = "+";  break;
            case MINUS: op = "-";  break;
            case TIMES: op = "*";  break;
            case DIV:   op = "/";  break;
            case AND:   op = "&&"; break;
            case OR:    op = "||"; break;
            case EQ:    op = "=="; break;
            case NE:    op = "!="; break;
            case LT:    op = "<";  break;
            case LE:    op = "<="; break;
            case GT:    op = ">";  break;
            case GE:    op = ">="; break;
        }

        return "(" + l + " " + op + " " + r + ")";
    }

    return "";
}
