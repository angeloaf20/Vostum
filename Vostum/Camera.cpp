#include "stdafx.h"
#include "Camera.h"

inline constexpr float PITCH_LIMIT = 89.0f;

namespace ve {
	Camera::Camera(const DirectX::XMFLOAT3& position, float fov, float aspectRatio, float nearPlane, float farPlane) :
		Position{ position },
		Fov{ fov },
		AspectRatio{ aspectRatio },
		NearPlane{ nearPlane },
		FarPlane{ farPlane }
	{
		Rotate(0.0f, 0.0f);
	}

	void Camera::Rotate(float dx, float dy)
	{
		Yaw += dx * Sensitivity;
		Pitch += dy * Sensitivity;

		Pitch = std::clamp(Pitch, -PITCH_LIMIT, PITCH_LIMIT);

		const auto pitchRad = DirectX::XMConvertToRadians(Pitch);
		const auto yawRad = DirectX::XMConvertToRadians(Yaw);

			auto rot = DirectX::XMQuaternionRotationRollPitchYaw(pitchRad, yawRad, 0.0f);

		const auto fwd = DirectX::XMVector3Normalize(DirectX::XMVector3Rotate(DirectX::XMVectorSet(0.0f, 0.0f, 1.0f, 0.0f), rot));
		const auto right = DirectX::XMVector3Normalize(DirectX::XMVector3Cross(DirectX::XMVectorSet(0.0f, 1.0f, 0.0f, 0.0f), fwd));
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
		return DirectX::XMMatrixLookAtLH(
			DirectX::XMLoadFloat3(&Position),
			DirectX::XMVectorAdd(DirectX::XMLoadFloat3(&Position), DirectX::XMLoadFloat3(&Forward)),
			DirectX::XMLoadFloat3(&Up)
		);
	}

	DirectX::XMMATRIX Camera::ProjectionMatrix() const
	{
		return DirectX::XMMatrixPerspectiveFovLH(Fov, AspectRatio, NearPlane, FarPlane);
	}

}
