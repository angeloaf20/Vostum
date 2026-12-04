#ifndef RENDER_WINDOW_HPP
#define RENDER_WINDOW_HPP

#include "service.hpp"
#include "window_handle.hpp"
#include "service_locator.hpp"

namespace ve {
	class IWindowService : public IService
	{
	public:
		virtual void PollEvents() = 0;
		virtual int GetWidth() const = 0;
		virtual int GetHeight() const = 0;

	protected:
		WindowHandle m_windowHandle = nullptr;
	};

	class RenderWindow : public BaseService<IWindowService>
	{
	public:
		RenderWindow(std::shared_ptr<ServiceLocator> serviceLocator, int width, int height);
		~RenderWindow();

		void PollEvents() override;
		int GetWidth() const override;
		int GetHeight() const override;

	private:
		std::shared_ptr<ServiceLocator> m_serviceLocator;
		WindowHandle m_windowHandle = nullptr;
		int m_width;
		int m_height;
	};
}


#endif
