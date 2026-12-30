// SPDX-License-Identifier: GPL-3.0-or-later
// SPDX-FileCopyrightText: 2026 Contributors

#include "coloradjustcommand.h"

#include "capturewidget.h"

ColorAdjustCommand::ColorAdjustCommand(CaptureWidget* widget,
                                       const QPixmap& before,
                                       const QPixmap& after)
  : m_widget(widget)
  , m_before(before)
  , m_after(after)
{}

void ColorAdjustCommand::undo()
{
    if (m_widget) {
        m_widget->restoreBaseImage(m_before);
    }
}

void ColorAdjustCommand::redo()
{
    if (m_widget) {
        m_widget->restoreBaseImage(m_after);
    }
}
