// SPDX-License-Identifier: GPL-3.0-or-later
// SPDX-FileCopyrightText: 2026 Contributors

#include "coloradjusttool.h"

ColorAdjustTool::ColorAdjustTool(QObject* parent)
  : AbstractActionTool(parent)
{}

bool ColorAdjustTool::closeOnButtonPressed() const
{
    return false;
}

QIcon ColorAdjustTool::icon(const QColor& background, bool inEditor) const
{
    Q_UNUSED(inEditor)
    return QIcon(iconPath(background) + "colorize.svg");
}

QString ColorAdjustTool::name() const
{
    return tr("Color Adjust");
}

CaptureTool::Type ColorAdjustTool::type() const
{
    return CaptureTool::TYPE_COLORADJUST;
}

QString ColorAdjustTool::description() const
{
    return tr("Adjust brightness, contrast, saturation and temperature");
}

CaptureTool* ColorAdjustTool::copy(QObject* parent)
{
    return new ColorAdjustTool(parent);
}

void ColorAdjustTool::pressed(CaptureContext& context)
{
    Q_UNUSED(context)
    emit requestAction(REQ_OPEN_COLOR_PANEL);
}
