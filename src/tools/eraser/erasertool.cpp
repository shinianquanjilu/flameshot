// SPDX-License-Identifier: GPL-3.0-or-later
// SPDX-FileCopyrightText: 2026 Contributors

#include "erasertool.h"

#include <QPainter>

EraserTool::EraserTool(QObject* parent)
  : AbstractPathTool(parent)
{}

QIcon EraserTool::icon(const QColor& background, bool inEditor) const
{
    Q_UNUSED(inEditor)
    return QIcon(iconPath(background) + "delete.svg");
}

QString EraserTool::name() const
{
    return tr("Eraser");
}

CaptureTool::Type EraserTool::type() const
{
    return CaptureTool::TYPE_ERASER;
}

QString EraserTool::description() const
{
    return tr("Erase annotation strokes");
}

CaptureTool* EraserTool::copy(QObject* parent)
{
    auto* tool = new EraserTool(parent);
    copyParams(this, tool);
    return tool;
}

void EraserTool::process(QPainter& painter, const QPixmap& pixmap)
{
    // The eraser does not paint onto the composite pixmap. Its effect is applied
    // at release time by removing the intersecting committed annotation
    // objects, which keeps the base screenshot pixels intact.
    Q_UNUSED(painter)
    Q_UNUSED(pixmap)
}

QRect EraserTool::eraseRect() const
{
    const qreal radius = size() / 2.0;
    QRect rect = boundingRect();
    rect = rect.adjusted(-static_cast<int>(radius),
                         -static_cast<int>(radius),
                         static_cast<int>(radius),
                         static_cast<int>(radius));
    return rect;
}

void EraserTool::paintMousePreview(QPainter& painter,
                                   const CaptureContext& context)
{
    const int radius = qMax(1, context.toolSize / 2);
    painter.save();
    painter.setPen(QPen(context.color, 1, Qt::DashLine));
    painter.setBrush(Qt::NoBrush);
    painter.drawEllipse(context.mousePos, radius, radius);
    painter.restore();
}

void EraserTool::drawStart(const CaptureContext& context)
{
    onSizeChanged(context.toolSize);
    m_points.append(context.mousePos);
    m_pathArea.setTopLeft(context.mousePos);
    m_pathArea.setBottomRight(context.mousePos);
}

void EraserTool::pressed(CaptureContext& context)
{
    Q_UNUSED(context)
}
