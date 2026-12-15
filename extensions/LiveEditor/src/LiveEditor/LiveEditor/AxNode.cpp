#include "AxNode.h"

AxNode::AxNode(ax::Node* n)
{
    node = n;
//    shadow = new ax::Node;;
};


AxNode::AxNode()
{
    node    = nullptr;
    shadow = nullptr;
};

