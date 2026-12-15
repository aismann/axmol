#include "serialize.h"
#include "LiveEditor.h"
#include "axmol/axmol.h"
#include "AxNode.h"

/*
ax::object
name
parent
position
rotation
scale
localeZ
globalZ
showProperties
    label::string
    sprite::image
    button::images...



*/

void ax::extension::LiveEditor::gotoRenameNode(AxNode* axNode)
{

    AXLOGD("{}", __FUNCSIG__);
}
void ax::extension::LiveEditor::gotoDeleteNode(AxNode* axNode)
{
    axNode->node->autorelease();
    AXLOGD("{}", __FUNCSIG__);
}

void ax::extension::LiveEditor::serializeNodeTree()
{
    scanNodeTree(_target);

    //if (axNodeList.size())
    //    for (auto&& ll : axNodeList)
    //    {
    //        AXLOGD("typeID: {}", ll->axClass->c_str());
    //        AXLOGD("Name: {}", ll->node->getName());
    //        auto parent = ll->parent;
    //        if (parent)
    //        {
    //            AXLOGD("Parent: {}", parent->getName());
    //        }
    //        else
    //            AXLOGD("Parent: ROOT");

    //        AXLOGD("Position: {} {}", ll->node->getPosition().x, ll->node->getPosition().y);
    //        AXLOGD("Rotation: {}", ll->node->getRotation());
    //        AXLOGD("Scale: {}", ll->node->getScale());
    //        AXLOGD("LocalZOrder: {}", ll->node->getLocalZOrder());
    //        AXLOGD("GlobalZOrder: {}", ll->node->getGlobalZOrder());
    //    }
}

bool ax::extension::LiveEditor::loadNodeTree()
{
    bool ret = false;
    scanNodeTree(_target);

    //if (axNodeList.size())
    //    for (auto&& ll : axNodeList)
    //    {
    //        AXLOGD("typeID: {}", ll->axClass->c_str());
    //        AXLOGD("Name: {}", ll->node->getName());
    //        auto parent = ll->parent;
    //        if (parent)
    //        {
    //            AXLOGD("Parent: {}", parent->getName());
    //        }
    //        else
    //            AXLOGD("Parent: ROOT");

    //        AXLOGD("Position: {} {}", ll->node->getPosition().x, ll->node->getPosition().y);
    //        AXLOGD("Rotation: {}", ll->node->getRotation());
    //        AXLOGD("Scale: {}", ll->node->getScale());
    //        AXLOGD("LocalZOrder: {}", ll->node->getLocalZOrder());
    //        AXLOGD("GlobalZOrder: {}", ll->node->getGlobalZOrder());
    //    }

    return ret;
}

//auto fileUtils = FileUtils::getInstance();
//// writable path:
//// in android => /data/data/package_name/files/
//std::string path = fileUtils->getWritablePath() + "parameters.txt";
//if (!fileUtils->isFileExist(path))
//{
//    // First time, copy to writable path
//    auto data = fileUtils->getDataFromFile("parameters.txt");
//    fileUtils->writeDataToFile(data, path);
//}
//else
//{
//    // After the second time
//
//    // read
//    std::string text = fileUtils->getStringFromFile(path);
//    ...
//
//        // write
//        std::string newText = "....";
//    fileUtils->writeStringToFile(newText, path);
//}



//auto contents = FileUtils::getInstance()->getStringFromFile("file_under_resources_folder");

//std::string fullPath     = CCFileUtils::fullPathFromRelativePath(YOUR_FILENAME);
//unsigned char* mFileData = NULL;
//unsigned long bufferSize = 0;
//mFileData                = CCFileUtils::getFileData(fullPath.c_str(), "r", &bufferSize); 


//
//std::string path = CCFileUtils::sharedFileUtils()->getWriteablePath() + "\\file.ext";
//FILE* f          = fopen(path.c_str(), "rb");
//
//if (f == NULL)
//{
//    // do stuff to create the empty data
//}
//else
//{
//    int count;
//    fread(&count, sizeof(int), 1, f);
//    for (int i = 0; i < count; i++)
//    {
//        my_struct p;
//        fread(&p, sizeof(my_struct), 1, f);
//        vector.push_back(p);  // vector of my_struct
//    }
//}


//write

//std::string path = CCFileUtils::sharedFileUtils()->getWriteablePath() + "\\file.ext";
//FILE* f          = fopen(path.c_str(), "wb");
//
//int size = vector.size();  // number of items to save
//fwrite(&size, sizeof(int), 1, f);
//for(unsigned int i = 0; i


bool ax::extension::LiveEditor::saveNodeTree()
{

    //		std::string filepath = FileDialogs::SaveFile("Hazel Scene (*.hazel)\0*.hazel\0");
    // if (!filepath.empty())
    //{
    //    SerializeScene(m_ActiveScene, filepath);
    //    m_EditorScenePath = filepath;
    //}

    auto fileUtils           = FileUtils::getInstance();
    std::string writablePath = fileUtils->getWritablePath();
    std::string musicFile    = "background.mp3";
    std::string saveFilePath = writablePath + "PeterEismann.txt";

 //   _oldSearchPaths = fileUtils->getOriginalSearchPaths();
    fileUtils->addSearchPath(writablePath, true);

    if (!fileUtils->isFileExist(saveFilePath))
    {
        Data data = fileUtils->getDataFromFile(musicFile);
        auto fp   = fopen(saveFilePath.c_str(), "wb");
        if (fp != nullptr)
        {
            fwrite(data.getBytes(), data.getSize(), 1, fp);
            fclose(fp);
        }
    }

    bool ret = false;
    scanNodeTree(_target);

    //if (axNodeList.size())
    //    for (auto&& ll : axNodeList)
    //    {
    //        AXLOGD("typeID: {}", ll->axClass->c_str());
    //        AXLOGD("Name: {}", ll->node->getName());
    //        auto parent = ll->parent;
    //        if (parent)
    //        {
    //            AXLOGD("Parent: {}", parent->getName());
    //        }
    //        else
    //            AXLOGD("Parent: ROOT");

    //        AXLOGD("Position: {} {}", ll->node->getPosition().x, ll->node->getPosition().y);
    //        AXLOGD("Rotation: {}", ll->node->getRotation());
    //        AXLOGD("Scale: {}", ll->node->getScale());
    //        AXLOGD("LocalZOrder: {}", ll->node->getLocalZOrder());
    //        AXLOGD("GlobalZOrder: {}", ll->node->getGlobalZOrder());
    //    }

    return ret;
}

bool ax::extension::LiveEditor::loadJsonNodeTree()
{
    bool ret = false;
    scanNodeTree(_target);

    //if (axNodeList.size())
    //    for (auto&& ll : axNodeList)
    //    {
    //        AXLOGD("typeID: {}", ll->axClass->c_str());
    //        AXLOGD("Name: {}", ll->node->getName());
    //        auto parent = ll->parent;
    //        if (parent)
    //        {
    //            AXLOGD("Parent: {}", parent->getName());
    //        }
    //        else
    //            AXLOGD("Parent: ROOT");

    //        AXLOGD("Position: {} {}", ll->node->getPosition().x, ll->node->getPosition().y);
    //        AXLOGD("Rotation: {}", ll->node->getRotation());
    //        AXLOGD("Scale: {}", ll->node->getScale());
    //        AXLOGD("LocalZOrder: {}", ll->node->getLocalZOrder());
    //        AXLOGD("GlobalZOrder: {}", ll->node->getGlobalZOrder());
    //    }

    return ret;
}

bool ax::extension::LiveEditor::saveJsonNodeTree()
{
    bool ret = false;
    scanNodeTree(_target);

 //   if (axNodeList.size())
        //for (auto&& ll : axNodeList)
        //{
        //    AXLOGD("typeID: {}", ll->axClass->c_str());
        //    AXLOGD("Name: {}", ll->node->getName());
        //    auto parent = ll->parent;
        //    if (parent)
        //    {
        //        AXLOGD("Parent: {}", parent->getName());
        //    }
        //    else
        //        AXLOGD("Parent: ROOT");

        //    AXLOGD("Position: {} {}", ll->node->getPosition().x, ll->node->getPosition().y);
        //    AXLOGD("Rotation: {}", ll->node->getRotation());
        //    AXLOGD("Scale: {}", ll->node->getScale());
        //    AXLOGD("LocalZOrder: {}", ll->node->getLocalZOrder());
        //    AXLOGD("GlobalZOrder: {}", ll->node->getGlobalZOrder());
        //}

    return ret;
}

bool ax::extension::LiveEditor::saveCPPNodeTree()
{
    bool ret = false;
    scanNodeTree(_target);

    //if (axNodeList.size())
        //for (auto&& ll : axNodeList)
        //{
        //    AXLOGD("typeID: {}", ll->axClass->c_str());
        //    AXLOGD("Name: {}", ll->node->getName());
        //    auto parent = ll->parent;
        //    if (parent)
        //    {
        //        AXLOGD("Parent: {}", parent->getName());
        //    }
        //    else
        //        AXLOGD("Parent: ROOT");

        //    AXLOGD("Position: {} {}", ll->node->getPosition().x, ll->node->getPosition().y);
        //    AXLOGD("Rotation: {}", ll->node->getRotation());
        //    AXLOGD("Scale: {}", ll->node->getScale());
        //    AXLOGD("LocalZOrder: {}", ll->node->getLocalZOrder());
        //    AXLOGD("GlobalZOrder: {}", ll->node->getGlobalZOrder());
        //}

    return ret;
}
