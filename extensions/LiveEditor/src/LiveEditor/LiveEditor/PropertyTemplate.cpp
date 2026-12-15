#include "PropertyTemplate.h"

#include "imgui.h"

#include <cstring>
#include <type_traits>

namespace ax::ext
{

namespace
{

void drawFloat(const PropertyField& field, float value, bool readOnly)
{
    ImGui::DragFloat(field.label.c_str(), &value);
    if (!readOnly && ImGui::IsItemDeactivatedAfterEdit())
        field.set(value);
}

void drawVec2(const PropertyField& field, ax::Vec2 value, bool readOnly)
{
    float v[2] = {value.x, value.y};
    ImGui::DragFloat2(field.label.c_str(), v);
    if (!readOnly && ImGui::IsItemDeactivatedAfterEdit())
        field.set(ax::Vec2(v[0], v[1]));
}

void drawInt(const PropertyField& field, int value, bool readOnly)
{
    if (!field.enumOptions.empty())
    {
        if (value < 0 || value >= static_cast<int>(field.enumOptions.size()))
            value = 0;

        if (ImGui::BeginCombo(field.label.c_str(), field.enumOptions[value].c_str()))
        {
            for (int i = 0; i < static_cast<int>(field.enumOptions.size()); ++i)
            {
                bool selected = (i == value);
                if (ImGui::Selectable(field.enumOptions[i].c_str(), selected) && !readOnly)
                    field.set(i);
                if (selected)
                    ImGui::SetItemDefaultFocus();
            }
            ImGui::EndCombo();
        }
    }
    else
    {
        ImGui::InputInt(field.label.c_str(), &value);
        if (!readOnly && ImGui::IsItemDeactivatedAfterEdit())
            field.set(value);
    }
}

void drawBool(const PropertyField& field, bool value, bool readOnly)
{
    if (ImGui::Checkbox(field.label.c_str(), &value) && !readOnly)
        field.set(value);
}

void drawString(const PropertyField& field, const std::string& value, bool readOnly)
{
    char buf[256];
    std::strncpy(buf, value.c_str(), sizeof(buf) - 1);
    buf[sizeof(buf) - 1] = '\0';
    if (ImGui::InputText(field.label.c_str(), buf, sizeof(buf)) && !readOnly)
        field.set(std::string(buf));
}

void drawColor32(const PropertyField& field, const ax::Color32& value, bool readOnly)
{
    float v[4] = {value.r / 255.f, value.g / 255.f, value.b / 255.f, value.a / 255.f};
    ImGui::ColorEdit4(field.label.c_str(), v);
    if (!readOnly && ImGui::IsItemDeactivatedAfterEdit())
        field.set(ax::Color32(static_cast<uint8_t>(v[0] * 255.f + 0.5f), static_cast<uint8_t>(v[1] * 255.f + 0.5f),
                               static_cast<uint8_t>(v[2] * 255.f + 0.5f), static_cast<uint8_t>(v[3] * 255.f + 0.5f)));
}

}  // namespace

void drawPropertyTemplate(const PropertyTemplate& fields)
{
    for (auto&& field : fields)
    {
        if (!field.get)
            continue;

        bool readOnly = !field.set;

        ImGui::PushID(field.label.c_str());
        if (readOnly)
            ImGui::BeginDisabled();

        PropertyField::Value value = field.get();
        std::visit(
            [&](auto&& v) {
                using T = std::decay_t<decltype(v)>;
                if constexpr (std::is_same_v<T, float>)
                    drawFloat(field, v, readOnly);
                else if constexpr (std::is_same_v<T, ax::Vec2>)
                    drawVec2(field, v, readOnly);
                else if constexpr (std::is_same_v<T, int>)
                    drawInt(field, v, readOnly);
                else if constexpr (std::is_same_v<T, bool>)
                    drawBool(field, v, readOnly);
                else if constexpr (std::is_same_v<T, std::string>)
                    drawString(field, v, readOnly);
                else if constexpr (std::is_same_v<T, ax::Color32>)
                    drawColor32(field, v, readOnly);
            },
            value);

        if (readOnly)
            ImGui::EndDisabled();
        ImGui::PopID();
    }
}

}  // namespace ax::ext
