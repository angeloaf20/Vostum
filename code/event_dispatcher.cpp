#include "event_dispatcher.hpp"

namespace ve {
	EventDispatcherService::EventDispatcherService() :
		m_eventQueue{},
		m_eventListeners{}
	{
	}	

	void EventDispatcherService::Process()
	{
		while (!m_eventQueue.empty())
		{
			auto& event = m_eventQueue.front();
			auto typeIndex = event->GetTypeIndex();
			if (m_eventListeners.find(typeIndex) != m_eventListeners.end())
			{
				auto listeners = m_eventListeners[typeIndex];
				for (auto& listener : listeners)
				{
					listener->Execute(*event);
				}
			}

			m_eventQueue.pop();
		}
	}
}
