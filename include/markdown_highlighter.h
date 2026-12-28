#pragma once

#include <QColor>
#include <QFont>
#include <QQuickTextDocument>
#include <QRegularExpression>
#include <QSyntaxHighlighter>
#include <QTextBlock>
#include <QTextCharFormat>
#include <QTextDocument>
#include <QtQml/qqmlregistration.h>

class MarkdownHighlighter : public QSyntaxHighlighter {
  Q_OBJECT
  QML_ELEMENT

  Q_PROPERTY(QQuickTextDocument *document READ document WRITE setDocument NOTIFY
                 documentChanged)
  Q_PROPERTY(int cursorPosition READ cursorPosition WRITE setCursorPosition
                 NOTIFY cursorPositionChanged)
  Q_PROPERTY(int baseFontSize READ baseFontSize WRITE setBaseFontSize NOTIFY
                 baseFontSizeChanged)
  Q_PROPERTY(
      QColor textColor READ textColor WRITE setTextColor NOTIFY colorsChanged)
  Q_PROPERTY(QColor mutedColor READ mutedColor WRITE setMutedColor NOTIFY
                 colorsChanged)
  Q_PROPERTY(
      QColor dimColor READ dimColor WRITE setDimColor NOTIFY colorsChanged)
  Q_PROPERTY(QColor accentColor READ accentColor WRITE setAccentColor NOTIFY
                 colorsChanged)
  Q_PROPERTY(QColor codeBgColor READ codeBgColor WRITE setCodeBgColor NOTIFY
                 colorsChanged)
  Q_PROPERTY(QColor borderColor READ borderColor WRITE setBorderColor NOTIFY
                 colorsChanged)

public:
  explicit MarkdownHighlighter(QObject *parent = nullptr)
      : QSyntaxHighlighter(parent) {}

  QQuickTextDocument *document() const { return quick_doc_; }
  void setDocument(QQuickTextDocument *doc) {
    if (doc == quick_doc_)
      return;
    quick_doc_ = doc;

    QSyntaxHighlighter::setDocument(doc ? doc->textDocument() : nullptr);
    active_block_ = -1;
    emit documentChanged();
  }

  int cursorPosition() const { return cursor_pos_; }
  void setCursorPosition(int pos) {
    if (pos == cursor_pos_)
      return;
    cursor_pos_ = pos;
    emit cursorPositionChanged();

    QTextDocument *doc = QSyntaxHighlighter::document();
    if (!doc)
      return;

    const int newBlock = pos >= 0 ? doc->findBlock(pos).blockNumber() : -1;
    if (newBlock == active_block_)
      return;

    const int oldBlock = active_block_;
    active_block_ = newBlock;

    if (oldBlock >= 0) {
      const QTextBlock b = doc->findBlockByNumber(oldBlock);
      if (b.isValid())
        rehighlightBlock(b);
    }
    if (active_block_ >= 0) {
      const QTextBlock b = doc->findBlockByNumber(active_block_);
      if (b.isValid())
        rehighlightBlock(b);
    }
  }

  int baseFontSize() const { return base_font_size_; }
  void setBaseFontSize(int size) {
    if (size == base_font_size_ || size <= 0)
      return;
    base_font_size_ = size;
    emit baseFontSizeChanged();
    rehighlight();
  }

  QColor textColor() const { return text_color_; }
  void setTextColor(const QColor &c) { updateColor(text_color_, c); }

  QColor mutedColor() const { return muted_color_; }
  void setMutedColor(const QColor &c) { updateColor(muted_color_, c); }

  QColor dimColor() const { return dim_color_; }
  void setDimColor(const QColor &c) { updateColor(dim_color_, c); }

  QColor accentColor() const { return accent_color_; }
  void setAccentColor(const QColor &c) { updateColor(accent_color_, c); }

  QColor codeBgColor() const { return code_bg_color_; }
  void setCodeBgColor(const QColor &c) { updateColor(code_bg_color_, c); }

  QColor borderColor() const { return border_color_; }
  void setBorderColor(const QColor &c) { updateColor(border_color_, c); }

signals:
  void documentChanged();
  void cursorPositionChanged();
  void baseFontSizeChanged();
  void colorsChanged();

protected:
  void highlightBlock(const QString &text) override {
    setCurrentBlockState(0);
    const bool isActive = (currentBlock().blockNumber() == active_block_);

    // Multi-line fenced code blocks (```)
    static const QRegularExpression fenceRe(QStringLiteral("^\\s*```"));
    const bool inCodeBlock = (previousBlockState() == 1);
    if (fenceRe.match(text).hasMatch() && previousBlockState() != 2) {
      setCurrentBlockState(inCodeBlock ? 0 : 1);
      QTextCharFormat fenceFmt;
      fenceFmt.setFontFamilies({QStringLiteral("monospace")});
      fenceFmt.setFontPointSize(qMax(10.0, base_font_size_ * 0.72));
      fenceFmt.setForeground(isActive ? dim_color_ : Qt::transparent);
      if (!isActive)
        fenceFmt.setFontPointSize(1.0);
      setFormat(0, text.length(), fenceFmt);
      return;
    }

    if (inCodeBlock) {
      setCurrentBlockState(1);
      QTextCharFormat codeFmt;
      codeFmt.setFontFamilies({QStringLiteral("monospace")});
      codeFmt.setFontPointSize(qMax(10.0, base_font_size_ * 0.72));
      codeFmt.setForeground(muted_color_);
      codeFmt.setBackground(code_bg_color_);
      setFormat(0, text.length(), codeFmt);
      return;
    }

    // Multi-line LaTeX math blocks ($$)
    static const QRegularExpression mathBlockFenceRe(
        QStringLiteral("^\\s*\\$\\$\\s*$"));
    const bool inMathBlock = (previousBlockState() == 2);
    if (mathBlockFenceRe.match(text).hasMatch()) {
      setCurrentBlockState(inMathBlock ? 0 : 2);
      QTextCharFormat mFenceFmt;
      mFenceFmt.setFontFamilies({QStringLiteral("monospace")});
      mFenceFmt.setFontPointSize(isActive ? qMax(10.0, base_font_size_ * 0.72) : 1.0);
      mFenceFmt.setForeground(isActive ? dim_color_ : Qt::transparent);
      setFormat(0, text.length(), mFenceFmt);
      return;
    }

    if (inMathBlock) {
      setCurrentBlockState(2);
      QTextCharFormat mathFmt;
      mathFmt.setFontFamilies({QStringLiteral("monospace")});
      mathFmt.setFontItalic(true);
      mathFmt.setFontPointSize(qMax(10.0, base_font_size_ * 0.75));
      mathFmt.setForeground(accent_color_);
      mathFmt.setBackground(code_bg_color_);
      setFormat(0, text.length(), mathFmt);
      return;
    }

    const qreal basePt = qMax(8.0, base_font_size_ * 0.75);

    QTextCharFormat hiddenFmt;
    hiddenFmt.setFontPointSize(1.0);
    hiddenFmt.setForeground(Qt::transparent);

    QTextCharFormat syntaxFmt;
    syntaxFmt.setForeground(dim_color_);

    auto markerFmt = [&](qreal pt) {
      if (!isActive)
        return hiddenFmt;
      QTextCharFormat f = syntaxFmt;
      f.setFontPointSize(pt);
      return f;
    };

    // Horizontal rule: --- / *** / ___
    static const QRegularExpression hrRe(
        QStringLiteral("^\\s*([-*_])\\s*\\1\\s*\\1[\\s\\1]*$"));
    if (hrRe.match(text).hasMatch()) {
      QTextCharFormat hrFmt;
      hrFmt.setForeground(border_color_);
      hrFmt.setFontStrikeOut(!isActive);
      setFormat(0, text.length(), hrFmt);
      return;
    }

    // Headings: # through ######
    static const QRegularExpression headingRe(
        QStringLiteral("^(#{1,6})\\s+(.*)$"));
    const auto headingMatch = headingRe.match(text);
    if (headingMatch.hasMatch()) {
      const int level = headingMatch.captured(1).length();
      static constexpr qreal scales[] = {1.75, 1.45, 1.25, 1.12, 1.05, 1.0};
      const qreal pt = basePt * scales[qBound(0, level - 1, 5)];

      QTextCharFormat hFmt;
      hFmt.setFontWeight(QFont::Bold);
      hFmt.setFontPointSize(pt);
      hFmt.setForeground(text_color_);

      const int contentStart = headingMatch.capturedStart(2);
      setFormat(0, contentStart, markerFmt(pt));
      setFormat(contentStart, headingMatch.capturedLength(2), hFmt);
      applyInline(text, contentStart, pt, isActive, hiddenFmt, syntaxFmt);
      return;
    }

    // Blockquote: > text
    static const QRegularExpression quoteRe(
        QStringLiteral("^(\\s*>\\s?)(.*)$"));
    const auto quoteMatch = quoteRe.match(text);
    if (quoteMatch.hasMatch()) {
      QTextCharFormat qMarkFmt;
      qMarkFmt.setForeground(accent_color_);
      qMarkFmt.setFontWeight(QFont::Bold);
      setFormat(quoteMatch.capturedStart(1), quoteMatch.capturedLength(1),
                qMarkFmt);

      QTextCharFormat qTextFmt;
      qTextFmt.setForeground(muted_color_);
      qTextFmt.setFontItalic(true);
      setFormat(quoteMatch.capturedStart(2), quoteMatch.capturedLength(2),
                qTextFmt);
      applyInline(text, quoteMatch.capturedStart(2), basePt, isActive,
                  hiddenFmt, syntaxFmt);
      return;
    }

    // Task list: - [ ] / - [x]
    static const QRegularExpression taskRe(
        QStringLiteral("^(\\s*[-*+]\\s+\\[([ xX])\\]\\s+)(.*)$"));
    const auto taskMatch = taskRe.match(text);
    if (taskMatch.hasMatch()) {
      const bool done = taskMatch.captured(2).compare(QStringLiteral("x"),
                                                      Qt::CaseInsensitive) == 0;
      QTextCharFormat boxFmt;
      boxFmt.setForeground(done ? dim_color_ : accent_color_);
      boxFmt.setFontWeight(QFont::Medium);
      setFormat(taskMatch.capturedStart(1), taskMatch.capturedLength(1),
                boxFmt);

      if (done) {
        QTextCharFormat doneFmt;
        doneFmt.setForeground(muted_color_);
        doneFmt.setFontStrikeOut(true);
        setFormat(taskMatch.capturedStart(3), taskMatch.capturedLength(3),
                  doneFmt);
      }
      applyInline(text, taskMatch.capturedStart(3), basePt, isActive, hiddenFmt,
                  syntaxFmt);
      return;
    }

    // Unordered & ordered lists
    static const QRegularExpression listRe(
        QStringLiteral("^(\\s*(?:[-*+]|\\d+\\.)\\s+)(.*)$"));
    const auto listMatch = listRe.match(text);
    if (listMatch.hasMatch()) {
      QTextCharFormat bulletFmt;
      bulletFmt.setForeground(accent_color_);
      bulletFmt.setFontWeight(QFont::Medium);
      setFormat(listMatch.capturedStart(1), listMatch.capturedLength(1),
                bulletFmt);
      applyInline(text, listMatch.capturedStart(2), basePt, isActive, hiddenFmt,
                  syntaxFmt);
      return;
    }

    applyInline(text, 0, basePt, isActive, hiddenFmt, syntaxFmt);
  }

private:
  QQuickTextDocument *quick_doc_ = nullptr;
  int cursor_pos_ = 0;
  int active_block_ = -1;
  int base_font_size_ = 16;

  QColor text_color_ = QColor("#f2f2f7");
  QColor muted_color_ = QColor("#98989d");
  QColor dim_color_ = QColor("#636366");
  QColor accent_color_ = QColor("#e5e5ea");
  QColor code_bg_color_ = QColor("#2c2c2e");
  QColor border_color_ = QColor("#2c2c2e");

  void updateColor(QColor &target, const QColor &value) {
    if (target == value)
      return;
    target = value;
    emit colorsChanged();
    rehighlight();
  }

  void applyInline(const QString &text, int from, qreal pt, bool isActive,
                   const QTextCharFormat &hiddenFmt,
                   const QTextCharFormat &syntaxFmt) {
    auto applyDelimited = [&](const QRegularExpression &re,
                              const QTextCharFormat &innerFmt, int markerLen) {
      auto it = re.globalMatch(text, from);
      while (it.hasNext()) {
        const auto m = it.next();
        const int s = m.capturedStart(0);
        const int l = m.capturedLength(0);
        const int cs = m.capturedStart(1);
        const int cl = m.capturedLength(1);

        QTextCharFormat mf = isActive ? syntaxFmt : hiddenFmt;
        if (isActive)
          mf.setFontPointSize(pt);
        setFormat(s, markerLen, mf);

        QTextCharFormat merged = format(cs);
        merged.merge(innerFmt);
        merged.setFontPointSize(pt);
        setFormat(cs, cl, merged);

        setFormat(s + l - markerLen, markerLen, mf);
      }
    };

    // Bold + Italic: ***text***
    static const QRegularExpression biRe(
        QStringLiteral("\\*\\*\\*(.+?)\\*\\*\\*"));
    QTextCharFormat biFmt;
    biFmt.setFontWeight(QFont::Bold);
    biFmt.setFontItalic(true);
    applyDelimited(biRe, biFmt, 3);

    // Bold: **text** or __text__
    static const QRegularExpression boldRe(
        QStringLiteral("(?:\\*\\*|__)(.+?)(?:\\*\\*|__)"));
    QTextCharFormat boldFmt;
    boldFmt.setFontWeight(QFont::Bold);
    applyDelimited(boldRe, boldFmt, 2);

    // Italic: *text* (avoid matching **bold**)
    static const QRegularExpression italicRe(
        QStringLiteral("(?<!\\*)\\*(?!\\*)([^*]+?)(?<!\\*)\\*(?!\\*)"));
    QTextCharFormat italicFmt;
    italicFmt.setFontItalic(true);
    applyDelimited(italicRe, italicFmt, 1);

    // Strikethrough: ~~text~~
    static const QRegularExpression strikeRe(QStringLiteral("~~(.+?)~~"));
    QTextCharFormat strikeFmt;
    strikeFmt.setFontStrikeOut(true);
    strikeFmt.setForeground(muted_color_);
    applyDelimited(strikeRe, strikeFmt, 2);

    // Inline code: `code`
    static const QRegularExpression codeRe(QStringLiteral("`([^`]+)`"));
    QTextCharFormat codeFmt;
    codeFmt.setFontFamilies({QStringLiteral("monospace")});
    codeFmt.setBackground(code_bg_color_);
    codeFmt.setForeground(text_color_);
    applyDelimited(codeRe, codeFmt, 1);

    // Block math on single line: $$expr$$
    static const QRegularExpression blockMathInlineRe(
        QStringLiteral("\\$\\$([^$]+?)\\$\\$"));
    QTextCharFormat mathFmt;
    mathFmt.setFontItalic(true);
    mathFmt.setForeground(accent_color_);
    mathFmt.setBackground(code_bg_color_);
    applyDelimited(blockMathInlineRe, mathFmt, 2);

    // Inline math: $expr$
    static const QRegularExpression inlineMathRe(
        QStringLiteral("(?<!\\$)\\$(?!\\$)([^\\$]+?)(?<!\\$)\\$(?!\\$)"));
    QTextCharFormat inlineMathFmt;
    inlineMathFmt.setFontItalic(true);
    inlineMathFmt.setForeground(accent_color_);
    applyDelimited(inlineMathRe, inlineMathFmt, 1);

    // Links: [label](url)
    static const QRegularExpression linkRe(
        QStringLiteral("\\[([^\\]]+)\\]\\(([^)]+)\\)"));
    auto linkIt = linkRe.globalMatch(text, from);
    while (linkIt.hasNext()) {
      const auto m = linkIt.next();
      const int openBracket = m.capturedStart(0);
      const int labelStart = m.capturedStart(1);
      const int labelLen = m.capturedLength(1);
      const int tailStart = labelStart + labelLen;
      const int tailLen = m.capturedEnd(0) - tailStart;

      QTextCharFormat mf = isActive ? syntaxFmt : hiddenFmt;
      if (isActive)
        mf.setFontPointSize(pt);
      setFormat(openBracket, 1, mf);

      QTextCharFormat linkFmt = format(labelStart);
      linkFmt.setForeground(accent_color_);
      linkFmt.setFontUnderline(true);
      linkFmt.setFontPointSize(pt);
      setFormat(labelStart, labelLen, linkFmt);

      setFormat(tailStart, tailLen, mf);
    }
  }
};
