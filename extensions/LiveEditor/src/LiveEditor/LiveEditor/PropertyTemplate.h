#pragma once

#include "axmol/scene/Node.h"

#include <functional>
#include <string>
#include <variant>
#include <vector>

// "extension" is a namespace ALIAS for "ext" (see NS_AX_EXT_BEGIN/END in ExtensionMacros.h),
// so new content must be defined inside the real namespace "ext", not opened as "ax::extension".
namespace ax::ext
{

// A single property of an object, described generically (label + getter + setter) so it can
// be rendered and edited by one shared ImGui widget instead of each object type hand-writing
// its own ImGui call for every property it wants to expose.
struct PropertyField
{
    using Value = std::variant<float, ax::Vec2, int, bool, std::string, ax::Color32>;

    std::string label;
    std::function<Value()> get;
    std::function<void(const Value&)> set;  // leave unset for a read-only field

    // Only used when the current value is an int: shown as a combo box instead of a plain
    // integer field, e.g. for enums like text alignment. Index i selects enumOptions[i].
    std::vector<std::string> enumOptions;
};

using PropertyTemplate = std::vector<PropertyField>;

// Draws every field of the template with the widget matching its current value's type,
// pulling the value via PropertyField::get and writing it back via PropertyField::set
// (skipped for read-only fields, i.e. where set is empty) whenever the user edits it.
void drawPropertyTemplate(const PropertyTemplate& fields);

}  // namespace ax::ext
