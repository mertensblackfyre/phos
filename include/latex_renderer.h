#pragma once

#include <QMap>
#include <QObject>
#include <QRegularExpression>
#include <QString>
#include <QStringList>
#include <QtQml/qqmlregistration.h>

class LatexRenderer : public QObject {
  Q_OBJECT
  QML_ELEMENT
  QML_SINGLETON

public:
  explicit LatexRenderer(QObject *parent = nullptr) : QObject(parent) {}

  Q_INVOKABLE bool hasMath(const QString &markdown) const {
    static const QRegularExpression anyMathRe(
        QStringLiteral("\\$\\$[\\s\\S]+?\\$\\$|(?<!\\$)\\$(?!\\$)([^\\$\\n]+?)(?<!\\$)\\$(?!\\$)"));
    return anyMathRe.match(markdown).hasMatch();
  }

  Q_INVOKABLE QString renderBlocksHtml(const QString &markdown) const {
    static const QRegularExpression mathRe(
        QStringLiteral("(\\$\\$([\\s\\S]+?)\\$\\$)|((?<!\\$)\\$(?!\\$)([^\\$\\n]+?)(?<!\\$)\\$(?!\\$))"));

    QStringList parts;
    auto it = mathRe.globalMatch(markdown);
    while (it.hasNext()) {
      const auto m = it.next();
      const bool isBlock = !m.captured(2).isEmpty();
      const QString expr = (isBlock ? m.captured(2) : m.captured(4)).trimmed();
      if (expr.isEmpty())
        continue;
      const QString rendered = renderExpression(expr);
      if (isBlock) {
        parts << QStringLiteral("<div style='margin:4px 0;font-size:115%;'>%1</div>")
                     .arg(rendered);
      } else {
        parts << QStringLiteral("<span style='margin-right:14px;'>%1</span>")
                     .arg(rendered);
      }
      if (parts.size() >= 12)
        break;
    }
    return parts.join(QString());
  }

  Q_INVOKABLE QString renderExpression(const QString &expr) const {
    QString s = expr.toHtmlEscaped();

    // Fractions: \frac{a}{b} -> (a)/(b) or styled numerator/denominator
    static const QRegularExpression fracRe(
        QStringLiteral("\\\\d?frac\\{([^{}]+)\\}\\{([^{}]+)\\}"));
    for (int pass = 0; pass < 3; ++pass) {
      auto fit = fracRe.globalMatch(s);
      if (!fit.hasNext())
        break;
      s.replace(fracRe, QStringLiteral("<sup>\\1</sup>&frasl;<sub>\\2</sub>"));
    }

    // Roots: \sqrt{x} -> √(x)
    static const QRegularExpression sqrtRe(
        QStringLiteral("\\\\sqrt\\{([^{}]+)\\}"));
    s.replace(sqrtRe, QStringLiteral("√(\\1)"));

    // Strip \left and \right sizing prefixes and LaTeX spacing commands
    s.replace(QStringLiteral("\\left("), QStringLiteral("("));
    s.replace(QStringLiteral("\\right)"), QStringLiteral(")"));
    s.replace(QStringLiteral("\\left["), QStringLiteral("["));
    s.replace(QStringLiteral("\\right]"), QStringLiteral("]"));
    s.replace(QStringLiteral("\\left\\{"), QStringLiteral("{"));
    s.replace(QStringLiteral("\\right\\}"), QStringLiteral("}"));
    s.replace(QStringLiteral("\\left|"), QStringLiteral("|"));
    s.replace(QStringLiteral("\\right|"), QStringLiteral("|"));
    s.replace(QStringLiteral("\\left."), QString());
    s.replace(QStringLiteral("\\right."), QString());
    s.replace(QStringLiteral("\\quad"), QStringLiteral("  "));
    s.replace(QStringLiteral("\\qquad"), QStringLiteral("    "));
    s.replace(QStringLiteral("\\,"), QStringLiteral(" "));
    s.replace(QStringLiteral("\\;"), QStringLiteral(" "));
    s.replace(QStringLiteral("\\!"), QString());

    // Text / mathbb / mathrm wrappers
    static const QRegularExpression textWrapRe(
        QStringLiteral("\\\\(?:text|mathrm|mathbf|mathit|operatorname)\\{([^{}]+)\\}"));
    s.replace(textWrapRe, QStringLiteral("\\1"));

    // \mathbb{R}, \mathbb{N}, \mathbb{Z}, \mathbb{C}, \mathbb{Q}
    s.replace(QStringLiteral("\\mathbb{R}"), QStringLiteral("ℝ"));
    s.replace(QStringLiteral("\\mathbb{N}"), QStringLiteral("ℕ"));
    s.replace(QStringLiteral("\\mathbb{Z}"), QStringLiteral("ℤ"));
    s.replace(QStringLiteral("\\mathbb{C}"), QStringLiteral("ℂ"));
    s.replace(QStringLiteral("\\mathbb{Q}"), QStringLiteral("ℚ"));

    // Named LaTeX symbols
    static const QMap<QString, QString> symbols = {
        {"\\alpha", "α"},      {"\\beta", "β"},       {"\\gamma", "γ"},
        {"\\delta", "δ"},      {"\\epsilon", "ε"},    {"\\varepsilon", "ε"},
        {"\\zeta", "ζ"},       {"\\eta", "η"},        {"\\theta", "θ"},
        {"\\iota", "ι"},       {"\\kappa", "κ"},      {"\\lambda", "λ"},
        {"\\mu", "μ"},         {"\\nu", "ν"},         {"\\xi", "ξ"},
        {"\\pi", "π"},         {"\\rho", "ρ"},        {"\\sigma", "σ"},
        {"\\tau", "τ"},        {"\\upsilon", "υ"},    {"\\phi", "φ"},
        {"\\varphi", "φ"},     {"\\chi", "χ"},        {"\\psi", "ψ"},
        {"\\omega", "ω"},      {"\\Gamma", "Γ"},      {"\\Delta", "Δ"},
        {"\\Theta", "Θ"},      {"\\Lambda", "Λ"},     {"\\Xi", "Ξ"},
        {"\\Pi", "Π"},         {"\\Sigma", "Σ"},      {"\\Phi", "Φ"},
        {"\\Psi", "Ψ"},        {"\\Omega", "Ω"},      {"\\sum", "∑"},
        {"\\prod", "∏"},       {"\\int", "∫"},        {"\\iint", "∬"},
        {"\\oint", "∮"},       {"\\infty", "∞"},      {"\\partial", "∂"},
        {"\\nabla", "∇"},      {"\\pm", "±"},         {"\\mp", "∓"},
        {"\\times", "×"},      {"\\div", "÷"},        {"\\cdot", "·"},
        {"\\ast", "∗"},        {"\\leq", "≤"},        {"\\le", "≤"},
        {"\\geq", "≥"},        {"\\ge", "≥"},         {"\\neq", "≠"},
        {"\\ne", "≠"},         {"\\approx", "≈"},     {"\\equiv", "≡"},
        {"\\sim", "∼"},        {"\\propto", "∝"},     {"\\forall", "∀"},
        {"\\exists", "∃"},     {"\\nexists", "∄"},    {"\\in", "∈"},
        {"\\notin", "∉"},      {"\\subset", "⊂"},     {"\\subseteq", "⊆"},
        {"\\supset", "⊃"},     {"\\supseteq", "⊇"},   {"\\cup", "∪"},
        {"\\cap", "∩"},        {"\\emptyset", "∅"},   {"\\varnothing", "∅"},
        {"\\land", "∧"},       {"\\lor", "∨"},        {"\\neg", "¬"},
        {"\\implies", "⇒"},    {"\\iff", "⇔"},        {"\\Rightarrow", "⇒"},
        {"\\Leftarrow", "⇐"},  {"\\Leftrightarrow", "⇔"}, {"\\rightarrow", "→"},
        {"\\to", "→"},         {"\\leftarrow", "←"},  {"\\leftrightarrow", "↔"},
        {"\\mapsto", "↦"},     {"\\ldots", "…"},      {"\\cdots", "⋯"},
        {"\\vdots", "⋮"},      {"\\degree", "°"},     {"\\angle", "∠"},
        {"\\perp", "⊥"},       {"\\parallel", "∥"},   {"\\log", "log"},
        {"\\ln", "ln"},        {"\\lg", "lg"},        {"\\exp", "exp"},
        {"\\sin", "sin"},      {"\\cos", "cos"},      {"\\tan", "tan"},
        {"\\csc", "csc"},      {"\\sec", "sec"},      {"\\cot", "cot"},
        {"\\arcsin", "arcsin"},{"\\arccos", "arccos"},{"\\arctan", "arctan"},
        {"\\sinh", "sinh"},    {"\\cosh", "cosh"},    {"\\tanh", "tanh"},
        {"\\lim", "lim"},      {"\\max", "max"},      {"\\min", "min"},
        {"\\sup", "sup"},      {"\\inf", "inf"},      {"\\det", "det"},
        {"\\dim", "dim"},      {"\\gcd", "gcd"},      {"\\mod", "mod"},
    };

    static const QRegularExpression cmdRe(QStringLiteral("\\\\[A-Za-z]+"));
    auto cit = cmdRe.globalMatch(s);
    struct Repl {
      int start;
      int len;
      QString val;
    };
    QList<Repl> repls;
    while (cit.hasNext()) {
      const auto m = cit.next();
      const QString key = m.captured(0);
      auto found = symbols.constFind(key);
      if (found != symbols.constEnd())
        repls.append({static_cast<int>(m.capturedStart(0)),
                      static_cast<int>(m.capturedLength(0)), found.value()});
    }
    for (int i = repls.size() - 1; i >= 0; --i)
      s.replace(repls[i].start, repls[i].len, repls[i].val);

    // Superscripts & subscripts: ^{...} or ^x, _{...} or _x
    static const QRegularExpression supGroupRe(
        QStringLiteral("\\^\\{([^{}]+)\\}"));
    static const QRegularExpression subGroupRe(
        QStringLiteral("_\\{([^{}]+)\\}"));
    static const QRegularExpression supCharRe(
        QStringLiteral("\\^([A-Za-z0-9\\+\\-])"));
    static const QRegularExpression subCharRe(
        QStringLiteral("_([A-Za-z0-9\\+\\-])"));

    s.replace(supGroupRe, QStringLiteral("<sup>\\1</sup>"));
    s.replace(subGroupRe, QStringLiteral("<sub>\\1</sub>"));
    s.replace(supCharRe, QStringLiteral("<sup>\\1</sup>"));
    s.replace(subCharRe, QStringLiteral("<sub>\\1</sub>"));

    return s;
  }
};
