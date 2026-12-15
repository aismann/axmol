/****************************************************************************
 Copyright (c) 2017-2018 Xiamen Yaji Software Co., Ltd.
 Copyright (c) 2019-present Simdsoft Limited.

 https://axmol.dev/

 SPDX-License-Identifier: MIT
 ****************************************************************************/

// Generated from a Live::Editor "::Save::C++" export (LiveEditorCPP.txt / LiveEditorHPP.txt),
// started from templates/cpp/Source/MainScene.h and wired in as a cpp-tests TestCase so it can be
// opened and verified like any other test.

#pragma once

#include "../BaseTest.h"

DEFINE_TEST_SUITE(LiveEditorExportTests);

class MainScene : public TestCase
{
public:
    CREATE_FUNC(MainScene);

    bool init() override;

    // LIVEEDITOR_CALLBACKS_BEGIN (merge_export.py replaces this block; edit only outside it)
    void axMenuItemFont0Callback(ax::Object* sender);
    void axMenuItemFont1Callback(ax::Object* sender);
    void axMenuItemImage1623Callback(ax::Object* sender);
    void axMenuItemImage1624Callback(ax::Object* sender);
    void axMenuItemImage1625Callback(ax::Object* sender);
    void axMenuItemLabel801Callback(ax::Object* sender);
    // LIVEEDITOR_CALLBACKS_END

private:
    // LIVEEDITOR_MEMBERS_BEGIN (merge_export.py replaces this block; edit only outside it)
    ax::Vec2 center;
    
    ax::Camera* axCamera801 = nullptr;
    ax::MenuItemFont* axMenuItemFont0 = nullptr;
    ax::MenuItemFont* axMenuItemFont1 = nullptr;
    ax::Menu* axMenu801 = nullptr;
    ax::Label* axLabel22 = nullptr;
    ax::Label* axLabel23 = nullptr;
    ax::MenuItemImage* axMenuItemImage1623 = nullptr;
    ax::MenuItemImage* axMenuItemImage1624 = nullptr;
    ax::MenuItemImage* axMenuItemImage1625 = nullptr;
    ax::MenuItemLabel* axMenuItemLabel801 = nullptr;
    ax::Menu* axMenu802 = nullptr;
    // LIVEEDITOR_MEMBERS_END
};
