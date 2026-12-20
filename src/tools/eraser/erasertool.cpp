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
    Q_UNUSED(pixmap)
    if (m_points.size() < 2) {
        return;
    }

    painter.save();
    // Erase the destination pixels covered by the stroke, keeping the base
    // screenshot untouched.
    painter.setCompositionMode(QPainter::CompositionMode_DestinationOut);
    painter.setRenderHint(QPainter::Antialiasing, false);

    QPen eraserPen;
    eraserPen.setWidth(size());
    eraserPen.setCapStyle(Qt::RoundCap);
    eraserPen.setJoinStyle(Qt::RoundJoin);
    eraserPen.setColor(QColor(0, 0, 0, 255));
    painter.setPen(eraserPen);
    painter.setBrush(Qt::NoBrush);

    painter.drawPolyline(m_points.data(), m_points.size());

    // Stamp round dots at every sampled point so fast movements do not leave
    // gaps between segments.
    const qreal radius = size() / 2.0;
    painter.setBrush(QBrush(QColor(0, 0, 0, 255)));
    painter.setPen(Qt::NoPen);
    for (const QPoint& point : m_points) {
        painter.drawEllipse(QPointF(point), radius, radius);
    }
    painter.restore();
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
