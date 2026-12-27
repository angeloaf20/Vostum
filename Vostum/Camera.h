#pragma once

namespace ve {
	class Camera
	{
	public:
		Camera(const DirectX::XMFLOAT3& position, float fov = 45.0f, float aspectRatio = (1280.0f/720.0f), float nearPlane = 0.1f, float farPlane = 1000.0f);
	
		void Rotate(float dx, float dy);
		void MoveX(float amount);
		void MoveZ(float amount);

		DirectX::XMMATRIX ViewMatrix() const;
		DirectX::XMMATRIX ProjectionMatrix() const;
		

		DirectX::XMFLOAT3 Position;
		DirectX::XMFLOAT3 Forward{ 0.0f, 0.0f, 1.0f };
		DirectX::XMFLOAT3 Right{ 1.0f, 0.0, 0.0f };
		DirectX::XMFLOAT3 Up{ 0.0f, 1.0f, 0.0f };
		float Pitch{ 0.0f };
		float Yaw{ 0.0f };
		float Fov;
		float AspectRatio;
		float NearPlane;
		float FarPlane;
		float Sensitivity{ 0.25f };

	private:
		DirectX::XMVECTOR m_oldRot;
	};
}
