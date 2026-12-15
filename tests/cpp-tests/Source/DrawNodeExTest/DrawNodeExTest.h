/****************************************************************************
Copyright (c) 2019-present Simdsoft Limited.

https://axmol.dev/

SPDX-License-Identifier: MIT
****************************************************************************/
#pragma once

#include "axmol/axmol.h"
#include "../BaseTest.h"

DEFINE_TEST_SUITE(DrawNodeExTests);

/**
 * Draws the same set of primitives with ax::DrawNode (left half of the screen)
 * and ax::DrawNodeEx (right half of the screen) so the two can be compared
 * visually side by side.
 */
class DrawNodeExCompareTest : public TestCase
{
public:
    CREATE_FUNC(DrawNodeExCompareTest);

    DrawNodeExCompareTest();

    std::string title() const override;
    std::string subtitle() const override;

private:
    void drawWithDrawNode(ax::DrawNode* dn, const ax::Vec2& anchor, float colWidth, float colHeight);
    void drawWithDrawNodeEx(ax::DrawNodeEx* dn, const ax::Vec2& anchor, float colWidth, float colHeight);
};
