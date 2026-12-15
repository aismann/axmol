#include "Grid.h"
//#include "axmol/../Variables.h"

#include "axmol/axmol.h"

#include "ImGuiPresenter.h"
#include <misc/cpp/imgui_stdlib.h>

Grid::Grid() {
    globalZOrder = 0;
    cross = true;
};

Grid::~Grid() {
}

