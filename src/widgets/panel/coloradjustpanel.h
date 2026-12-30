// SPDX-License-Identifier: GPL-3.0-or-later
// SPDX-FileCopyrightText: 2026 Contributors

#pragma once

#include "color/coloradjuster.h"

#include <QImage>
#include <QWidget>

class QSlider;
class QLabel;
class QPushButton;

//! Floating side panel for the image color adjustment feature.
//!
//! Offers four sliders (brightness, contrast, saturation, color temperature)
//! in the range [-100, 100], a reset action and an apply action. While the
//! user drags a slider, \ref paramsChanged carries the current parameters so
//! the main canvas can render a live preview. The full-resolution result is
//! committed on Apply or when the panel is closed.
class ColorAdjustPanel : public QWidget
{
    Q_OBJECT
public:
    explicit ColorAdjustPanel(const QPixmap& base, QWidget* parent = nullptr);

    ColorParams params() const;

    //! Refresh the base image the adjustments are computed from. Called after
    //! an adjustment is committed so a second Apply does not revert to the
    //! original screenshot.
    void setBaseImage(const QImage& base);

signals:
    //! Emitted while the user drags a slider, for live preview refresh.
    void paramsChanged(const ColorParams& params);
    //! Emitted on Apply (or on close) carrying the full-resolution adjusted image.
    void applyRequested(const QImage& image);
    //! Emitted when the panel is closed.
    void panelClosed();

private slots:
    void onSliderChanged();
    void onReset();
    void onClose();

private:
    void addParamRow(const QString& title,
                     QSlider*& slider,
                     QLabel*& valueLabel);
    void refreshPreview();

    QImage m_base;
    QSlider* m_brightnessSlider;
    QSlider* m_contrastSlider;
    QSlider* m_saturationSlider;
    QSlider* m_temperatureSlider;
    QLabel* m_brightnessValue;
    QLabel* m_contrastValue;
    QLabel* m_saturationValue;
    QLabel* m_temperatureValue;
    QLabel* m_previewLabel;
    QPushButton* m_applyButton;
    QPushButton* m_resetButton;
    QPushButton* m_closeButton;
};
