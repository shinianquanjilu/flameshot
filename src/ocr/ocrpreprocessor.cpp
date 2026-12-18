// SPDX-License-Identifier: GPL-3.0-or-later
// SPDX-FileCopyrightText: 2026 Contributors

#include "ocr/ocrpreprocessor.h"

#include <algorithm>
#include <QtMath>

QImage OcrPreprocessor::toGray(const QImage& source)
{
    if (source.isNull()) {
        return {};
    }
    return source.convertToFormat(QImage::Format_Grayscale8);
}

QImage OcrPreprocessor::binarizeOtsu(const QImage& gray)
{
    if (gray.isNull()) {
        return {};
    }
    QImage out = gray.convertToFormat(QImage::Format_Grayscale8);
    const int width = out.width();
    const int height = out.height();

    QVector<int> histogram(256, 0);
    for (int y = 0; y < height; ++y) {
        const auto* line = out.constScanLine(y);
        for (int x = 0; x < width; ++x) {
            histogram[line[x]]++;
        }
    }

    const qreal total = width * height;
    qreal sumAll = 0;
    for (int v = 0; v < 256; ++v) {
        sumAll += v * histogram[v];
    }

    qreal sumBg = 0;
    int countBg = 0;
    qreal maxBetween = 0;
    int threshold = 128;

    for (int t = 0; t < 256; ++t) {
        countBg += histogram[t];
        if (countBg == 0) {
            continue;
        }
        const int countFg = static_cast<int>(total) - countBg;
        if (countFg == 0) {
            break;
        }
        sumBg += t * histogram[t];
        const qreal meanBg = sumBg / countBg;
        const qreal meanFg = (sumAll - sumBg) / countFg;
        const qreal wBg = countBg / total;
        const qreal wFg = countFg / total;
        const qreal between = wBg * wFg * (meanBg - meanFg) * (meanBg - meanFg);
        if (between > maxBetween) {
            maxBetween = between;
            threshold = t;
        }
    }

    for (int y = 0; y < height; ++y) {
        auto* line = out.scanLine(y);
        for (int x = 0; x < width; ++x) {
            line[x] = line[x] > threshold ? 255 : 0;
        }
    }
    return out;
}

QImage OcrPreprocessor::denoiseMedian(const QImage& gray)
{
    if (gray.isNull()) {
        return {};
    }
    QImage out = gray.convertToFormat(QImage::Format_Grayscale8);
    const int width = out.width();
    const int height = out.height();

    for (int y = 0; y < height; ++y) {
        auto* outLine = out.scanLine(y);
        for (int x = 0; x < width; ++x) {
            QVector<uchar> window;
            for (int dy = -1; dy <= 1; ++dy) {
                for (int dx = -1; dx <= 1; ++dx) {
                    const int nx = qBound(0, x + dx, width - 1);
                    const int ny = qBound(0, y + dy, height - 1);
                    window.append(gray.constScanLine(ny)[nx]);
                }
            }
            std::sort(window.begin(), window.end());
            outLine[x] = window[4];
        }
    }
    return out;
}

QImage OcrPreprocessor::enforceMaxSide(const QImage& source,
                                       int maxSide,
                                       double& scaleFactor)
{
    scaleFactor = 1.0;
    if (source.isNull() || maxSide <= 0) {
        return source;
    }
    const int longSide = qMax(source.width(), source.height());
    if (longSide <= maxSide) {
        return source;
    }
    scaleFactor = static_cast<double>(maxSide) / longSide;
    return source.scaled(
        qRound(source.width() * scaleFactor),
        qRound(source.height() * scaleFactor),
        Qt::KeepAspectRatio,
        Qt::SmoothTransformation);
}

QImage OcrPreprocessor::prepare(const QImage& source,
                                 const OcrOptions& options,
                                 double& scaleFactor)
{
    QImage gray = toGray(source);
    if (options.preprocess) {
        gray = binarizeOtsu(gray);
        gray = denoiseMedian(gray);
    }
    return enforceMaxSide(gray, options.maxSide, scaleFactor);
}
