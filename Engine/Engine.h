#pragma once

#include "Core/Random.h"
#include "Math/Vector2.h"
#include "Math/Vector3.h"
#include "Math/Transform.h"
#include "Math/MathUtils.h"
#include "core/File.h"
#include "Renderer/Texture.h"
#include "Core/StringUtils.h"


#include "Core/Factory.h"

#include "Renderer/Renderer.h"
#include "Input/Input.h"
#include "Renderer/Font.h"
#include "Audio/Audio.h"
#include "Core/GameTime.h"
#include "Renderer/ParticleSystem.h"

#include "Resources/ResourceManager.h"
#include "Components/RendererComponent.h"

#include "Framework/Actor.h"
#include "Framework/Scene.h"
#include "Framework/Game.h"
#include "fmod.hpp"
#include "Framework/Object.h"
#include "Editor/Editor.h"


#define ENGINE			Engine::Get()

namespace nu
{
	class Engine
	{
	public:
	    static Engine& Get() { static Engine engine; return engine; }

		bool Initialize();
		void Shutdown();

		void Update();

		Input& GetInput() { return m_input; }
		Renderer& GetRenderer() { return m_renderer; }
		Time& GetTime() { return m_time; }
		ParticleSystem& GetPS() { return m_particleSystem; }
		Editor& GetEditor() { return m_editor; }

		Engine(const Engine&) = delete;
		Engine& operator = (const Engine&) = delete;

		Audio& GetAudio() { return m_audio; }

	private:
		Engine() = default;

	private:
		Input m_input;
		Renderer m_renderer;
		Audio m_audio;
		ParticleSystem m_particleSystem;
		Time m_time;
		Editor m_editor;
	};
}

