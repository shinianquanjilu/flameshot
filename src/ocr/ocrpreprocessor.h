// SPDX-License-Identifier: GPL-3.0-or-later
// SPDX-FileCopyrightText: 2026 Contributors

#pragma once

#include "ocr/ocrdocument.h"

#include <QImage>

//! Image preprocessing for the OCR pipeline: grayscale, Otsu binarization,
//! 3x3 median denoising and long-side downsampling.
class OcrPreprocessor
{
public:
    //! Convert to 8-bit grayscale.
    static QImage toGray(const QImage& source);

    //! Global Otsu threshold binarization.
    static QImage binarizeOtsu(const QImage& gray);

    //! 3x3 median filter to remove isolated noise pixels.
    static QImage denoiseMedian(const QImage& gray);

    //! Downsample so the long side does not exceed \p maxSide. \p scaleFactor
    //! receives the ratio applied to the image (used to map boxes back).
    static QImage enforceMaxSide(const QImage& source,
                                int maxSide,
                                double& scaleFactor);

    //! Run the full preprocessing pipeline described by the options.
    static QImage prepare(const QImage& source,
                          const OcrOptions& options,
                          double& scaleFactor);
};
