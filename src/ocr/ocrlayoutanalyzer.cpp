// SPDX-License-Identifier: GPL-3.0-or-later
// SPDX-FileCopyrightText: 2026 Contributors

#include "ocr/ocrlayoutanalyzer.h"

#include <algorithm>
#include <QSet>
#include <QStringList>
#include <QtMath>

namespace
{
bool isAsciiWordChar(QChar c)
{
    return c.isLetterOrNumber() && c.unicode() < 128;
}

int medianHeight(const QVector<OcrWord>& words)
{
    if (words.isEmpty()) {
        return 12;
    }
    QVector<int> heights;
    for (const auto& w : words) {
        heights.append(w.bbox.height());
    }
    std::sort(heights.begin(), heights.end());
    return heights[heights.size() / 2];
}
}

QString OcrLayoutAnalyzer::joinLine(const QVector<OcrWord>& words)
{
    QString line;
    for (int i = 0; i < words.size(); ++i) {
        const QString& text = words[i].text;
        if (i > 0) {
            const QString& prevText = words[i - 1].text;
            const QChar prev = prevText.isEmpty() ? QChar()
                                                  : prevText.at(prevText.size() - 1);
            const QChar cur = text.isEmpty() ? QChar() : text.at(0);
            if (isAsciiWordChar(prev) && isAsciiWordChar(cur)) {
                line.append(QLatin1Char(' '));
            }
        }
        line.append(text);
    }
    return line;
}

QVector<OcrLine> OcrLayoutAnalyzer::buildLines(const QVector<OcrWord>& input)
{
    QVector<OcrWord> words;
    const int medianH = medianHeight(input);
    for (const auto& w : input) {
        // Drop very low confidence, very small noise fragments.
        if (w.confidence < 60.0f && w.bbox.height() < medianH * 0.4) {
            continue;
        }
        words.append(w);
    }

    std::sort(words.begin(), words.end(), [](const OcrWord& a, const OcrWord& b) {
        const int ca = a.bbox.center().y();
        const int cb = b.bbox.center().y();
        if (ca != cb) {
            return ca < cb;
        }
        return a.bbox.left() < b.bbox.left();
    });

    QVector<OcrLine> lines;
    const qreal lineTolerance = 0.6 * medianH;

    for (const auto& word : words) {
        const int wordCenter = word.bbox.center().y();
        OcrLine* target = nullptr;
        for (auto& line : lines) {
            if (line.words.isEmpty()) {
                continue;
            }
            const int lineCenter = line.bbox.center().y();
            if (qAbs(wordCenter - lineCenter) <= lineTolerance) {
                target = &line;
                break;
            }
        }
        if (!target) {
            OcrLine line;
            line.words.append(word);
            line.bbox = word.bbox;
            lines.append(line);
            target = &lines.last();
        } else {
            target->words.append(word);
            target->bbox = target->bbox.united(word.bbox);
        }
    }

    for (auto& line : lines) {
        std::sort(line.words.begin(), line.words.end(),
                  [](const OcrWord& a, const OcrWord& b) {
                      return a.bbox.left() < b.bbox.left();
                  });
        line.text = joinLine(line.words);
    }

    std::sort(lines.begin(), lines.end(), [](const OcrLine& a, const OcrLine& b) {
        return a.bbox.top() < b.bbox.top();
    });
    return lines;
}

QVector<OcrBlock> OcrLayoutAnalyzer::buildBlocks(const QVector<OcrLine>& lines)
{
    QVector<OcrBlock> blocks;
    if (lines.isEmpty()) {
        return blocks;
    }

    int medianLineH = 0;
    for (const auto& l : lines) {
        medianLineH += l.bbox.height();
    }
    medianLineH = qMax(1, medianLineH / lines.size());

    QVector<OcrWord> firstWords;
    for (const auto& l : lines) {
        firstWords.append(l.words);
    }
    const int medianCharW = qMax(1, medianHeight(firstWords) / 4);

    OcrBlock current;
    current.lines.append(lines.first());
    current.bbox = lines.first().bbox;

    for (int i = 1; i < lines.size(); ++i) {
        const OcrLine& line = lines[i];
        const OcrLine& prev = lines[i - 1];
        const int spacing = line.bbox.top() - prev.bbox.bottom();
        const int indent = line.bbox.left() - prev.bbox.left();
        const bool newParagraph = spacing > 1.6 * medianLineH ||
                                  indent > 1.5 * medianCharW;
        if (newParagraph) {
            blocks.append(current);
            current = OcrBlock();
        }
        current.lines.append(line);
        current.bbox = current.bbox.united(line.bbox);
    }
    blocks.append(current);
    return blocks;
}

OcrDocument OcrLayoutAnalyzer::assemble(const QVector<OcrBlock>& blocks,
                                        const QString& lang,
                                        int elapsedMs,
                                        float avgConfidence)
{
    OcrDocument doc;
    doc.blocks = blocks;
    doc.lang = lang;
    doc.elapsedMs = elapsedMs;
    doc.avgConfidence = avgConfidence;

    QStringList paragraphs;
    for (const auto& block : blocks) {
        QStringList lineTexts;
        for (const auto& line : block.lines) {
            if (!line.text.isEmpty()) {
                lineTexts.append(line.text);
            }
        }
        paragraphs.append(lineTexts.join(QLatin1Char('\n')));
    }
    doc.plainText = paragraphs.join(QStringLiteral("\n\n"));
    return doc;
}
