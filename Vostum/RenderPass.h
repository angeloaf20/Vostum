#pragma once

namespace ve {
	class Scene;
	class Camera;

	class RenderPass
	{
	public:
		virtual void Apply(Scene& scene, Camera& camera);
	};
}

