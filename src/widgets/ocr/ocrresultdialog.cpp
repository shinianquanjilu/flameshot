// SPDX-License-Identifier: GPL-3.0-or-later
// SPDX-FileCopyrightText: 2026 Contributors

#include "widgets/ocr/ocrresultdialog.h"

#include <QApplication>
#include <QClipboard>
#include <QHBoxLayout>
#include <QLabel>
#include <QPlainTextEdit>
#include <QPushButton>
#include <QVBoxLayout>

OcrResultDialog::OcrResultDialog(QWidget* parent)
  : QDialog(parent)
{
    setWindowTitle(tr("OCR Recognition"));
    resize(720, 480);

    auto* mainLayout = new QVBoxLayout(this);

    m_statusLabel = new QLabel(this);
    mainLayout->addWidget(m_statusLabel);

    m_textEdit = new QPlainTextEdit(this);
    m_textEdit->setPlaceholderText(tr("No recognizable text detected."));
    mainLayout->addWidget(m_textEdit);

    m_statsLabel = new QLabel(this);
    mainLayout->addWidget(m_statsLabel);

    auto* buttonRow = new QHBoxLayout;
    m_copySelectionButton = new QPushButton(tr("Copy Selection"), this);
    m_copyAllButton = new QPushButton(tr("Copy All"), this);
    m_cancelButton = new QPushButton(tr("Cancel"), this);
    m_closeButton = new QPushButton(tr("Close"), this);
    buttonRow->addWidget(m_copySelectionButton);
    buttonRow->addWidget(m_copyAllButton);
    buttonRow->addWidget(m_cancelButton);
    buttonRow->addStretch();
    buttonRow->addWidget(m_closeButton);
    mainLayout->addLayout(buttonRow);

    connect(m_copyAllButton, &QPushButton::clicked, this,
            &OcrResultDialog::copyAll);
    connect(m_copySelectionButton, &QPushButton::clicked, this,
            &OcrResultDialog::copySelection);
    connect(m_closeButton, &QPushButton::clicked, this, &QDialog::close);
    connect(m_cancelButton, &QPushButton::clicked, this,
            [this]() { emit cancelRequested(); });
    connect(m_textEdit, &QPlainTextEdit::copyAvailable, this,
            [this](bool available) {
                m_copySelectionButton->setEnabled(available && !m_busy);
            });

    refreshButtons();
}

void OcrResultDialog::setBusy(bool busy, const QString& message)
{
    m_busy = busy;
    m_textEdit->setReadOnly(busy);
    if (busy) {
        m_textEdit->setPlainText(message.isEmpty() ? tr("Recognizing…")
                                                   : message);
        m_statusLabel->setText(tr("Working offline…"));
        m_statsLabel->clear();
    }
    refreshButtons();
}

void OcrResultDialog::setDocument(const OcrDocument& document)
{
    m_document = document;
    m_busy = false;
    m_textEdit->setReadOnly(false);

    if (document.isEmpty()) {
        m_textEdit->clear();
        m_statusLabel->setText(
          tr("No recognizable text was detected. Make sure the capture "
             "contains clear text."));
        m_statsLabel->clear();
    } else {
        m_textEdit->setPlainText(document.plainText);
        int lineCount = 0;
        for (const auto& block : document.blocks) {
            lineCount += block.lines.size();
        }
        m_statusLabel->setText(
          tr("Language: %1 · %2 ms · Offline").arg(document.lang).arg(
            document.elapsedMs));
        m_statsLabel->setText(
          tr("Paragraphs: %1 · Lines: %2 · Characters: %3 · Avg. "
             "confidence: %4%")
            .arg(document.blocks.size())
            .arg(lineCount)
            .arg(document.plainText.length())
            .arg(static_cast<int>(document.avgConfidence)));
    }
    refreshButtons();
}

void OcrResultDialog::setError(const QString& message)
{
    m_busy = false;
    m_textEdit->setReadOnly(false);
    m_textEdit->clear();
    m_statusLabel->setText(message);
    m_statsLabel->clear();
    refreshButtons();
}

void OcrResultDialog::copyAll()
{
    const QString text = m_textEdit->toPlainText();
    if (text.isEmpty()) {
        return;
    }
    QApplication::clipboard()->setText(text);
    m_statusLabel->setText(tr("Copied %1 characters.").arg(text.length()));
}

void OcrResultDialog::copySelection()
{
    const QString selected = m_textEdit->textCursor().selectedText();
    if (selected.isEmpty()) {
        return;
    }
    QApplication::clipboard()->setText(selected);
    m_statusLabel->setText(tr("Copied %1 characters.").arg(selected.length()));
}

void OcrResultDialog::refreshButtons()
{
    m_copyAllButton->setEnabled(!m_busy && !m_textEdit->toPlainText().isEmpty());
    m_copySelectionButton->setEnabled(
      !m_busy && m_textEdit->textCursor().hasSelection());
    m_cancelButton->setEnabled(m_busy);
}
