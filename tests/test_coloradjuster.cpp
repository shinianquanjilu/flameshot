// SPDX-License-Identifier: GPL-3.0-or-later
// SPDX-FileCopyrightText: 2026 Contributors
//
// Minimal headless unit tests for the color adjustment pipeline. These cover
// the pure ColorAdjuster logic without requiring a QGuiApplication or a
// display: identity preservation, color-temperature direction and channel
// gains, and the brightness/contrast LUT.

#include "color/coloradjuster.h"

#include <QImage>
#include <QColor>
#include <QVector>
#include <cassert>
#include <cstdio>

namespace
{

void checkIdentityPreserved()
{
    QImage src(4, 4, QImage::Format_RGB32);
    src.fill(QColor(90, 140, 200));
    const ColorParams identity;
    const QImage out = ColorAdjuster::apply(src, identity);
    assert(!out.isNull());
    for (int y = 0; y < 4; ++y) {
        for (int x = 0; x < 4; ++x) {
            assert(out.pixelColor(x, y) == src.pixelColor(x, y));
        }
    }
    std::printf("ok identity preserved\n");
}

void checkWarmTemperatureRaisesRedLowersBlue()
{
    QImage src(1, 1, QImage::Format_RGB32);
    src.fill(QColor(128, 128, 128));

    ColorParams warm;
    warm.temperature = 100;
    const QImage out = ColorAdjuster::apply(src, warm);
    const QColor c = out.pixelColor(0, 0);
    // Warm: red gain 1.12, blue gain 0.88 on a neutral gray => R > B.
    assert(c.red() > c.blue());
    std::printf("ok warm temperature R>B (r=%d g=%d b=%d)\n",
                c.red(), c.green(), c.blue());

    ColorParams cold;
    cold.temperature = -100;
    const QImage coldOut = ColorAdjuster::apply(src, cold);
    const QColor cc = coldOut.pixelColor(0, 0);
    // Cold: red gain 0.88, blue gain 1.12 => B > R.
    assert(cc.blue() > cc.red());
    std::printf("ok cold temperature B>R (r=%d g=%d b=%d)\n",
                cc.red(), cc.green(), cc.blue());
}

void testTemperatureGainNormalized()
{
    // A small slider value must not saturate the channel. With the previous
    // unnormalized code, temperature +50 produced a gain of 7 (red) and -5
    // (blue); the normalized gain must stay close to 1.
    QImage src(1, 1, QImage::Format_RGB32);
    src.fill(QColor(200, 120, 60));
    ColorParams p;
    p.temperature = 50;
    const QImage out = ColorAdjuster::apply(src, p);
    const QColor c = out.pixelColor(0, 0);
    // Red should stay within [0, 255] and remain close to the original 200,
    // not be clamped to 255 by a huge gain.
    assert(c.red() <= 255);
    assert(c.red() > 150 && c.red() < 255);
    std::printf("ok normalized gain (r=%d g=%d b=%d)\n",
                c.red(), c.green(), c.blue());
}

void checkIdentityLUT()
{
    const ColorParams p;
    const QVector<int> lut = ColorAdjuster::buildBrightnessContrastLUT(p);
    assert(lut.size() == 256);
    for (int v = 0; v < 256; ++v) {
        assert(lut[v] == v);
    }
    std::printf("ok identity LUT\n");
}

} // namespace

int main()
{
    checkIdentityPreserved();
    checkWarmTemperatureRaisesRedLowersBlue();
    testTemperatureGainNormalized();
    checkIdentityLUT();
    std::printf("all color adjuster tests passed\n");
    return 0;
}
