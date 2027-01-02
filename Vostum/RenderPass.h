#pragma once

namespace ve {
	class Scene;
	class Camera;

	class RenderPass
	{
	public:
		virtual void Execute();
	};
}

