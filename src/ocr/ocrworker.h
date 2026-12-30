// SPDX-License-Identifier: GPL-3.0-or-later
// SPDX-FileCopyrightText: 2026 Contributors

#pragma once

#include "ocr/ocrdocument.h"

#include <atomic>

#include <QImage>
#include <QObject>

//! Background OCR worker.
//!
//! Lives on a dedicated worker thread. It preprocesses the captured image,
//! runs the offline Tesseract engine, reconstructs lines and paragraphs with
//! the layout analyzer, and reports the result back to the GUI thread through
//! queued signals. The canvas is never modified.
class OcrWorker : public QObject
{
    Q_OBJECT
public:
    explicit OcrWorker(QObject* parent = nullptr);

    //! Override the recognition options (language, PSM, preprocessing, max side).
    //! When not called, sensible defaults are used.
    void setOptions(const OcrOptions& options);

public slots:
    //! Recognize text in \p image using the configured options.
    void recognize(const QImage& image);
    //! Request the in-flight recognition to stop at the next checkpoint.
    void requestCancel();

signals:
    //! Emitted on success with the reconstructed document.
    void finished(OcrDocument document);
    //! Emitted on failure with a short, user-facing reason.
    void failed(QString error);

private:
    OcrOptions m_options;
    std::atomic<bool> m_cancelRequested{false};
};
