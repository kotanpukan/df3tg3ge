#pragma once
#include "ImGui/imgui.h"

namespace features {
	//FOV
	inline bool FOV = false;
	inline float fov_value = 110.0f;
	inline float cannon_fov = 110.0f;
	inline float capstan_fov = 110.0f;
	inline float ladder_fov = 110.0f;
	inline float wheel_fov = 110.0f;
	inline float map_fov = 110.0f;
	inline float roboat_fov = 110.0f;
	inline float sails_fov = 110.0f;
	inline float talebook_fov = 110.0f;
	inline float bareel_fov = 110.0f;
	inline bool noZoom = false;
	inline bool noSprint = false;

	//Weapon
	inline bool enalbeTweaks = false;
	inline bool QS = false;
	inline bool fastReload = false;
	inline bool fastShoot = false;
	inline bool fastScope = false;
	inline bool fastZoom = false;

	//Crosshair
	namespace crosshair {

		inline bool enable = false;

		enum class Shape {
			Dot,
			Cross,
			Crosshair
		};

		inline Shape shape = Shape::Crosshair;

		inline float size = 8.0f;
		inline float thickness = 2.0f;
		inline float gap = 4.0f;
		inline float outlineThickness = 1.5f;

		inline ImColor color = ImColor(0.0f, 1.0f, 1.0f, 1.0f);
		inline ImColor outlineColor = ImColor(0.0f, 0.0f, 0.0f, 1.0f);

		inline bool drawOutline = true;
		inline bool centerDot = false;
		inline float dotSize = 2.0f;
	}

	inline bool ESP = false;
	inline bool aimbot = false;
	inline float scale = 0.0f;

	namespace freecam {
		inline bool enabled = false;
		inline float freecam_Speed = 8.0f;
	}
}