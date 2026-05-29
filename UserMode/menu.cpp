#include "menu.h"
#include "features.h"
#include "overlay.h"

#include <dwmapi.h>
#include <d3d11.h>
#include "ImGui/imgui.h"
#include "ImGui/imgui_impl_dx11.h"
#include "ImGui/imgui_impl_win32.h"

#include <cmath>
#include <string>
#include <vector>

namespace Menu {

    void RenderMenu()
    {
        if (!isOpen) return;

        ImGui::SetNextWindowSizeConstraints(ImVec2(700, 410), ImVec2(FLT_MAX, FLT_MAX));
        ImGui::Begin("SoT External", nullptr, ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoCollapse);

        if (ImGui::BeginTable("MainTable", 2, ImGuiTableFlags_BordersInnerV)) {
            ImGui::TableSetupColumn("Left", ImGuiTableColumnFlags_WidthFixed, 375.0f);
            ImGui::TableSetupColumn("Right", ImGuiTableColumnFlags_WidthFixed, 350.0f);

            ImGui::TableNextRow();
            ImGui::TableSetColumnIndex(0);

            ImGui::Checkbox("Enable", &features::crosshair::enable);

            const char* shapeItems[] = { "Dot", "Cross", "Crosshair" };
            int currentShape = static_cast<int>(features::crosshair::shape);
            if (ImGui::Combo("Shape", &currentShape, shapeItems, IM_ARRAYSIZE(shapeItems)))
                features::crosshair::shape = static_cast<features::crosshair::Shape>(currentShape);

            ImGui::SliderFloat("Size", &features::crosshair::size, 1.0f, 50.0f, "%.1f");
            ImGui::SliderFloat("Gap", &features::crosshair::gap, 0.0f, 50.0f, "%.1f");
            ImGui::SliderFloat("Thickness", &features::crosshair::thickness, 0.5f, 10.0f, "%.1f");
            ImGui::SliderFloat("Outline Thickness", &features::crosshair::outlineThickness, 0.0f, 10.0f, "%.1f");
            ImGui::SliderFloat("Dot Size", &features::crosshair::dotSize, 0.5f, 20.0f, "%.1f");

            ImGui::ColorEdit4("Crosshair Color", (float*)&features::crosshair::color, ImGuiColorEditFlags_NoInputs);
            ImGui::ColorEdit4("Outline Color", (float*)&features::crosshair::outlineColor, ImGuiColorEditFlags_NoInputs);

            ImGui::Checkbox("Draw Outline", &features::crosshair::drawOutline);
            ImGui::Checkbox("Center Dot", &features::crosshair::centerDot);

            ImGui::Separator();
            ImGui::Checkbox("Enalbe Tweaks", &features::enalbeTweaks);
            ImGui::Checkbox("QS", &features::QS);
            ImGui::Checkbox("fastReload", &features::fastReload);
            ImGui::Checkbox("fastShoot", &features::fastShoot);
            ImGui::Checkbox("fastScope", &features::fastScope);
            ImGui::Checkbox("fastZoom", &features::fastZoom);

            ImGui::TableSetColumnIndex(1);

            ImGui::Checkbox("FOV", &features::FOV);
            ImGui::Checkbox("noSprint", &features::noSprint);
            ImGui::Checkbox("noZoom", &features::noZoom);
            ImGui::SliderFloat("FOV Value", &features::fov_value, 60.0f, 160.0f, "%.1f");

            ImGui::Separator();

            ImGui::Checkbox("ESP", &features::ESP);
            ImGui::Checkbox("Aimbot", &features::aimbot);
            ImGui::DragFloat("SCALE fine", &features::scale, 0.0001f, 0.0001f, 1.0f, "%.4f");

            ImGui::EndTable();
        }

        ImGui::End();
    }

    void RenderCrosshair()
    {
        if (!features::crosshair::enable)
            return;

        ImDrawList* draw = ImGui::GetBackgroundDrawList();
        ImVec2 s = ImGui::GetIO().DisplaySize;
        ImVec2 c(s.x / 2, s.y / 2);

        float size = features::crosshair::size;
        float th = features::crosshair::thickness;
        float gap = features::crosshair::gap;
        float outline = features::crosshair::outlineThickness;

        ImU32 colMain = features::crosshair::color;
        ImU32 colOut = features::crosshair::outlineColor;

        auto DrawLine = [&](ImVec2 p1, ImVec2 p2)
            {
                if (features::crosshair::drawOutline)
                    draw->AddLine(p1, p2, colOut, th + outline);
                draw->AddLine(p1, p2, colMain, th);
            };

        switch (features::crosshair::shape)
        {
        case features::crosshair::Shape::Dot:
            if (features::crosshair::drawOutline)
                draw->AddCircleFilled(c, features::crosshair::dotSize + outline, colOut);
            draw->AddCircleFilled(c, features::crosshair::dotSize, colMain);
            break;

        case features::crosshair::Shape::Cross:
            DrawLine({ c.x - size, c.y }, { c.x + size, c.y });
            DrawLine({ c.x, c.y - size }, { c.x, c.y + size });
            break;

        case features::crosshair::Shape::Crosshair:

            DrawLine({ c.x - (gap + size), c.y }, { c.x - gap, c.y });
            DrawLine({ c.x + gap, c.y }, { c.x + gap + size, c.y });

            DrawLine({ c.x, c.y - (gap + size) }, { c.x, c.y - gap });
            DrawLine({ c.x, c.y + gap }, { c.x, c.y + gap + size });
            break;
        }

        if (features::crosshair::centerDot && features::crosshair::shape != features::crosshair::Shape::Dot)
        {
            if (features::crosshair::drawOutline)
                draw->AddCircleFilled(c, features::crosshair::dotSize + outline, colOut);
            draw->AddCircleFilled(c, features::crosshair::dotSize, colMain);
        }
    }

    inline float NormalizeAngle(float angle) {
        while (angle < 0) angle += 360.0f;
        while (angle >= 360) angle -= 360.0f;
        return angle;
    }

    inline float AngleDelta(float a, float b) {
        float diff = fmodf(a - b + 540.0f, 360.0f) - 180.0f;
        return diff;
    }

    void RenderHUD()
    {
        auto& io = ImGui::GetIO();
        float screenWidth = io.DisplaySize.x;
        float compassCenterX = screenWidth * 0.5f;
        float compassY = 50.f;
        float pixelsPerDegree = 3.0f;
        float maxAngleVisible = 90.0f;

        ImDrawList* drawList = ImGui::GetForegroundDrawList();
        float baseAngle = NormalizeAngle(infos::playerRot);

        for (int angleStep = 0; angleStep < 360; angleStep += 15) {
            float angle = (float)angleStep;

            float delta = AngleDelta(angle, baseAngle);

            if (fabsf(delta) > maxAngleVisible)
                continue;

            float drawX = compassCenterX + delta * pixelsPerDegree;

            float fade = 1.0f - (fabsf(delta) / maxAngleVisible);
            int alpha = (int)(fade * 255.0f);

            drawList->AddLine(
                ImVec2(drawX, compassY),
                ImVec2(drawX, compassY + 10),
                IM_COL32(255, 255, 255, alpha),
                2.0f
            );

            std::string label;
            float textScale = 1.0f;

            if (fmod(angle, 90.0f) == 0.0f) {
                if (angle == 0) label = "N";
                else if (angle == 90) label = "E";
                else if (angle == 180) label = "S";
                else if (angle == 270) label = "W";
                textScale = 1.5f;
            }
            else if (fmod(angle, 45.0f) == 0.0f) {
                if (angle == 45) label = "NE";
                else if (angle == 135) label = "SE";
                else if (angle == 225) label = "SW";
                else if (angle == 315) label = "NW";
                textScale = 1.2f;
            }
            else {
                label = std::to_string((int)angle);
                textScale = 0.9f;
            }

            if (!label.empty()) {
                ImVec2 textSize = ImGui::CalcTextSize(label.c_str());
                drawList->AddText(
                    ImVec2(drawX - (textSize.x * textScale) * 0.5f + 2.f, compassY - textSize.y * textScale - 5.0f),
                    IM_COL32(255, 255, 255, alpha),
                    label.c_str()
                );
            }
        }

        float triSize = 10.0f;
        float triOffsetY = 40.0f;

        ImVec2 p1(compassCenterX, compassY - 25 + triOffsetY);
        ImVec2 p2(compassCenterX - triSize, compassY - 10 + triOffsetY);
        ImVec2 p3(compassCenterX + triSize, compassY - 10 + triOffsetY);

        drawList->AddTriangleFilled(p1, p2, p3, IM_COL32(255, 255, 255, 255));
    }
}