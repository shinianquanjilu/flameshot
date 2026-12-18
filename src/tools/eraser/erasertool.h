// SPDX-License-Identifier: GPL-3.0-or-later
// SPDX-FileCopyrightText: 2026 Contributors

#pragma once

#include "tools/abstractpathtool.h"

//! Eraser tool.
//!
//! Erases annotation strokes on the working surface using a DestinationOut
//! composition. The untouched base screenshot is kept in
//! CaptureContext::origScreenshot and is never overwritten by this tool.
//! The eraser diameter follows the shared tool size (1..100 px).
class EraserTool : public AbstractPathTool
{
    Q_OBJECT
public:
    explicit EraserTool(QObject* parent = nullptr);

    QIcon icon(const QColor& background, bool inEditor) const override;
    QString name() const override;
    QString description() const override;

    CaptureTool* copy(QObject* parent = nullptr) override;

    void process(QPainter& painter, const QPixmap& pixmap) override;
    void paintMousePreview(QPainter& painter,
                           const CaptureContext& context) override;

protected:
    CaptureTool::Type type() const override;

public slots:
    void drawStart(const CaptureContext& context) override;
    void pressed(CaptureContext& context) override;
};
