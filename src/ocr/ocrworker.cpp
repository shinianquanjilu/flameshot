// SPDX-License-Identifier: GPL-3.0-or-later
// SPDX-FileCopyrightText: 2026 Contributors

#include "ocr/ocrworker.h"

#include "ocr/ocrlayoutanalyzer.h"
#include "ocr/ocrpreprocessor.h"

#include <QElapsedTimer>
#include <QtMath>

#ifdef ENABLE_OCR
#include <tesseract/baseapi.h>
#endif

OcrWorker::OcrWorker(QObject* parent)
  : QObject(parent)
{}

void OcrWorker::setOptions(const OcrOptions& options)
{
    m_options = options;
}

void OcrWorker::requestCancel()
{
    m_cancelRequested.store(true);
}

void OcrWorker::recognize(const QImage& image)
{
    m_cancelRequested.store(false);
    if (image.isNull()) {
        emit failed(tr("The capture image is empty."));
        return;
    }

#ifdef ENABLE_OCR
    const OcrOptions options = m_options;
    QElapsedTimer timer;
    timer.start();

    double scaleFactor = 1.0;
    const QImage prepared =
      OcrPreprocessor::prepare(image, options, scaleFactor);

    if (m_cancelRequested.load()) {
        emit failed(tr("OCR cancelled."));
        return;
    }

    tesseract::TessBaseAPI api;
    const QString lang = options.language;
    const int initResult =
      api.Init(nullptr, lang.toUtf8().constData(), tesseract::OEM_LSTM_ONLY);
    if (initResult != 0) {
        emit failed(tr("OCR engine is unavailable. Please check the "
                       "Tesseract installation and language packs."));
        return;
    }

    api.SetPageSegMode(static_cast<tesseract::PageSegMode>(options.psm));
    api.SetImage(prepared.bits(),
                 prepared.width(),
                 prepared.height(),
                 1,
                 prepared.bytesPerLine());

    if (api.Recognize(nullptr) != 0) {
        api.End();
        emit failed(tr("Text recognition timed out or failed."));
        return;
    }

    if (m_cancelRequested.load()) {
        api.End();
        emit failed(tr("OCR cancelled."));
        return;
    }

    QVector<OcrWord> words;
    float confidenceSum = 0.0f;
    int confidenceCount = 0;

    tesseract::ResultIterator* it = api.GetIterator();
    if (it != nullptr) {
        do {
            char* utf8Word = it->GetUTF8Text(tesseract::RIL_WORD);
            if (utf8Word == nullptr) {
                continue;
            }
            const QString text = QString::fromUtf8(utf8Word).trimmed();
            delete[] utf8Word;

            int x1, y1, x2, y2;
            if (!it->BoundingBox(tesseract::RIL_WORD, &x1, &y1, &x2, &y2)) {
                continue;
            }
            const float conf =
              static_cast<float>(it->Confidence(tesseract::RIL_WORD));

            if (text.isEmpty()) {
                continue;
            }

            OcrWord word;
            word.text = text;
            word.confidence = conf;
            // Map the box back to the original image coordinates.
            word.bbox = QRect(
                qRound(x1 / scaleFactor), qRound(y1 / scaleFactor),
                qRound((x2 - x1) / scaleFactor), qRound((y2 - y1) / scaleFactor));
            words.append(word);

            confidenceSum += conf;
            ++confidenceCount;
        } while (it->Next(tesseract::RIL_WORD));
    }
    api.End();

    const QVector<OcrLine> lines = OcrLayoutAnalyzer::buildLines(words);
    const QVector<OcrBlock> blocks = OcrLayoutAnalyzer::buildBlocks(lines);
    const float avgConfidence =
      confidenceCount > 0 ? confidenceSum / confidenceCount : 0.0f;

    OcrDocument doc = OcrLayoutAnalyzer::assemble(
      blocks, lang, static_cast<int>(timer.elapsed()), avgConfidence);
    emit finished(doc);
#else
    Q_UNUSED(image)
    emit failed(tr("OCR is not available in this build (Tesseract support "
                   "was disabled at compile time)."));
#endif
}
