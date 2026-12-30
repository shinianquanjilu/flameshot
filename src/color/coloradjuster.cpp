// SPDX-License-Identifier: GPL-3.0-or-later
// SPDX-FileCopyrightText: 2026 Contributors

#include "color/coloradjuster.h"

#include <QtMath>

static inline int clamp255(int v)
{
    return v < 0 ? 0 : (v > 255 ? 255 : v);
}

QVector<int> ColorAdjuster::buildBrightnessContrastLUT(const ColorParams& p)
{
    QVector<int> lut(256);

    // Contrast factor anchored at mid-gray (128).
    const double c = p.contrast;
    double k;
    if (c >= 0) {
        k = (100.0 + c) / 100.0;
    } else {
        k = 100.0 / (100.0 - c);
    }
    // Brightness maps the [-100, 100] range onto a +/-255 gray offset.
    const double brightnessOffset = p.brightness * 2.55;

    for (int v = 0; v < 256; ++v) {
        double contrasted = (v - 128.0) * k + 128.0;
        lut[v] = clamp255(static_cast<int>(qRound(contrasted + brightnessOffset)));
    }
    return lut;
}

QImage ColorAdjuster::apply(const QImage& source, const ColorParams& p)
{
    if (source.isNull()) {
        return {};
    }
    if (p.isIdentity()) {
        return source.copy();
    }

    // ARGB32 stores pixels as packed QRgb (0xAARRGGBB), so reading/writing
    // through QRgb* scanlines matches qRed/qGreen/qBlue/qAlpha. RGBA8888 must
    // NOT be accessed this way because its byte order differs from QRgb.
    QImage out = source.convertToFormat(QImage::Format_ARGB32);
    const QVector<int> lut = buildBrightnessContrastLUT(p);

    // Saturation factor: 0 -> fully desaturated, 1 -> unchanged.
    const double s = 1.0 + p.saturation / 100.0;
    // Temperature is normalized to [-1, 1] before scaling the channel gain.
    // Positive (warm) raises red and lowers blue; negative (cold) the reverse.
    const double t = p.temperature / 100.0;
    const double redGain = 1.0 + 0.12 * t;
    const double blueGain = 1.0 - 0.12 * t;

    const int width = out.width();
    const int height = out.height();

    for (int y = 0; y < height; ++y) {
        auto* line = reinterpret_cast<QRgb*>(out.scanLine(y));
        for (int x = 0; x < width; ++x) {
            const QRgb px = line[x];
            int r = lut[qRed(px)];
            int g = lut[qGreen(px)];
            int b = lut[qBlue(px)];
            const int a = qAlpha(px);

            // Desaturate toward the BT.601 luminance (R, G, B weights).
            const double gray = 0.299 * r + 0.587 * g + 0.114 * b;
            r = static_cast<int>(gray + (r - gray) * s);
            g = static_cast<int>(gray + (g - gray) * s);
            b = static_cast<int>(gray + (b - gray) * s);

            // Color temperature: warm adds red / removes blue, cold the reverse.
            r = static_cast<int>(r * redGain);
            b = static_cast<int>(b * blueGain);

            line[x] = qRgba(clamp255(r), clamp255(g), clamp255(b), a);
        }
    }
    return out;
}
