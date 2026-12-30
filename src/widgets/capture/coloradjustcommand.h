// SPDX-License-Identifier: GPL-3.0-or-later
// SPDX-FileCopyrightText: 2026 Contributors

#pragma once

#include <QPixmap>
#include <QUndoCommand>

class CaptureWidget;

//! Undo/redo command for a committed image color adjustment.
//!
//! Unlike annotation objects, color adjustments replace the current base
//! screenshot, so this command snapshots the base image before and after the
//! adjustment. Undo restores the previous base; redo restores the adjusted
//! base. Committed annotations are replayed on top of whichever base is active.
class ColorAdjustCommand : public QUndoCommand
{
public:
    ColorAdjustCommand(CaptureWidget* widget,
                       const QPixmap& before,
                       const QPixmap& after);

    virtual void undo() override;
    virtual void redo() override;

private:
    CaptureWidget* m_widget;
    QPixmap m_before;
    QPixmap m_after;
};
