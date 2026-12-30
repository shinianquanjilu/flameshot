// SPDX-License-Identifier: GPL-3.0-or-later
// SPDX-FileCopyrightText: 2026 Contributors
//
// Headless unit tests for the eraser tool's pure behavior. The eraser removes
// committed annotation objects at release time and deliberately does not paint
// onto the base screenshot. These tests verify the tool identity, sizing,
// hit-region geometry and copy consistency without a QGuiApplication or a
// display; the object-level removal itself lives in CaptureWidget and is
// exercised manually against the real editor.

#include "tools/eraser/erasertool.h"

#include <QPoint>
#include <QRect>
#include <cassert>
#include <cstdio>

namespace
{

void checkToolIdentity()
{
    EraserTool tool;
    assert(tool.type() == CaptureTool::TYPE_ERASER);
    assert(!tool.name().isEmpty());
    assert(!tool.description().isEmpty());
    assert(tool.isSelectable());
    assert(!tool.closeOnButtonPressed());
    assert(tool.showMousePreview());
    std::printf("ok eraser tool identity and flags\n");
}

void checkSizing()
{
    EraserTool tool;
    tool.onSizeChanged(20);
    assert(tool.size() == 20);
    std::printf("ok eraser size follows shared tool size\n");
}

void checkEraseRegionGeometry()
{
    EraserTool tool;
    tool.onSizeChanged(20);
    tool.drawMove(QPoint(100, 100));
    tool.drawMove(QPoint(120, 100));

    assert(tool.isValid());
    const QRect region = tool.eraseRect();
    assert(region.contains(QPoint(100, 100)));
    assert(region.contains(QPoint(120, 100)));
    // The region is expanded by the brush radius, so it is wider than the
    // raw point span.
    assert(region.width() > 20);
    std::printf("ok erase region expands around the stroke (x=%d y=%d w=%d h=%d)\n",
                region.x(), region.y(), region.width(), region.height());
}

void checkCopyMatchesType()
{
    EraserTool tool;
    tool.onSizeChanged(20);
    CaptureTool* copy = tool.copy();
    assert(copy != nullptr);
    assert(copy->type() == CaptureTool::TYPE_ERASER);
    assert(copy->size() == 20);
    delete copy;
    std::printf("ok copied eraser keeps type and size\n");
}

} // namespace

int main()
{
    checkToolIdentity();
    checkSizing();
    checkEraseRegionGeometry();
    checkCopyMatchesType();
    std::printf("all eraser headless tests passed\n");
    return 0;
}
