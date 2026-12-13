#ifndef EXPR_HPP
#define EXPR_HPP

#include <memory>
#include <string>

class ExprNode {
public:
  // FIXME: Make any of these functions virtual, or pure virtual, if necessary.
  ExprNode() = default;

  virtual double evaluate(double x) const;

  virtual double derivative(double x) const;

  virtual std::string toString() const;
  
  virtual ~ExprNode() = default;
};

class Expr {
  std::shared_ptr<ExprNode> mNode;

  Expr(std::shared_ptr<ExprNode> ptr) : mNode{std::move(ptr)} {}

public:
  Expr(double value);
  // TODO: Add member functions if necessary.
  Expr(const Expr&) = default;
  Expr(Expr&&) noexcept = default;
  Expr& operator=(const Expr&) = default;
  Expr& operator=(Expr&&) noexcept = default;
  ~Expr() = default;

  double evaluate(double x) const { return mNode->evaluate(x); }
  double derivative(double x) const { return mNode->derivative(x); }
  std::string toString() const { return mNode->toString(); }

  static const Expr x;
  // TODO: Add friend declarations if necessary.
  friend Expr operator+(const Expr& l, const Expr& r);
  friend Expr operator-(const Expr& l, const Expr& r);
  friend Expr operator*(const Expr& l, const Expr& r);
  friend Expr operator/(const Expr& l, const Expr& r);
  friend Expr operator-(const Expr& op);
  friend Expr operator+(const Expr& op);
};

class Variable : public ExprNode {
public:
  // TODO: evaluate, derivative and toString ...
  double evaluate(double x) const override { return x; }
  double derivative(double) const override { return 1.0; }
  std::string toString() const override { return "x"; }
};

const Expr Expr::x{std::make_shared<Variable>()};

class Constant : public ExprNode {
  double mValue;

public:
  explicit Constant(double value) : mValue{value} {}
  // TODO: evaluate, derivative and toString ...
  double evaluate(double) const override { return mValue; }
  double derivative(double) const override { return 0.0; }
  std::string toString() const override { return std::to_string(mValue); }
};

Expr::Expr(double value) : mNode{std::make_shared<Constant>(value)} {}

enum class UnaryOpKind {
  UOK_Plus, UOK_Minus
};

class UnaryOperator : public ExprNode {
  UnaryOpKind mOpKind;
  Expr mOperand;

public:
  UnaryOperator(UnaryOpKind op, Expr operand) : mOpKind{op}, mOperand{std::move(operand)} {}
  // TODO: evaluate, derivative and toString ...
  double evaluate(double x) const override {
    double val = mOperand.evaluate(x);
    return mOpKind == UnaryOpKind::UOK_Minus ? -val : val;
  }
  double derivative(double x) const override {
    double val = mOperand.derivative(x);
    return mOpKind == UnaryOpKind::UOK_Minus ? -val : val;
  }
  std::string toString() const override {
    if (mOpKind == UnaryOpKind::UOK_Minus) return "-(" + mOperand.toString() + ")";
    return "+(" + mOperand.toString() + ")";
  }
};

class BinaryOperator : public ExprNode {
protected:
  Expr mLeft;
  Expr mRight;

public:
  BinaryOperator(Expr left, Expr right)
      : mLeft{std::move(left)}, mRight{std::move(right)} {}
};

class PlusOp : public BinaryOperator {
public:
  using BinaryOperator::BinaryOperator;
  // TODO: evaluate, derivative and toString ...
  double evaluate(double x) const override { return mLeft.evaluate(x) + mRight.evaluate(x); }
  double derivative(double x) const override { return mLeft.derivative(x) + mRight.derivative(x); }
  std::string toString() const override { return "(" + mLeft.toString() + ") + (" + mRight.toString() + ")"; }
};

class MinusOp : public BinaryOperator {
public:
  using BinaryOperator::BinaryOperator;
  // TODO: evaluate, derivative and toString ...
  double evaluate(double x) const override { return mLeft.evaluate(x) - mRight.evaluate(x); }
  double derivative(double x) const override { return mLeft.derivative(x) - mRight.derivative(x); }
  std::string toString() const override { return "(" + mLeft.toString() + ") - (" + mRight.toString() + ")"; }
};

class MultiplyOp : public BinaryOperator {
public:
  using BinaryOperator::BinaryOperator;
  // TODO: evaluate, derivative and toString ...
  double evaluate(double x) const override { return mLeft.evaluate(x) * mRight.evaluate(x); }
  double derivative(double x) const override {
    return mLeft.derivative(x) * mRight.evaluate(x) + mLeft.evaluate(x) * mRight.derivative(x);
  }
  std::string toString() const override { return "(" + mLeft.toString() + ") * (" + mRight.toString() + ")"; }
};

class DivideOp : public BinaryOperator {
public:
  using BinaryOperator::BinaryOperator;
  // TODO: evaluate, derivative and toString ...
  double evaluate(double x) const override { return mLeft.evaluate(x) / mRight.evaluate(x); }
  double derivative(double x) const override {
    double num = mLeft.derivative(x) * mRight.evaluate(x) - mLeft.evaluate(x) * mRight.derivative(x);
    double den = mRight.evaluate(x) * mRight.evaluate(x);
    return num / den;
  }
  std::string toString() const override { return "(" + mLeft.toString() + ") / (" + mRight.toString() + ")"; }
};
// TODO: Add functions if necessary.
Expr operator-(const Expr& op) { return Expr{std::make_shared<UnaryOperator>(UnaryOpKind::UOK_Minus, op)}; }
Expr operator+(const Expr& op) { return Expr{std::make_shared<UnaryOperator>(UnaryOpKind::UOK_Plus, op)}; }
Expr operator+(const Expr& l, const Expr& r) { return Expr{std::make_shared<PlusOp>(l, r)}; }
Expr operator-(const Expr& l, const Expr& r) { return Expr{std::make_shared<MinusOp>(l, r)}; }
Expr operator*(const Expr& l, const Expr& r) { return Expr{std::make_shared<MultiplyOp>(l, r)}; }
Expr operator/(const Expr& l, const Expr& r) { return Expr{std::make_shared<DivideOp>(l, r)}; }

#endif // EXPR_HPP