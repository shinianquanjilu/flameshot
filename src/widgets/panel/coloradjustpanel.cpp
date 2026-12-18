// SPDX-License-Identifier: GPL-3.0-or-later
// SPDX-FileCopyrightText: 2026 Contributors

#include "widgets/panel/coloradjustpanel.h"

#include <QFont>
#include <QHBoxLayout>
#include <QLabel>
#include <QPixmap>
#include <QPushButton>
#include <QSlider>
#include <QVBoxLayout>

namespace
{
constexpr int kSliderMin = -100;
constexpr int kSliderMax = 100;
constexpr int kPreviewMaxWidth = 160;
}

ColorAdjustPanel::ColorAdjustPanel(const QPixmap& base, QWidget* parent)
  : QWidget(parent)
  , m_base(base.toImage())
  , m_brightnessSlider(nullptr)
  , m_contrastSlider(nullptr)
  , m_saturationSlider(nullptr)
  , m_temperatureSlider(nullptr)
  , m_brightnessValue(nullptr)
  , m_contrastValue(nullptr)
  , m_saturationValue(nullptr)
  , m_temperatureValue(nullptr)
  , m_previewLabel(nullptr)
  , m_applyButton(nullptr)
  , m_resetButton(nullptr)
  , m_closeButton(nullptr)
{
    auto* mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(16, 16, 16, 16);
    mainLayout->setSpacing(10);

    auto* title = new QLabel(tr("Color Adjust"), this);
    QFont titleFont = title->font();
    titleFont.setBold(true);
    title->setFont(titleFont);
    mainLayout->addWidget(title);

    addParamRow(tr("Brightness"), m_brightnessSlider, m_brightnessValue);
    addParamRow(tr("Contrast"), m_contrastSlider, m_contrastValue);
    addParamRow(tr("Saturation"), m_saturationSlider, m_saturationValue);
    addParamRow(tr("Temperature"), m_temperatureSlider, m_temperatureValue);

    m_previewLabel = new QLabel(this);
    m_previewLabel->setAlignment(Qt::AlignCenter);
    m_previewLabel->setMinimumHeight(80);
    mainLayout->addWidget(m_previewLabel);

    auto* buttonRow = new QHBoxLayout;
    m_applyButton = new QPushButton(tr("Apply"), this);
    m_resetButton = new QPushButton(tr("Reset"), this);
    m_closeButton = new QPushButton(tr("Close"), this);
    buttonRow->addWidget(m_applyButton);
    buttonRow->addWidget(m_resetButton);
    buttonRow->addWidget(m_closeButton);
    mainLayout->addLayout(buttonRow);

    connect(m_applyButton, &QPushButton::clicked, this, [this]() {
        const QImage adjusted = ColorAdjuster::apply(m_base, params());
        emit applyRequested(adjusted);
    });
    connect(m_resetButton, &QPushButton::clicked, this, &ColorAdjustPanel::onReset);
    connect(m_closeButton, &QPushButton::clicked, this,
            &ColorAdjustPanel::panelClosed);

    refreshPreview();
}

void ColorAdjustPanel::addParamRow(const QString& title,
                                   QSlider*& slider,
                                   QLabel*& valueLabel)
{
    auto* row = new QHBoxLayout;
    auto* label = new QLabel(title, this);
    slider = new QSlider(Qt::Horizontal, this);
    slider->setRange(kSliderMin, kSliderMax);
    slider->setValue(0);
    valueLabel = new QLabel(QStringLiteral("0"), this);
    valueLabel->setMinimumWidth(36);
    valueLabel->setAlignment(Qt::AlignCenter);
    row->addWidget(label);
    row->addWidget(slider);
    row->addWidget(valueLabel);
    qobject_cast<QVBoxLayout*>(layout())->addLayout(row);
    connect(slider, &QSlider::valueChanged, this,
            &ColorAdjustPanel::onSliderChanged);
}

ColorParams ColorAdjustPanel::params() const
{
    ColorParams p;
    p.brightness = m_brightnessSlider->value();
    p.contrast = m_contrastSlider->value();
    p.saturation = m_saturationSlider->value();
    p.temperature = m_temperatureSlider->value();
    return p;
}

void ColorAdjustPanel::onSliderChanged()
{
    m_brightnessValue->setText(QString::number(m_brightnessSlider->value()));
    m_contrastValue->setText(QString::number(m_contrastSlider->value()));
    m_saturationValue->setText(QString::number(m_saturationSlider->value()));
    m_temperatureValue->setText(QString::number(m_temperatureSlider->value()));
    refreshPreview();
    emit paramsChanged(params());
}

void ColorAdjustPanel::onReset()
{
    m_brightnessSlider->setValue(0);
    m_contrastSlider->setValue(0);
    m_saturationSlider->setValue(0);
    m_temperatureSlider->setValue(0);
}

void ColorAdjustPanel::refreshPreview()
{
    if (m_base.isNull()) {
        return;
    }
    QImage preview = ColorAdjuster::apply(m_base, params());
    QPixmap pix = QPixmap::fromImage(preview).scaled(
        kPreviewMaxWidth, kPreviewMaxWidth, Qt::KeepAspectRatio,
        Qt::SmoothTransformation);
    m_previewLabel->setPixmap(pix);
}
