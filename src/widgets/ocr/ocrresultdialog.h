// SPDX-License-Identifier: GPL-3.0-or-later
// SPDX-FileCopyrightText: 2026 Contributors

#pragma once

#include "ocr/ocrdocument.h"

#include <QDialog>

class QPlainTextEdit;
class QLabel;
class QPushButton;

//! Non-modal dialog that presents the offline OCR result.
//!
//! The recognized text is editable; the user can copy the whole text or the
//! current selection. The dialog never modifies the capture canvas.
class OcrResultDialog : public QDialog
{
    Q_OBJECT
public:
    explicit OcrResultDialog(QWidget* parent = nullptr);

    //! Show the "recognizing" state and disable the copy buttons.
    void setBusy(bool busy, const QString& message = QString());
    //! Fill the dialog with a completed document.
    void setDocument(const OcrDocument& document);
    //! Show an error / unavailable state.
    void setError(const QString& message);

signals:
    //! Emitted when the user requests the in-flight recognition to stop.
    void cancelRequested();

private slots:
    void copyAll();
    void copySelection();

private:
    void refreshButtons();

    QPlainTextEdit* m_textEdit;
    QLabel* m_statusLabel;
    QLabel* m_statsLabel;
    QPushButton* m_copyAllButton;
    QPushButton* m_copySelectionButton;
    QPushButton* m_cancelButton;
    QPushButton* m_closeButton;
    OcrDocument m_document;
    bool m_busy = false;
};
