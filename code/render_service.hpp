#ifndef RENDER_H
#define RENDER_H

#include <vulkan/vulkan.hpp>
#include "window_service.hpp"

namespace ve {

	class IRenderService : public IService
	{
	public:
		virtual void Render() = 0;
	};

	class RenderService : public BaseService<IRenderService>
	{
	public:
		RenderService(std::shared_ptr<IWindowService> window);
		~RenderService() = default;

		void Render() override;

	private:
		std::shared_ptr<IWindowService> m_window;
	};

}
#endif
