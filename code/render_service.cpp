#include "render_service.hpp"

namespace ve {
    RenderService::RenderService(std::shared_ptr<IWindowService> window) :
        m_window{ window }
    {
    }

    void RenderService::Render()
    {
    }
}
