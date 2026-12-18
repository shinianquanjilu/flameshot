// SPDX-License-Identifier: GPL-3.0-or-later
// SPDX-FileCopyrightText: 2026 Contributors

#pragma once

#include <QImage>
#include <QVector>

//! User adjustable color parameters, each in the range [-100, 100], 0 being
//! the neutral (identity) value.
struct ColorParams
{
    int brightness = 0;
    int contrast = 0;
    int saturation = 0;
    int temperature = 0;

    bool isIdentity() const
    {
        return brightness == 0 && contrast == 0 && saturation == 0 &&
               temperature == 0;
    }
};

//! Pure image color adjustment service.
//!
//! Implements the two-level / LUT pipeline described in the design document:
//! brightness and contrast are pre-computed into 256-entry lookup tables,
//! saturation interpolates each channel toward its luminance, and color
//! temperature applies a red/blue gain. The transformation only reads the
//! passed image and returns a new one; it never touches annotation layers.
class ColorAdjuster
{
public:
    //! Apply \p params to \p source and return the adjusted image.
    //! An empty (identity) parameter set returns a copy of the source.
    static QImage apply(const QImage& source, const ColorParams& params);

    //! Build the brightness/contrast 256-entry lookup table (exposed for
    //! testing and reuse by the preview pipeline).
    static QVector<int> buildBrightnessContrastLUT(const ColorParams& params);
};
