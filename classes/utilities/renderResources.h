#pragma once
#include "raylib.h"

class RenderResources {
	public:
		static void LoadAlphaCutoutShader() {
			if (m_AlphaCutoutShader.id == 0) {
				m_AlphaCutoutShader = LoadShader(nullptr, "classes/player/artwork/alpha_cutout.fs");
				if (m_AlphaCutoutShader.id == 0) {
					TraceLog(LOG_ERROR, "Failed to load alpha-cutout shader");
				}
			}
		}

		static void UnloadAlphaCutoutShader() {
			if (m_AlphaCutoutShader.id != 0) {
				UnloadShader(m_AlphaCutoutShader);
				m_AlphaCutoutShader = {};
			}
		}

		static void BeginAlphaCutout() {
			BeginShaderMode(m_AlphaCutoutShader);
		}

		static void EndAlphaCutout() {
			EndShaderMode();
		}

	private:
		static inline Shader m_AlphaCutoutShader{};
};
