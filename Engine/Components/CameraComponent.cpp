#include "pch.h"
#include "CameraComponent.h"
#include "Core/Factory.h"
#include "Framework/Actor.h"
#include "Engine.h"

namespace nu
{
	FACTORY_REGISTER(CameraComponent)

	void CameraComponent::Start()
	{
		if (m_aspectRatio == 0.0f)
		{
			m_aspectRatio = Engine::Get().GetRenderer().GetWidth() / (float)Engine::Get().GetRenderer().GetHeight();
		}
	}

	void CameraComponent::Update(float dt)
	{
		glm::vec3 forward = m_owner->GetTransform().Forward();

		m_view = glm::lookAtRH(m_owner->GetTransform().position, m_owner->GetTransform().position + forward, glm::vec3{0, 1, 0});
		
		if (m_projectionType == ProjetionType::Perspetive)
		{
		m_projection = glm::perspectiveRH_ZO(glm::radians(m_fov), m_aspectRatio, m_nearPlane, m_farPlane);
		}
		else if (m_projectionType == ProjetionType::Orthographic)
		{
			float halfHeight = m_size;
		}
	}

	void CameraComponent::Draw(const Renderer& renderer)
	{
	}

	void CameraComponent::Read(const json::value_t& value)
	{
		JSON_READ_NAME(value, "fov", m_fov);
		JSON_READ_NAME(value, "near_plane", m_nearPlane);
		JSON_READ_NAME(value, "far_plane", m_farPlane);
		JSON_READ_NAME(value, "aspect_ratio", m_aspectRatio);
	}

	void CameraComponent::UpdateGui()
	{
		ImGui::Combo("Projection", (int*)&m_projectionType, "Perspetive\0Orthographic\0");
		if (m_projectionType == ProjetionType::Perspetive)
		{
			ImGui::DragFloat("FOV", &m_fov, 0.1f);
		}
		else if (m_projectionType == ProjetionType::Orthographic)
		{
			ImGui::DragFloat("Size", &m_size, 0.1f);
		}

		ImGui::DragFloat("Near Plane", &m_nearPlane, 1.0f);
		ImGui::DragFloat("Far Plane", &m_farPlane, 1.0f);
		ImGui::DragFloat("aspect_ratio", &m_aspectRatio, 1.0f);
	}
}
