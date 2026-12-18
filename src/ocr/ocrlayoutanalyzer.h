// SPDX-License-Identifier: GPL-3.0-or-later
// SPDX-FileCopyrightText: 2026 Contributors

#pragma once

#include "ocr/ocrdocument.h"

#include <QVector>

//! Groups engine words into lines and paragraphs, and reassembles the plain
//! text while preserving reading order and paragraph breaks.
class OcrLayoutAnalyzer
{
public:
    //! Cluster words into lines by vertical center alignment and horizontal
    //! projection overlap.
    static QVector<OcrLine> buildLines(const QVector<OcrWord>& words);

    //! Group lines into paragraphs using line spacing and indentation rules.
    static QVector<OcrBlock> buildBlocks(const QVector<OcrLine>& lines);

    //! Assemble the final document with plain text and metadata.
    static OcrDocument assemble(const QVector<OcrBlock>& blocks,
                               const QString& lang,
                               int elapsedMs,
                               float avgConfidence);

private:
    static QString joinLine(const QVector<OcrWord>& words);
};
