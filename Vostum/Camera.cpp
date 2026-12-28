#include "stdafx.h"
#include "Camera.h"
#include "Game.h"

inline constexpr float PITCH_LIMIT = 89.0f;

namespace ve {
	Camera::Camera(const DirectX::XMFLOAT3& position, float fov, float aspectRatio, float nearPlane, float farPlane) :
		Position{ position },
		Fov{ fov },
		AspectRatio{ aspectRatio },
		NearPlane{ nearPlane },
		FarPlane{ farPlane }
	{
		m_oldRot = DirectX::XMQuaternionIdentity();
		Rotate(0.0f, 0.0f);
	}

	void Camera::Rotate(float dx, float dy)
	{
		auto dt = Game::Get().GetTimer().GetDeltaTime();

		Yaw += dx * Sensitivity;
		Pitch += dy * Sensitivity;

		Pitch = std::clamp(Pitch, -PITCH_LIMIT, PITCH_LIMIT);

		const auto pitchRad = DirectX::XMConvertToRadians(Pitch);
		const auto yawRad = DirectX::XMConvertToRadians(Yaw);

		//auto rot = DirectX::XMQuaternionRotationRollPitchYaw(pitchRad, yawRad, 0.0f);
		auto newRot = DirectX::XMQuaternionRotationRollPitchYaw(pitchRad, yawRad, 0.0f);
		auto rot = DirectX::XMQuaternionSlerp(m_oldRot, newRot, 0.05f);
		m_oldRot = rot;

		const auto fwd = DirectX::XMVector3Normalize(DirectX::XMVector3Rotate(DirectX::XMVectorSet(0.0f, 0.0f, 1.0f, 0.0f), rot));
		const auto right = DirectX::XMVector3Normalize(DirectX::XMVector3Cross(DirectX::XMVectorSet(0.0f, -1.0f, 0.0f, 0.0f), fwd));
		const auto up = DirectX::XMVector3Normalize(DirectX::XMVector3Cross(right, fwd));

		DirectX::XMStoreFloat3(&Forward, fwd);
		DirectX::XMStoreFloat3(&Right, right);
		DirectX::XMStoreFloat3(&Up, up);
	}

	void Camera::MoveX(float amount)
	{
		auto p = DirectX::XMVectorAdd(
			DirectX::XMLoadFloat3(&Position),
			DirectX::XMVectorScale(DirectX::XMLoadFloat3(&Right), amount));

		DirectX::XMStoreFloat3(&Position, p);
	}

	void Camera::MoveZ(float amount)
	{
		auto p = DirectX::XMVectorAdd(
			DirectX::XMLoadFloat3(&Position), 
			DirectX::XMVectorScale(DirectX::XMLoadFloat3(&Forward), amount));

		DirectX::XMStoreFloat3(&Position, p);
	}

	DirectX::XMMATRIX Camera::ViewMatrix() const
	{
		auto pos = Position;
		if (pos.x == 0.0f
			&& pos.y == 0.0f
			&& pos.z == 0.0f)
		{
			pos.x += 0.00001f;
			pos.y += 0.00001f;
			pos.z += 0.00001f;
		}

		return DirectX::XMMatrixLookAtRH(
			DirectX::XMLoadFloat3(&pos),
			DirectX::XMVectorAdd(DirectX::XMLoadFloat3(&Position), DirectX::XMLoadFloat3(&Forward)),
			DirectX::XMLoadFloat3(&Up)
		);
	}

	DirectX::XMMATRIX Camera::ProjectionMatrix() const
	{
		return DirectX::XMMatrixPerspectiveFovRH(Fov, AspectRatio, NearPlane, FarPlane);
	}

}
