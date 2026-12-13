#ifndef EXPR_TYPE_CHECK_HPP
#define EXPR_TYPE_CHECK_HPP

#include "expr.hpp"

class TypeCheckVisitor;

/// @brief Performs type checking on the expression @c expr, including all of
/// its subexpressions.
/// @param expr The expression, which is the root of the AST.
void typeCheck(Expr &expr);

static bool isNumeric(ExprType type) {
    return type == ExprType::Integer || type == ExprType::Float;
}

static bool isSame(ExprType t1, ExprType t2) {
    return t1 == t2 && t1 != ExprType::ErrorType && t1 != ExprType::Unevaluated;
}

static ExprType promoteType(ExprType t1, ExprType t2) {
    if (t1 == ExprType::Float || t2 == ExprType::Float) return ExprType::Float;
    return ExprType::Integer;
}

class TypeCheckVisitor : public ExprNodeVisitor {
public:
    void visit(Variable &) override {}

    void visit(IntegerConstant &c) override { c.setType(ExprType::Integer); }
    void visit(FloatConstant &c) override { c.setType(ExprType::Float); }
    void visit(BooleanConstant &c) override { c.setType(ExprType::Boolean); }

    void visit(UnaryArithOp &u) override {
        u.getOperand().accept(*this);
        ExprType t = u.getOperand().getType();
        u.setType(t == ExprType::ErrorType ? ExprType::ErrorType : (isNumeric(t) ? t : ExprType::ErrorType));
    }

    void visit(LogicalNotOp &u) override {
        u.getOperand().accept(*this);
        ExprType t = u.getOperand().getType();
        u.setType(t == ExprType::ErrorType ? ExprType::ErrorType : (t == ExprType::Boolean ? ExprType::Boolean : ExprType::ErrorType));
    }

    void visit(BinaryArithOp &b) override {
        b.getLHS().accept(*this);
        b.getRHS().accept(*this);
        ExprType t1 = b.getLHS().getType(), t2 = b.getRHS().getType();
        if (t1 == ExprType::ErrorType || t2 == ExprType::ErrorType) b.setType(ExprType::ErrorType);
        else if (isNumeric(t1) && isNumeric(t2)) b.setType(promoteType(t1, t2));
        else b.setType(ExprType::ErrorType);
    }

    void visit(EqualityOp &b) override {
        b.getLHS().accept(*this);
        b.getRHS().accept(*this);
        ExprType t1 = b.getLHS().getType(), t2 = b.getRHS().getType();
        if (t1 == ExprType::ErrorType || t2 == ExprType::ErrorType) b.setType(ExprType::ErrorType);
        else if (isSame(t1, t2) || (isNumeric(t1) && isNumeric(t2))) b.setType(ExprType::Boolean);
        else b.setType(ExprType::ErrorType);
    }

    void visit(RelationalOp &b) override {
        b.getLHS().accept(*this);
        b.getRHS().accept(*this);
        ExprType t1 = b.getLHS().getType(), t2 = b.getRHS().getType();
        if (t1 == ExprType::ErrorType || t2 == ExprType::ErrorType) b.setType(ExprType::ErrorType);
        else if (isNumeric(t1) && isNumeric(t2)) b.setType(ExprType::Boolean);
        else b.setType(ExprType::ErrorType);
    }

    void visit(BinaryLogicalOp &b) override {
        b.getLHS().accept(*this);
        b.getRHS().accept(*this);
        ExprType t1 = b.getLHS().getType(), t2 = b.getRHS().getType();
        if (t1 == ExprType::ErrorType || t2 == ExprType::ErrorType) b.setType(ExprType::ErrorType);
        else if (t1 == ExprType::Boolean && t2 == ExprType::Boolean) b.setType(ExprType::Boolean);
        else b.setType(ExprType::ErrorType);
    }

    void visit(ConditionalOp &c) override {
        c.getCondition().accept(*this);
        c.getExprTrue().accept(*this);
        c.getExprFalse().accept(*this);
        ExprType cond = c.getCondition().getType(), tTrue = c.getExprTrue().getType(), tFalse = c.getExprFalse().getType();
        
        if (cond == ExprType::ErrorType || tTrue == ExprType::ErrorType || tFalse == ExprType::ErrorType || cond != ExprType::Boolean) {
            c.setType(ExprType::ErrorType);
            return;
        }
        if (isSame(tTrue, tFalse)) c.setType(tTrue);
        else if (isNumeric(tTrue) && isNumeric(tFalse)) c.setType(promoteType(tTrue, tFalse));
        else c.setType(ExprType::ErrorType);
    }
};

void typeCheck(Expr &expr) {
    TypeCheckVisitor visitor;
    expr.accept(visitor);
}

#endif // EXPR_TYPE_CHECK_HPP
