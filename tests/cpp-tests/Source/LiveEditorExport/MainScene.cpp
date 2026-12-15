/****************************************************************************
 Copyright (c) 2017-2018 Xiamen Yaji Software Co., Ltd.
 Copyright (c) 2019-present Simdsoft Limited.

 https://axmol.dev/

 SPDX-License-Identifier: MIT
 ****************************************************************************/

#include "MainScene.h"

using namespace ax;

LiveEditorExportTests::LiveEditorExportTests()
{
    ADD_TEST_CASE(MainScene);
}

bool MainScene::init()
{
    if (!TestCase::init())
    {
        return false;
    }

    auto visibleSize = _director->getVisibleSize();
    auto origin       = _director->getVisibleOrigin();

    // LIVEEDITOR_INIT_BEGIN (merge_export.py replaces this block; edit only outside it.
    // A hand-edit made INSIDE this block, like commenting out a line below, is lost the
    // next time ::Save::C++ is merged in -- move anything that must survive a merge
    // outside this block instead, e.g. into a statement placed after LIVEEDITOR_INIT_END.)
    center = ax::Vec2(visibleSize.width / 2 + origin.x, visibleSize.height / 2 + origin.y);

    axCamera801 = ax::Camera::create();
    axCamera801->setName("axCamera801");
    axCamera801->setPosition(Vec2(240, 160));
    this->addChild(axCamera801, 0);

    // axMenu801
    axMenuItemFont0 = ax::MenuItemFont::create("axMenuItemFont0", AX_CALLBACK_1(MainScene::axMenuItemFont0Callback, this));
    axMenuItemFont1 = ax::MenuItemFont::create("axMenuItemFont1", AX_CALLBACK_1(MainScene::axMenuItemFont1Callback, this));
    axMenu801 = ax::Menu::create(axMenuItemFont0, axMenuItemFont1, nullptr);
    axMenu801->setName("axMenu801");
    axMenu801->setPosition(Vec2(240.06256, 188.17926));
    axMenu801->setAnchorPoint(Vec2(0.5f, 0.5f));
    axMenu801->setContentSize(ax::Vec2(480,320));
    this->addChild(axMenu801, 0);

    axLabel22 = ax::Label::createWithTTF("2:Bug422", "fonts/arial.ttf", 26);
    axLabel22->setName("axLabel22");
    axLabel22->setPosition(Vec2(240, 290));
    axLabel22->setAnchorPoint(Vec2(0.5f, 0.5f));
    axLabel22->setLocalZOrder(9999);
    axLabel22->setContentSize(ax::Vec2(112.53125,29.25));
    this->addChild(axLabel22, 9999);

    axLabel23 = ax::Label::createWithTTF("", "fonts/arial.ttf", 16);
    axLabel23->setName("axLabel23");
    axLabel23->setPosition(Vec2(240, 260));
    axLabel23->setAnchorPoint(Vec2(0.5f, 0.5f));
    axLabel23->setLocalZOrder(9999);
    this->addChild(axLabel23, 9999);

    // axMenu802
    axMenuItemImage1623 = ax::MenuItemImage::create("hd/Images/b1.png" ,"hd/Images/b2.png", "", AX_CALLBACK_1(MainScene::axMenuItemImage1623Callback, this));
    axMenuItemImage1623->setPosition(Vec2(142, 23.5));
    axMenuItemImage1623->setAnchorPoint(Vec2(0.5f, 0.5f));

    axMenuItemImage1624 = ax::MenuItemImage::create("hd/Images/r1.png" ,"hd/Images/r2.png", "", AX_CALLBACK_1(MainScene::axMenuItemImage1624Callback, this));
    axMenuItemImage1624->setPosition(Vec2(240, 23.5));
    axMenuItemImage1624->setAnchorPoint(Vec2(0.5f, 0.5f));

    axMenuItemImage1625 = ax::MenuItemImage::create("hd/Images/f1.png" ,"hd/Images/f2.png", "", AX_CALLBACK_1(MainScene::axMenuItemImage1625Callback, this));
    axMenuItemImage1625->setPosition(Vec2(338, 23.5));
    axMenuItemImage1625->setAnchorPoint(Vec2(0.5f, 0.5f));

    axMenuItemLabel801 = ax::MenuItemLabel::create(ax::Label::createWithTTF("Back", "fonts/arial.ttf", 20), AX_CALLBACK_1(MainScene::axMenuItemLabel801Callback, this));
    axMenuItemLabel801->setPosition(Vec2(430, 25));
    axMenuItemLabel801->setAnchorPoint(Vec2(0.5f, 0.5f));

    axMenu802 = ax::Menu::create(axMenuItemImage1623, axMenuItemImage1624, axMenuItemImage1625, axMenuItemLabel801, nullptr);
    axMenu802->setName("axMenu802");
    axMenu802->setPosition(Vec2(0, 0));
    axMenu802->setAnchorPoint(Vec2(0.5f, 0.5f));
    axMenu802->setLocalZOrder(9999);
    axMenu802->setContentSize(ax::Vec2(480,320));
    this->addChild(axMenu802, 9999);
    // LIVEEDITOR_INIT_END

    return true;
}

// LIVEEDITOR_CALLBACK_IMPLS_BEGIN (merge_export.py replaces this block; edit only outside it.
// A stub's body is regenerated on merge, so put real logic in a separate private helper
// method called from the stub instead of editing the stub body directly.)
void MainScene::axMenuItemFont0Callback(ax::Object* sender)
{
    AXLOGD("axMenuItemFont0Callback");
}

void MainScene::axMenuItemFont1Callback(ax::Object* sender)
{
    AXLOGD("axMenuItemFont1Callback");
}

void MainScene::axMenuItemImage1623Callback(ax::Object* sender)
{
    AXLOGD("axMenuItemImage1623Callback");
}

void MainScene::axMenuItemImage1624Callback(ax::Object* sender)
{
    AXLOGD("axMenuItemImage1624Callback");
}

void MainScene::axMenuItemImage1625Callback(ax::Object* sender)
{
    AXLOGD("axMenuItemImage1625Callback");
}

void MainScene::axMenuItemLabel801Callback(ax::Object* sender)
{
    AXLOGD("axMenuItemLabel801Callback");
}
// LIVEEDITOR_CALLBACK_IMPLS_END
