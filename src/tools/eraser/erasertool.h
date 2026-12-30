// SPDX-License-Identifier: GPL-3.0-or-later
// SPDX-FileCopyrightText: 2026 Contributors

#pragma once

#include "tools/abstractpathtool.h"

//! Eraser tool.
//!
//! Removes committed annotation strokes whose area intersects the eraser
//! stroke. Unlike a DestinationOut paint operation, it never punches holes
//! into the base screenshot: the original pixels are kept in
//! CaptureContext::origScreenshot and are restored by replaying the remaining
//! annotations on top. The eraser stroke itself is not kept on the canvas.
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

    //! Region covered by the eraser stroke, expanded by the brush radius.
    QRect eraseRect() const;

protected:
    CaptureTool::Type type() const override;

public slots:
    void drawStart(const CaptureContext& context) override;
    void pressed(CaptureContext& context) override;
};
