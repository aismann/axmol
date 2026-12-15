#pragma once
//#include "axmol/axmol.h"


#include "axmol/scene/Node.h"

// LiveEditor's Super Class
class AxNode : public ax::Node
{
public:
    enum SpriteType
    {
        sprite,
        plist,
    };

    AxNode();
    AxNode(ax::Node* n);
    AxNode* cloneMe();


//private:
    ax::Node* node;
    ax::Node* shadow;
    ax::Node* parent;
    int id;

    std::string* axClass; // e.g. ax::Label
    std::string* name;
    //parent
    std::string* axClassParent; // e.g. ax::Menu
    std::string* nameParent;

    std::string* infoIntern;
    std::string* infoExtern;
    SpriteType spriteType;

    // Set once this node's C++ has already been emitted by its parent's own Print function
    // (e.g. ax::Menu prints its MenuItemImage/MenuItemLabel children inline, since they must be
    // created before Menu::create() can reference them), so the full-tree scan in
    // LiveEditor::createSourceFromAxmolObject skips printing it again on its own.
    bool printedToSource = false;
};
