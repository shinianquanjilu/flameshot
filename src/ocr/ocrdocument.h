// SPDX-License-Identifier: GPL-3.0-or-later
// SPDX-FileCopyrightText: 2026 Contributors

#pragma once

#include <QMetaType>
#include <QRect>
#include <QString>
#include <QVector>

//! A single recognized word together with its confidence and bounding box.
struct OcrWord
{
    QString text;
    float confidence = 0.0f; // 0..100
    QRect bbox;
};

//! A line of words produced by the layout analysis.
struct OcrLine
{
    QVector<OcrWord> words;
    QString text;
    QRect bbox;
};

//! A paragraph (block) of lines.
struct OcrBlock
{
    QVector<OcrLine> lines;
    QRect bbox;
};

//! The fully reconstructed OCR document handed to the result dialog.
struct OcrDocument
{
    QVector<OcrBlock> blocks;
    QString plainText;
    int elapsedMs = 0;
    QString lang;
    float avgConfidence = 0.0f;

    bool isEmpty() const
    {
        return blocks.isEmpty() || plainText.trimmed().isEmpty();
    }
};

//! OCR recognition options, mirrored from the settings schema.
struct OcrOptions
{
    QString language = QStringLiteral("chi_sim+eng");
    int psm = 3;
    bool preprocess = true;
    int maxSide = 2560;
};

Q_DECLARE_METATYPE(OcrDocument)
Q_DECLARE_METATYPE(OcrOptions)
