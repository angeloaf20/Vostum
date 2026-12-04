#include "event_dispatcher.hpp"

namespace ve {
	EventDispatcherService::EventDispatcherService() :
		m_eventQueue{},
		m_eventListeners{}
	{
	}
}
