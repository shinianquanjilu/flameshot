// SPDX-License-Identifier: GPL-3.0-or-later
// SPDX-FileCopyrightText: 2026 Contributors
//
// Headless unit tests for the offline OCR pipeline's pure logic. These do
// not instantiate the Tesseract engine or a worker thread: they cover the
// layout analyzer (word -> line -> paragraph grouping, reading order and
// plain-text assembly) and the image preprocessor (grayscale, Otsu
// binarization, long-side downsampling) on synthetic images.

#include "ocr/ocrpreprocessor.h"
#include "ocr/ocrlayoutanalyzer.h"

#include <QImage>
#include <QColor>
#include <QVector>
#include <cassert>
#include <cstdio>

namespace
{

OcrWord makeWord(const QString& text, float confidence, int x, int y, int w, int h)
{
    OcrWord word;
    word.text = text;
    word.confidence = confidence;
    word.bbox = QRect(x, y, w, h);
    return word;
}

void checkDefaultOptions()
{
    const OcrOptions opt;
    assert(opt.language == QStringLiteral("chi_sim+eng"));
    assert(opt.psm == 3);
    assert(opt.preprocess == true);
    assert(opt.maxSide == 2560);
    std::printf("ok OcrOptions defaults\n");
}

void checkLineGroupingAndOrder()
{
    QVector<OcrWord> words;
    words.append(makeWord(QStringLiteral("Hello"), 95, 0, 4, 40, 12));
    words.append(makeWord(QStringLiteral("world"), 95, 50, 4, 40, 12));
    words.append(makeWord(QStringLiteral("\u4f60\u597d"), 95, 0, 34, 30, 12));

    const QVector<OcrLine> lines = OcrLayoutAnalyzer::buildLines(words);
    assert(lines.size() == 2);
    assert(lines[0].text == QStringLiteral("Hello world"));
    assert(lines[1].text == QStringLiteral("\u4f60\u597d"));
    std::printf("ok words grouped into lines in reading order\n");
}

void checkLowConfidenceFragmentDropped()
{
    QVector<OcrWord> words;
    words.append(makeWord(QStringLiteral("Hello"), 95, 0, 4, 40, 12));
    words.append(makeWord(QStringLiteral("x"), 10, 200, 4, 3, 3));

    const QVector<OcrLine> lines = OcrLayoutAnalyzer::buildLines(words);
    int total = 0;
    for (const auto& line : lines) {
        total += line.words.size();
    }
    assert(total == 1);
    std::printf("ok low-confidence tiny fragment dropped\n");
}

OcrLine makeLine(const QString& text, int x, int y, int w, int h)
{
    OcrLine line;
    line.text = text;
    line.bbox = QRect(x, y, w, h);
    return line;
}

void checkParagraphGroupingAndAssembly()
{
    QVector<OcrLine> lines;
    lines.append(makeLine(QStringLiteral("Hello world"), 0, 4, 80, 12));
    lines.append(makeLine(QStringLiteral("line two"), 0, 18, 80, 12));
    lines.append(makeLine(QStringLiteral("line three"), 0, 60, 80, 12));

    const QVector<OcrBlock> blocks = OcrLayoutAnalyzer::buildBlocks(lines);
    assert(blocks.size() == 2);

    const OcrDocument doc =
        OcrLayoutAnalyzer::assemble(blocks, QStringLiteral("eng"), 120, 90.0f);
    assert(!doc.isEmpty());
    assert(doc.lang == QStringLiteral("eng"));
    assert(doc.elapsedMs == 120);
    assert(doc.avgConfidence == 90.0f);
    // Paragraphs are separated by a blank line, lines by a newline.
    const QString expected =
        QStringLiteral("Hello world\nline two\n\nline three");
    assert(doc.plainText == expected);
    std::printf("ok paragraphs assembled with paragraph breaks\n");
}

void checkEmptyDocument()
{
    const OcrDocument doc = OcrLayoutAnalyzer::assemble({}, QStringLiteral("eng"), 0, 0.0f);
    assert(doc.isEmpty());
    std::printf("ok empty document reported empty\n");
}

void checkPreprocessorGray()
{
    QImage src(8, 8, QImage::Format_RGB32);
    src.fill(QColor(200, 30, 30));
    const QImage gray = OcrPreprocessor::toGray(src);
    assert(!gray.isNull());
    assert(gray.format() == QImage::Format_Grayscale8);
    std::printf("ok toGray produces Grayscale8\n");
}

void checkPreprocessorDownsample()
{
    QImage small(10, 10, QImage::Format_RGB32);
    small.fill(QColor(120, 120, 120));
    double factor = 1.0;
    const QImage kept = OcrPreprocessor::enforceMaxSide(small, 2560, factor);
    assert(factor == 1.0);
    assert(kept.size() == small.size());

    QImage big(3000, 1500, QImage::Format_RGB32);
    big.fill(QColor(120, 120, 120));
    double bigFactor = 1.0;
    const QImage down = OcrPreprocessor::enforceMaxSide(big, 2560, bigFactor);
    assert(bigFactor < 1.0);
    assert(qMax(down.width(), down.height()) <= 2560);
    std::printf("ok long-side downsampling (factor=%.3f)\n", bigFactor);
}

void checkBinarizationTwoLevels()
{
    QImage src(16, 16, QImage::Format_RGB32);
    for (int y = 0; y < 16; ++y) {
        for (int x = 0; x < 16; ++x) {
            const int g = (x + y) % 2 == 0 ? 40 : 210;
            src.setPixelColor(x, y, QColor(g, g, g));
        }
    }
    const QImage gray = OcrPreprocessor::toGray(src);
    const QImage bin = OcrPreprocessor::binarizeOtsu(gray);
    assert(!bin.isNull());
    for (int y = 0; y < bin.height(); ++y) {
        for (int x = 0; x < bin.width(); ++x) {
            const int v = bin.constScanLine(y)[x];
            assert(v == 0 || v == 255);
        }
    }
    std::printf("ok Otsu binarization keeps only black/white levels\n");
}

} // namespace

int main()
{
    checkDefaultOptions();
    checkLineGroupingAndOrder();
    checkLowConfidenceFragmentDropped();
    checkParagraphGroupingAndAssembly();
    checkEmptyDocument();
    checkPreprocessorGray();
    checkPreprocessorDownsample();
    checkBinarizationTwoLevels();
    std::printf("all OCR pure-logic tests passed\n");
    return 0;
}
