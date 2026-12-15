#include "NativStuff.h"
#include <Windows.h>
#include <string>
#include <shobjidl.h>
#include <vector>
#include "axmol/axmol.h"
#include "LiveEditor.h"
#include <iostream>
#include <fstream>
#include <filesystem>

// #include "axmol/LiveEditor/LiveEditor/FuncPtrs.h"

// #include "axmol/platform/PlatformConfig.h"

std::string sSelectedFile;
std::string sFilePath;

bool ax::extension::LiveEditor::saveFile()
{
    auto fileUtils           = ax::FileUtils::getInstance();
    std::string writablePath = fileUtils->getWritablePath();

    // writablePath  = C:/Users/Peter.PETER-PC/AppData/Local/cpp-tests/
    std::filesystem::path filePath = writablePath + "examplePeter.txt";
    //    AXLOGD("writablePath {}", filePath.c_str());

    // Create an output file stream object
    std::ofstream outFile(filePath);

    // Check if the file stream is open
    if (outFile.is_open())
    {
        bool ret = false;
        scanNodeTree(_target);

        if (axNodeList.size())
            for (auto&& ll : axNodeList)
            {
                outFile << ll->axClass->c_str() << std::endl;
                outFile << ll->node->getName() << std::endl;

                auto parent = ll->parent;
                if (parent)
                {
                    outFile << parent->getName() << std::endl;
                }
                else
                {
                    outFile << "ROOT" << std::endl;
                }

                outFile << ll->node->getPosition().x << std::endl;
                outFile << ll->node->getPosition().y << std::endl;
                outFile << ll->node->getRotation() << std::endl;
                outFile << ll->node->getScale() << std::endl;
                outFile << ll->node->getLocalZOrder() << std::endl;
                outFile << ll->node->getGlobalZOrder() << std::endl;

                if (ll->axClass->contains("ax::Label"))
                {
                    auto obj = (ax::Label*)ll->node;
                    outFile << obj->getString() << std::endl;
                }
                if (ll->axClass->contains("ax::Sprite"))
                {
                    auto obj = (ax::Sprite*)ll->node;
             //       outFile << obj->getString() << std::endl;
                }
            }

        return ret;
    }
    else
    {
        std::cerr << "Failed to open the file." << std::endl;
        return false;
    }

    return true;
}

bool ax::extension::LiveEditor::loadFile()
{
    bool ret                 = false;
    auto fileUtils           = ax::FileUtils::getInstance();
    std::string writablePath = fileUtils->getWritablePath();

    std::string line;
    std::ifstream rfile;

    AxNode* axNode = nullptr;  // new AxNode;
    /*   axNode->node   = nullptr;
       axNode->shadow = nullptr;*/

    //  axNodeList.clear();

    rfile.open(writablePath + "examplePeter.txt");
    if (rfile.is_open())
    {
        AXLOGD("loadFile VVVV --------------------------------------------------------");
        int lineCounter     = 0;
        int realLineCounter = 0;
        while (std::getline(rfile, line))
        {
            AXLOGD("{}  {}  axNodeList.size: {}", lineCounter, line, axNodeList.size());
            switch (lineCounter)
            {
            case 0:
     //           axNode = createAxmolObjectsFromFile(line);
                //  axNode->node->setName(line);
                break;
            case 1:
            {
                axNode->node->setName(line);

                break;
            }
            case 2:
            {
                axNode->nameParent = new std::string(line);
                if (axNode->node->getParent())
                {
                    break;
                }

                for (auto&& ll : axNodeList)
                {
                    AXLOGD("{} == {}", axNode->nameParent->c_str(), ll->getName().data());

                    if (ll->getName().size() > 0)
                    {
                        auto res = axNode->nameParent->find(ll->getName());

                        if (res != std::string::npos)
                        {
                            if (!axNode->node->getParent())
                            {
                                ll->addChild(axNode->node, 0);
                                break;
                            }
                        }
                        else if (line.find("ROOT") != std::string::npos)
                        {
                            _target->addChild(axNode->node, 1);
                            break;
                        }
                    }
                    else
                    {
                        if (_target)
                        {
                            _target->addChild(axNode->node, 1);
                            break;
                        }
                    }
                }

                ////auto parent = _target->getChildByName(axNode->nameParent->c_str());
                // if (!parent || line.find("ROOT") != std::string::npos)
                //     parent = _target;

                // AXLOGD("parent->getName {}", parent->getName());
                // parent->addChild(axNode->node, 1);
                //  auto label = ax_Label(100);
                //  auto parent = _target->getChildByName(axNode->nameParent->c_str());
                //  if (!parent)
                //      parent = _target;
                //  parent->addChild(axNode->node, 1);
                //  parent->addChild(axNode->node, 1);

                break;
            }
            case 3:
            {
                ax::Vec2 pos = axNode->node->getPosition();
                axNode->node->setPosition(ax::Vec2(std::stof(line), pos.y));
                break;
            }
            case 4:
            {
                ax::Vec2 pos = axNode->node->getPosition();
                axNode->node->setPosition(pos.x, std::stof(line));
                break;
            }
            case 5:
                axNode->node->setRotation(std::stoi(line));

                break;
            case 6:
                axNode->node->setScale(std::stof(line));

                break;
            case 7:
                axNode->node->setLocalZOrder(std::stoi(line));

                break;
            case 8:
                axNode->node->setGlobalZOrder(std::stoi(line));

                break;
            case 9:
            {
                if (axNode->axClass->contains("ax::Label"))
                {
                    auto obj = (ax::Label*)axNode->node;
                    obj->setString(line);
                }
                if (axNode->axClass->contains("ax::Sprite"))
                {
                    auto obj = (ax::Sprite*)axNode->node;
                    //       outFile << obj->getString() << std::endl;
                }

            }



                break;

            case 10:

                break;
            case 11:

                break;
            case 12:

                break;
            case 13:

                break;
            case 14:

                break;
            case 15:

                break;
            case 16:

                break;
            case 17:

                break;
            case 18:

                break;
            case 19:

                break;
            case 20:

                break;
            case 21:

                break;
            case 22:

                break;
            default:
                break;
            }

            if (lineCounter >= 8)
            {
                // auto label = ax_Label(100);
                // auto parent = _target->getChildByName(axNode->nameParent->c_str());
                // if (!parent)
                //    parent = _target;
                // parent->addChild(axNode->node, 1);
                if (axNode->shadow == nullptr)
                {
                    axNode->shadow = new ax::Node;
                    axNode->shadow->setColor(axNode->node->getColor());
                    axNode->shadow->setLocalZOrder(axNode->node->getLocalZOrder());
                    axNode->shadow->setGlobalZOrder(axNode->node->getGlobalZOrder());
                }

                axNodeList.emplace_back(axNode);
                lineCounter = 0;
                continue;
            }

            lineCounter++;

            //     return ret;

            //           std::cout << line << std::endl;
        }

        AXLOGD("loadFile ^^^^^ --------------------------------------------------------");
        rfile.close();
        return true;
    }

    return false;
}

void readDirectoryRecursive(const std::string& directoryPath, std::vector<std::string>& fileList)
{

    // std::string mypath = directoryPath;

    // for (auto& line : std::filesystem::directory_iterator(mypath))
    //{
    //     std::cout << line.path() << std::endl;

    // fileList.emplace_back(line.path().generic_string());
    //}

    // Get the list of files and directories in the current directory
    std::vector<std::string> items = ax::FileUtils::getInstance()->listFiles(directoryPath);

    for (const auto& item : items)
    {
        // Check if the item is a directory
        if (ax::FileUtils::getInstance()->isDirectoryExist(item))
        {
            // Recursively read the directory
            readDirectoryRecursive(item, fileList);
        }
        else
        {
            // Add the file to the list
            fileList.emplace_back(item);
        }
    }
}

bool openFile()
{
    //  CREATE FILE OBJECT INSTANCE
    HRESULT f_SysHr = CoInitializeEx(NULL, COINIT_APARTMENTTHREADED | COINIT_DISABLE_OLE1DDE);
    if (FAILED(f_SysHr))
        return FALSE;

    // CREATE FileOpenDialog OBJECT
    IFileOpenDialog* f_FileSystem;
    f_SysHr = CoCreateInstance(CLSID_FileOpenDialog, NULL, CLSCTX_ALL, IID_IFileOpenDialog,
                               reinterpret_cast<void**>(&f_FileSystem));
    if (FAILED(f_SysHr))
    {
        CoUninitialize();
        return FALSE;
    }

    //  SHOW OPEN FILE DIALOG WINDOW
    f_SysHr = f_FileSystem->Show(NULL);
    if (FAILED(f_SysHr))
    {
        f_FileSystem->Release();
        CoUninitialize();
        return FALSE;
    }

    //  RETRIEVE FILE NAME FROM THE SELECTED ITEM
    IShellItem* f_Files;
    f_SysHr = f_FileSystem->GetResult(&f_Files);
    if (FAILED(f_SysHr))
    {
        f_FileSystem->Release();
        CoUninitialize();
        return FALSE;
    }

    //  STORE AND CONVERT THE FILE NAME
    PWSTR f_Path;
    f_SysHr = f_Files->GetDisplayName(SIGDN_FILESYSPATH, &f_Path);
    if (FAILED(f_SysHr))
    {
        f_Files->Release();
        f_FileSystem->Release();
        CoUninitialize();
        return FALSE;
    }

    //  FORMAT AND STORE THE FILE PATH
    std::wstring path(f_Path);
    std::string c(path.begin(), path.end());
    sFilePath = c;

    //  FORMAT STRING FOR EXECUTABLE NAME
    const size_t slash = sFilePath.find_last_of("/\\");
    sSelectedFile      = sFilePath.substr(slash + 1);

    //  SUCCESS, CLEAN UP
    CoTaskMemFree(f_Path);
    f_Files->Release();
    f_FileSystem->Release();
    CoUninitialize();
    return TRUE;
}

// bool result = FALSE;
// int main()
//{
//     result = openFile();
//     switch (result)
//     {
//     case (TRUE):
//     {
//         printf("SELECTED FILE: %s\nFILE PATH: %s\n\n", sSelectedFile.c_str(), sFilePath.c_str());
//         system("pause");
//     }
//     case (FALSE):
//     {
//         printf("ENCOUNTERED AN ERROR: (%d)\n", GetLastError());
//         system("pause");
//     }
//     }
//     return 0;
// }
